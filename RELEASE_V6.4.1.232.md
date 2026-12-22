# V6.4.1.232 : couleurs étendues et page web plus légère

## Nouveautés

- **Couleurs étendues :** Dans le mode « Arc-en-ciel », un nouvel interrupteur ajoute des nuances, des tons vifs aux pastels, par mot comme par lettre. Désactivé (réglage par défaut), les couleurs sont les mêmes qu'avant.
- **Indicateurs A et R :** En arc-en-ciel « par mot », l'alarme (A) et le rappel (R) font partie du même cercle de couleurs que les mots et les points des minutes.
- **Modes d'ambiance :** Plus de flash blanc à chaque redessin, sur l'horloge et dans l'aperçu.
- **Aperçu web :** Mêmes couleurs que l'horloge ; A et R suivent les réglages d'alarme une fois ceux-ci enregistrés.
- **Page web plus légère :** Les commentaires sont retirés de la copie embarquée avant compression, ce qui préserve de la mémoire flash. `web/index.html` reste inchangé par cette étape.

## Mise à jour

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. La carte du capteur peut toujours être un D1 mini (ESP8266).

### V6.4.1.227 corrigée pour ESP8266 (NodeMCU, D1 mini)

Le fichier `WordClockWithWeb.ino.ESP8266.bin` joint à cette release est une 227 mise à jour :

- couleurs étendues dans le mode « Arc-en-ciel » ;
- couleurs des indicateurs A et R en arc-en-ciel « par mot » ;
- plus de flash blanc dans les modes d'ambiance ;
- page web plus légère.

Elle n'est **pas proposée automatiquement** : installez-la avec la mise à jour locale (port 2022) ou par USB. Le numéro de version affiché reste `V6.4.1.227`.

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Firmware du capteur fourni prêt à flasher à l'adresse 0x0, en mode batterie : `CapteurExt.<PUCE>.V<x.y.z>.bin` (sans mesure de batterie) ou `CapteurExt.<PUCE>.V<x.y.z>.BAT.bin` (avec), `<PUCE>` = ESP8266, ESP32C3 ou ESP32S3. Il peut aussi être compilé depuis les sources (`CapteurExt/CapteurExt.ino`, `BAT_PIN -1` par défaut). Journal complet : [RELEASE.md](./RELEASE.md).
