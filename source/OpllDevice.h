#ifndef OPLL_DEVICE_H
#define OPLL_DEVICE_H

#include <memory>

extern "C" {
    struct __OPLL;
}

// Owns one emulated YM2413 (OPLL) chip. Move-only.
class OpllDevice {
public:
    // Throws std::bad_alloc if the emulator cannot be allocated.
    explicit OpllDevice(unsigned int sampleRate);
    
    void SetSampleRate(unsigned int sampleRate);
    void WriteRegister(int address, int data);
    
    // Generates the next output sample.
    float Step();
    
private:
    struct Deleter {
        void operator()(__OPLL* opll) const noexcept;
    };
    
    std::unique_ptr<__OPLL, Deleter> opll_;
};

#endif
