#ifndef SYNTH_DRIVER_H
#define SYNTH_DRIVER_H

#include "OpllDevice.h"
#include <array>
#include <string>

class SynthDriver {
public:
    using String = std::string;
    
    static constexpr int kChannels = 9;
    
    enum ProgramID : int {
        kProgramUser,
        kProgramFirstPreset,
        kPrograms = 16
    };
    
    enum ParameterID : int {
        kParameterAR0,
        kParameterAR1,
        kParameterDR0,
        kParameterDR1,
        kParameterSL0,
        kParameterSL1,
        kParameterRR0,
        kParameterRR1,
        kParameterMUL0,
        kParameterMUL1,
        kParameterFB,
        kParameterTL,
        kParameterDM,
        kParameterDC,
        kParameterAM0,
        kParameterAM1,
        kParameterVIB0,
        kParameterVIB1,
        kParameterWheelRange,
        kParameterFineTune,
        kParameterEG0,
        kParameterEG1,
        kParameterKSR0,
        kParameterKSR1,
        kParameterKSL0,
        kParameterKSL1,
        kParameters
    };
    
    explicit SynthDriver(unsigned int sampleRate);
    
    void SetSampleRate(unsigned int sampleRate);
    
    void SetProgram(ProgramID id) { program_ = id; }
    ProgramID GetProgram() const { return program_; }
    String GetProgramName(ProgramID id) const;
    
    void KeyOn(int note, float velocity);
    void KeyOff(int note);
    void KeyOffAll();
    
    void SetPitchWheel(float value);
    
    void SetParameter(ParameterID id, float value);
    float GetParameter(ParameterID id) const;
    String GetParameterName(ParameterID id) const;
    String GetParameterLabel(ParameterID id) const;
    String GetParameterText(ParameterID id) const;
    
    float Step();
    
private:
    struct ChannelInfo {
        bool active = false;
        int note = 0;
    };
    
    OpllDevice opll_;
    
    ProgramID program_ = kProgramUser;
    std::array<float, kParameters> parameters_;
    
    std::array<ChannelInfo, kChannels> channels_{};
    int lastChannel_ = 0;
    float wheel_ = 0.0f;
    
    int ChooseChannelIndex() const;
};

#endif
