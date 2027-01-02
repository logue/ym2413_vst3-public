#include "SynthDriver.h"
#include "emu2413/emu2413.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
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
    constexpr int kMaxFNumber = 0x1ff;
    constexpr int kMaxBlock = 7;
    
    // Modulation vibrato. The rate is that of the vibrato built into the chip.
    constexpr float kTwoPi = 6.28318531f;
    constexpr float kVibratoRateHz = 6.4f;
    constexpr float kVibratoMaxDepth = 0.5f; // semitones
    
    constexpr float kMaxPortamentoSeconds = 2.0f;
    
    // Interval of the pitch updates for the vibrato and the portamento.
    constexpr int kPitchUpdateInterval = 64; // samples
    
    // Parameter conversion. Rounded to the nearest register value, which is also
    // the value shown by the plug-in.
    
    constexpr int Scale(float value, int max) noexcept {
        return static_cast<int>(value * max + 0.5f);
    }
    
    constexpr int ScaleInverted(float value, int max) noexcept {
        return static_cast<int>((1.0f - value) * max + 0.5f);
    }
    
    constexpr bool IsOn(float value) noexcept {
        return value > 0.0f;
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
        return std::clamp((note - 9) / kSemitonesPerOctave, 0, kMaxBlock);
    }
    
    int CalculateBlockAndFNumber(int note, const Parameters& parameters, float wheel, float offset) {
        const int range = Scale(parameters[SynthDriver::kParameterWheelRange], kSemitonesPerOctave);
        const float tune = parameters[SynthDriver::kParameterFineTune] - 0.5f;
        int block = NoteToBlock(note);
        int fNumber = CalculateFNumber(note, wheel * range + tune + offset);
        // A wide upward bend can exceed the 9-bit F-number: move up an octave.
        if (fNumber > kMaxFNumber && block < kMaxBlock) {
            fNumber /= 2;
            ++block;
        }
        return (block << 9) + std::min(fNumber, kMaxFNumber);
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
    parameters_(MakeDefaultParameters()),
    sampleRate_(static_cast<float>(sampleRate))
{
    SendUserProgram(opll_, parameters_);
}

// Output setting

void SynthDriver::SetSampleRate(unsigned int sampleRate) {
    opll_.SetSampleRate(sampleRate);
    sampleRate_ = static_cast<float>(sampleRate);
}

// Program

SynthDriver::String SynthDriver::GetProgramName(ProgramID id) {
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

std::array<float, SynthDriver::kParameters> SynthDriver::GetPresetParameters(ProgramID id) {
    std::array<OPLL_PATCH, 2> patch{};
    OPLL_getDefaultPatch(OPLL_2413_TONE, id, patch.data());
    
    const auto normalize = [](std::uint32_t value, int max) { return static_cast<float>(value) / max; };
    Parameters parameters = MakeDefaultParameters();
    for (int op = 0; op < 2; ++op) {
        const OPLL_PATCH& source = patch[op];
        parameters[kParameterAR0 + op] = 1.0f - normalize(source.AR, kMax4Bit);
        parameters[kParameterDR0 + op] = 1.0f - normalize(source.DR, kMax4Bit);
        parameters[kParameterSL0 + op] = 1.0f - normalize(source.SL, kMax4Bit);
        parameters[kParameterRR0 + op] = 1.0f - normalize(source.RR, kMax4Bit);
        parameters[kParameterMUL0 + op] = normalize(source.ML, kMax4Bit);
        parameters[kParameterKSL0 + op] = normalize(source.KL, kMax2Bit);
        parameters[kParameterDM + op] = normalize(source.WS, 1);
        parameters[kParameterAM0 + op] = normalize(source.AM, 1);
        parameters[kParameterVIB0 + op] = normalize(source.PM, 1);
        parameters[kParameterEG0 + op] = normalize(source.EG, 1);
        parameters[kParameterKSR0 + op] = normalize(source.KR, 1);
    }
    parameters[kParameterTL] = 1.0f - normalize(patch[0].TL, kMax6Bit);
    parameters[kParameterFB] = normalize(patch[0].FB, kMax3Bit);
    return parameters;
}

// Key on and off

void SynthDriver::KeyOn(int note, float velocity) {
    const int index = ChooseChannelIndex();
    // Key off a stolen channel first, or the chip would not restart its envelope.
    if (channels_[index].active) ReleaseChannel(index);
    
    const ChannelInfo& previous = channels_[lastChannel_];
    const float previousPitch = previous.note + previous.glide;
    ChannelInfo info;
    info.active = true;
    info.note = note;
    if (portamento_ && hasPreviousNote_) StartGlide(info, previousPitch);
    channels_[index] = info;
    
    SendPitch(opll_, index, GetBlockAndFNumber(info), true);
    SendProgramAndVolume(opll_, index, program_, velocity);
    lastChannel_ = index;
    hasPreviousNote_ = true;
}

void SynthDriver::KeyOff(int note) {
    for (int i = 0; i < kChannels; ++i) {
        ChannelInfo& info = channels_[i];
        if (info.active && !info.held && info.note == note) {
            if (holdPedal_) info.held = true;
            else ReleaseChannel(i);
            break;
        }
    }
}

void SynthDriver::KeyOffAll() {
    for (int i = 0; i < kChannels; ++i) {
        if (channels_[i].active) ReleaseChannel(i);
    }
    hasPreviousNote_ = false;
}

void SynthDriver::SetHoldPedal(bool down) {
    holdPedal_ = down;
    if (down) return;
    for (int i = 0; i < kChannels; ++i) {
        if (channels_[i].held) ReleaseChannel(i);
    }
}

// Modifiers

void SynthDriver::SetPitchWheel(float value) {
    wheel_ = value;
    SendAllPitches();
}

void SynthDriver::SetModulation(float value) {
    const bool wasOn = modulation_ > 0.0f;
    modulation_ = std::clamp(value, 0.0f, 1.0f);
    if (modulation_ > 0.0f) {
        if (!wasOn) {
            vibratoPhase_ = 0.0f;
        }
    } else if (wasOn) {
        SendAllPitches(); // back to the unmodulated pitch
    }
}

void SynthDriver::SetVibratoRate(float value) {
    vibratoRate_ = std::exp2(2.0f * value - 1.0f);
}

void SynthDriver::SetPortamento(bool on) {
    portamento_ = on;
}

void SynthDriver::SetPortamentoTime(float value) {
    // Squared for finer control of short times.
    portamentoTime_ = value * value * kMaxPortamentoSeconds;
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
    if (++pitchUpdateCounter_ >= kPitchUpdateInterval) {
        pitchUpdateCounter_ = 0;
        if (modulation_ > 0.0f || IsGliding()) AdvancePitchModulation();
    }
    return opll_.Step();
}

// Internal functions

int SynthDriver::GetBlockAndFNumber(const ChannelInfo& info) const {
    const float vibrato = modulation_ > 0.0f
        ? modulation_ * kVibratoMaxDepth * std::sin(kTwoPi * vibratoPhase_)
        : 0.0f;
    // Take the block from the current position of the glide, as the F-number
    // alone does not cover a glide over several octaves.
    const float glideSemitones = std::floor(info.glide);
    const int note = info.note + static_cast<int>(glideSemitones);
    return CalculateBlockAndFNumber(note, parameters_, wheel_, vibrato + info.glide - glideSemitones);
}

bool SynthDriver::IsGliding() const {
    return std::any_of(channels_.begin(), channels_.end(),
                       [](const ChannelInfo& info) { return info.glide != 0.0f; });
}

void SynthDriver::StartGlide(ChannelInfo& info, float fromPitch) const {
    const float updates = portamentoTime_ * sampleRate_ / kPitchUpdateInterval;
    if (updates < 1.0f) return;
    info.glide = fromPitch - info.note;
    info.glideStep = std::abs(info.glide) / updates;
}

void SynthDriver::SendAllPitches() {
    for (int i = 0; i < kChannels; ++i) {
        const ChannelInfo& info = channels_[i];
        SendPitch(opll_, i, GetBlockAndFNumber(info), info.active);
    }
}

void SynthDriver::ReleaseChannel(int index) {
    ChannelInfo& info = channels_[index];
    SendKeyOff(opll_, index, GetBlockAndFNumber(info));
    info.active = false;
    info.held = false;
}

void SynthDriver::AdvancePitchModulation() {
    for (ChannelInfo& info : channels_) {
        if (std::abs(info.glide) <= info.glideStep) info.glide = 0.0f;
        else info.glide -= std::copysign(info.glideStep, info.glide);
    }
    vibratoPhase_ += vibratoRate_ * kVibratoRateHz * kPitchUpdateInterval / sampleRate_;
    vibratoPhase_ -= std::floor(vibratoPhase_);
    SendAllPitches();
}

int SynthDriver::ChooseChannelIndex() const {
    int index = lastChannel_;
    for (int i = 0; i < kChannels - 1; ++i) {
        index = (index + 1) % kChannels;
        if (!channels_[index].active) return index;
    }
    // Prefer stealing a note that only the hold pedal keeps on.
    index = lastChannel_;
    for (int i = 0; i < kChannels; ++i) {
        index = (index + 1) % kChannels;
        if (channels_[index].held) return index;
    }
    // All the other channels are busy: steal the one after the last used.
    return (lastChannel_ + 1) % kChannels;
}
