# Getting started

VST2413 is a mono-output VST3 instrument that emulates the YM2413 (OPLL). Create an instrument track in Cubase and select the plug-in that matches the job.

| Plug-in  | Use                                         |
| -------- | ------------------------------------------- |
| VST2413P | Play the chip's built-in instrument patches |
| VST2413R | Trigger YM2413 drums with MIDI notes        |
| VST2413S | Design MSX-MUSIC user patch 0               |

Play it from a keyboard, MIDI controller, or MIDI part. P and S provide up to nine voices; avoid sending more than nine simultaneous notes. The output is mono, so use Cubase panning, chorus, delay, or reverb for stereo placement and space.

## What is FM synthesis?

FM (frequency modulation) synthesis rapidly shifts one sine wave with another and uses the harmonics this creates to shape a sound. Subtractive synthesis starts with a harmonically rich waveform and filters it down. FM works the other way around, building complex sounds from simple waveforms.

The wave you hear is the **carrier**, and the wave that shifts it is the **modulator**. The deeper the modulation, the further the sound moves from a sine wave, becoming brighter and more complex.

### Two-operator FM

FM with one carrier and one modulator is described by this equation:

```math
F(t) = A \sin(\omega_c t + I \sin \omega_m t)
```

Its four values correspond to these VST2413S controls:

| Symbol     | Meaning                  | VST2413S control                                  |
| ---------- | ------------------------ | ------------------------------------------------- |
| $A$        | Output amplitude         | CARRIER envelope (AR / DR / SL / RR) and velocity |
| $I$        | Modulation index (depth) | TL and the MODULATOR envelope                     |
| $\omega_c$ | Carrier frequency        | Note pitch and CARRIER MUL                        |
| $\omega_m$ | Modulator frequency      | Note pitch and MODULATOR MUL                      |

Envelopes change $A$ and $I$ over time. A change in $A$ is heard as a change in volume, and a change in $I$ as a change in timbre. For a sound that starts bright and quickly mellows, make $I$ decay early.

The carrier and the modulator have the same structure. Each one is called an **operator** and has three parts:

- **PG (phase generator)** produces the phase $\omega t$, which advances according to the frequency.
- **SIN** converts the phase into a sine wave.
- **EG (envelope generator)** produces an amplitude that changes over time.

```mermaid
flowchart TB
    subgraph OP1["Modulator"]
        direction TB
        PG1["PG (ωm)"] --> SIN1["SIN"] --> MUL1(("×"))
        EG1["EG"] -->|"I"| MUL1
    end

    subgraph OP2["Carrier"]
        direction TB
        PG2["PG (ωc)"] --> ADD2(("+")) --> SIN2["SIN"] --> MUL2(("×"))
        EG2["EG"] -->|"A"| MUL2
    end

    MUL1 --> ADD2
    MUL2 --> OUT(["F(t)"])
```

### Where the harmonics come from

Expanding the equation shows that new components appear on both sides of the carrier frequency, spaced by the modulator frequency:

```math
\begin{aligned}
F(t) = A \{ & J_0(I) \sin \omega_c t \\
& + J_1(I) [\sin(\omega_c + \omega_m)t - \sin(\omega_c - \omega_m)t] \\
& + J_2(I) [\sin(\omega_c + 2\omega_m)t + \sin(\omega_c - 2\omega_m)t] \\
& + \cdots \}
\end{aligned}
```

$J_n(I)$ is the Bessel function of the first kind, which sets the strength of each component. For sound design, two points are enough:

- **Which harmonics appear** depends on the ratio of $\omega_c$ to $\omega_m$, that is, on the combination of MUL values.
- **How far the harmonics spread** depends on $I$. At $I = 0$ only the carrier's sine wave remains; higher values bring in more distant components.

With CARRIER MUL set to `1`, expect roughly the following:

| MODULATOR MUL | Harmonics             | Character                                     |
| ------------: | --------------------- | --------------------------------------------- |
|           `1` | All integer harmonics | Full, like brass or strings                   |
|           `2` | Odd harmonics only    | Hollow, like a woodwind or square wave        |
| `7` and above | Sparse high harmonics | Hard, like a bell or an electric piano attack |

Raising $I$ does not strengthen every harmonic evenly. Some components grow while others shrink, so a small change in TL can alter the timbre considerably.

### Feedback FM

In feedback FM, an operator's output is fed back into its own phase. $\beta$ is the amount of feedback.

```math
F(t) = A \sin(\omega t + \beta F(t))
```

```mermaid
flowchart TB
    subgraph OP["Operator"]
        direction TB
        PG["PG (ω)"] --> ADD(("+")) --> SIN["SIN"] --> MUL(("×"))
        EG["EG"] -->|"A"| MUL
    end

    MUL --> OUT(["F(t)"])
    MUL --> B["β"]
    B --> ADD
```

As $\beta$ increases, the waveform moves from a sine toward a sawtooth, whose harmonics fall off smoothly as they get higher. This suits thick string-like and brass-like sounds that are difficult to make with two-operator FM alone. With too much feedback, the waveform becomes unstable and approaches noise.

On the YM2413, only the MODULATOR has feedback, and FB sets the amount.

## The minimum YM2413 model

The YM2413 is a two-operator FM synthesizer.

- The **MODULATOR (M)** mainly creates harmonic content and hardness.
- The **CARRIER (C)** mainly creates the audible level and amplitude contour.

Start by shaping the volume contour with the CARRIER, then change timbre with MODULATOR LEVEL, MUL, envelope, and FEEDBACK. VST2413P uses the 15 chip presets. VST2413S edits the equivalent of the eight-byte user patch 0.

The YM2413 has only one user patch for the entire chip. Accordingly, all nine simultaneous VST2413S voices share the same patch. This is part of the hardware model, not a plug-in fault.
