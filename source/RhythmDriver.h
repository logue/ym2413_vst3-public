#ifndef RHYTHM_DRIVER_H
#define RHYTHM_DRIVER_H

#include "OpllDevice.h"
#include <array>

class RhythmDriver {
public:
    explicit RhythmDriver(unsigned int sampleRate);
    
    void SetSampleRate(unsigned int sampleRate);
    
    void KeyOn(int note, float velocity);
    void KeyOff(int note);
    void KeyOffAll();
    
    float Step();
    
private:
    // Two volume slots for each of the registers 0x36 to 0x38.
    static constexpr int kVolumeSlots = 6;
    
    OpllDevice opll_;
    int keyState_ = 0;
    std::array<float, kVolumeSlots> volumes_{};
    
    void SendKeyState();
    void SendVolume(int slot);
};

#endif
