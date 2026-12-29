# Plug-ins

## VST2413 P — preset instrument

![VST2413P plug-in window](/assets/VST2413P.png)

Select one of these 15 voices from `INSTRUMENT PROGRAM`:

`Violin / Guitar / Piano / Flute / Clarinet / Oboe / Trumpet / Organ / Horn / Synthesizer / Harpsichord / Vibraphone / S.Bass / A.Bass / E.Guitar`

- **Instrument** selects the chip preset and can be automated.
- **Fine Tune** adjusts global tuning from -50 to +50 cents. `0` is neutral.
- **Pitch Wheel Range** sets how far a full MIDI pitch bend moves the pitch, from 0 to 12 semitones.

Velocity controls note level. `Piano`, `Organ`, and `S.Bass` are useful starting points for comparing the preset characters.

## VST2413 R — rhythm instrument

![VST2413R plug-in window](/assets/VST2413R.png)

R has no sound parameters. Trigger it with these MIDI notes:

|    MIDI note | Approximate GM name    | YM2413 sound |
| -----------: | ---------------------- | ------------ |
|           36 | Bass Drum 1            | KICK         |
|           38 | Acoustic Snare         | SNARE        |
|      42 / 44 | Closed / Pedal Hi-Hat  | HAT          |
| 43 / 47 / 50 | Floor / Mid / High Tom | TOM          |
|      49 / 51 | Crash / Ride Cymbal    | CYMBAL       |

Multiple notes in one row trigger the same YM2413 drum and do not transpose it. Velocity controls the corresponding drum level. Cubase Drum Editor or pads assigned to the listed notes are the easiest way to play it.

## VST2413S — user patch

![VST2413S plug-in window](/assets/VST2413S.png)

Displayed values are generally YM2413 register values, not normalized 0.0-to-1.0 values. Values can also be typed into the text fields.

### Presets

`PRESET` at the top of the window loads the parameters of the same 15 built-in instruments as VST2413P. You can then edit the sound freely.

- Selecting a preset replaces every patch parameter with the preset's values. Fine Tune and Pitch Wheel Range stay as they are.
- Selecting `User` leaves the current sound unchanged.
- To return to the preset's values after editing, select `User` and then the same preset again.

### Common patch parameters

| Parameter        | Range | Effect                                                                                                                                                                           |
| ---------------- | ----: | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Total Level (TL) |  0–63 | MODULATOR level. `0` gives the strongest modulation; `63` gives the weakest. Lower values are brighter and more complex, while higher values approach a rounder sine-like sound. |
| Feedback (FB)    |   0–7 | MODULATOR self-feedback. Higher values add harmonics and roughness.                                                                                                              |

Although TL appears in the common section, the register controls MODULATOR Total Level. It is not the plug-in output volume.

### MODULATOR / CARRIER parameters

| Parameter               |    Range | Effect                                                                                                                       |
| ----------------------- | -------: | ---------------------------------------------------------------------------------------------------------------------------- |
| Envelope Type (EG)      |    0 / 1 | `0` suits decaying sounds; `1` suits sounds sustained while a key is held.                                                   |
| Multiple (MUL)          |     0–15 | Operator frequency multiplier. The M/C combination strongly changes harmonic content.                                        |
| Attack (AR)             |     0–15 | Attack rate. `15` is fastest; very low values can make a note rise extremely slowly.                                         |
| Decay (DR)              |     0–15 | Rate from the attack peak toward SL. Higher values decay faster.                                                             |
| Sustain Level (SL)      |     0–15 | Attenuation after decay. `0` is loudest and `15` is quietest.                                                                |
| Release (RR)            |     0–15 | Rate after note-off. Higher values release faster.                                                                           |
| Key Rate Scaling (KSR)  | OFF / ON | Makes envelope rate depend on keyboard range. Use it for faster high notes.                                                  |
| Key Level Scaling (KSL) |      0–3 | Attenuates higher notes; larger values give a stronger effect.                                                               |
| Tremolo (AM)            | OFF / ON | Enables amplitude movement from the chip LFO.                                                                                |
| Vibrato (VIB)           | OFF / ON | Enables pitch movement from the chip LFO.                                                                                    |
| Distortion              | OFF / ON | Selects half-wave rectification through the DM/DC bits. It is not a conventional distortion effect. M and C are independent. |

MUL register values correspond to `1/2, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 10, 12, 12, 15, 15`.

```mermaid
xychart-beta
    title "ADSR Envelope"
    x-axis ["Note On", "Attack", "Decay", "Sustain", "Note Off", "Release"]
    y-axis "Level" 0 --> 100
    line [0, 100, 60, 60, 60, 0]
```

### Other controls

- **Fine Tune** adjusts global tuning from -50 to +50 cents.
- **Pitch Wheel Range** sets the pitch bend range from 0 to 12 semitones.
