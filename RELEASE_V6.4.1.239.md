# V6.4.1.239 : grande plaque française 14x14 (200 LED)


## Nouveauté

L'horloge prend en charge une grande plaque française **14x14 + 4**, soit 200 LED.

- **Réglage :** dans l'interface web en français, **Affichage → Type d'horloge → Grande 14 × 14**.
- **Câblage :** 196 LED en serpentin, départ en haut à gauche, puis les minutes 196 (haut gauche), 197 (haut droite), 198 (bas droite) et 199 (bas gauche). Schéma dans le [README](https://github.com/KM3L0TT/Wordclock/blob/HEAD/README.md#plaque-française-14-x-14).
- **Fonctions :** mêmes lettres et mêmes affichages que la plaque 16x16 (matrice V8).
- **WLED :** disposition « Matrice (2D) » en 14x14, ou « Ordre des LED (1D) » avec 196 LED, qui suit le serpentin des lettres.


## Fichiers des matrices

Classeur Excel, plan SVG 540×540 mm et gabarits A4 à l'échelle 1:1 : voir [Matrices.md](https://github.com/KM3L0TT/Wordclock/blob/HEAD/Matrices.md).


# ESP8266 - V6.4.1.227.8 : grande plaque française 14x14 (200 LED)

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. Une 227.8 avec les corrections ci-dessous est jointe à cette release ; installation par la mise à jour locale (port 2022) ou par USB. Son numéro de version ne change pas.

L'horloge prend en charge une grande plaque française **14x14 + 4**, soit 200 LED.

## Nouveauté

- **Réglage :** dans l'interface web en français, **Affichage → Type d'horloge → Grande 14 × 14**.
- **Câblage :** 196 LED en serpentin, départ en haut à gauche, puis les minutes 196 (haut gauche), 197 (haut droite), 198 (bas droite) et 199 (bas gauche). Schéma dans le [README](https://github.com/KM3L0TT/Wordclock/blob/HEAD/README.md#plaque-française-14-x-14).
- **Fonctions :** mêmes lettres et mêmes affichages que la plaque 16x16 (matrice V8).



## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](https://github.com/KM3L0TT/Wordclock/blob/HEAD/RELEASE.md).
