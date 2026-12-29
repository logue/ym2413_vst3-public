#include "Vst2413SController.h"
#include "Vst2413SIds.h"
#include "OutputGain.h"
#include "SynthDriver.h"
#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ustring.h"
#include "pluginterfaces/vst/ivstcomponent.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace Steinberg::Vst {
using namespace Vst2413S;

namespace {
// On/off parameter: 0 is off and any other value is on, as in the processor.
class SwitchParameter final : public Parameter {
public:
    SwitchParameter (const TChar* title, ParamID tag, ParamValue defaultValue)
    : Parameter (title, tag, nullptr, defaultValue, 1, ParameterInfo::kCanAutomate) {}
    bool setNormalized (ParamValue value) SMTG_OVERRIDE { return Parameter::setNormalized (toPlain (value)); }
    ParamValue toPlain (ParamValue value) const SMTG_OVERRIDE { return value > 0.0 ? 1.0 : 0.0; }
};

// Parameters that exist for both operators use the MSB/LSB controller pairs:
// the MSB number sets the modulator and the LSB number sets the carrier.
constexpr CtrlNumber kLsbOffset = 32;

struct OperatorControllerPair {
    CtrlNumber msb;
    ParamID modulator;
    ParamID carrier;
};

constexpr OperatorControllerPair kOperatorControllers[] = {
    {16, kAR0, kAR1},
    {17, kDR0, kDR1},
    {18, kSL0, kSL1},
    {19, kRR0, kRR1},
    {20, kMUL0, kMUL1},
    {21, kKSL0, kKSL1},
    {22, kKSR0, kKSR1},
    {23, kEG0, kEG1},
    {24, kAM0, kAM1},
    {25, kVIB0, kVIB1},
    {26, kDM, kDC},
};
}

tresult PLUGIN_API Vst2413SController::initialize (FUnknown* context) {
    const auto result = EditControllerEx1::initialize (context);
    if (result != kResultOk) return result;
    const auto autoFlag = ParameterInfo::kCanAutomate;
    // Common patch parameters.
    parameters.addParameter (STR16 ("Total Level (TL)"), nullptr, 63, 0, autoFlag, kTL);
    parameters.addParameter (STR16 ("Feedback (FB)"), nullptr, 7, 0, autoFlag, kFB);

    // Modulator: primary envelope controls, then secondary shaping controls.
    parameters.addParameter (new SwitchParameter (STR16 ("Modulator Envelope Type (EG)"), kEG0, 1));
    parameters.addParameter (STR16 ("Modulator Multiple (MUL)"), nullptr, 15, 1.0 / 15.0, autoFlag, kMUL0);
    parameters.addParameter (STR16 ("Modulator Attack (AR)"), nullptr, 15, 0, autoFlag, kAR0);
    parameters.addParameter (STR16 ("Modulator Decay (DR)"), nullptr, 15, 0, autoFlag, kDR0);
    parameters.addParameter (STR16 ("Modulator Sustain Level (SL)"), nullptr, 15, 1, autoFlag, kSL0);
    parameters.addParameter (STR16 ("Modulator Release (RR)"), nullptr, 15, 0, autoFlag, kRR0);
    parameters.addParameter (new SwitchParameter (STR16 ("Modulator Key Rate Scaling (KSR)"), kKSR0, 0));
    parameters.addParameter (STR16 ("Modulator Key Level Scaling (KSL)"), nullptr, 3, 0, autoFlag, kKSL0);
    parameters.addParameter (new SwitchParameter (STR16 ("Modulator Tremolo (AM)"), kAM0, 0));
    parameters.addParameter (new SwitchParameter (STR16 ("Modulator Vibrato (VIB)"), kVIB0, 0));
    parameters.addParameter (new SwitchParameter (STR16 ("Modulator Distortion"), kDM, 0));

    // Carrier: same order as the modulator.
    parameters.addParameter (new SwitchParameter (STR16 ("Carrier Envelope Type (EG)"), kEG1, 1));
    parameters.addParameter (STR16 ("Carrier Multiple (MUL)"), nullptr, 15, 1.0 / 15.0, autoFlag, kMUL1);
    parameters.addParameter (STR16 ("Carrier Attack (AR)"), nullptr, 15, 0, autoFlag, kAR1);
    parameters.addParameter (STR16 ("Carrier Decay (DR)"), nullptr, 15, 0, autoFlag, kDR1);
    parameters.addParameter (STR16 ("Carrier Sustain Level (SL)"), nullptr, 15, 1, autoFlag, kSL1);
    parameters.addParameter (STR16 ("Carrier Release (RR)"), nullptr, 15, 0, autoFlag, kRR1);
    parameters.addParameter (new SwitchParameter (STR16 ("Carrier Key Rate Scaling (KSR)"), kKSR1, 0));
    parameters.addParameter (STR16 ("Carrier Key Level Scaling (KSL)"), nullptr, 3, 0, autoFlag, kKSL1);
    parameters.addParameter (new SwitchParameter (STR16 ("Carrier Tremolo (AM)"), kAM1, 0));
    parameters.addParameter (new SwitchParameter (STR16 ("Carrier Vibrato (VIB)"), kVIB1, 0));
    parameters.addParameter (new SwitchParameter (STR16 ("Carrier Distortion"), kDC, 0));

    // Performance controls are not part of the eight-byte user patch.
    parameters.addParameter (STR16 ("Pitch Wheel Range"), STR16 ("st"), 12, .25, autoFlag, kWheelRange);
    parameters.addParameter (STR16 ("Fine Tune"), STR16 ("cent"), 0, .5, autoFlag, kFineTune);
    parameters.addParameter (STR16 ("Modulation"), nullptr, 0, 0, autoFlag, kModulation);
    parameters.addParameter (STR16 ("Pitch Bend"), nullptr, 0, .5, autoFlag, Vst2413S::kPitchBend);
    parameters.addParameter (STR16 ("Main Volume"), nullptr, 0, OutputGain::kDefaultVolume, autoFlag, kMainVolume);
    parameters.addParameter (STR16 ("Expression"), nullptr, 0, 1, autoFlag, kExpression);
    parameters.addParameter (STR16 ("Hold Pedal"), nullptr, 1, 0, autoFlag, kHoldPedal);
    parameters.addParameter (STR16 ("Modulation Rate"), nullptr, 0, .5, autoFlag, kVibratoRate);
    parameters.addParameter (STR16 ("Portamento Time"), nullptr, 0, 0, autoFlag, kPortamentoTime);
    parameters.addParameter (STR16 ("Portamento"), nullptr, 1, 0, autoFlag, kPortamento);

    addUnit (new Unit (STR16 ("Root"), kRootUnitId, kNoParentUnitId, kPreset));
    auto* presets = new ProgramList (STR16 ("Preset"), kPreset, kRootUnitId);
    for (int32 i = 0; i < kPresetCount; ++i) {
        const auto name = SynthDriver::GetProgramName (static_cast<SynthDriver::ProgramID> (i));
        UString128 text (name.c_str ());
        presets->addProgram (text);
    }
    addProgramList (presets);
    parameters.addParameter (presets->getParameter ());
    return kResultOk;
}

tresult PLUGIN_API Vst2413SController::setComponentState (IBStream* state) {
    IBStreamer stream (state, kLittleEndian);
    for (ParamID id = 0; id <= kFineTune; ++id) {
        float value = 0.f;
        if (!stream.readFloat (value)) return kResultFalse;
        setParamNormalized (id, value);
    }
    for (ParamID id = kEG0; id < kParameterCount; ++id) {
        float value = static_cast<float> (getParamNormalized (id));
        if (!stream.readFloat (value)) break;
        setParamNormalized (id, value);
    }
    // Restore only the selection: the patch may have been edited since.
    float preset = 0.f;
    if (!stream.readFloat (preset)) preset = 0.f; // saved by an older version
    EditControllerEx1::setParamNormalized (kPreset, preset);
    return kResultOk;
}

tresult PLUGIN_API Vst2413SController::setParamNormalized (ParamID tag, ParamValue value) {
    const auto previous = tag == kPreset ? presetIndex (getParamNormalized (kPreset)) : 0;
    const auto result = EditControllerEx1::setParamNormalized (tag, value);
    if (tag != kPreset || result != kResultTrue) return result;
    // Mirror what the processor does when it receives the selection.
    const auto index = presetIndex (value);
    if (index == previous || index == 0) return result;
    const auto preset = SynthDriver::GetPresetParameters (static_cast<SynthDriver::ProgramID> (index));
    for (ParamID id = 0; id < kParameterCount; ++id)
        if (SynthDriver::IsProgramParameter (static_cast<SynthDriver::ParameterID> (id)))
            EditControllerEx1::setParamNormalized (id, preset[id]);
    if (componentHandler) componentHandler->restartComponent (kParamValuesChanged);
    return result;
}

tresult PLUGIN_API Vst2413SController::getParamStringByValue (
    ParamID tag, ParamValue value, String128 string) {
    UString128 text;
    const bool inverted15 = tag <= kRR1;
    const bool direct15 = tag == kMUL0 || tag == kMUL1;
    if (inverted15) text.printInt (static_cast<int64> (std::lround ((1.0 - value) * 15.0)));
    else if (direct15) text.printInt (static_cast<int64> (std::lround (value * 15.0)));
    else if (tag == kFB) text.printInt (static_cast<int64> (std::lround (value * 7.0)));
    else if (tag == kTL) text.printInt (static_cast<int64> (std::lround ((1.0 - value) * 63.0)));
    else if (tag == kKSL0 || tag == kKSL1) text.printInt (static_cast<int64> (std::lround (value * 3.0)));
    else if (tag == kWheelRange) text.printFloat (value * 12.0, 0);
    else if (tag == kFineTune) text.printFloat ((value - .5) * 100.0, 1);
    else if (tag == kEG0 || tag == kEG1)
        text.printInt (static_cast<int64> (value > 0.0 ? 1 : 0));
    else if ((tag >= kDM && tag <= kVIB1) || tag == kKSR0 || tag == kKSR1)
        text.fromAscii (value > 0.0 ? "ON" : "OFF");
    else return EditControllerEx1::getParamStringByValue (tag, value, string);
    text.copyTo (string, 128);
    return kResultTrue;
}

tresult PLUGIN_API Vst2413SController::getParamValueByString (
    ParamID tag, TChar* string, ParamValue& value) {
    const bool inverted15 = tag <= kRR1;
    const bool direct15 = tag == kMUL0 || tag == kMUL1;
    const bool numericToggle = tag == kEG0 || tag == kEG1;
    const bool toggle = (tag >= kDM && tag <= kVIB1) || tag == kKSR0 || tag == kKSR1;
    const bool rawNumber = inverted15 || direct15 || tag == kFB || tag == kTL ||
                           tag == kKSL0 || tag == kKSL1;
    if (numericToggle) {
        UString text (string, -1);
        double parsed = 0.0;
        if (!text.scanFloat (parsed)) return kResultFalse;
        value = parsed < 0.5 ? 0.0 : 1.0;
        return kResultTrue;
    }
    if (toggle) {
        if (!string) return kResultFalse;
        const auto first = string[0] >= u'a' && string[0] <= u'z' ? string[0] - 32 : string[0];
        const auto second = string[1] >= u'a' && string[1] <= u'z' ? string[1] - 32 : string[1];
        if (first == u'O' && second == u'N') value = 1.0;
        else if (first == u'O' && second == u'F') value = 0.0;
        else return EditControllerEx1::getParamValueByString (tag, string, value);
        return kResultTrue;
    }
    if (!rawNumber && tag != kWheelRange && tag != kFineTune)
        return EditControllerEx1::getParamValueByString (tag, string, value);

    UString text (string, -1);
    double parsed = 0.0;
    if (!text.scanFloat (parsed)) return kResultFalse;

    if (inverted15) value = 1.0 - parsed / 15.0;
    else if (direct15) value = parsed / 15.0;
    else if (tag == kFB) value = parsed / 7.0;
    else if (tag == kTL) value = 1.0 - parsed / 63.0;
    else if (tag == kKSL0 || tag == kKSL1) value = parsed / 3.0;
    else if (tag == kWheelRange) value = parsed / 12.0;
    else value = parsed / 100.0 + 0.5;
    value = std::clamp (value, 0.0, 1.0);
    return kResultTrue;
}

tresult PLUGIN_API Vst2413SController::getUnitByBus (
    MediaType type, BusDirection dir, int32 busIndex, int32 /*channel*/, UnitID& unitId) {
    if (type != kEvent || dir != kInput || busIndex != 0) return kResultFalse;
    unitId = kRootUnitId;
    return kResultTrue;
}

tresult PLUGIN_API Vst2413SController::getMidiControllerAssignment (
    int32 busIndex, int16 /*channel*/, CtrlNumber midiControllerNumber, ParamID& id) {
    if (busIndex != 0) return kResultFalse;
    for (const auto& pair : kOperatorControllers) {
        if (midiControllerNumber == pair.msb) {
            id = pair.modulator;
            return kResultTrue;
        }
        if (midiControllerNumber == pair.msb + kLsbOffset) {
            id = pair.carrier;
            return kResultTrue;
        }
    }
    switch (midiControllerNumber) {
        case kCtrlModWheel: id = kModulation; return kResultTrue;
        case kCtrlPortaTime: id = kPortamentoTime; return kResultTrue;
        case kCtrlPortaOnOff: id = kPortamento; return kResultTrue;
        case kCtrlVolume: id = kMainVolume; return kResultTrue;
        case kCtrlExpression: id = kExpression; return kResultTrue;
        case kCtrlSustainOnOff: id = kHoldPedal; return kResultTrue;
        case kCtrlVibratoRate: id = kVibratoRate; return kResultTrue;
        case Steinberg::Vst::kPitchBend: id = Vst2413S::kPitchBend; return kResultTrue;
        // The carrier envelope is the one that shapes the volume.
        case kCtrlAttackTime: id = kAR1; return kResultTrue;
        case kCtrlDecayTime: id = kDR1; return kResultTrue;
        case kCtrlReleaseTime: id = kRR1; return kResultTrue;
        // The SDK names 71 "cutoff" and 74 "resonance", but MIDI defines them as
        // timbre (harmonic content) and brightness.
        case kCtrlFilterCutoff: id = kFB; return kResultTrue;
        case kCtrlFilterResonance: id = kTL; return kResultTrue;
        // Tremolo and vibrato built into the chip.
        case kCtrlEff2Depth: id = kAM1; return kResultTrue;
        case kCtrlVibratoDepth: id = kVIB1; return kResultTrue;
        default: return kResultFalse;
    }
}

IPlugView* PLUGIN_API Vst2413SController::createView (const char* name) {
    if (name && std::strcmp (name, ViewType::kEditor) == 0)
        return new VSTGUI::VST3Editor (this, "view", "VST2413S.uidesc");
    return nullptr;
}
}
