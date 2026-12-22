# V6.4.1.230 : version du capteur et corrections

## Nouveauté

- **Version du capteur dans l'onglet Système :** la version du firmware du capteur extérieur (1.0.1) est aussi affichée dans l'onglet Système, dès que l'horloge a reçu le capteur.

## Corrections

- **Mini tableau de bord :** ses jauges et les informations système sont de nouveau masquées quand l'onglet Tableau de bord est ouvert ; la tuile des alertes reste affichée s'il y a une alerte.
- **Batterie du capteur :** le libellé de la jauge affiche « Batterie » au lieu de « undefined ».
- **Compilation du capteur :** correction pour l'ESP32-S3 (noms T1 à T3 déjà pris par les broches tactiles) et pour les options de compilation sur ESP32 (GitHub Actions). Le fonctionnement du capteur ne change pas.

## Mise à jour

Les réglages existants sont conservés. Un capteur en 1.0.0 peut rester tel quel : le fonctionnement ne change pas.

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. La carte du capteur peut toujours être un D1 mini (ESP8266).

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Firmware du capteur fourni prêt à flasher à l'adresse 0x0, en mode batterie : `CapteurExt.<PUCE>.V<x.y.z>.bin` (sans mesure de batterie) ou `CapteurExt.<PUCE>.V<x.y.z>.BAT.bin` (avec), `<PUCE>` = ESP8266, ESP32C3 ou ESP32S3. Il peut aussi être compilé depuis les sources (`CapteurExt/CapteurExt.ino`, `BAT_PIN -1` par défaut). Journal complet : [RELEASE.md](./RELEASE.md).
