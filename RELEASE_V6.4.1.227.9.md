# V6.4.1.227.9 : mise à jour pour ESP8266 (NodeMCU, D1 mini)

Dernière mise à jour de la 227. Elle reprend toutes les précédentes (227.1 à 227.8). Le numéro affiché par l'horloge reste `V6.4.1.227`.

## Nouveau dans la 227.9

- **Météo :** quand la mémoire manque pour le HTTPS, elle est demandée en HTTP simple au lieu d'échouer (erreur « memory »). En HTTP, la latitude et la longitude circulent en clair et la réponse n'est pas protégée.
- **Page web :** la durée de pause des textes défilants s'affiche avec une virgule (sauf en anglais).

## Plaque française 14x14 (227.8)

- **Réglage :** interface web en français, **Affichage → Grande 14 × 14**.
- **Câblage :** 196 LED en serpentin, départ en haut à gauche, puis les minutes 196 (haut gauche), 197 (haut droite), 198 (bas droite) et 199 (bas gauche).
- **Fonctions :** mêmes lettres et mêmes affichages que la plaque 16x16. WLED n'est pas disponible sur ESP8266.

## Confirmations des alarmes et rappels (227.7)

| Action | Plaques françaises 16x16 et 14x14 | Autres plaques |
|---|---|---|
| Enregistrement d'une alarme activée | ALARME + OK + son heure | ✓, puis cloche, puis heure |
| Enregistrement d'un rappel activé | RAPPEL + OK + son heure | ✓, puis cloche, puis heure |
| Alarme ou rappel désactivé ou supprimé | rien | rien |
| Snooze d'une alarme (manuel ou automatique) | ALARME + RAPPEL + OK + heure de la prochaine sonnerie | ✓, puis cloche, puis nouvelle heure |
| Snooze d'un rappel | RAPPEL + OK + heure de la prochaine sonnerie | ✓, puis cloche, puis nouvelle heure |
| Arrêt pendant la sonnerie (appui de 1 s, page web ou `cmd=stop`) | OK | ✓ |
| Annulation du snooze d'une alarme (double appui ou `cmd=stop`) | ALARME + RAPPEL + NOK | ✗ |
| Annulation du snooze d'un rappel (double appui ou `cmd=stop`) | RAPPEL + NOK | ✗ |

Le ✓ est vert et le ✗ rouge. Ces confirmations s'affichent même si l'option « Confirmation à l'enregistrement » est désactivée. Sur les autres plaques, les autres confirmations (réglages, Wi-Fi, mise à jour locale) utilisent aussi ✓ / ✗. Rien ne s'affiche quand les LED sont éteintes ou pendant un jeu.

## Snooze affiché sur la page web

Tant qu'un snooze est en attente :

- **Tuile :** elle reste active (non grisée), même pour une alarme « 1 fois », avec l'heure de reprise et le temps restant. Un rappel affiche « Rappel → 14h39 ».
- **Mini tableau de bord :** la ligne du snooze remplace la prochaine alarme ou le prochain rappel.
- **Bouton « Annuler » :** il annule le snooze (`cmd=stop`) ; l'horloge affiche NOK ou ✗.

À la fin du snooze, le bandeau disparaît et les boutons Snooze / Arrêter reviennent pendant la sonnerie.

## Depuis la 227

| Mise à jour | Contenu |
|---|---|
| **227.1** | Arc-en-ciel avec **couleurs étendues** (interrupteur), indicateurs A et R dans le cercle de couleurs, plus de flash blanc en mode ambiance, page web plus légère |
| **227.2** | Textes d'aide de l'onglet Système replacés, messages de la fenêtre du code PIN de nouveau affichés |
| **227.3** | Double appui pendant un snooze plus fiable, A / R et points des minutes aux couleurs festives, neige de Noël fluide, aperçu web des effets festifs |
| **227.4** | Liste des serveurs NTP et bouton « Synchroniser maintenant » |
| **227.5** | Rappels répétés, LED d'état (simple ou inversée), nouvelles fiches d'anniversaires, adresse `wordclock.local` |
| **227.6** | API `btn`, `led`, `rappel`, tuile « API », clé protégée par le code PIN, marges de l'aperçu des textes défilants ; correctifs du mode éteint et de la tuile « API » ; `show`, `lamp` et `night` avec la clé |
| **227.7** | Confirmations des alarmes et rappels sur l'horloge ; snooze en attente affiché sur la page web |
| **227.8** | Grande plaque française 14x14 (200 LED) |
| **227.9** | Météo en HTTP quand la mémoire manque ; virgule sur la durée de pause des textes |

**Attention :** depuis la 227.5, l'horloge numéro 0 répond à `wordclock.local` au lieu de `wordclock0.local`. Mettez à jour vos favoris et automatisations.

## Exemples d'API

Remplacez l'adresse et la clé par les vôtres. La clé se trouve dans Réseau → API.

| Requête | Effet |
|---|---|
| `http://wordclock.local/api/btn?key=VOTRE_CLE` | Comme un appui court sur le bouton |
| `http://wordclock.local/api/led?key=VOTRE_CLE&cmd=off` | Horloge éteinte et muette (les alarmes ne réveillent plus) |
| `http://wordclock.local/api/led?key=VOTRE_CLE&cmd=on` | Rallume l'horloge |
| `http://wordclock.local/api/rappel?key=VOTRE_CLE&in=10&txt=Four` | Rappel « Four » dans 10 minutes |
| `http://wordclock.local/api/rappel?key=VOTRE_CLE&h=14&m=30&txt=Appel` | Rappel à 14h30 |
| `http://wordclock.local/api/rappel?key=VOTRE_CLE&cmd=annuler` | Annule les rappels ponctuels |
| `http://wordclock.local/api/timer?key=VOTRE_CLE&min=10` | Minuteur de 10 minutes |
| `http://wordclock.local/api/show?key=VOTRE_CLE&what=temp` | Affiche la température (`date`, `hum`, `sun`, `stop` aussi) |
| `http://wordclock.local/api/lamp?key=VOTRE_CLE&cmd=on` | Allume la lampe (`off` pour l'éteindre) |
| `http://wordclock.local/api/night?key=VOTRE_CLE&mode=1` | Mode nuit : 0 sans, 1 éteint, 2 atténué |

## Installation

Par la mise à jour locale (`http://<IP-de-l-horloge>:2022/update`) ou par USB. La mise à jour automatique n'est pas proposée sur ESP8266. Les réglages sont conservés.
