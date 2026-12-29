# 最初の音を作る

まず次の値から始めると、音が出る状態で各パラメータの効果を確認できます。これは YM2413 の公式プリセットではなく、調整用の出発点です。

| 区分      | 設定                                              |
| --------- | ------------------------------------------------- |
| COMMON    | TL `32`、FB `2`                                   |
| MODULATOR | EG `1`、MUL `1`、AR `15`、DR `4`、SL `8`、RR `5`  |
| CARRIER   | EG `1`、MUL `1`、AR `15`、DR `4`、SL `4`、RR `5`  |
| DETAIL    | KSR OFF、KSL `0`、AM OFF、VIB OFF、DISTORTION OFF |
| OTHER     | Fine Tune `0`                                     |

そこから次の順で触ると変化を理解しやすくなります。

1. CARRIER の AR / DR / SL / RR で音量の形を決めます。
2. TL を下げ、MODULATOR の変調量を増やします。
3. MODULATOR の MUL を変えて倍音の位置を動かします。
4. FB を上げて硬さを加えます。
5. AM / VIB、必要なら DISTORTION を加えます。

音が出ないときは、まず CARRIER の AR を `15`、SL を `0` ～ `8`、MUL を `1` に戻してください。高い TL は変調を弱めますが、CARRIER 自体を消音する値ではありません。
