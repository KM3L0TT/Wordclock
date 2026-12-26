# V6.4.1.227.6 : mise à jour pour ESP8266 (NodeMCU, D1 mini)

Dernière mise à jour de la 227. Elle reprend toutes les précédentes (227.1 à 227.5). Le numéro affiché par l'horloge reste `V6.4.1.227`.

## Nouveau dans la 227.6

- **API de commande :** `/api/btn` (appui court), `/api/led` (allumer / éteindre) et `/api/rappel` (rappel ponctuel, annulation), clé obligatoire.
- **Tuile « API » (onglet Réseau) :** clé, bouton « Nouvelle clé » et adresses prêtes à copier.
- **Clé protégée par le code PIN :** quand un code est défini, la clé n'est envoyée à la page qu'après sa saisie.
- **Aperçu des textes défilants :** marges corrigées.
- **Correctif du mode éteint :** quand l'horloge est éteinte (`/api/led?cmd=off`, bouton, MQTT ou surveillance ping), la température et les textes programmés ne s'affichent plus.
- **Correctif de la tuile « API » :** le bloc reste toujours déplié.
- **API (affichages, lampe, mode nuit) :** aussi par une simple adresse avec la clé (`/api/show`, `/api/lamp`, `/api/night`) ; les envois en POST sans clé restent possibles.

## Depuis la 227

| Mise à jour | Contenu |
|---|---|
| **227.1** | Arc-en-ciel avec **couleurs étendues** (interrupteur), indicateurs A et R dans le cercle de couleurs, plus de flash blanc en mode ambiance, page web plus légère |
| **227.2** | Textes d'aide de l'onglet Système replacés, messages de la fenêtre du code PIN de nouveau affichés |
| **227.3** | Double appui pendant un snooze plus fiable, A / R et points des minutes aux couleurs festives, neige de Noël fluide, aperçu web des effets festifs |
| **227.4** | Liste des serveurs NTP et bouton « Synchroniser maintenant » |
| **227.5** | Rappels répétés, LED d'état (simple ou inversée), nouvelles fiches d'anniversaires, adresse `wordclock.local` |
| **227.6** | API `btn`, `led`, `rappel`, tuile « API », clé protégée par le code PIN, marges de l'aperçu des textes défilants ; correctifs du mode éteint et de la tuile « API » ; `show`, `lamp` et `night` avec la clé |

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
