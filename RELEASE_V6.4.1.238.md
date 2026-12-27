# V6.4.1.238 : confirmations des alarmes et rappels, WLED plus fluide


## Nouveautés

L'horloge confirme maintenant ce qui arrive à vos alarmes et rappels :

| Action | Affichage (plaque française 16x16) |
|---|---|
| Enregistrement d'une alarme activée | ALARME + OK + son heure |
| Enregistrement d'un rappel activé | RAPPEL + OK + son heure |
| Alarme ou rappel désactivé ou supprimé | rien |
| Snooze d'une alarme (manuel ou automatique) | ALARME + RAPPEL + OK + heure de la prochaine sonnerie |
| Snooze d'un rappel | RAPPEL + OK + heure de la prochaine sonnerie |
| Arrêt pendant la sonnerie | OK |
| Annulation du snooze d'une alarme | ALARME + RAPPEL + NOK |
| Annulation du snooze d'un rappel | RAPPEL + NOK |

- **Arrêt :** appui de 1 s sur le bouton, bouton « Arrêter » de la page web ou `/api/alarm?key=VOTRE_CLE&cmd=stop`.
- **Annulation du snooze :** double appui sur le bouton ou `cmd=stop`.
- **Toujours actives :** ces confirmations ne dépendent pas de l'option « Confirmation à l'enregistrement ».
- **Désactivation et suppression :** Quand une alarme ou un rappel est enregistré désactivé, ou supprimé, rien ne s'affiche (toutes les plaques).
- **Autres plaques :** un ✓ vert ou un ✗ rouge remplace les mots. Pour un enregistrement ou un snooze : ✓, puis la cloche, puis l'heure. Pour un arrêt : ✓ seul ; pour une annulation de snooze : ✗ seul. Les autres confirmations (réglages, Wi-Fi, mise à jour locale) utilisent aussi ✓ / ✗ ; la mise à jour depuis GitHub ne change pas.

Rien ne s'affiche quand les LED sont éteintes ou pendant un jeu.


## Snooze affiché sur la page web

Tant qu'un snooze est en attente :

- **Tuile :** elle reste active (non grisée), même pour une alarme « 1 fois », avec l'heure de reprise et le temps restant. Un rappel affiche « Rappel → 14h39 ».
- **Mini tableau de bord :** la ligne du snooze remplace la prochaine alarme ou le prochain rappel.
- **Bouton « Annuler » :** il annule le snooze (`cmd=stop`) ; l'horloge affiche NOK ou ✗.

À la fin du snooze, le bandeau disparaît et les boutons Snooze / Arrêter reviennent pendant la sonnerie.


## Correctif WLED (ESP32)

**WLED plus fluide :** pendant la réception WLED, les capteurs I2C (AHT20, BMP280 / BME280, GY-21) sont mesurés sans mettre l'animation en attente, à un rythme au moins aussi élevé.


# Mise à jour ESP8266 (227.7)

## Une horloge sur ESP8266 reste en V6.4.1.227
La mise à jour 227.7 jointe à cette release ajoute les mêmes confirmations des alarmes et rappels, ainsi que le snooze affiché sur la page web.

Elle reprend aussi le contenu de la 227.6. Installation par la mise à jour locale (port 2022) ou par USB ; le numéro de version ne change pas.


## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).
