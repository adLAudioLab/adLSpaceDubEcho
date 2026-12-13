# adLSpaceDubEcho — Manuel utilisateur

**V0.1.21**

adLSpaceDubEcho est un delay audio stéréo conçu pour les échos dub et la manipulation expressive du feedback. Il associe coloration inspirée de la bande, filtrage, modulation et mouvements stéréo. Entrée et sortie stéréo ; MIDI non requis.

![adLSpaceDubEcho](Screenshot.png)

Windows x64 : compilation des trois formats réussie ; audio VST3 et synchronisation testés dans REAPER. Compilation et fonctionnement Linux V0.1.21 restant à valider.

## Installation

Extraire l’archive avant installation. Conserver intégralement le dossier `.vst3`.

| Format | Windows | Linux |
|---|---|---|
| VST3 | `C:\Program Files\Common Files\VST3` | `~/.vst3/` |
| CLAP | `C:\Program Files\Common Files\CLAP` | `~/.clap/` |
| Standalone | Lancer `adLSpaceDubEcho.exe` | Lancer `./adLSpaceDubEcho` dans un terminal depuis le dossier extrait |

Créer le dossier de plugins si nécessaire, puis relancer leur détection dans le DAW. L’application autonome ne nécessite aucun DAW ; sélectionner le périphérique dans ses réglages audio. Sous Linux, si nécessaire, rétablir le droit d’exécution avec `chmod +x adLSpaceDubEcho`.

## Commandes

- **INPUT HI PASS** — Filtre les basses du signal envoyé à l’écho (20–2 000 Hz), sans modifier le signal direct.
- **MIX** — Dose le signal direct et le signal traité.
- **TIME** — Durée du delay en mode FREE (40–2 000 ms) ; division rythmique en mode SYNC. Les changements de durée produisent des variations de hauteur comme sur un écho à bande.
- **FEEDBACK** — Quantité de signal réinjectée dans le delay (0–115 %). Au-delà de 100 %, l’auto-oscillation peut apparaître.
- **TONE** — Atténue les aigus des répétitions.
- **DRIVE** — Règle la saturation des échos.
- **TAPE AGING** — Simule le vieillissement de la bande par une perte progressive des aigus et une coloration des répétitions.
- **WOW** — Introduit des fluctuations lentes de hauteur.
- **FLUTTER** — Introduit des fluctuations rapides de hauteur.
- **TAPE HISS** — Ajoute un souffle de bande au signal traité, sans le réinjecter dans le delay.
- **LOW CUT** — Fréquence de coupure du filtre passe-haut dans la boucle de feedback (20–5 000 Hz).
- **LOW RESONANCE** — Accentue les fréquences proches de la coupure du LOW CUT.
- **HIGH CUT** — Fréquence de coupure du filtre passe-bas dans la boucle de feedback (800–20 000 Hz).
- **HIGH RESONANCE** — Accentue les fréquences proches de la coupure du HIGH CUT.
- **OSC CHARACTER** — Modifie le caractère de la saturation dans la boucle de feedback, notamment lors de l’auto-oscillation.
- **MOD DEPTH** — Profondeur de modulation du temps de delay, jusqu’à ±30 ms.
- **MOD RATE** — Vitesse de modulation (0,01–8 Hz).
- **STEREO WIDTH** — Règle la largeur stéréo des échos, du mono à une image élargie, sans augmenter le gain de feedback en mode normal.
- **PING PONG** — Règle l’intensité du feedback croisé entre les canaux gauche et droit, jusqu’à l’alternance des répétitions.
- **STEREO CHAOS** — Introduit une interaction volontairement instable entre la largeur stéréo et le feedback croisé.
- **SEND TO ECHO** — Règle la quantité de signal entrant envoyée au delay. À zéro, les échos déjà présents continuent de se répéter.
- **FEEDBACK BOOST** — Commande momentanée : maintenir pour augmenter le feedback et ouvrir entièrement l’envoi vers le delay, indépendamment de SEND TO ECHO. Au relâchement, l’envoi retrouve son réglage normal.
- **BOOST LEVEL** — Niveau minimal de feedback pendant le boost : 98 %, 105 % ou 115 %. Un feedback déjà supérieur n’est pas réduit.
- **BOOST RELEASE** — Durée de retour du feedback à sa valeur normale : 50 ms, 500 ms, 1 s, 3 s, 5 s ou 10 s.
- **VU** — Indique le niveau RMS du signal de sortie.

Un feedback élevé et Stereo Chaos peuvent produire des niveaux sonores importants. Commencer avec un volume d’écoute faible.

## Synchronisation au tempo

- **FREE :** régler directement la durée du delay de 40 à 2 000 ms.
- **SYNC :** choisir parmi 18 divisions rythmiques, du triolet de triple croche à la ronde pointée. T signifie triolet ; D signifie pointée.
- Dans un hôte compatible, SYNC suit le tempo communiqué entre 40 et 240 BPM. Hors de cette plage, le tempo est limité à la borne la plus proche.
- Cliquer sur l’afficheur de tempo/division pour choisir un tempo manuel (40 à 240 BPM, par pas de 5 BPM). Il est utilisé en Standalone ou lorsque le tempo de l’hôte est indisponible. Valeur initiale : 120 BPM.
- La durée nominale maximale synchronisée est de 9 secondes (ronde pointée à 40 BPM).

Les changements de durée ou de tempo peuvent produire des variations de hauteur caractéristiques des échos à bande.

