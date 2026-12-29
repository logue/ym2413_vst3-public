#include "Vst2413PController.h"
#include "Vst2413PIds.h"
#include "OutputGain.h"
#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ustring.h"
#include "pluginterfaces/vst/ivstcomponent.h"
#include <algorithm>
#include <cstring>

namespace Steinberg::Vst {
using namespace Vst2413P;

tresult PLUGIN_API Vst2413PController::initialize (FUnknown* context) {
    const auto result = EditControllerEx1::initialize (context);
    if (result != kResultOk) return result;
    // The program list makes MIDI program changes select the instrument.
    addUnit (new Unit (STR16 ("Root"), kRootUnitId, kNoParentUnitId, kInstrument));
    auto* instruments = new ProgramList (STR16 ("Instrument"), kInstrument, kRootUnitId);
    instruments->addProgram (STR16 ("Violin"));
    instruments->addProgram (STR16 ("Guitar"));
    instruments->addProgram (STR16 ("Piano"));
    instruments->addProgram (STR16 ("Flute"));
    instruments->addProgram (STR16 ("Clarinet"));
    instruments->addProgram (STR16 ("Oboe"));
    instruments->addProgram (STR16 ("Trumpet"));
    instruments->addProgram (STR16 ("Organ"));
    instruments->addProgram (STR16 ("Horn"));
    instruments->addProgram (STR16 ("Synthesizer"));
    instruments->addProgram (STR16 ("Harpsichord"));
    instruments->addProgram (STR16 ("Vibraphone"));
    instruments->addProgram (STR16 ("S.Bass"));
    instruments->addProgram (STR16 ("A.Bass"));
    instruments->addProgram (STR16 ("E.Guitar"));
    addProgramList (instruments);
    parameters.addParameter (instruments->getParameter ());
    parameters.addParameter (STR16 ("Pitch Wheel Range"), STR16 ("st"), 0, .25, ParameterInfo::kCanAutomate, kPitchWheelRange);
    parameters.addParameter (STR16 ("Fine Tune"), STR16 ("cent"), 0, .5, ParameterInfo::kCanAutomate, kFineTune);
    parameters.addParameter (STR16 ("Modulation"), nullptr, 0, 0, ParameterInfo::kCanAutomate, kModulation);
    parameters.addParameter (STR16 ("Pitch Bend"), nullptr, 0, .5, ParameterInfo::kCanAutomate, Vst2413P::kPitchBend);
    parameters.addParameter (STR16 ("Main Volume"), nullptr, 0, OutputGain::kDefaultVolume, ParameterInfo::kCanAutomate, kMainVolume);
    parameters.addParameter (STR16 ("Expression"), nullptr, 0, 1, ParameterInfo::kCanAutomate, kExpression);
    parameters.addParameter (STR16 ("Hold Pedal"), nullptr, 1, 0, ParameterInfo::kCanAutomate, kHoldPedal);
    parameters.addParameter (STR16 ("Modulation Rate"), nullptr, 0, .5, ParameterInfo::kCanAutomate, kVibratoRate);
    parameters.addParameter (STR16 ("Portamento Time"), nullptr, 0, 0, ParameterInfo::kCanAutomate, kPortamentoTime);
    parameters.addParameter (STR16 ("Portamento"), nullptr, 1, 0, ParameterInfo::kCanAutomate, kPortamento);
    return kResultOk;
}

tresult PLUGIN_API Vst2413PController::setComponentState (IBStream* state) {
    IBStreamer stream (state, kLittleEndian);
    float instrument = 0, wheel = .25f, tune = .5f;
    if (!stream.readFloat (instrument) || !stream.readFloat (wheel) || !stream.readFloat (tune)) return kResultFalse;
    setParamNormalized (kInstrument, instrument); setParamNormalized (kPitchWheelRange, wheel); setParamNormalized (kFineTune, tune);
    return kResultOk;
}

tresult PLUGIN_API Vst2413PController::getParamStringByValue (
    ParamID tag, ParamValue value, String128 string) {
    UString128 text;
    if (tag == kPitchWheelRange)
        text.printFloat (value * 12.0, 0);
    else if (tag == kFineTune)
        text.printFloat ((value - 0.5) * 100.0, 1);
    else
        return EditControllerEx1::getParamStringByValue (tag, value, string);
    text.copyTo (string, 128);
    return kResultTrue;
}

tresult PLUGIN_API Vst2413PController::getParamValueByString (
    ParamID tag, TChar* string, ParamValue& value) {
    if (tag != kPitchWheelRange && tag != kFineTune)
        return EditControllerEx1::getParamValueByString (tag, string, value);
    UString text (string, -1);
    double parsed = 0.0;
    if (!text.scanFloat (parsed)) return kResultFalse;
    value = tag == kPitchWheelRange ? parsed / 12.0 : parsed / 100.0 + 0.5;
    value = std::clamp (value, 0.0, 1.0);
    return kResultTrue;
}

tresult PLUGIN_API Vst2413PController::getUnitByBus (
    MediaType type, BusDirection dir, int32 busIndex, int32 /*channel*/, UnitID& unitId) {
    if (type != kEvent || dir != kInput || busIndex != 0) return kResultFalse;
    unitId = kRootUnitId;
    return kResultTrue;
}

tresult PLUGIN_API Vst2413PController::getMidiControllerAssignment (
    int32 busIndex, int16 /*channel*/, CtrlNumber midiControllerNumber, ParamID& id) {
    if (busIndex != 0) return kResultFalse;
    switch (midiControllerNumber) {
        case kCtrlModWheel: id = kModulation; return kResultTrue;
        case kCtrlPortaTime: id = kPortamentoTime; return kResultTrue;
        case kCtrlPortaOnOff: id = kPortamento; return kResultTrue;
        case kCtrlVolume: id = kMainVolume; return kResultTrue;
        case kCtrlExpression: id = kExpression; return kResultTrue;
        case kCtrlSustainOnOff: id = kHoldPedal; return kResultTrue;
        case kCtrlVibratoRate: id = kVibratoRate; return kResultTrue;
        case Steinberg::Vst::kPitchBend: id = Vst2413P::kPitchBend; return kResultTrue;
        default: return kResultFalse;
    }
}

IPlugView* PLUGIN_API Vst2413PController::createView (const char* name) {
    if (name && std::strcmp (name, ViewType::kEditor) == 0)
        return new VSTGUI::VST3Editor (this, "view", "VST2413P.uidesc");
    return nullptr;
}
}
