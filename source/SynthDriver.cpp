#include "SynthDriver.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
    using Parameters = std::array<float, SynthDriver::kParameters>;
    
    // Channel registers (one per channel)
    constexpr int kRegisterFNumber = 0x10;
    constexpr int kRegisterKeyBlock = 0x20;
    constexpr int kRegisterProgramVolume = 0x30;
    
    // User program registers
    constexpr int kRegisterMUL = 0x00; // one per operator
    constexpr int kRegisterTL = 0x02;
    constexpr int kRegisterFB = 0x03;
    constexpr int kRegisterARDR = 0x04; // one per operator
    constexpr int kRegisterSLRR = 0x06; // one per operator
    
    constexpr int kKeyOnBit = 0x10;
    
    // Maximum values of the register fields
    constexpr int kMax2Bit = 3;
    constexpr int kMax3Bit = 7;
    constexpr int kMax4Bit = 15;
    constexpr int kMax6Bit = 63;
    
    constexpr int kSemitonesPerOctave = 12;
    constexpr int kMaxLevelDb = 45;
    
    // Parameter conversion
    
    constexpr int Scale(float value, int max) noexcept {
        return static_cast<int>(value * max);
    }
    
    constexpr int ScaleInverted(float value, int max) noexcept {
        return static_cast<int>((1.0f - value) * max);
    }
    
    constexpr bool IsOn(float value) noexcept {
        return !(value < 0.5f);
    }
    
    constexpr int Flag(float value, int bit) noexcept {
        return IsOn(value) ? bit : 0;
    }
    
    // Pitch calculation
    
    int CalculateFNumber(int note, float tune) {
        const int intervalFromA = (note - 9) % kSemitonesPerOctave;
        return static_cast<int>(144.1792f * std::pow(2.0f, (1.0f / kSemitonesPerOctave) * (intervalFromA + tune)));
    }
    
    constexpr int NoteToBlock(int note) {
        return std::clamp((note - 9) / kSemitonesPerOctave, 0, 7);
    }
    
    int CalculateBlockAndFNumber(int note, const Parameters& parameters, float wheel) {
        const int range = Scale(parameters[SynthDriver::kParameterWheelRange], kSemitonesPerOctave);
        const float tune = parameters[SynthDriver::kParameterFineTune] - 0.5f;
        return (NoteToBlock(note) << 9) + CalculateFNumber(note, wheel * range + tune);
    }
    
    // Channel control
    
    void SendPitch(OpllDevice& opll, int channel, int blockAndFNumber, bool keyOn) {
        opll.WriteRegister(kRegisterFNumber + channel, blockAndFNumber & 0xff);
        opll.WriteRegister(kRegisterKeyBlock + channel, (keyOn ? kKeyOnBit : 0) + (blockAndFNumber >> 8));
    }
    
    void SendProgramAndVolume(OpllDevice& opll, int channel, int program, float velocity) {
        const int attenuation = static_cast<int>(15.0f - velocity * 15);
        opll.WriteRegister(kRegisterProgramVolume + channel, (program << 4) + attenuation);
    }
    
    void SendKeyOff(OpllDevice& opll, int channel, int blockAndFNumber) {
        opll.WriteRegister(kRegisterKeyBlock + channel, blockAndFNumber >> 8);
    }
    
    // User program. "op" is the operator index (0: modulator, 1: carrier).
    
    void SendARDR(OpllDevice& opll, const Parameters& parameters, int op) {
        const int ar = ScaleInverted(parameters[SynthDriver::kParameterAR0 + op], kMax4Bit);
        const int dr = ScaleInverted(parameters[SynthDriver::kParameterDR0 + op], kMax4Bit);
        opll.WriteRegister(kRegisterARDR + op, (ar << 4) + dr);
    }
    
    void SendSLRR(OpllDevice& opll, const Parameters& parameters, int op) {
        const int sl = ScaleInverted(parameters[SynthDriver::kParameterSL0 + op], kMax4Bit);
        const int rr = ScaleInverted(parameters[SynthDriver::kParameterRR0 + op], kMax4Bit);
        opll.WriteRegister(kRegisterSLRR + op, (sl << 4) + rr);
    }
    
    void SendMUL(OpllDevice& opll, const Parameters& parameters, int op) {
        const int am = Flag(parameters[SynthDriver::kParameterAM0 + op], 0x80);
        const int vib = Flag(parameters[SynthDriver::kParameterVIB0 + op], 0x40);
        const int eg = Flag(parameters[SynthDriver::kParameterEG0 + op], 0x20);
        const int ksr = Flag(parameters[SynthDriver::kParameterKSR0 + op], 0x10);
        const int mul = Scale(parameters[SynthDriver::kParameterMUL0 + op], kMax4Bit);
        opll.WriteRegister(kRegisterMUL + op, am + vib + eg + ksr + mul);
    }
    
    void SendFB(OpllDevice& opll, const Parameters& parameters) {
        const int ksl = Scale(parameters[SynthDriver::kParameterKSL1], kMax2Bit);
        const int dc = Flag(parameters[SynthDriver::kParameterDC], 0x10);
        const int dm = Flag(parameters[SynthDriver::kParameterDM], 0x08);
        const int fb = Scale(parameters[SynthDriver::kParameterFB], kMax3Bit);
        opll.WriteRegister(kRegisterFB, (ksl << 6) + dc + dm + fb);
    }
    
    void SendTL(OpllDevice& opll, const Parameters& parameters) {
        const int ksl = Scale(parameters[SynthDriver::kParameterKSL0], kMax2Bit);
        const int tl = ScaleInverted(parameters[SynthDriver::kParameterTL], kMax6Bit);
        opll.WriteRegister(kRegisterTL, (ksl << 6) + tl);
    }
    
    void SendUserProgram(OpllDevice& opll, const Parameters& parameters) {
        for (int op = 0; op < 2; ++op) {
            SendARDR(opll, parameters, op);
            SendSLRR(opll, parameters, op);
            SendMUL(opll, parameters, op);
        }
        SendFB(opll, parameters);
        SendTL(opll, parameters);
    }
    
    constexpr Parameters MakeDefaultParameters() {
        Parameters parameters{};
        parameters[SynthDriver::kParameterSL0] = 1.0f;
        parameters[SynthDriver::kParameterSL1] = 1.0f;
        parameters[SynthDriver::kParameterMUL0] = 1.0f / kMax4Bit;
        parameters[SynthDriver::kParameterMUL1] = 1.0f / kMax4Bit;
        parameters[SynthDriver::kParameterWheelRange] = 3.0f / kSemitonesPerOctave;
        parameters[SynthDriver::kParameterFineTune] = 0.5f;
        parameters[SynthDriver::kParameterEG0] = 1.0f;
        parameters[SynthDriver::kParameterEG1] = 1.0f;
        return parameters;
    }
}

// Creation

SynthDriver::SynthDriver(unsigned int sampleRate)
:   opll_(sampleRate),
    parameters_(MakeDefaultParameters())
{
    SendUserProgram(opll_, parameters_);
}

// Output setting

void SynthDriver::SetSampleRate(unsigned int sampleRate) {
    opll_.SetSampleRate(sampleRate);
}

// Program

SynthDriver::String SynthDriver::GetProgramName(ProgramID id) const {
    static constexpr std::array<const char*, kPrograms> names{
        "User",
        "Violin",
        "Guitar",
        "Piano",
        "Flute",
        "Clarinet",
        "Oboe",
        "Trumpet",
        "Organ",
        "Horn",
        "Synthesizer",
        "Harpsichord",
        "Vibraphone",
        "S.Bass",
        "A.Bass",
        "E.Guitar"
    };
    return names[id];
}

// Key on and off

void SynthDriver::KeyOn(int note, float velocity) {
    const int index = ChooseChannelIndex();
    SendPitch(opll_, index, CalculateBlockAndFNumber(note, parameters_, wheel_), true);
    SendProgramAndVolume(opll_, index, program_, velocity);
    channels_[index] = {true, note};
    lastChannel_ = index;
}

void SynthDriver::KeyOff(int note) {
    for (int i = 0; i < kChannels; ++i) {
        ChannelInfo& info = channels_[i];
        if (info.active && info.note == note) {
            SendKeyOff(opll_, i, CalculateBlockAndFNumber(note, parameters_, wheel_));
            info.active = false;
            break;
        }
    }
}

void SynthDriver::KeyOffAll() {
    for (int i = 0; i < kChannels; ++i) {
        ChannelInfo& info = channels_[i];
        if (info.active) {
            SendKeyOff(opll_, i, CalculateBlockAndFNumber(info.note, parameters_, wheel_));
            info.active = false;
        }
    }
}

// Modifiers

void SynthDriver::SetPitchWheel(float value) {
    wheel_ = value;
    for (int i = 0; i < kChannels; ++i) {
        const ChannelInfo& info = channels_[i];
        SendPitch(opll_, i, CalculateBlockAndFNumber(info.note, parameters_, wheel_), info.active);
    }
}

// Parameters

void SynthDriver::SetParameter(ParameterID id, float value) {
    parameters_[id] = value;
    switch (id) {
        case kParameterAR0:
        case kParameterDR0:
            SendARDR(opll_, parameters_, 0);
            break;
        case kParameterAR1:
        case kParameterDR1:
            SendARDR(opll_, parameters_, 1);
            break;
        case kParameterSL0:
        case kParameterRR0:
            SendSLRR(opll_, parameters_, 0);
            break;
        case kParameterSL1:
        case kParameterRR1:
            SendSLRR(opll_, parameters_, 1);
            break;
        case kParameterMUL0:
        case kParameterVIB0:
        case kParameterAM0:
        case kParameterEG0:
        case kParameterKSR0:
            SendMUL(opll_, parameters_, 0);
            break;
        case kParameterMUL1:
        case kParameterVIB1:
        case kParameterAM1:
        case kParameterEG1:
        case kParameterKSR1:
            SendMUL(opll_, parameters_, 1);
            break;
        case kParameterFB:
        case kParameterDM:
        case kParameterDC:
        case kParameterKSL1:
            SendFB(opll_, parameters_);
            break;
        case kParameterTL:
        case kParameterKSL0:
            SendTL(opll_, parameters_);
            break;
        case kParameterWheelRange:
        case kParameterFineTune:
            SetPitchWheel(wheel_);
            break;
        case kParameters:
            break;
    }
}

float SynthDriver::GetParameter(ParameterID id) const {
    return parameters_[id];
}

SynthDriver::String SynthDriver::GetParameterName(ParameterID id) const {
    static constexpr std::array<const char*, kParameters> names{
        "AR 0",
        "AR 1",
        "DR 0",
        "DR 1",
        "SL 0",
        "SL 1",
        "RR 0",
        "RR 1",
        "MUL 0",
        "MUL 1",
        "FB",
        "TL",
        "DM",
        "DC",
        "AM0",
        "AM1",
        "VIB0",
        "VIB1",
        "P.Wheel",
        "FineTune",
        "EG0",
        "EG1",
        "KSR0",
        "KSR1",
        "KSL0",
        "KSL1"
    };
    return names[id];
}

SynthDriver::String SynthDriver::GetParameterLabel(ParameterID id) const {
    switch (id) {
        case kParameterAR0:
        case kParameterAR1:
        case kParameterDR0:
        case kParameterDR1:
        case kParameterRR0:
        case kParameterRR1:
            return "msec";
        case kParameterSL0:
        case kParameterSL1:
        case kParameterTL:
            return "db";
        case kParameterWheelRange:
            return "st";
        case kParameterFineTune:
            return "cent";
        default:
            return "";
    }
}

SynthDriver::String SynthDriver::GetParameterText(ParameterID id) const {
    const float value = parameters_[id];
    // Attack rates
    if (id == kParameterAR0 || id == kParameterAR1) {
        static constexpr std::array<const char*, 16> texts{
            "0", "0.28", "0.50", "0.84",
            "1.69", "3.30", "6.76", "13.52",
            "27.03", "54.87", "108.13", "216.27",
            "432.54", "865.88", "1730.15", "inf"
        };
        return texts[Scale(value, kMax4Bit)];
    }
    // Decay-like rates
    if (id == kParameterDR0 || id == kParameterDR1 || id == kParameterRR0 || id == kParameterRR1) {
        static constexpr std::array<const char*, 16> texts{
            "1.27", "2.55", "5.11", "10.22",
            "20.44", "40.07", "81.74", "163.49",
            "326.98", "653.95", "1307.91", "2615.82",
            "5231.64", "10463.30", "20926.60", "inf"
        };
        return texts[Scale(value, kMax4Bit)];
    }
    // Levels
    if (id == kParameterSL0 || id == kParameterSL1 || id == kParameterTL) {
        return std::to_string(ScaleInverted(value, kMaxLevelDb));
    }
    // Multipliers
    if (id == kParameterMUL0 || id == kParameterMUL1) {
        static constexpr std::array<const char*, 16> texts{
            "1/2", "1", "2", "3",
            "4", "5", "6", "7",
            "8", "9", "10", "10",
            "12", "12", "15", "15"
        };
        return texts[Scale(value, kMax4Bit)];
    }
    // Feedback
    if (id == kParameterFB) {
        static constexpr std::array<const char*, 8> texts{
            "0", "n/16", "n/8", "n/4", "n/2", "n", "2n", "4n"
        };
        return texts[Scale(value, kMax3Bit)];
    }
    // Wheel range
    if (id == kParameterWheelRange) {
        return std::to_string(Scale(value, kSemitonesPerOctave));
    }
    // Fine tune
    if (id == kParameterFineTune) {
        std::array<char, 32> buffer{};
        std::snprintf(buffer.data(), buffer.size(), "%.2f", (value - 0.5f) * 100);
        return buffer.data();
    }
    // Switches
    return IsOn(value) ? "on" : "off";
}

// Output processing

float SynthDriver::Step() {
    return opll_.Step();
}

// Internal functions

int SynthDriver::ChooseChannelIndex() const {
    int index = lastChannel_;
    for (int i = 0; i < kChannels - 1; ++i) {
        index = (index + 1) % kChannels;
        if (!channels_[index].active) return index;
    }
    // All the other channels are busy: steal the one after the last used.
    return (lastChannel_ + 1) % kChannels;
}
