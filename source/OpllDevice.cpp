#include "OpllDevice.h"
#include "emu2413/emu2413.h"
#include <cstdint>
#include <new>

namespace {
    // OPLL master clock = 3.579545 MHz
    constexpr unsigned int kMasterClock = 3579545;
    
    // Converts the 16-bit emulator output to float, with make-up gain.
    constexpr float kOutputScale = 4.0f / 32767;
}

void OpllDevice::Deleter::operator()(__OPLL* opll) const noexcept {
    OPLL_delete(opll);
}

OpllDevice::OpllDevice(unsigned int sampleRate)
:   opll_(OPLL_new(kMasterClock, sampleRate))
{
    if (!opll_) throw std::bad_alloc();
}

void OpllDevice::SetSampleRate(unsigned int sampleRate) {
    OPLL_setRate(opll_.get(), sampleRate);
}

void OpllDevice::WriteRegister(int address, int data) {
    OPLL_writeReg(opll_.get(), static_cast<std::uint32_t>(address), static_cast<std::uint8_t>(data));
}

float OpllDevice::Step() {
    return kOutputScale * OPLL_calc(opll_.get());
}
