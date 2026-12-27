# Matrices de l'horloge à mots (WordClock WS2812B)

Ce document décrit les fichiers des matrices de l'horloge : **11×11**, **14×14 V8** et **16×16 V8**.

## Vue d'ensemble

| Fichier | Matrice | Contenu |
|---|---|---|
| `WordClock_WS2812_SpaceAge_FondNoir_540x540mm__visible500mm__entraxe_40-40_Matrice_11x11.svg` | 11×11 | Plan 540×540 mm, entraxe 40 mm : lettres, LED, câblage, trous, cotes |
| `Gabarit_Horloge_11x11_A4_taille_reelle.pdf` | 11×11 | Gabarit à l'échelle 1:1 sur 6 feuilles A4 |
| `Gabarit_Horloge_11x11_A4_taille_reelle + entraxe.pdf` | 11×11 | Même gabarit, avec les cotes d'entraxe sur la feuille 1 |
| `Gabarit_Horloge_14x14_A4_taille_reelle.pdf` | 14×14 | Gabarit à l'échelle 1:1 sur 6 feuilles A4 |
| `Gabarit_Horloge_14x14_A4_taille_reelle + entraxe.pdf` | 14×14 | Même gabarit, avec les cotes d'entraxe sur la feuille 1 |
| `cablage_FR_11x11.png` | 11×11 | Schéma de câblage vu de face |
| `cablage_FR_16x16.png` | 16×16 | Câblage 256 LED (version 115×115), vu de face |
| `cablage_FR_14x14.png` | 14×14 | Câblage 200 LED (version 540×540), vu de face |
| `WordClock_11x11.xlsx` | 11×11 | Simulateur, plan de la matrice, câblage des LED et planche d'impression |
| `WordClock_WS2812_SpaceAge_FondNoir_540x540mm__visible500mm__entraxe_33-33mm_Matrice_14x14_v8.svg` | 14×14 | Façade 540×540 mm (zone visible 500×500 mm), entraxe 33,33 mm : lettres, trous, LED et câblage |
| `WordClock_WS2812_SpaceAge_FondNoir_115x115mm_Matrice_16x16_v8.svg` | 16×16 | Version compacte, cadre PCB 115×115 mm (page A4) |
| `WordClock_14x14-V8.xlsx` | 14×14 | Simulateur, plan de la matrice, câblage des LED et planche d'impression |
| `WordClock_16x16-V8.xlsx` | 16×16 | Simulateur, plan de la matrice, câblage des LED et planche d'impression |

## Matrice 11×11

125 LED : 121 pour les lettres (0 à 120) et 4 pour les minutes (121 à 124).

### Câblage

Chaînage en **serpentin** : DIN entre sur la LED 0, la première rangée va de 0 à 10, la suivante revient de 11 à 21, et ainsi de suite.

Points minutes (firmware ESP32 V6.4.1.241 et ESP8266 227.10, et suivants), dans l'ordre de la chaîne : la sortie de la LED 120 va à 121 (bas droite), puis 122 (bas gauche), 123 (haut gauche) et 124 (haut droite). L'affichage ne change pas : +1 = 123 (haut gauche), +2 = 124 (haut droite), +3 = 121 (bas droite), +4 = 122 (bas gauche).

Les gabarits PDF et le schéma indiquent le sens des données par des flèches vertes, qui restent visibles une fois les LED collées.

![Câblage 11×11](https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_FR_11x11.png?raw=true)

En soudant par l'arrière, la gauche et la droite sont inversées.

### Lettres (dans l'orientation du gabarit)

| Rangée | Lettres | LED (de gauche à droite) |
|---|---|---|
| 1 | `I L n E S T r Z E r o` | 0 → 10 |
| 2 | `d E U X p d o U Z E j` | 21 → 11 |
| 3 | `q u A T r E T r o i s` | 22 → 32 |
| 4 | `n E u F u n E s E p T` | 43 → 33 |
| 5 | `H u i T s i X c i n q` | 44 → 54 |
| 6 | `M i d i X M i n u i T` | 65 → 55 |
| 7 | `o n z E r H E u r E s` | 66 → 76 |
| 8 | `M o i n s g B d i X u` | 87 → 77 |
| 9 | `j l E T j q u A r T E` | 88 → 98 |
| 10 | `v i n g T - c i n q d` | 109 → 99 |
| 11 | `k E T s u d E M I E B` | 110 → 120 |

### Classeur Excel

Dans `WordClock_11x11.xlsx`, la disposition des mots vient du firmware `WordClockWithWeb.ino` (table `FR_TAB[0]`).

- **Simulateur 11x11** : heure réelle ou manuelle, couleurs, test des mots, points minutes et phrase affichée (F9 pour actualiser).
- **Matrice 11x11 & Casse** : légende par ligne, chaîne des 121 caractères et numéros des LED.
- **Câblage 11x11** : numéro de chaque LED, vu de face, avec les lettres à la même position.
- **Matrice 11x11 impression** : deux exemplaires côte à côte (ajustage à l'échelle non garanti, utiliser le gabarit PDF pour le perçage).

La signature **SEB** (dernières lettres des rangées 7, 9 et 11) s'allume au démarrage de l'horloge. Dans le simulateur 11×11, elle se règle sur « Toujours ON » ou « OFF ».

### Imprimer le gabarit

1. Imprimer à **100 %** (désactiver « Ajuster à la page »).
2. Vérifier que le trait témoin mesure **50 mm**.
3. Assembler les 6 feuilles : 2 rangées de 3 colonnes.

## Matrices 14×14 V8 et 16×16 V8

Les deux versions ont les mêmes 196 caractères (14×14) et 4 points minutes aux coins. Seuls les numéros des LED changent.

| Version | Format | LED | Câblage | Réglage « Type d'horloge » de la page web |
|---|---|---|---|---|
| **14×14** | 540×540 mm | 200 | serpentin | Grande 14 × 14 |
| **16×16** | 115×115 mm | 256 | sans serpentin | Petite 16 × 16 |

### Câblage 14×14 (200 LED)

LED 0 à 195 en **serpentin** sur les lettres, puis les points minutes 196 (+1, haut gauche), 197 (+2, haut droite), 198 (+3, bas droite) et 199 (+4, bas gauche).

![Câblage 14×14](https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_FR_14x14.png?raw=true)

En soudant par l'arrière, la gauche et la droite sont inversées.

### Câblage 16×16 (256 LED)

La matrice 14×14 est centrée dans une dalle 16×16. **Sans serpentin** : chaque rangée va de gauche à droite, et la sortie de la fin d'une rangée revient au début de la suivante. Les points minutes sont les LED 0, 15, 255 et 240. La bordure doit rester dans la chaîne, sinon la numérotation est décalée.

![Câblage 16×16](https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_FR_16x16.png?raw=true)

En soudant par l'arrière, la gauche et la droite sont inversées.

### Plan SVG 14×14 (540×540 mm)

`WordClock_WS2812_SpaceAge_FondNoir_540x540mm__visible500mm__entraxe_33-33mm_Matrice_14x14_v8.svg` reprend la présentation du plan 11×11, vu de face (côté LED).

| Calque | Contenu |
|---|---|
| `ws_leds` | 200 LED avec numéro, sens de la flèche et lettre (+1 à +4 pour les minutes) |
| `ws_cablage` | Données (vert) |
| `ws_5v` | Alimentation +5 V (rouge) |
| `ws_gnd` | Masse GND (noir) |

Le plan s'affiche sur fond blanc avec les trous visibles. Les calques de façade (fond noir, lettres, coins et emplacements LED) sont masqués : les réafficher dans Inkscape. Les rails d'alimentation et le retour des données passent hors de la zone visible de 500×500 mm.

### Imprimer le gabarit 14×14

1. Imprimer à **100 %** (désactiver « Ajuster à la page »).
2. Vérifier que le trait témoin mesure **50 mm**.
3. Assembler les 6 feuilles : 2 rangées de 3 colonnes, en alignant les traits de coupe en pointillés.

Entraxe 33,33 mm. Trous de 26 mm pour les lettres et de 15 mm pour les minutes, comme dans le SVG.

### Lettres

| Rangée 14×14 | Rangée 16×16 | Lettres | LED 14×14 | LED 16×16 | Mots principaux |
|---|---|---|---|---|---|
| 1 | 2 | `IpILBESTMETEO%` | 0 → 13 | 17 → 30 | IP, IL, EST, METEO |
| 2 | 3 | `rAppELFALArMEC` | 27 → 14 | 33 → 46 | RAPPEL, ALARME |
| 3 | 4 | `MdEUXrESETJnOK` | 28 → 41 | 49 → 62 | DEUX, RESET, NOK, OK |
| 4 | 5 | `ITrOISYqUATrEM` | 55 → 42 | 65 → 78 | TROIS, QUATRE |
| 5 | 6 | `nnEUFGUnESEpT/` | 56 → 69 | 81 → 94 | NEUF, UNE, SEPT |
| 6 | 7 | `KHUITCSIXCInqH` | 83 → 70 | 97 → 110 | HUIT, SIX, CINQ |
| 7 | 8 | `MMIdIXpMInUITp` | 84 → 97 | 113 → 126 | MIDI, DIX, MINUIT, NUIT |
| 8 | 9 | `AOnZETUHEUrESA` | 111 → 98 | 129 → 142 | ONZE, HEURES |
| 9 | 10 | `XCOnFIGEMWIFIT` | 112 → 125 | 145 → 158 | CONFIG, WIFI |
| 10 | 11 | `BMOInSETLEdIXH` | 139 → 126 | 161 → 174 | MOINS, ET, LE, DIX |
| 11 | 12 | `ETIMErKM3L0TTG` | 140 → 153 | 177 → 190 | TIMER, KM3L0TT |
| 12 | 13 | `XqUArTMUdEMIEV` | 167 → 154 | 193 → 206 | QUART, DEMIE |
| 13 | 14 | `TMESSAGESWInFO` | 168 → 181 | 209 → 222 | MESSAGE(S), INFO |
| 14 | 15 | `AFVInGT-CInqHr` | 195 → 182 | 225 → 238 | VINGT, VINGT-CINQ, CINQ |

La colonne des LED va de la première à la dernière lettre, de gauche à droite. Sur la dalle 16×16, les rangées 1 et 16 sont des bordures avec les points minutes `*` aux coins.

### Classeurs Excel

`WordClock_14x14-V8.xlsx` et `WordClock_16x16-V8.xlsx` contiennent chacun :

- **Simulateur** : heure réelle ou manuelle, phrase affichée et test des mots spéciaux (F9 pour actualiser).
- **Matrice & Casse** : légende détaillée de chaque case et règle de casse « Space Age ».
- **Matrice impression** : planche à imprimer.
- **Câblage** : numéro de chaque LED, vu de face, avec les lettres à la même position. En 16×16, les LED de bordure non utilisées sont en gris.

La signature **KM3L0TT** (rangée 11 en 14×14, rangée 12 en 16×16) s'allume au démarrage de l'horloge. Dans le simulateur, elle se règle sur « Toujours ON » ou « OFF ».

## Police

Les classeurs et les SVG utilisent la police **Space Age**. Il faut l'installer avant de les ouvrir, sinon une police de remplacement est utilisée.

## Modifier les fichiers

- Les SVG ont été créés avec **Inkscape 1.4.4** et sont organisés en calques.
- Après une modification des lettres, reporter le changement dans le SVG, le gabarit, le classeur et la table `FR_TAB` du firmware, puis mettre à jour ce document.
