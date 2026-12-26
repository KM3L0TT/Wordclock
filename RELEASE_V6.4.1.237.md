# V6.4.1.237 : API de commande


## Nouveautés

- **API de commande :** `/api/btn`, `/api/led` et `/api/rappel`, en plus de `timer`, `alarm` et `notify`.
- **Tuile « API » (onglet Réseau) :** clé, bouton « Nouvelle clé » et adresses prêtes à copier.
- **Clé protégée par le code PIN :** quand un code est défini, la clé n'est envoyée à la page qu'après sa saisie.
- **Aperçu des textes défilants :** marges corrigées.
- **Nouveautés après mise à jour :** le bandeau de mise à jour propose un bouton « Voir les nouveautés » vers les notes de la version installée.
- **API :** affichages (température, date, humidité, soleil, arrêt), lampe et mode nuit aussi par une simple adresse avec la clé (`/api/show`, `/api/lamp`, `/api/night`).

**Attention :** la clé est obligatoire pour toutes ces commandes. Ajoutez `?key=VOTRE_CLE` aux automatisations qui ne l'envoient pas.


## Corrections

- **Mode éteint :** Horloge éteinte (`/api/led?cmd=off`, bouton, MQTT ou surveillance ping) : la température et les textes programmés ne s'affichent plus.
- **Tuile « API » :** le bloc « API » de l'onglet Réseau reste toujours déplié.
- **WLED par une adresse :** `/api/wled?key=VOTRE_CLE&mode=0` à `3` (désactivé, mots, plein écran, fond).
- **WLED, clignotement :** l'effet n'alterne plus avec l'heure pendant la réception.
- **WLED, saccades :** les images reçues sont aussi affichées pendant les attentes et les textes défilants.


## Exemples

Remplacez l'adresse et la clé par les vôtres. La clé se trouve dans Réseau → API.

| Requête | Effet |
|---|---|
| `http://192.168.178.50/api/btn?key=VOTRE_CLE` | Comme un appui court sur le bouton |
| `http://192.168.178.50/api/led?key=VOTRE_CLE&cmd=off` | Horloge éteinte et muette (les alarmes ne réveillent plus) |
| `http://192.168.178.50/api/led?key=VOTRE_CLE&cmd=on` | Rallume l'horloge |
| `http://192.168.178.50/api/rappel?key=VOTRE_CLE&in=10&txt=Four` | Rappel « Four » dans 10 minutes |
| `http://192.168.178.50/api/rappel?key=VOTRE_CLE&h=14&m=30&txt=Appel` | Rappel à 14h30 |
| `http://192.168.178.50/api/rappel?key=VOTRE_CLE&cmd=annuler` | Annule les rappels ponctuels |
| `http://192.168.178.50/api/alarm?key=VOTRE_CLE&cmd=snooze` | Repousse l'alarme qui sonne |
| `http://192.168.178.50/api/timer?key=VOTRE_CLE&min=10` | Minuteur de 10 minutes |
| `http://192.168.178.50/api/notify?key=VOTRE_CLE&type=whatsapp&text=MARIE` | Notification WhatsApp |
| `http://192.168.178.50/api/wled?key=VOTRE_CLE&mode=0` | Désactive WLED |
| `http://192.168.178.50/api/wled?key=VOTRE_CLE&mode=1` | WLED sur les mots |
| `http://192.168.178.50/api/wled?key=VOTRE_CLE&mode=2` | WLED en plein écran |
| `http://192.168.178.50/api/wled?key=VOTRE_CLE&mode=3` | WLED en fond |

Toutes les commandes : [README, API HTTP](./README.md#api-http--commander-lhorloge). L'API est prévue pour le réseau local : n'ouvrez aucun port de votre box vers l'horloge.


# Mise à jour ESP8266 (227.6)

## Une horloge sur ESP8266 reste en V6.4.1.227
La mise à jour 227.6 jointe à cette release ajoute :
- **API de commande :** `/api/btn`, `/api/led`, `/api/rappel` (clé obligatoire). La clé reste facultative pour `timer`, `alarm` et `notify` sur le réseau local.
- **Tuile « API » (onglet Réseau) :** clé, bouton « Nouvelle clé » et adresses prêtes à copier.
- **Clé protégée par le code PIN :** quand un code est défini, la clé n'est envoyée à la page qu'après sa saisie.
- **Aperçu des textes défilants :** marges corrigées.
- **Tuile « API » :** toujours dépliée.
- **API :** affichages (température, date, humidité, soleil, arrêt), lampe et mode nuit aussi par une simple adresse avec la clé (`/api/show`, `/api/lamp`, `/api/night`).
- **Mode éteint :** Horloge éteinte (`/api/led?cmd=off`, bouton, MQTT ou surveillance ping) : la température et les textes programmés ne s'affichent plus.
- **Tuile « API » :** le bloc « API » de l'onglet Réseau reste toujours déplié.

Elle reprend aussi le contenu de la 227.5. Installation par la mise à jour locale (port 2022) ou par USB ; le numéro de version ne change pas.


## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](./RELEASE.md).
