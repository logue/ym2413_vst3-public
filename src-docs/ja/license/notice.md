# 由来と変更の通知

このリポジトリは [keijiro/vst2413](https://github.com/keijiro/vst2413) を出発点に、64-bit VST3 としてビルドできるよう整備した派生版です。原版を作者自身が変更・公開したものではありません。

音源コアの [emu2413](https://github.com/digital-sound-antiques/emu2413)（Mitsutaka Okazaki 氏）は、Git サブモジュール `source/emu2413` としてバージョン 1.7.1（コミット `cfcf0386c8bc1eba283cd032c5e27e75ee10d94d`）を参照します。ソースは改変していません。内蔵音色（ROM パッチ）と VST2413S のプリセットも、emu2413 が持つデータをそのまま使います。バージョン 1.1.0 までは、列挙子名だけを変更した emu2413 0.61 を同梱していました。

`source/SynthDriver.cpp` と `source/SynthDriver.h` には、VST2413S で YM2413 の EG / KSR / KSL ビットをレジスタへ転送するための拡張があります。

VST3 SDK 3.8.1（コミット `3cdf9ca4e1044ddc036393c50a3930cffcd8c694`）はビルド時の依存関係です。SDK 本体は本リポジトリに含めず、MIT ライセンスに従って取得します。
