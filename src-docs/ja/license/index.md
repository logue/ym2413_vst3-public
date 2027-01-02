# ライセンス

VST2413 には複数のライセンスが適用されます。配布・改変・商用利用は、それぞれの条件と第三者通知を守る限り可能です。

このページは概要です。正式な条件は、リポジトリと配布物に含まれる次の文書を参照してください。

- [LICENSE](https://github.com/logue/ym2413_vst3-public/blob/main/LICENSE) — プロジェクト全体のライセンス
- [第三者ソフトウェア通知](./third-party-notices.md) — ライセンス原文と配布時の要件
- [由来と変更の通知](./notice.md) — 元のプロジェクトと、このポートでの変更点
- [謝辞](./acknowledgments.md) — 各権利者への謝辞

## VST2413

このプロジェクトは [keijiro/vst2413](https://github.com/keijiro/vst2413) を基にした派生 VST3 ポートです。

- 元の VST2413 のファイルには、元の `LICENSE` の指定により、emu2413 の利用条件（[当時の原文](https://github.com/keijiro/vst2413/blob/master/source/emu2413/readme.txt)）が適用されます。
- このポートで追加した `vst3/`、CMake、スクリプト、説明文書は MIT License で提供します。ただし、第三者の通知文やロゴなど、別の条件が明記されているものを除きます。

## emu2413

音源コアは Mitsutaka Okazaki 氏の [emu2413](https://github.com/digital-sound-antiques/emu2413) です。MIT License で提供されています。このリポジトリにはソースを含めず、Git サブモジュールとして無改変で参照しています。

## VST

![VST Compatible](/assets/VST_Compatible_Logo_Steinberg_with_TM.png)

VST および VST Compatible ロゴは Steinberg Media Technologies GmbH の商標です。このプロジェクトは、Steinberg による承認・支援・提携を意味しません。

VST3 SDK は MIT License、画面の描画に使う VSTGUI は BSD 3-Clause License で提供されています。いずれも著作権者は Steinberg Media Technologies GmbH です。

## 第三者ソフトウェア

| 構成要素   | 著作権者                                                                  | ライセンス                                         |
| ---------- | ------------------------------------------------------------------------- | -------------------------------------------------- |
| emu2413    | Mitsutaka Okazaki                                                         | MIT                                                |
| VST3 SDK   | Steinberg Media Technologies GmbH                                         | MIT                                                |
| VSTGUI     | Steinberg Media Technologies GmbH                                         | BSD 3-Clause                                       |
| Expat      | Thai Open Source Software Center Ltd                                      | MIT                                                |
| miniz      | RAD Game Tools / Valve Software / Rich Geldreich / Tenacious Software LLC | MIT                                                |
| RapidJSON  | THL A29 Limited (Tencent) / Milo Yip                                      | MIT                                                |
| msinttypes | Alexander Chemeris / THL A29 Limited                                      | BSD 3-Clause                                       |
