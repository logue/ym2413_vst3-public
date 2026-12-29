#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

namespace Steinberg::Vst::Vst2413P {
static const FUID ProcessorUID (0xD67D29A1, 0x4D774C07, 0xA6AB01D5, 0xCF7AB024);
static const FUID ControllerUID (0xAA6E26EF, 0x502F4F50, 0xB71F7B8F, 0xA9B23C34);

enum ParamIds : ParamID {
    kInstrument = 0,
    kPitchWheelRange = 1,
    kFineTune = 2,
};

// Live MIDI controllers. They are not part of the saved state, so their IDs are
// kept apart from the parameters above.
enum PerformanceParamIds : ParamID {
    kModulation = 1000,
    kPitchBend = 1001,
    kMainVolume = 1002,
    kExpression = 1003,
    kHoldPedal = 1004,
    kVibratoRate = 1005,
    kPortamentoTime = 1006,
    kPortamento = 1007,
};
}
