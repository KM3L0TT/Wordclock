# V6.4.1.231 : batterie, alertes et signal du capteur

## Nouveautés

- **Capteur extérieur 1.0.2 :** le capteur envoie aussi le type de sa carte (ESP8266, ESP32-C3, ESP32-S3) et, sur ESP32, la révision de la puce, affichés dans l'onglet Système. Mettre à jour l'horloge avant le capteur.
- **Onglet Système :** le capteur extérieur est placé après le capteur de lumière dans la liste des capteurs ; dans sa section (onglets Système et Météo), au-dessus de « Dernier envoi », une ligne « État » avec une pastille indique s'il est actif (vert) ou non actif (rouge).
- **Jauge de batterie :** dans la section « Capteur extérieur » des onglets Météo et Système, la jauge avec la tension, le pourcentage estimé et le seuil d'alerte est placée à la fin de la section. Elle n'apparaît que si le capteur envoie une mesure de batterie.
- **Explication des alertes :** une phrase sous chaque alerte de la tuile indique le problème ou quoi vérifier ; pour un capteur extérieur muet, la durée sans signal est indiquée.
- **Signal du capteur :** nouvel indicateur « EXT » sur le mini tableau de bord, avec la couleur et le pourcentage du signal, comme pour le Wi-Fi. La pastille du Wi-Fi s'appelle maintenant « Wi-Fi » au lieu de « Signal Wi-Fi ».
- **Onglet Réseau :** signal et adresse MAC du capteur extérieur, dès que l'horloge l'a reçu.
- **Présentation :** marge harmonisée avant les séparateurs du mini tableau de bord.

## Mise à jour

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. La carte du capteur peut toujours être un D1 mini (ESP8266).

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Firmware du capteur fourni prêt à flasher à l'adresse 0x0, en mode batterie : `CapteurExt.<PUCE>.V<x.y.z>.bin` (sans mesure de batterie) ou `CapteurExt.<PUCE>.V<x.y.z>.BAT.bin` (avec), `<PUCE>` = ESP8266, ESP32C3 ou ESP32S3. Il peut aussi être compilé depuis les sources (`CapteurExt/CapteurExt.ino`, `BAT_PIN -1` par défaut). Journal complet : [RELEASE.md](./RELEASE.md).
