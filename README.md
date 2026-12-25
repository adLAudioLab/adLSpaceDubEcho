# adLSpaceDubEcho — adLAudioLab

**[Download / Télécharger — Releases](https://github.com/adLAudioLab/adLSpaceDubEcho/releases/latest)**

![adLSpaceDubEcho V0.2.3](Docs/Screenshot.png)

## Français
Delay audio stéréo conçu pour les échos dub et la manipulation expressive du feedback. Coloration inspirée de la bande, saturation, filtrage, modulation, ping-pong et auto-oscillation. Temps libre ou synchronisé au tempo, avec 18 divisions rythmiques. Aucun MIDI requis.

Windows x64 : VST3, CLAP, LV2 et Standalone compilés. Linux x86_64 : compilation et fonctionnement de la V0.2.3 restant à valider.

Thèmes White et Black accessibles par clic droit sur une zone libre de la façade.

### Contrôles du plugin

#### ECHO ENGINE

| Contrôle | Fonction |
|---|---|
| **INPUT HPF** | Filtre passe-haut du signal envoyé vers l’écho, sans affecter le signal direct. |
| **DRY / WET** | Dosage entre signal direct et signal traité. |
| **FREE / SYNC** | Sélection du délai libre ou synchronisé au tempo. |
| **Afficheur** | Affiche le temps ou la division rythmique ; cliquer pour régler le tempo manuel (20–400 BPM). |
| **TIME** | Retard de 40 à 2 000 ms en FREE ; choix parmi 18 divisions en SYNC, jusqu’à 18 s. |
| **FEEDBACK** | Quantité de signal réinjecté (0–115 %), avec possibilité d’auto-oscillation. |
| **TONE** | Atténuation des hautes fréquences des répétitions. |

#### TAPE MACHINE

| Contrôle | Fonction |
|---|---|
| **DRIVE** | Saturation et coloration de l’écho. |
| **TAPE AGING** | Perte progressive des hautes fréquences au fil des répétitions. |
| **WOW** | Fluctuations lentes de hauteur. |
| **FLUTTER** | Fluctuations rapides de hauteur. |
| **TAPE HISS** | Souffle de bande ajouté au signal traité, hors boucle de feedback. |

#### VU & Dub Performance

| Contrôle | Fonction |
|---|---|
| **VU** | Indicateur du niveau RMS de sortie. |
| **SEND TO ECHO** | Dosage de l’envoi vers l’écho ; les répétitions existantes continuent même à zéro. |
| **FDBK BOOST** | Commande momentanée augmentant le feedback et ouvrant entièrement l’envoi vers l’écho. |
| **LEVEL** | Feedback minimal pendant le Boost : 98, 105 ou 115 %, sans réduire un niveau déjà supérieur. |
| **RELEASE (s)** | Retour au feedback normal après relâchement : 0,05 / 0,5 / 1 / 3 / 5 / 10 s. |

#### FILTERS AND RESONANCE

| Contrôle | Fonction |
|---|---|
| **LOW CUT** | Fréquence de coupure passe-haut dans la boucle (20–5 000 Hz). |
| **HIGH CUT** | Fréquence de coupure passe-bas dans la boucle (800–20 000 Hz). |
| **LOW RES** | Résonance autour de la fréquence LOW CUT. |
| **HIGH RES** | Résonance autour de la fréquence HIGH CUT. |
| **OSC CHARACTER** | Caractère de la saturation de la boucle, notamment en auto-oscillation. |

#### MODULATION

| Contrôle | Fonction |
|---|---|
| **MOD DEPTH** | Profondeur de modulation du retard (jusqu’à ±30 ms). |
| **MOD RATE** | Vitesse de modulation (0,01–8 Hz). |

#### STEREO AND SPACE

| Contrôle | Fonction |
|---|---|
| **WIDTH** | Largeur stéréo, du mono à une image élargie. |
| **PING PONG** | Réinjection croisée gauche/droite, jusqu’aux répétitions alternées. |
| **CHAOS** | Interaction volontairement instable entre largeur stéréo et réinjection croisée. |

**Attention :** un feedback élevé ou le mode CHAOS peuvent produire des niveaux sonores importants. Commencer à faible volume d’écoute.

[Manuel français](Docs/User_manual_FR.md)

## English
Stereo audio delay designed for dub echoes and expressive feedback manipulation. Tape-inspired coloration, saturation, filtering, modulation, ping-pong and self-oscillation. Free or tempo-synchronised delay with 18 rhythmic divisions. No MIDI required.

Windows x64: VST3, CLAP, LV2 and Standalone builds completed. Linux x86_64: V0.2.3 build and runtime validation pending.

White and Black themes available by right-clicking an empty area of the faceplate.

### Plugin controls

#### ECHO ENGINE

| Control | Function |
|---|---|
| **INPUT HPF** | High-pass filter on the echo send, leaving the dry signal unchanged. |
| **DRY / WET** | Balance between dry and processed signals. |
| **FREE / SYNC** | Selects free or tempo-synchronised delay. |
| **Display** | Displays delay time or rhythmic division; click to set manual tempo (20–400 BPM). |
| **TIME** | Delay from 40 to 2,000 ms in FREE; 18 rhythmic divisions in SYNC, up to 18 s. |
| **FEEDBACK** | Amount of signal fed back (0–115%), allowing self-oscillation. |
| **TONE** | Reduces high frequencies in the repeats. |

#### TAPE MACHINE

| Control | Function |
|---|---|
| **DRIVE** | Echo saturation and coloration. |
| **TAPE AGING** | Progressive high-frequency loss across repeats. |
| **WOW** | Slow pitch fluctuations. |
| **FLUTTER** | Rapid pitch fluctuations. |
| **TAPE HISS** | Tape hiss added to the wet signal, outside the feedback loop. |

#### VU & Dub Performance

| Control | Function |
|---|---|
| **VU** | Output RMS level meter. |
| **SEND TO ECHO** | Echo send level; existing repeats continue even at zero. |
| **FDBK BOOST** | Momentary control increasing feedback and fully opening the echo send. |
| **LEVEL** | Minimum feedback during Boost: 98, 105 or 115%, without reducing a higher existing setting. |
| **RELEASE (s)** | Return to normal feedback after release: 0.05 / 0.5 / 1 / 3 / 5 / 10 s. |

#### FILTERS AND RESONANCE

| Control | Function |
|---|---|
| **LOW CUT** | Feedback-loop high-pass cutoff (20–5,000 Hz). |
| **HIGH CUT** | Feedback-loop low-pass cutoff (800–20,000 Hz). |
| **LOW RES** | Resonance around the LOW CUT frequency. |
| **HIGH RES** | Resonance around the HIGH CUT frequency. |
| **OSC CHARACTER** | Shapes feedback-loop saturation, especially during self-oscillation. |

#### MODULATION

| Control | Function |
|---|---|
| **MOD DEPTH** | Delay-time modulation depth (up to ±30 ms). |
| **MOD RATE** | Modulation rate (0.01–8 Hz). |

#### STEREO AND SPACE

| Control | Function |
|---|---|
| **WIDTH** | Stereo width, from mono to an expanded image. |
| **PING PONG** | Left/right cross-feedback, up to alternating repeats. |
| **CHAOS** | Deliberately unstable interaction between stereo width and cross-feedback. |

**Caution:** high feedback or CHAOS can produce loud signals. Start with a low monitoring level.

[English reference manual](Docs/User_manual_EN.md)

## Build / Compilation
CMake 3.22+, C++17, JUCE 9.0.7 and a recursive checkout of clap-juce-extensions. See [build instructions](Docs/BUILD.md).

## License / Licence
GNU AGPL v3: [LICENSE](LICENSE). See [third-party dependencies](Docs/THIRD_PARTY.md).
