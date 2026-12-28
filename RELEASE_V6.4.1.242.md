# V6.4.1.242 : correction des réveils et rappels

## Correction

Un réveil ou un rappel enregistré depuis la page web était confirmé sur l'horloge, puis disparaissait aussitôt. C'est corrigé sur toutes les puces.

**Après la mise à jour**, recréez vos réveils et rappels.

## ESP8266 : V6.4.1.227.11

Une horloge sur ESP8266 n'a pas la 242 : la 227.11 est jointe à cette release. Le numéro qu'elle affiche reste `V6.4.1.227`.

- Même correction des réveils et rappels.
- Plaque française 11 x 11 : nouveau câblage des LED des minutes (121 bas droite, 122 bas gauche, 123 haut gauche, 124 haut droite).
- Page web plus légère.

Installation par la mise à jour locale (port 2022) ou par USB.

## Installation (ESP32)

Par la mise à jour en ligne (ESP32), la mise à jour locale (`http://<IP-de-l-horloge>:2022/update`) ou USB.
