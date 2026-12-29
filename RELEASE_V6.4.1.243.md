# V6.4.1.243 : capteur de lumière « Aucun » (ESP32)

- Le capteur de lumière peut être réglé sur **Aucun** (Système → Matériel).
- **Aucun** est le choix par défaut sur une installation neuve ou après une réinitialisation.
- Sans capteur choisi, **Luminosité auto** est grisée.

**Vous avez déjà une horloge réglée ?** Votre broche est conservée. Sans capteur branché, choisissez **Aucun**.

## Correction : aperçu web

L’aperçu de la page web affiche de nouveau les points des minutes sur les plaques **11x11** et **DE / EN**. Les LED de l’horloge n’étaient pas concernées par ce bug.

## Bouton et réinitialisations

Rien n’est effacé pendant l’appui : tout se décide au relâchement.

| Relâché | Coins | 11x11 | 16x16 / 14x14 | Effet |
|---|---|---|---|---|
| 0,6 à 3 s | 🟠 un à un | RZ clignote | RESET CONFIG WIFI clignote | Annulé |
| 3 à 6 s | 🟠 fixes | RZ | RESET CONFIG WIFI | **Réinitialisation du Wi-Fi** |
| 6 à 9 s | 🟢 | HEURE | HEURE | Annulé |
| 9 à 12 s | 🔴 un à un | RZ SEB clignotent | RESET CONFIG KM3L0TT clignote | Annulé |
| 12 à 15 s | 🔴 fixes | RZ SEB | RESET CONFIG KM3L0TT | **Réinitialisation d’usine** |
| après 15 s | 🟢 | HEURE | HEURE | Annulé |

Au relâchement, ✓ (OK) confirme et ✗ (NOK) annule.

Depuis la page web, chaque action a sa couleur :

| Action | Couleur | 11x11 | 16x16 / 14x14 |
|---|---|---|---|
| Redémarrage | 🟢 vert | RZ | RESET |
| Scores et historique | 🔵 bleu | RZ | RESET INFO |
| Configuration | 🟣 violet | RZ | RESET CONFIG |
| Wi-Fi | 🟠 orange | RZ | RESET CONFIG WIFI |
| Usine | 🔴 rouge | RZ SEB | RESET CONFIG KM3L0TT |

Plaque 11x11 : plus de lettres « SETUP » éparpillées en attente du Wi-Fi, les 4 coins sont orange.

Détails dans le README, section « Bouton : réinitialisation ».

## ESP8266 : V6.4.1.227.12

La 227.12 est jointe à cette release, avec le même choix (**Aucun** ou **A0**), la même correction de l’aperçu et le même fonctionnement du bouton (sans les réinitialisations « Scores » et « Configuration », propres à l’ESP32). Le numéro affiché reste `V6.4.1.227`.
