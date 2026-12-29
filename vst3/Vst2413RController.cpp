#include "Vst2413RController.h"
#include "Vst2413RIds.h"
#include "OutputGain.h"
#include <cstring>

namespace Steinberg::Vst {
using namespace Vst2413R;

tresult PLUGIN_API Vst2413RController::initialize (FUnknown* context) {
    const auto result = EditController::initialize (context);
    if (result != kResultOk) return result;
    parameters.addParameter (STR16 ("Main Volume"), nullptr, 0, OutputGain::kDefaultVolume, ParameterInfo::kCanAutomate, kMainVolume);
    parameters.addParameter (STR16 ("Expression"), nullptr, 0, 1, ParameterInfo::kCanAutomate, kExpression);
    return kResultOk;
}

tresult PLUGIN_API Vst2413RController::getMidiControllerAssignment (
    int32 busIndex, int16 /*channel*/, CtrlNumber midiControllerNumber, ParamID& id) {
    if (busIndex != 0) return kResultFalse;
    switch (midiControllerNumber) {
        case kCtrlVolume: id = kMainVolume; return kResultTrue;
        case kCtrlExpression: id = kExpression; return kResultTrue;
        default: return kResultFalse;
    }
}

IPlugView* PLUGIN_API Vst2413RController::createView (const char* name) {
    if (name && std::strcmp (name, ViewType::kEditor) == 0)
        return new VSTGUI::VST3Editor (this, "view", "VST2413R.uidesc");
    return nullptr;
}
}
