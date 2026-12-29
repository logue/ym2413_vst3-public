# Provenance and modification notice

This repository is a derived buildable 64-bit VST3 port of [keijiro/vst2413](https://github.com/keijiro/vst2413). It is not presented as an author-maintained release of the original project.

`source/emu2413/emu2413.c` includes Mitsutaka Okazaki's emu2413. Its envelope-state enumerators have been prefixed with `EG_` solely to avoid collisions with Windows headers. The sound algorithm and tone tables were not changed. The file itself is plainly marked as an altered source version.

`source/SynthDriver.cpp` and `source/SynthDriver.h` extend VST2413S so its EG / KSR / KSL controls are written to the corresponding YM2413 registers.

VST3 SDK 3.8.1 (commit `3cdf9ca4e1044ddc036393c50a3930cffcd8c694`) is a build-time dependency. The SDK is not bundled in this repository and is obtained under its MIT license.
