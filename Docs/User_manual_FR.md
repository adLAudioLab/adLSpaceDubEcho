# adLSpaceDubEcho — Manuel utilisateur

**V0.2.3**

adLSpaceDubEcho est un delay audio stéréo conçu pour les échos dub et la manipulation expressive du feedback. Il associe coloration inspirée de la bande, filtrage, modulation et mouvements stéréo. Entrée et sortie stéréo ; MIDI non requis.

![adLSpaceDubEcho](Screenshot.png)

Windows x64 : compilation des quatre formats VST3, CLAP, LV2 et Standalone réussie. Compilation et fonctionnement Linux V0.2.3 restant à valider.

## Installation

Extraire l’archive avant installation. Conserver intégralement les dossiers `.vst3` et `.lv2`.

| Format | Windows | Linux |
|---|---|---|
| VST3 | `C:\Program Files\Common Files\VST3` | `~/.vst3/` |
| CLAP | `C:\Program Files\Common Files\CLAP` | `~/.clap/` |
| LV2 | Dossier compatible LV2 | `~/.lv2/` |
| Standalone | Lancer `adLSpaceDubEcho.exe` | Lancer `./adLSpaceDubEcho` dans un terminal depuis le dossier extrait |

Créer le dossier de plugins si nécessaire, puis relancer leur détection dans le DAW. L’application autonome ne nécessite aucun DAW ; sélectionner le périphérique dans ses réglages audio. Sous Linux, si nécessaire, rétablir le droit d’exécution avec `chmod +x adLSpaceDubEcho`.

## Interface

Thèmes White et Black : clic droit sur une zone libre de la façade.

## ECHO ENGINE

| Contrôle | Fonction |
|---|---|
| **INPUT HPF** | Filtre passe-haut du signal envoyé vers l’écho, sans affecter le signal direct. |
| **DRY / WET** | Dosage entre signal direct et signal traité. |
| **FREE / SYNC** | Sélection du délai libre ou synchronisé au tempo. |
| **Afficheur** | Affiche le temps ou la division rythmique ; cliquer pour régler le tempo manuel (20–400 BPM). |
| **TIME** | Retard de 40 à 2 000 ms en FREE ; choix parmi 18 divisions en SYNC, jusqu’à 18 s. |
| **FEEDBACK** | Quantité de signal réinjecté (0–115 %), avec possibilité d’auto-oscillation. |
| **TONE** | Atténuation des hautes fréquences des répétitions. |

## TAPE MACHINE

| Contrôle | Fonction |
|---|---|
| **DRIVE** | Saturation et coloration de l’écho. |
| **TAPE AGING** | Perte progressive des hautes fréquences au fil des répétitions. |
| **WOW** | Fluctuations lentes de hauteur. |
| **FLUTTER** | Fluctuations rapides de hauteur. |
| **TAPE HISS** | Souffle de bande ajouté au signal traité, hors boucle de feedback. |

## VU & Dub Performance

| Contrôle | Fonction |
|---|---|
| **VU** | Indicateur du niveau RMS de sortie. |
| **SEND TO ECHO** | Dosage de l’envoi vers l’écho ; les répétitions existantes continuent même à zéro. |
| **FDBK BOOST** | Commande momentanée augmentant le feedback et ouvrant entièrement l’envoi vers l’écho. |
| **LEVEL** | Feedback minimal pendant le Boost : 98, 105 ou 115 %, sans réduire un niveau déjà supérieur. |
| **RELEASE (s)** | Retour au feedback normal après relâchement : 0,05 / 0,5 / 1 / 3 / 5 / 10 s. |

## FILTERS AND RESONANCE

| Contrôle | Fonction |
|---|---|
| **LOW CUT** | Fréquence de coupure passe-haut dans la boucle (20–5 000 Hz). |
| **HIGH CUT** | Fréquence de coupure passe-bas dans la boucle (800–20 000 Hz). |
| **LOW RES** | Résonance autour de la fréquence LOW CUT. |
| **HIGH RES** | Résonance autour de la fréquence HIGH CUT. |
| **OSC CHARACTER** | Caractère de la saturation de la boucle, notamment en auto-oscillation. |

## MODULATION

| Contrôle | Fonction |
|---|---|
| **MOD DEPTH** | Profondeur de modulation du retard (jusqu’à ±30 ms). |
| **MOD RATE** | Vitesse de modulation (0,01–8 Hz). |

## STEREO AND SPACE

| Contrôle | Fonction |
|---|---|
| **WIDTH** | Largeur stéréo, du mono à une image élargie. |
| **PING PONG** | Réinjection croisée gauche/droite, jusqu’aux répétitions alternées. |
| **CHAOS** | Interaction volontairement instable entre largeur stéréo et réinjection croisée. |


**Attention :** un feedback élevé ou le mode CHAOS peuvent produire des niveaux sonores importants. Commencer à faible volume.

## Synchronisation au tempo

- **FREE :** régler directement la durée du delay de 40 à 2 000 ms.
- **SYNC :** choisir parmi 18 divisions rythmiques, du triolet de triple croche à la ronde pointée. T signifie triolet ; D signifie pointée.
- Dans un hôte compatible, SYNC suit le tempo communiqué entre 20 et 400 BPM. Hors de cette plage, le tempo est limité à la borne la plus proche.
- Cliquer sur l’afficheur de tempo/division pour choisir un tempo manuel (20 à 400 BPM, par pas de 5 BPM). Il est utilisé en Standalone ou lorsque le tempo de l’hôte est indisponible. Valeur initiale : 120 BPM.
- La durée nominale maximale synchronisée est de 18 secondes (ronde pointée à 20 BPM).

Les changements de durée ou de tempo peuvent produire des variations de hauteur caractéristiques des échos à bande.

