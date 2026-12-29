# MIDI controllers

The plug-ins respond to the following MIDI messages. A CC value is divided by 127 and used as a 0 to 1 parameter value. The default is the state of a newly loaded plug-in, given as a CC value, with the displayed value or state in parentheses.

| MIDI message   | Parameter               | Default           | P   | S   | R   |
| -------------- | ----------------------- | ----------------- | --- | --- | --- |
| CC 1           | Modulation (vibrato) \* | 0 (OFF)           | Yes | Yes | No  |
| CC 5           | Portamento Time \*      | 0                 | Yes | Yes | No  |
| CC 7           | Main Volume \*          | 100               | Yes | Yes | Yes |
| CC 11          | Expression \*           | 127               | Yes | Yes | Yes |
| CC 64          | Hold Pedal \*           | 0 (OFF)           | Yes | Yes | No  |
| CC 65          | Portamento \*           | 0 (OFF)           | Yes | Yes | No  |
| CC 71          | Feedback (FB)           | 0 (0)             | No  | Yes | No  |
| CC 72          | Carrier Release (RR)    | 0 (15)            | No  | Yes | No  |
| CC 73          | Carrier Attack (AR)     | 0 (15)            | No  | Yes | No  |
| CC 74          | Total Level (TL)        | 0 (63)            | No  | Yes | No  |
| CC 75          | Carrier Decay (DR)      | 0 (15)            | No  | Yes | No  |
| CC 76          | Modulation Rate \*      | 64 (about 6.4 Hz) | Yes | Yes | No  |
| CC 77          | Carrier Vibrato (VIB)   | 0 (OFF)           | No  | Yes | No  |
| CC 92          | Carrier Tremolo (AM)    | 0 (OFF)           | No  | Yes | No  |
| Pitch bend     | Pitch Bend \*           | Center (±0)       | Yes | Yes | No  |
| Program change | Instrument              | 0 (Violin)        | Yes | No  | No  |
| Program change | Preset                  | 0 (User)          | No  | Yes | No  |

\* Not part of the YM2413 itself. The plug-in provides this function by controlling the pitch or the output in software.

- **Modulation** is off at 0. From 1 to 127 it adds vibrato with a depth proportional to the value, up to ±50 cents. It works independently of the YM2413's built-in VIB switch.
- **Main Volume and Expression** set the output level. The two values are multiplied together, and they start at 100 and 127 (full level) respectively.
- **Hold Pedal** is down at 64 and above, and keeps released notes sounding.
- **Modulation Rate** is the speed of the CC 1 vibrato: standard (about 6.4 Hz) at 64, half at 0 and double at 127.
- **Portamento** is on when CC 65 is 64 or above: each new note glides from the pitch of the previously played note. CC 5 sets the glide time, which does not depend on the interval: none at 0, about 0.5 seconds at 64 and 2 seconds at 127. At the default of 0, turning portamento on has no effect.
- **Program change** selects `Violin` to `E.Guitar` with 0 to 14 on P. On S, 0 is `User` and 1 to 15 are `Violin` to `E.Guitar`. Add 1 if your DAW counts programs from 1.
- **CC 72, 73 and 75** give longer times at higher values. At 123 and above the rate becomes 0: with attack the note stays silent, and with release it never stops.
- The current modulation, pitch bend, main volume, expression, hold pedal, modulation rate and portamento values are not saved in the project.

## Per-operator controllers (VST2413S)

Parameters that exist for both operators use the MSB/LSB controller pairs. These CC assignments are specific to this plug-in and are not defined by the MIDI standard. The MSB number sets the modulator and the LSB number (+32) sets the carrier. Each one is an independent 7-bit value; they are not combined into a 14-bit value.

| Parameter               | Modulator (MSB) | Carrier (LSB) | Default |
| ----------------------- | --------------- | ------------- | ------- |
| Attack (AR)             | CC 16           | CC 48         | 0 (15)  |
| Decay (DR)              | CC 17           | CC 49         | 0 (15)  |
| Sustain Level (SL)      | CC 18           | CC 50         | 127 (0) |
| Release (RR)            | CC 19           | CC 51         | 0 (15)  |
| Multiple (MUL)          | CC 20           | CC 52         | 8 (1)   |
| Key Level Scaling (KSL) | CC 21           | CC 53         | 0 (0)   |
| Key Rate Scaling (KSR)  | CC 22           | CC 54         | 0 (OFF) |
| Envelope Type (EG)      | CC 23           | CC 55         | 127 (1) |
| Tremolo (AM)            | CC 24           | CC 56         | 0 (OFF) |
| Vibrato (VIB)           | CC 25           | CC 57         | 0 (OFF) |
| Distortion (DM / DC)    | CC 26           | CC 58         | 0 (OFF) |

KSR, EG, AM, VIB and Distortion are off (`0` for EG) at 0 and on (`1` for EG) from 1 to 127. CC 77 and CC 92 work the same way. CC 72, 73, 75, 77 and 92 control the same parameters as the matching carrier controllers.
