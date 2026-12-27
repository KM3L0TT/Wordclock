# Matrices de l'horloge à mots (WordClock WS2812B)

Ce document décrit les fichiers des deux matrices de l'horloge : **11×11** et **16×16 V8**.

## Vue d'ensemble

| Fichier | Matrice | Contenu |
|---|---|---|
| `WordClock_WS2812_SpaceAge_FondNoir_540x540mm__visible500mm__entraxe_40-40_Matrice_11x11.svg` | 11×11 | Plan 540×540 mm, entraxe 40 mm : lettres, LED, câblage, trous, cotes |
| `Gabarit_Horloge_11x11_A4_taille_reelle.pdf` | 11×11 | Gabarit à l'échelle 1:1 sur 6 feuilles A4 |
| `Gabarit_Horloge_11x11_A4_taille_reelle + entraxe.pdf` | 11×11 | Même gabarit, avec les cotes d'entraxe sur la feuille 1 |
| `cablage_FR_11x11.png` | 11×11 | Schéma de câblage vu de face |
| `cablage_FR_16x16.png` | 16×16 | Schéma de câblage vu de face |
| `WordClock_11x11.xlsx` | 11×11 | Simulateur, plan de la matrice et planche d'impression |
| `WordClock_WS2812_SpaceAge_FondNoir_540x540mm__visible500mm__entraxe_33-33mm_Matrice_16x16_v8.svg` | 16×16 | Façade 540×540 mm (zone visible 500×500 mm), entraxe 33,33 mm |
| `WordClock_WS2812_SpaceAge_FondNoir_115x115mm_Matrice_16x16_v8.svg` | 16×16 | Version compacte, cadre PCB 115×115 mm (page A4) |
| `WordClock_16x16-V8.xlsx` | 16×16 | Simulateur, plan de la matrice et planche d'impression |

## Matrice 11×11

125 LED : 121 pour les lettres (0 à 120) et 4 pour les minutes (121 à 124).

### Câblage

Chaînage en **serpentin** : DIN entre sur la LED 0, la première rangée va de 0 à 10, la suivante revient de 11 à 21, et ainsi de suite.

Points minutes : 121 (+1, haut gauche), 122 (+2, haut droite), 123 (+3, bas droite), 124 (+4, bas gauche).

![Câblage 11×11](cablage_FR_11x11.png)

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
- **Matrice 11x11 impression** : deux exemplaires côte à côte (ajustage à l'échelle non garanti, utiliser le gabarit PDF pour le perçage).

La signature **SEB** (dernières lettres des rangées 7, 9 et 11) s'allume au démarrage de l'horloge. Dans le simulateur 11×11, elle se règle sur « Toujours ON » ou « OFF ».

### Imprimer le gabarit

1. Imprimer à **100 %** (désactiver « Ajuster à la page »).
2. Vérifier que le trait témoin mesure **50 mm**.
3. Assembler les 6 feuilles : 2 rangées de 3 colonnes.

## Matrice 16×16 V8

Matrice de 14×14 lettres (196 caractères) centrée dans une grille 16×16, avec 4 points minutes aux coins.

### Câblage

**256 LED**, sans serpentin : chaque rangée va de gauche à droite, et la sortie de la fin d'une rangée revient au début de la suivante. Les points minutes sont les LED 0, 15, 255 et 240. La bordure doit rester dans la chaîne, sinon la numérotation est décalée.

![Câblage 16×16](cablage_FR_16x16.png)

En soudant par l'arrière, la gauche et la droite sont inversées.

| L \ Contenu | Lettres (colonnes 2 à 15) | Mots principaux |
|---|---|---|
| 2 | `IpILBESTMETEO%` | IP, IL, EST, METEO |
| 3 | `rAppELFALArMEC` | RAPPEL, ALARME |
| 4 | `MdEUXrESETJnOK` | DEUX, RESET, NOK, OK |
| 5 | `ITrOISYqUATrEM` | TROIS, QUATRE |
| 6 | `nnEUFGUnESEpT/` | NEUF, UNE, SEPT |
| 7 | `KHUITCSIXCInqH` | HUIT, SIX, CINQ |
| 8 | `MMIdIXpMInUITp` | MIDI, DIX, MINUIT, NUIT |
| 9 | `AOnZETUHEUrESA` | ONZE, HEURES |
| 10 | `XCOnFIGEMWIFIT` | CONFIG, WIFI |
| 11 | `BMOInSETLEdIXH` | MOINS, ET, LE, DIX |
| 12 | `ETIMErKM3L0TTG` | TIMER, KM3L0TT |
| 13 | `XqUArTMUdEMIEV` | QUART, DEMIE |
| 14 | `TMESSAGESWInFO` | MESSAGE(S), INFO |
| 15 | `AFVInGT-CInqHr` | VINGT, VINGT-CINQ, CINQ |

Les lignes 1 et 16 sont des bordures avec les points minutes `*` aux coins.

### Classeur Excel

- **Simulateur 16x16** : heure réelle ou manuelle, phrase affichée et test des mots spéciaux (F9 pour actualiser).
- **Matrice 16x16 & Casse** : légende détaillée de chaque case et règle de casse « Space Age ».
- **Matrice 16x16 impression** : planche à imprimer.

La signature **KM3L0TT** (rangée 12) s'allume au démarrage de l'horloge. Dans le simulateur 16×16, elle se règle sur « Toujours ON » ou « OFF ».

## Police

Les classeurs et les SVG utilisent la police **Space Age**. Il faut l'installer avant de les ouvrir, sinon une police de remplacement est utilisée.

## Modifier les fichiers

- Les SVG ont été créés avec **Inkscape 1.4.4** et sont organisés en calques.
- Après une modification des lettres, reporter le changement dans le SVG, le gabarit, le classeur et la table `FR_TAB` du firmware, puis mettre à jour ce document.
