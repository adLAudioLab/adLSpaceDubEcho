# adLSpaceDubEcho — User manual

**V0.2.3**

Stereo audio delay designed for dub-style echoes and expressive feedback manipulation, with tape-inspired coloration, filtering, modulation and stereo movement. Stereo input/output; no MIDI required.

![adLSpaceDubEcho](Screenshot.png)

Windows x64: all four formats compiled: VST3, CLAP, LV2 and Standalone. Linux V0.2.3 build and runtime validation pending.

## Installation

Extract the archive before installation. Keep the entire `.vst3` and `.lv2` bundles intact.

| Format | Windows | Linux |
|---|---|---|
| VST3 | `C:\Program Files\Common Files\VST3` | `~/.vst3/` |
| CLAP | `C:\Program Files\Common Files\CLAP` | `~/.clap/` |
| LV2 | LV2-compatible directory | `~/.lv2/` |
| Standalone | Run `adLSpaceDubEcho.exe` | Run `./adLSpaceDubEcho` from a terminal in the extracted directory |

Create the plugin directory if necessary, then rescan plugins in your DAW. Standalone does not require a DAW; select the audio device in its audio settings. On Linux, if needed, restore executable permission with `chmod +x adLSpaceDubEcho`.

## Interface

White and Black themes: right-click an empty area of the faceplate.

## ECHO ENGINE

| Control | Function |
|---|---|
| **INPUT HPF** | High-pass filter on the echo send, leaving the dry signal unchanged. |
| **DRY / WET** | Balance between dry and processed signals. |
| **FREE / SYNC** | Selects free or tempo-synchronised delay. |
| **Display** | Displays delay time or rhythmic division; click to set manual tempo (20–400 BPM). |
| **TIME** | Delay from 40 to 2,000 ms in FREE; 18 rhythmic divisions in SYNC, up to 18 s. |
| **FEEDBACK** | Amount of signal fed back (0–115%), allowing self-oscillation. |
| **TONE** | Reduces high frequencies in the repeats. |

## TAPE MACHINE

| Control | Function |
|---|---|
| **DRIVE** | Echo saturation and coloration. |
| **TAPE AGING** | Progressive high-frequency loss across repeats. |
| **WOW** | Slow pitch fluctuations. |
| **FLUTTER** | Rapid pitch fluctuations. |
| **TAPE HISS** | Tape hiss added to the wet signal, outside the feedback loop. |

## VU & Dub Performance

| Control | Function |
|---|---|
| **VU** | Output RMS level meter. |
| **SEND TO ECHO** | Echo send level; existing repeats continue even at zero. |
| **FDBK BOOST** | Momentary control increasing feedback and fully opening the echo send. |
| **LEVEL** | Minimum feedback during Boost: 98, 105 or 115%, without reducing a higher existing setting. |
| **RELEASE (s)** | Return to normal feedback after release: 0.05 / 0.5 / 1 / 3 / 5 / 10 s. |

## FILTERS AND RESONANCE

| Control | Function |
|---|---|
| **LOW CUT** | Feedback-loop high-pass cutoff (20–5,000 Hz). |
| **HIGH CUT** | Feedback-loop low-pass cutoff (800–20,000 Hz). |
| **LOW RES** | Resonance around the LOW CUT frequency. |
| **HIGH RES** | Resonance around the HIGH CUT frequency. |
| **OSC CHARACTER** | Shapes feedback-loop saturation, especially during self-oscillation. |

## MODULATION

| Control | Function |
|---|---|
| **MOD DEPTH** | Delay-time modulation depth (up to ±30 ms). |
| **MOD RATE** | Modulation rate (0.01–8 Hz). |

## STEREO AND SPACE

| Control | Function |
|---|---|
| **WIDTH** | Stereo width, from mono to an expanded image. |
| **PING PONG** | Left/right cross-feedback, up to alternating repeats. |
| **CHAOS** | Deliberately unstable interaction between stereo width and cross-feedback. |


**Caution:** high feedback or CHAOS can produce loud signals. Start with a low monitoring level.

## Tempo synchronisation

- **FREE:** set the delay time directly from 40 to 2,000 ms.
- **SYNC:** select one of 18 rhythmic divisions, from 1/32 triplet to dotted whole note. T means triplet; D means dotted.
- In a compatible host, SYNC follows the reported tempo within 20–400 BPM. Tempos outside this range are clamped to the nearest limit.
- Click the tempo/division display to select a manual tempo (20–400 BPM, in 5 BPM steps). This is used in Standalone or when host tempo is unavailable. Default: 120 BPM.
- The longest nominal synchronised delay is 18 seconds (dotted whole note at 20 BPM).

Changing delay time or tempo can produce tape-like pitch transitions.

