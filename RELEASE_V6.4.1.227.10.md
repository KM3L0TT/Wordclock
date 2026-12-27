# V6.4.1.227.10 : mise à jour pour ESP8266 (NodeMCU, D1 mini)

Elle reprend toutes les mises à jour précédentes (227.1 à 227.9). Le numéro affiché par l'horloge reste `V6.4.1.227`.

## Plaque française 11 x 11 : câblage des minutes

| LED | Position (vue de face) | Minute |
|---|---|---|
| 121 | bas droite | +3 |
| 122 | bas gauche | +4 |
| 123 | haut gauche | +1 |
| 124 | haut droite | +2 |

L'affichage des minutes ne change pas.

**Attention :** une plaque 11 x 11 câblée à l'ancienne manière (121 en haut à gauche) affichera les minutes tournées d'un demi-tour. Recâblez les coins, ou réglez leur ordre en mode personnalisé. Les autres plaques ne sont pas concernées.

## Page web

La police de l'aperçu ne garde que les caractères des plaques françaises : la page est plus légère.

## Installation

Par la mise à jour locale (`http://<IP-de-l-horloge>:2022/update`) ou par USB. La mise à jour automatique n'est pas proposée sur ESP8266. Les réglages sont conservés.
