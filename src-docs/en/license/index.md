# License

Several licenses apply to VST2413. Distribution, modification, and commercial use are permitted as long as you follow each license and keep the third-party notices.

This page is a summary. The authoritative terms are in these documents, included in the repository and the release packages:

- [LICENSE](https://github.com/logue/ym2413_vst3-public/blob/main/LICENSE) — license for the project as a whole
- [Third-party software notices](./third-party-notices.md) — license texts and distribution requirements
- [Provenance and modification notice](./notice.md) — the original project and the changes in this port
- [Acknowledgements](./acknowledgments.md) — credits to the rights holders

## VST2413

This project is a derived VST3 port of [keijiro/vst2413](https://github.com/keijiro/vst2413).

- The original VST2413 files and `source/emu2413/` are subject to the emu2413 terms.
- Files added for this port (`vst3/`, CMake files, scripts, and documentation) are available under the MIT License, except for items that carry different terms, such as third-party notices and logos.

## emu2413

The sound core is emu2413 by Mitsutaka Okazaki. When redistributing it, do not remove or alter the original notice, and plainly mark modified source as altered.

## VST

![VST Compatible](/assets/VST_Compatible_Logo_Steinberg_with_TM.png)

VST and the VST Compatible logo are trademarks of Steinberg Media Technologies GmbH. This project is not endorsed by, sponsored by, or affiliated with Steinberg.

The VST3 SDK is provided under the MIT License, and VSTGUI, which draws the plug-in interface, under the BSD 3-Clause License. Steinberg Media Technologies GmbH holds the copyright to both.

## Third-party software

| Component  | Copyright holder                                                          | License                                                      |
| ---------- | ------------------------------------------------------------------------- | ------------------------------------------------------------ |
| emu2413    | Mitsutaka Okazaki                                                         | Custom terms (keep the original notice and mark alterations) |
| VST3 SDK   | Steinberg Media Technologies GmbH                                         | MIT                                                          |
| VSTGUI     | Steinberg Media Technologies GmbH                                         | BSD 3-Clause                                                 |
| Expat      | Thai Open Source Software Center Ltd                                      | MIT                                                          |
| miniz      | RAD Game Tools / Valve Software / Rich Geldreich / Tenacious Software LLC | MIT                                                          |
| RapidJSON  | THL A29 Limited (Tencent) / Milo Yip                                      | MIT                                                          |
| msinttypes | Alexander Chemeris / THL A29 Limited                                      | BSD 3-Clause                                                 |
