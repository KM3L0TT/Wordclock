# V6.4.1.227.12 : mise à jour pour ESP8266 (NodeMCU, D1 mini)

Elle reprend toutes les mises à jour précédentes (227.1 à 227.11). Le numéro affiché par l'horloge reste `V6.4.1.227`.

## Capteur de lumière

- **Système → Matériel** propose **Aucun** ou **A0** pour le capteur de lumière.
- **Aucun** est le choix par défaut sur une installation neuve ou après une réinitialisation.
- Sans capteur choisi, **Luminosité auto** est grisée.

**Vous avez déjà une horloge réglée ?** Vos réglages enregistrés sont conservés. Sans capteur branché, choisissez **Aucun**.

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
| Wi-Fi | 🟠 orange | RZ | RESET CONFIG WIFI |
| Usine | 🔴 rouge | RZ SEB | RESET CONFIG KM3L0TT |

Plaque 11x11 : plus de lettres « SETUP » éparpillées en attente du Wi-Fi, les 4 coins sont orange.

Détails dans le README, section « Bouton : réinitialisation ».

## Installation

Par la mise à jour locale (`http://<IP-de-l-horloge>:2022/update`) ou par USB. La mise à jour automatique n'est pas proposée sur ESP8266.
