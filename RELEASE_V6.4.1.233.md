# V6.4.1.233 : Capteurs de l'horloge dans l'onglet Météo, Ajout de deux boutons de réinitalisation dans l'onglet Système, Corrections Onglet Système, textes d'aide


## Nouveautés

- **Tuile « Capteurs de l'horloge » :** Dans l'onglet Météo, avant le capteur extérieur : chaque capteur détecté (DHT22, GY-21, AHT20, BMP280 / BME280) avec son nom et ses mesures.
- **Température du BMP280 :** La température de la puce est affichée ; dans le boîtier, elle dépasse souvent celle de la pièce. Elle n'est pas utilisée ailleurs.
- **Capteur en panne :** Un capteur qui a fonctionné puis ne répond plus est signalé « pas de réponse » ; le retirer dans l'onglet Système l'enlève aussi de la tuile.

- **boutons de réinitalisation :** Scores et historique; Efface scores des jeux et historique (LittleFS); Garde réglages et Wi-Fi.
- **boutons de réinitalisation :** Réinitialiser la configuration; Efface réglages, mots de passe, code PIN, alertes, ville météo ; Garde Wi-Fi, broches LED / RTC, disposition de la plaque, scores, historique.


## Corrections

- **Onglet Système, textes d'aide :** L'explication des numéros GPIO est placée sous le titre « Hardware » et celle des appuis sur le bouton directement sous la ligne « Bouton ».
- **Fenêtre du code PIN :** Les messages (code incorrect, blocage, erreur réseau) s'affichent de nouveau dans la fenêtre.

# V6.4.1.227.2 : Corrections Onglet Système, textes d'aide


## Mise à jour ESP8266

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. Une 227 avec les deux corrections ci-dessus est jointe à cette release ; installation par la mise à jour locale (port 2022) ou par USB. Son numéro de version ne change pas. La carte du capteur peut toujours être un D1 mini (ESP8266).

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Firmware du capteur fourni prêt à flasher à l'adresse 0x0, en mode batterie : `CapteurExt.<PUCE>.V<x.y.z>.bin` (sans mesure de batterie) ou `CapteurExt.<PUCE>.V<x.y.z>.BAT.bin` (avec), `<PUCE>` = ESP8266, ESP32C3 ou ESP32S3. Il peut aussi être compilé depuis les sources (`CapteurExt/CapteurExt.ino`, `BAT_PIN -1` par défaut). Journal complet : [RELEASE.md](./RELEASE.md).
