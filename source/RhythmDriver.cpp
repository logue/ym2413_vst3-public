#include "RhythmDriver.h"

namespace {
    constexpr int kRegisterRhythm = 0x0e;
    constexpr int kRegisterVolume = 0x36;
    
    constexpr int kRhythmModeBit = 0x20;
    constexpr int kKeyMask = 0x1f;
    constexpr int kMaxAttenuation = 15;
    
    struct Instrument {
        int keyBit;
        int volumeSlot;
    };
    
    constexpr Instrument kKick   {0x10, 0};
    constexpr Instrument kSnare  {0x08, 2};
    constexpr Instrument kTom    {0x04, 5};
    constexpr Instrument kCymbal {0x02, 4};
    constexpr Instrument kHat    {0x01, 3};
    constexpr Instrument kNone   {0x00, 1}; // Slot 1 is not used by the chip.
    
    constexpr Instrument NoteToInstrument(int note) noexcept {
        switch (note) {
            case 36:
                return kKick;
            case 38:
                return kSnare;
            case 43:
            case 47:
            case 50:
                return kTom;
            case 49:
            case 51:
                return kCymbal;
            case 42:
            case 44:
                return kHat;
            default:
                return kNone;
        }
    }
    
    constexpr int VolumeToAttenuation(float volume) noexcept {
        return static_cast<int>((1.0f - volume) * kMaxAttenuation);
    }
    
    void ResetRhythmMode(OpllDevice& opll) {
        opll.WriteRegister(kRegisterRhythm, kRhythmModeBit);
        // Recommended F-numbers and blocks for the rhythm channels.
        opll.WriteRegister(0x16, 0x20);
        opll.WriteRegister(0x17, 0x50);
        opll.WriteRegister(0x18, 0xC0);
        opll.WriteRegister(0x26, 0x05);
        opll.WriteRegister(0x27, 0x05);
        opll.WriteRegister(0x28, 0x01);
    }
}

// Creation

RhythmDriver::RhythmDriver(unsigned int sampleRate)
:   opll_(sampleRate)
{
    ResetRhythmMode(opll_);
}

// Output setting

void RhythmDriver::SetSampleRate(unsigned int sampleRate) {
    opll_.SetSampleRate(sampleRate);
}

// Key on and off

void RhythmDriver::KeyOn(int note, float velocity) {
    const Instrument instrument = NoteToInstrument(note);
    keyState_ |= instrument.keyBit;
    volumes_[instrument.volumeSlot] = velocity;
    SendVolume(instrument.volumeSlot);
    SendKeyState();
}

void RhythmDriver::KeyOff(int note) {
    keyState_ &= ~NoteToInstrument(note).keyBit;
    SendKeyState();
}

void RhythmDriver::KeyOffAll() {
    keyState_ = 0;
    SendKeyState();
}

// Output processing

float RhythmDriver::Step() {
    return opll_.Step();
}

// Internal functions

void RhythmDriver::SendKeyState() {
    opll_.WriteRegister(kRegisterRhythm, kRhythmModeBit + (keyState_ & kKeyMask));
}

void RhythmDriver::SendVolume(int slot) {
    // Each register holds a pair of slots: even in the low nibble, odd in the high.
    const int pair = slot / 2;
    const int low = VolumeToAttenuation(volumes_[pair * 2]);
    const int high = VolumeToAttenuation(volumes_[pair * 2 + 1]);
    opll_.WriteRegister(kRegisterVolume + pair, low + (high << 4));
}
