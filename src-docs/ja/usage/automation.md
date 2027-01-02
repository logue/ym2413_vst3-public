# オートメーションと保存

P、S、R のパラメータは Cubase のオートメーション対象です。トラックのオートメーションレーンから対象パラメータを選び、書き込みまたは描画します。プラグインの状態は Cubase プロジェクトおよびホストのプリセットへ保存されます。

ユーザー音色を切り替えるオートメーションでは、その時点で鳴っている VST2413S の全ボイスが同じパッチ変更を受けます。音色ごとに別インスタンスを用意すると管理しやすくなります。

MIDI CC とピッチベンドによる操作は [MIDI コントローラー](./midi) を参照してください。

## 参考資料について

本ガイドの説明文と表は、このプラグインの実装および YM2413 の動作を基に独自に記述しています。外部資料の文章・図・表は転載していません。

- Yamaha, [_YM2413 OPLL Applications Manual_](https://map.grauw.nl/resources/sound/yamaha_ym2413_frs.pdf)
- Mitsutaka Okazaki, [`emu2413`](https://github.com/digital-sound-antiques/emu2413)（サブモジュール `source/emu2413`）
