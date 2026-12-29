#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

namespace Steinberg::Vst::Vst2413S {
static const FUID ProcessorUID (0x2CA72C6B, 0xFC404D12, 0xB52F8D48, 0x2B1FB8D3);
static const FUID ControllerUID (0x9B91F63A, 0xD87E4BF5, 0xA7D81A37, 0x98C150E4);
enum ParamIds : ParamID {
    kAR0, kAR1, kDR0, kDR1, kSL0, kSL1, kRR0, kRR1,
    kMUL0, kMUL1, kFB, kTL, kDM, kDC, kAM0, kAM1, kVIB0, kVIB1,
    kWheelRange, kFineTune, kEG0, kEG1, kKSR0, kKSR1, kKSL0, kKSL1,
    kParameterCount
};

// Preset selector, also used as the program list ID. 0 is "User", which leaves the
// patch as it is; the others copy a preset of the chip to the patch parameters.
enum PresetIds : ParamID {
    kPreset = 2000,
};
constexpr int32 kPresetCount = 16;

inline int32 presetIndex (ParamValue value) {
    const auto index = static_cast<int32> (value * kPresetCount);
    return index < 0 ? 0 : index >= kPresetCount ? kPresetCount - 1 : index;
}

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
