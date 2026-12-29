#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

namespace Steinberg::Vst::Vst2413R {
static const FUID ProcessorUID (0x10F7AB91, 0x82544AD7, 0xA221D4E2, 0xF7223B61);
static const FUID ControllerUID (0x7D628D0A, 0xAFCE44C9, 0x94F8E43F, 0x79DA935B);

// Live MIDI controllers. They are not part of the saved state. The IDs match
// those of VST2413P and VST2413S.
enum PerformanceParamIds : ParamID {
    kMainVolume = 1002,
    kExpression = 1003,
};
}
