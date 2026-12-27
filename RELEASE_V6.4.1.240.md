# V6.4.1.240 : météo plus robuste et page web

## Météo

Quand la mémoire manquait pour le HTTPS, la météo échouait avec l'erreur « memory ». Elle est maintenant demandée en HTTP simple dans ce cas.

**À savoir :** en HTTP, la latitude et la longitude circulent en clair et la réponse n'est pas protégée.

## Mises à jour en ligne (ESP32)

L'horloge cherche la nouvelle version au démarrage, quand la mémoire est libre. Si la mémoire manque au moment d'installer, elle redémarre puis télécharge la mise à jour. La recherche au démarrage demande le mode de mise à jour **Automatique** (onglet Système).

**Première installation :** si votre horloge affiche « Mémoire libre insuffisante » à la connexion à GitHub, installez la 240 par USB, ou choisissez la mise à jour locale puis `http://<IP-de-l-horloge>:2022/update`. Repassez ensuite en Automatique.

## Alerte « Mise à jour disponible » (ESP32)

Quand une version plus récente est détectée, l'horloge fait défiler « MAJ dispo » environ 1 minute après le démarrage, puis à l'intervalle des alertes, pendant leurs heures (7 h à 22 h par défaut). L'alerte est cochée par défaut dans l'onglet Textes défilants → Texte d'alerte ; l'interrupteur « Afficher les alertes » doit être activé.

**Déjà en 240 ?** Le numéro ne change pas : la mise à jour en ligne ne proposera pas cette nouvelle 240. Installez-la par la mise à jour locale (port 2022) ou par USB.

## Page web

- **WLED :** ligne « État » avec pastille dans les onglets LED et Réseau.
- **Mini tableau de bord :** avec WLED et le capteur extérieur, 4 badges au plus ; le RTC prend la place du NTP quand celui-ci tombe.
- **Virgule décimale :** capteurs de l'horloge, tensions de batterie et durée de pause des textes (sauf en anglais).
- **Page plus légère :** la police de l’aperçu ne garde que les caractères des plaques françaises (environ 13 Ko gagnés dans le firmware).

# ESP8266 - V6.4.1.227.9 : météo en HTTP quand la mémoire manque

**ESP8266 :** une horloge sur ESP8266 reste en V6.4.1.227. Une 227.9 est jointe à cette release ; installation par la mise à jour locale (port 2022) ou par USB. Son numéro de version ne change pas.

- Même repli de la météo en HTTP que sur la 240.
- Virgule sur la durée de pause des textes.

## Fichiers

`WordClockWithWeb.ino.<PUCE>.bin` (mise à jour) et `WordClockWithWeb.ino.<PUCE>.factory.bin` (première installation ESP32). Journal complet : [RELEASE.md](https://github.com/KM3L0TT/Wordclock/blob/HEAD/RELEASE.md).
