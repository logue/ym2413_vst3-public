#ifndef OUTPUT_GAIN_H
#define OUTPUT_GAIN_H

#include <cmath>

// Output level controlled by the MIDI main volume and expression controllers.
// Changes are smoothed over a few milliseconds to avoid clicks.
class OutputGain {
public:
    // Default main volume: MIDI CC 7 = 100. The expression defaults to 127.
    static constexpr double kDefaultVolume = 100.0 / 127.0;
    
    void SetSampleRate(double sampleRate) {
        coefficient_ = 1.0f - static_cast<float>(std::exp(-1.0 / (kSmoothingSeconds * sampleRate)));
    }
    
    // Both range from 0 (silent) to 1 (full level).
    void SetVolume(float value) { volume_ = value; }
    void SetExpression(float value) { expression_ = value; }
    
    float Apply(float input) {
        const float target = volume_ * expression_;
        if (current_ != target) {
            current_ += (target - current_) * coefficient_;
            if (std::abs(target - current_) < kSnapThreshold) current_ = target;
        }
        return input * current_;
    }
    
private:
    static constexpr double kSmoothingSeconds = 0.005;
    static constexpr float kSnapThreshold = 1.0e-4f;
    
    float volume_ = static_cast<float>(kDefaultVolume);
    float expression_ = 1.0f;
    float current_ = static_cast<float>(kDefaultVolume);
    float coefficient_ = 1.0f;
};

#endif
