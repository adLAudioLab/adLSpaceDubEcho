# adLSpaceDubEcho — User manual

**V0.1.21**

Stereo audio delay designed for dub-style echoes and expressive feedback manipulation, with tape-inspired coloration, filtering, modulation and stereo movement. Stereo input/output; no MIDI required.

![adLSpaceDubEcho](Screenshot.png)

Windows x64: all three formats compiled; VST3 audio and tempo sync tested in REAPER. Linux V0.1.21 build and runtime validation pending.

## Installation

Extract the archive before installation. Keep the entire `.vst3` bundle intact.

| Format | Windows | Linux |
|---|---|---|
| VST3 | `C:\Program Files\Common Files\VST3` | `~/.vst3/` |
| CLAP | `C:\Program Files\Common Files\CLAP` | `~/.clap/` |
| Standalone | Run `adLSpaceDubEcho.exe` | Run `./adLSpaceDubEcho` from a terminal in the extracted directory |

Create the plugin directory if necessary, then rescan plugins in your DAW. Standalone does not require a DAW; select the audio device in its audio settings. On Linux, if needed, restore executable permission with `chmod +x adLSpaceDubEcho`.

## Controls

- **INPUT HI PASS** — Filters low frequencies from the signal sent to the echo (20–2,000 Hz), leaving the dry signal unchanged.
- **MIX** — Balances dry and wet signals.
- **TIME** — Delay time in FREE mode (40–2,000 ms); rhythmic division in SYNC mode. Changing the time produces tape-like pitch bends.
- **FEEDBACK** — Amount of signal fed back into the delay (0–115%). Above 100%, self-oscillation may occur.
- **TONE** — Reduces high frequencies in the repeats.
- **DRIVE** — Controls echo saturation.
- **TAPE AGING** — Simulates tape aging through progressive high-frequency loss and coloration of repeats.
- **WOW** — Introduces slow pitch fluctuations.
- **FLUTTER** — Introduces rapid pitch fluctuations.
- **TAPE HISS** — Adds tape hiss to the wet signal without feeding it back into the delay.
- **LOW CUT** — High-pass cutoff in the feedback loop (20–5,000 Hz).
- **LOW RESONANCE** — Emphasizes frequencies near the LOW CUT cutoff.
- **HIGH CUT** — Low-pass cutoff in the feedback loop (800–20,000 Hz).
- **HIGH RESONANCE** — Emphasizes frequencies near the HIGH CUT cutoff.
- **OSC CHARACTER** — Shapes feedback-loop saturation, particularly during self-oscillation.
- **MOD DEPTH** — Delay-time modulation depth, up to ±30 ms.
- **MOD RATE** — Modulation rate (0.01–8 Hz).
- **STEREO WIDTH** — Adjusts echo stereo width from mono to an expanded image without increasing feedback gain in normal mode.
- **PING PONG** — Controls cross-feedback between left and right channels, up to alternating repeats.
- **STEREO CHAOS** — Introduces a deliberately unstable interaction between stereo width and cross-feedback.
- **SEND TO ECHO** — Controls the amount of incoming signal sent to the delay. At zero, existing echoes continue to repeat.
- **FEEDBACK BOOST** — Momentary control: hold to increase feedback and fully open the delay send, independently of SEND TO ECHO. On release, the send returns to its normal setting.
- **BOOST LEVEL** — Minimum feedback during boost: 98%, 105% or 115%. A higher existing feedback setting is not reduced.
- **BOOST RELEASE** — Time for feedback to return to its normal setting: 50 ms, 500 ms, 1 s, 3 s, 5 s or 10 s.
- **VU** — Displays the RMS level of the output signal.

High feedback and Stereo Chaos can produce loud signals. Start with a low monitoring level.

## Tempo synchronisation

- **FREE:** set the delay time directly from 40 to 2,000 ms.
- **SYNC:** select one of 18 rhythmic divisions, from 1/32 triplet to dotted whole note. T means triplet; D means dotted.
- In a compatible host, SYNC follows the reported tempo within 40–240 BPM. Tempos outside this range are clamped to the nearest limit.
- Click the tempo/division display to select a manual tempo (40–240 BPM, in 5 BPM steps). This is used in Standalone or when host tempo is unavailable. Default: 120 BPM.
- The longest nominal synchronised delay is 9 seconds (dotted whole note at 40 BPM).

Changing delay time or tempo can produce tape-like pitch transitions.

