# Creating a first sound

These values provide an audible starting point for exploring the controls. They are not an official YM2413 preset.

| Section   | Settings                                          |
| --------- | ------------------------------------------------- |
| COMMON    | TL `32`, FB `2`                                   |
| MODULATOR | EG `1`, MUL `1`, AR `15`, DR `4`, SL `8`, RR `5`  |
| CARRIER   | EG `1`, MUL `1`, AR `15`, DR `4`, SL `4`, RR `5`  |
| DETAIL    | KSR OFF, KSL `0`, AM OFF, VIB OFF, DISTORTION OFF |
| OTHER     | Fine Tune `0`                                     |

Then work in this order:

1. Shape level with CARRIER AR / DR / SL / RR.
2. Lower TL to increase MODULATOR strength.
3. Change MODULATOR MUL to move the harmonics.
4. Raise FB to add hardness.
5. Add AM / VIB and, if desired, DISTORTION.

If no sound is produced, restore CARRIER AR to `15`, SL to `0`–`8`, and MUL to `1`. A high TL reduces modulation but does not mute the CARRIER itself.
