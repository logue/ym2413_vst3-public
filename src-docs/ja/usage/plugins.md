# プラグイン

## VST2413P — 内蔵音色

![VST2413P の画面](/assets/VST2413P.png)

`INSTRUMENT PROGRAM` から次の15音色を選びます。

`Violin / Guitar / Piano / Flute / Clarinet / Oboe / Trumpet / Organ / Horn / Synthesizer / Harpsichord / Vibraphone / S.Bass / A.Bass / E.Guitar`

- **Instrument**: 内蔵音色を選択します。演奏中のオートメーションも可能です。
- **Fine Tune**: 全体の音程を -50 ～ +50 cent の範囲で調整します。`0` が基準です。
- **Pitch Wheel Range**: ピッチベンド幅を 0 ～ 12 semitone で設定する項目です。ただし現在の VST3 版では MIDI pitch bend 入力が音源へ接続されていないため、単独では音程を変えません。

ベロシティは発音音量に反映されます。まずは `Piano`、`Organ`、`S.Bass` を選ぶと、それぞれの性格を比較しやすいです。

## VST2413R — リズム音源

![VST2413R の画面](/assets/VST2413R.png)

R には音色パラメータがありません。次の MIDI ノートを送って演奏します。

|    MIDI note | GM 名の目安            | YM2413 の音 |
| -----------: | ---------------------- | ----------- |
|           36 | Bass Drum 1            | KICK        |
|           38 | Acoustic Snare         | SNARE       |
|      42 / 44 | Closed / Pedal Hi-Hat  | HAT         |
| 43 / 47 / 50 | Floor / Mid / High Tom | TOM         |
|      49 / 51 | Crash / Ride Cymbal    | CYMBAL      |

同じ欄に複数ノートがあるものは、YM2413 上では同じドラム音を鳴らします。ノート番号による音程差はありません。ベロシティは各ドラムの音量に反映されます。Cubase の Drum Editor か、上記ノートへ割り当てたパッドを使うと扱いやすくなります。

## VST2413S — ユーザー音色

![VST2413S の画面](/assets/VST2413S.png)

画面の数値は 0.0 ～ 1.0 の正規化値ではなく、原則として YM2413 のレジスタ値で表示されます。数値欄へ直接入力することもできます。

### 共通パッチパラメータ

| パラメータ       |    範囲 | 効果                                                                                                                              |
| ---------------- | ------: | --------------------------------------------------------------------------------------------------------------------------------- |
| Total Level (TL) | 0 ～ 63 | MODULATOR のレベル。`0` で変調が最も強く、`63` で最も弱くなります。小さいほど明るく複雑、大きいほど丸く正弦波に近い音になります。 |
| Feedback (FB)    |  0 ～ 7 | MODULATOR の自己フィードバック。大きくすると倍音やざらつきが増えます。                                                            |

TL は画面上では共通欄にありますが、レジスタ上は MODULATOR の Total Level です。プラグイン全体の出力ボリュームではありません。

### MODULATOR / CARRIER 共通パラメータ

| パラメータ              |     範囲 | 効果                                                                                                                    |
| ----------------------- | -------: | ----------------------------------------------------------------------------------------------------------------------- |
| Envelope Type (EG)      |    0 / 1 | `0` は減衰音向け、`1` は鍵盤を押している間の持続音向けです。                                                            |
| Multiple (MUL)          |  0 ～ 15 | オペレータの周波数倍率。MUL の組み合わせが倍音構成を大きく変えます。                                                    |
| Attack (AR)             |  0 ～ 15 | 立ち上がり速度。`15` が最速です。小さすぎると発音が非常に遅くなります。                                                 |
| Decay (DR)              |  0 ～ 15 | アタック後に SL まで下がる速度。大きいほど速く減衰します。                                                              |
| Sustain Level (SL)      |  0 ～ 15 | ディケイ後の減衰量。`0` が最も大きな音量、`15` が最も小さな音量です。                                                   |
| Release (RR)            |  0 ～ 15 | ノートオフ後の減衰速度。大きいほど速く消えます。                                                                        |
| Key Rate Scaling (KSR)  | OFF / ON | ON にすると音域によってエンベロープ速度が変化します。高音側を速くしたいときに使います。                                 |
| Key Level Scaling (KSL) |   0 ～ 3 | 高音域ほどレベルを減衰させます。大きいほど効果が強くなります。                                                          |
| Tremolo (AM)            | OFF / ON | チップ内蔵 LFO による音量の揺れを有効にします。                                                                         |
| Vibrato (VIB)           | OFF / ON | チップ内蔵 LFO による音程の揺れを有効にします。                                                                         |
| Distortion              | OFF / ON | DM / DC ビットによる半波整流波形を選びます。一般的な distortion エフェクトではありません。M と C で別々に設定できます。 |

MUL のレジスタ値と実際の倍率は、順に `1/2, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 12, 12, 15, 15` です。

```mermaid
xychart-beta
    title "ADSR Envelope"
    x-axis ["Note On", "Attack", "Decay", "Sustain", "Note Off", "Release"]
    y-axis "Level" 0 --> 100
    line [0, 100, 60, 60, 60, 0]
```

### その他

- **Fine Tune**: 全体の音程を -50 ～ +50 cent で調整します。
- **Pitch Wheel Range**: 0 ～ 12 semitone の設定値です。ただし現在の VST3 版では MIDI pitch bend 入力が未接続です。
