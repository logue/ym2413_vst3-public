#pragma once

#include "public.sdk/source/vst/vstaudioeffect.h"
#include "SynthDriver.h"
#include "OutputGain.h"
#include "Vst2413SIds.h"
#include <array>

namespace Steinberg::Vst {
class Vst2413SProcessor final : public AudioEffect {
public:
    Vst2413SProcessor ();
    static FUnknown* createInstance (void*) { return static_cast<IAudioProcessor*> (new Vst2413SProcessor); }
    tresult PLUGIN_API initialize (FUnknown* context) SMTG_OVERRIDE;
    tresult PLUGIN_API setupProcessing (ProcessSetup& setup) SMTG_OVERRIDE;
    tresult PLUGIN_API setActive (TBool state) SMTG_OVERRIDE;
    tresult PLUGIN_API process (ProcessData& data) SMTG_OVERRIDE;
    tresult PLUGIN_API canProcessSampleSize (int32 sampleSize) SMTG_OVERRIDE;
    tresult PLUGIN_API setState (IBStream* state) SMTG_OVERRIDE;
    tresult PLUGIN_API getState (IBStream* state) SMTG_OVERRIDE;
private:
    void setParameter (ParamID id, ParamValue value);
    void selectPreset (int32 index);
    SynthDriver driver_ {44100};
    OutputGain gain_;
    std::array<ParamValue, Vst2413S::kParameterCount> values_ {};
    int32 preset_ {0};
};
}
