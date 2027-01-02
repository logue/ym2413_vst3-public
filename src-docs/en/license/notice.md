# Provenance and modification notice

This repository is a derived buildable 64-bit VST3 port of [keijiro/vst2413](https://github.com/keijiro/vst2413). It is not presented as an author-maintained release of the original project.

The sound core, Mitsutaka Okazaki's [emu2413](https://github.com/digital-sound-antiques/emu2413), is referenced as the Git submodule `source/emu2413` at version 1.7.1 (commit `cfcf0386c8bc1eba283cd032c5e27e75ee10d94d`). Its source is not modified. The built-in instruments (ROM patches) and the VST2413S presets also use the data in emu2413 as is. Versions up to 1.1.0 bundled emu2413 0.61 with only its enumerators renamed.

`source/SynthDriver.cpp` and `source/SynthDriver.h` extend VST2413S so its EG / KSR / KSL controls are written to the corresponding YM2413 registers.

VST3 SDK 3.8.1 (commit `3cdf9ca4e1044ddc036393c50a3930cffcd8c694`) is a build-time dependency. The SDK is not bundled in this repository and is obtained under its MIT license.
