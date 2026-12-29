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
    
    // True for the parameters that make up the user program (the sound itself).
    static constexpr bool IsProgramParameter(ParameterID id) {
        return id != kParameterWheelRange && id != kParameterFineTune;
    }
    
    // Parameter values that make the user program equal to a preset of the chip.
    // Only the program parameters are meaningful.
    static std::array<float, kParameters> GetPresetParameters(ProgramID id);
    
    explicit SynthDriver(unsigned int sampleRate);
    
    void SetSampleRate(unsigned int sampleRate);
    
    void SetProgram(ProgramID id) { program_ = id; }
    ProgramID GetProgram() const { return program_; }
    static String GetProgramName(ProgramID id);
    
    void KeyOn(int note, float velocity);
    void KeyOff(int note);
    void KeyOffAll();
    
    void SetPitchWheel(float value);
    
    // Vibrato depth: 0 turns the vibrato off, 1 is the maximum depth.
    void SetModulation(float value);
    
    // Vibrato rate: 0.5 is the standard rate, 0 is half and 1 is double.
    void SetVibratoRate(float value);
    
    // Portamento: each new note glides from the pitch of the previous one.
    void SetPortamento(bool on);
    // Glide time: 0 is immediate, 1 is the maximum time.
    void SetPortamentoTime(float value);
    
    // While the pedal is down, released notes keep sounding.
    void SetHoldPedal(bool down);
    
    void SetParameter(ParameterID id, float value);
    float GetParameter(ParameterID id) const;
    String GetParameterName(ParameterID id) const;
    String GetParameterLabel(ParameterID id) const;
    String GetParameterText(ParameterID id) const;
    
    float Step();
    
private:
    struct ChannelInfo {
        bool active = false;
        bool held = false; // released, but kept on by the hold pedal
        int note = 0;
        float glide = 0.0f; // remaining portamento distance in semitones
        float glideStep = 0.0f; // change of the distance per pitch update
    };
    
    OpllDevice opll_;
    
    ProgramID program_ = kProgramUser;
    std::array<float, kParameters> parameters_;
    
    std::array<ChannelInfo, kChannels> channels_{};
    int lastChannel_ = 0;
    float wheel_ = 0.0f;
    
    float sampleRate_; // used by the vibrato
    float modulation_ = 0.0f;
    float vibratoRate_ = 1.0f; // relative to the standard rate
    bool holdPedal_ = false;
    float vibratoPhase_ = 0.0f; // in cycles, [0, 1)
    int pitchUpdateCounter_ = 0;
    bool portamento_ = false;
    float portamentoTime_ = 0.0f; // seconds
    bool hasPreviousNote_ = false;
    
    int ChooseChannelIndex() const;
    int GetBlockAndFNumber(const ChannelInfo& info) const;
    bool IsGliding() const;
    void StartGlide(ChannelInfo& info, float fromPitch) const;
    void SendAllPitches();
    void ReleaseChannel(int index);
    void AdvancePitchModulation();
};

#endif
