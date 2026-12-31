# WordClock - FR - KM3L0TT

Logiciel de l'horloge à mots **WordClock**, d'après le projet Thingiverse : [Wordclock Wortuhr](https://www.thingiverse.com/thing:4693081). Également disponible sur [Prusa Printables](https://www.printables.com/de/model/311949-wordclock-2022).

Ce dépôt est un fork de [N1cls](https://github.com/N1cls) / [AWSW-de](https://github.com/AWSW-de), fusionné avec le fork de jffbbb2011 (V6.2.0.8). Il ajoute notamment les plaques françaises 11x11 (police Space Age), 14x14 et 16x16, des alarmes, des jeux, des capteurs et un tableau de bord web.

N'hésitez pas à ajouter des fonctions, des idées, et tout ce qui aide ce projet à grandir !

---

### Version actuelle : V6.4.1.227 (mise à jour 227.14), ESP8266

Cette branche est destinée aux cartes **ESP8266** (NodeMCU V3, D1 mini). Le numéro affiché par l'horloge reste `V6.4.1.227`.

| Mise à jour | Contenu |
|---|---|
| **227.1** | Arc-en-ciel avec **couleurs étendues** (interrupteur), indicateurs A et R dans le cercle de couleurs, plus de flash blanc en mode ambiance, page web plus légère |
| **227.2** | Textes d'aide de l'onglet Système replacés, messages de la fenêtre du code PIN de nouveau affichés |
| **227.3** | Double appui pendant un snooze plus fiable, A / R et points des minutes aux couleurs festives, neige de Noël fluide, aperçu web des effets festifs |
| **227.4** | Liste des serveurs NTP et bouton « Synchroniser maintenant » |
| **227.5** | Rappels répétés, LED d'état (simple ou inversée), nouvelles fiches d'anniversaires, adresse `wordclock.local` |
| **227.6** | API `btn`, `led`, `rappel`, tuile « API », clé protégée par le code PIN, marges de l'aperçu des textes défilants ; correctifs du mode éteint et de la tuile « API » ; `show`, `lamp` et `night` avec la clé |
| **227.7** | Confirmations des alarmes et rappels sur l'horloge ; ✓ / ✗ à la place de OK / NOK hors plaque française 16x16 ; snooze en attente affiché sur la page web |
| **227.8** | Grande plaque française **14x14** (200 LED) |
| **227.9** | Météo en HTTP quand la mémoire manque pour le HTTPS (position alors envoyée en clair) ; virgule sur la durée de pause des textes |
| **227.10** | Plaque française 11x11 : nouveau câblage des LED des minutes ; page web plus légère |
| **227.11** | Correction : réveils et rappels qui disparaissaient après l’enregistrement |
| **227.12** | Capteur de lumière « Aucun » par défaut (ou A0) ; la luminosité automatique demande de choisir le capteur. Correction : points des minutes dans l’aperçu web (11x11 et DE / EN) |
| **227.13** | Plaque 11x11 : voyants d’alarme et de rappel sur les points des minutes du bas, styles compacts revus ; son et vibration non activables sans buzzer ou vibreur ; minuteur et flash de l'heure enregistrés avec « Enregistrer » ; volume général du buzzer (ou volume maximum) et force générale du vibreur ; sauvegarde des réglages avec bouton « Voir », ville et scores inclus |
| **227.14** | Arc-en-ciel « par mot » : deux mots qui se suivent ont des couleurs bien différentes ; signature SEB / KM3L0TT avec la même vague que le mode TEST ; correctifs du mode TEST et des couleurs ou positions des voyants d’alarme et de rappel (horloge et aperçu web) ; option « Arc-en-ciel au démarrage » ; test de la signature corrigé ; sons et vibrations des jeux corrigés ; plage du capteur de lumière enregistrée après 1 minute ; vitesse réglable des effets d’ambiance, liste « Effet », vague arc-en-ciel et icônes météo corrigées |

Le journal complet des modifications est dans [RELEASE.md](./RELEASE.md).

---

## Aperçu

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/plaque-11x11-fr.png?raw=true" alt="WordClock plaque française 11x11" width="480">

*Plaque française 11x11 : « il est huit heures moins vingt », soit 19h40 (aperçu de l'interface web).*

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/plaque-16x16-fr.png?raw=true" alt="WordClock plaque 16x16" width="480">

*Plaque 16x16 (19h43) : « il est huit heures moins vingt + 3 », soit 19h43 (aperçu de l'interface web).*

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/plaque-16x16-fr_mots.png?raw=true" alt="WordClock plaque 16x16" width="480">

*Plaque 16x16 (19h43) : avec les mots RAPPEL, ALARME, MESSAGE et INFO...*

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/photos/WordClockDE.jpeg?raw=true" alt="Variante allemande" width="360">

*Variante allemande (d'origine) : 07:43 ou 19:43. La variante anglaise existe aussi.*

---

## Vidéo

[![DE](https://img.youtube.com/vi/_Dh8sHsFg8s/0.jpg)](https://www.youtube.com/embed/_Dh8sHsFg8s)

Musique : musique libre de droits d'Apple iMovie.

---

## Matériel nécessaire

- Une carte ESP8266 (NodeMCU V3 ou D1 mini)
- Un module RTC (DS3231 ou PCF8563, seuls ou ensemble) : facultatif mais recommandé, l'horloge affiche alors l'heure même sans Wi-Fi
- Des LED WS2812B : 114 (plaque 11x11), 200 (plaque française 14x14) ou une matrice 16x16
- Une alimentation 5 V / ≥ 3 A
- Facultatif : capteur de température / humidité (DHT22, AHT20), capteur de pression (BMP280 / BME280), capteur de lumière, buzzer, vibreur, bouton
- Facultatif : un accès Internet pour la météo (Open-Meteo, sans compte ni clé)

---

## Configurer l'IDE Arduino

- Suivez ce tutoriel : https://randomnerdtutorials.com/how-to-install-esp8266-board-arduino-ide/
- Carte « NodeMCU 1.0 (ESP-12E Module) » ou « LOLIN(WEMOS) D1 R2 & mini », cœur ESP8266 3.1.x.

**Broches par défaut** (numéros GPIO, modifiables dans l'interface web sous Système → Matériel, conservées lors des mises à jour) :

| Puce | Données LED | RTC SDA | RTC SCL |
|------|-------------|---------|---------|
| ESP8266 (NodeMCU, D1 mini) | 12 (D6) | 4 (D2) | 5 (D1) |

N'utilisez pas D0 / GPIO16 pour le bouton (redémarrages en boucle).

---

## Bibliothèques nécessaires

À installer depuis le gestionnaire de bibliothèques de l'IDE Arduino :

| Bibliothèque | Auteur | Utilité |
|--------------|--------|---------|
| Adafruit NeoPixel | Adafruit | Pilotage des LED |
| Adafruit BusIO | Adafruit | Dépendance de RTClib |
| RTClib | Adafruit | Modules RTC DS3231 / PCF8563 |
| WiFiManager | tzapu / tablatronix | Configuration du Wi-Fi sans modifier le code |
| ArduinoJson | Benoit Blanchon | Version 7 ou plus récente : échanges avec l'interface web |
| PubSubClient | Nick O'Leary | Connexion MQTT à Home Assistant |
| ESPping | dvarrel | PING des téléphones (remplace ESP8266Ping) : https://github.com/dvarrel/ESPping |
| DHT sensor library | Adafruit | Capteur DHT22 / AM2302 (installez aussi « Adafruit Unified Sensor ») |
| Adafruit HTU21DF | Adafruit | Capteur GY-21 / HTU21D |

L'AHT20 et le BMP280 / BME280 sont lus directement par le code, sans bibliothèque. LittleFS (scores des jeux et historique du tableau de bord) est fourni avec le cœur ESP8266.

---

## Installer une mise à jour

**Horloge déjà installée (par le Wi-Fi)**

1. Ouvrez `http://wordclock.local:2022/update` (ou `http://<IP-de-l-horloge>:2022/update`). Le mot de passe de mise à jour est demandé s'il est défini. Avant la 227.5, l'adresse était `wordclock0.local`.
2. Dans « Firmware », choisissez le fichier `.bin` ESP8266.
3. Attendez le redémarrage sans couper le courant.

**Carte neuve :** téléversez le sketch par USB avec l'IDE Arduino.

La mise à jour automatique depuis GitHub n'est plus proposée sur ESP8266.

## Fonctions disponibles

> Consultez le fichier `settings.h` pour les fonctions les plus récentes.

### Base

- Intégration de WiFiManager : plus besoin d'écrire ses identifiants Wi-Fi dans le code.
- L'adresse IP reçue du routeur peut défiler au démarrage.
- Au démarrage, un test des LED (toutes en vert puis éteintes) vérifie le câblage. Vous choisissez ce qui s'affiche au démarrage : adresse IP, texte SET WLAN / WiFi, test des LED, version.
- **Arc-en-ciel au démarrage** (« Au démarrage », sous « Test des LED », désactivé par défaut) : 3 s d’arc-en-ciel seul, puis SEB / KM3L0TT arrive en blanc scintillant pendant que l’arc-en-ciel s’atténue ; l’arc-en-ciel s’éteint et le scintillement reste seul. Luminosité : celle du jour, ou le maximum automatique avec le capteur de lumière. Désactivé : signature arc-en-ciel, comme avant. Le mode TEST propose « Signature classique » et « Signature arc-en-ciel », quel que soit le réglage. (227.14)
- **Son et vibration des jeux :** en réglage général, le curseur est grisé dès l’ouverture (message sous la tuile, ou une seule fois centré si les deux sont concernés) ; sans buzzer ou sans vibreur, sa tuile est masquée et le curseur restant prend toute la ligne. (227.14)
- **Capteur de lumière :** la plage apprise est enregistrée 1 minute après la fin de l’apprentissage, et de même quand elle s’élargit nettement ensuite ; l’état de l’enregistrement s’affiche dans Système, ligne « Capteur de lumière » : « Calibrage en cours », « Mémorisation du calibrage dans … », « Calibrage mémorisé il y a … » (pendant 1 h) puis « Calibrage OK » (avant : jusqu’à 30 minutes, et perdue en cas de redémarrage). (227.14)
- Sans Wi-Fi, l'horloge affiche l'heure du module RTC, même juste après la mise sous tension. Après chaque synchronisation NTP, le RTC est remis à l'heure (stocké en UTC, l'heure d'été fonctionne donc aussi hors ligne). Sans RTC ni Wi-Fi, le texte « SET WLAN » (DE) ou « WIFI » (EN) s'affiche.
- Si l'horloge ne se connecte pas au Wi-Fi enregistré au démarrage, elle ouvre le hotspot « WordClock » pendant 240 secondes tout en continuant d'afficher l'heure, puis réessaie en arrière-plan. Pour saisir un nouveau Wi-Fi, redémarrez l'horloge et connectez-vous au hotspot. La page « Configure WiFi » permet aussi de choisir le numéro de l'horloge (0 = `WordClock`, 1 à 9 = `WordClock1` à `WordClock9`) ; s'il change, l'horloge redémarre une fois connectée.
- Les réglages Wi-Fi du WiFiManager peuvent être remis à zéro pour changer de routeur.
- Nom d'hôte configurable, transmis au DNS du routeur pour accéder à l'interface par son nom.
- Redémarrage possible depuis l'interface web.
- Fuseau horaire et serveur NTP configurables (liste de serveurs et bouton « Synchroniser maintenant »).
- Variantes de disposition allemande, anglaise et française. L'interrupteur DE / EN en haut à droite de l'interface web règle la disposition de l'horloge et la langue de l'interface.

### Interface web

- Configuration dans l'interface intégrée, par ex. http://wordclock.local (`wordclock1.local` à `wordclock9.local` s'il y en a plusieurs) ou http://192.168.178.50. Aperçu en direct de la face de l'horloge, adaptée au téléphone, thème clair / sombre.
- Mot de passe facultatif pour la mise à jour locale, code PIN facultatif pour verrouiller les réglages de la page.
- Tableau de bord : graphiques, jauges, mini / maxi, tendances, historique de 48 h conservé après un redémarrage, qualité du Wi-Fi, état des capteurs et des modules RTC.
- Boutons Snooze / Arrêter pendant une sonnerie.
- Snooze en attente : heure de reprise, temps restant et bouton « Annuler ».

### Couleurs, luminosité et mode nuit

- Couleur des LED statique, ou mode arc-en-ciel aléatoire (changement chaque minute), éventuellement un mot par couleur.
- Arc-en-ciel par mot ou par lettre, avec en option des **couleurs étendues** (des tons vifs aux pastels). Depuis la 227.14, en « par mot », deux mots qui se suivent sont toujours éloignés d’au moins un tiers de la roue des couleurs.
- Luminosité de jour et, en option, de nuit ; capteur de lumière avec courbe et durée de fondu réglables. Depuis la 227.12, le capteur est réglé par défaut sur « Aucun » (Système → Matériel) : choisissez A0 pour activer la luminosité automatique.
- Plages horaires pour éteindre ou atténuer les LED, jour par jour, à la minute. Option : jour et nuit suivent le lever et le coucher du soleil de votre position (calculés sur l'horloge, sans internet).
- Option « Silence la nuit » : pendant les heures de nuit, seules les alarmes sonnent et vibrent.
- Mode lampe : allume toutes les LED dans la couleur et la luminosité réglées (aussi depuis Home Assistant).
- Modes d'ambiance (feu, aurore, respiration, soleil, océan, bougie, vague arc-en-ciel, scintillement, coucher de soleil).
- **Vitesse de l’effet** (onglet LED, mode Ambiance) : curseur de −100 % (10 fois plus lent) à +100 % (3 fois plus rapide) par pas de 5 %, avec un repère au milieu pour la vitesse normale (0 %, par défaut). Il s’applique aussi aux textes colorés par l’effet, sans changer leur vitesse de défilement. Il est masqué pour « Soleil », qui suit l’heure du jour. Au ralenti, « Feu », « Bougie » et « Scintillements » passent en fondu d’un état au suivant. (227.14)
- **Liste « Effet » :** elle affiche l’effet actif dès que le mode Ambiance est choisi (avant : liste vide). (227.14)
- **Vague arc-en-ciel :** elle ne risque plus de se figer après plusieurs jours sans redémarrage. (227.14)
- **Icônes météo :** elles gardent leurs couleurs en mode Ambiance, les mots affichés continuant de suivre l’effet (avant : nuages, soleil, pluie… étaient recolorés par l’effet). (227.14)

### Heure, date et textes

- Flash orange de l'heure à chaque nouvelle heure (effets clignotement, fondu, vague, couleur aléatoire).
- Son et vibration du flash de l'heure (au choix, avec volume, puissance et test) : une sonnerie et une vibration au début du flash, une fois par heure. Muet par défaut. Rien ne joue quand le mode nuit éteint l'affichage, ni pendant le test du flash, ni à minuit les 25 décembre, 1er janvier et 31 octobre (les vœux jouent à la place). Ces réglages s'enregistrent avec le bouton « Enregistrer » (227.13).
- Date en défilement toutes les heures ou toutes les 30 minutes, en toutes lettres ou au format personnalisé (numéro de semaine, etc.).
- Textes libres (jusqu'à 5), textes périodiques, emojis (avec éditeur et import), icônes de notifications.
- Sens de rotation des LED de minute dans les coins : horaire, antihoraire ou personnalisé.

### Bouton : réinitialisation

Rien n’est effacé tant que le bouton est maintenu : tout se décide au relâchement (depuis la 227.12).

#### 1. Appuyer et maintenir

| Relâché | Coins | 11x11 | 16x16 / 14x14 | Effet |
|---|---|---|---|---|
| 0,6 à 3 s | orange, un à un | RZ clignote | RESET CONFIG WIFI clignote | Annulé |
| 3 à 6 s | orange fixes | RZ | RESET CONFIG WIFI | **Réinitialisation du Wi-Fi** |
| 6 à 9 s | verts | HEURE | HEURE | Annulé |
| 9 à 12 s | rouges, un à un | RZ SEB clignotent | RESET CONFIG KM3L0TT clignote | Annulé |
| 12 à 15 s | rouges fixes | RZ SEB | RESET CONFIG KM3L0TT | **Réinitialisation d’usine** |
| après 15 s | verts | HEURE | HEURE | Annulé |

Si un buzzer ou un vibreur est actif, chaque nouveau coin donne autant de signaux que son rang (1 à 4).

#### 2. Relâcher

- **Annulé :** ✗ rouge (NOK sur 16x16 / 14x14) pendant 1 s, puis l’heure revient.
- **Validé :** ✓ vert (OK sur 16x16 / 14x14) pendant 1 s, puis les mots et les coins se rallument en orange (Wi-Fi) ou en rouge (usine) et l’horloge redémarre.

Les mots (RZ, RESET, HEURE…) concernent les plaques françaises.

#### 3. Ce que chaque réinitialisation efface

- **Wi-Fi :** le réseau enregistré, les mots de passe (mise à jour, hotspot) et le code PIN.
- **Usine :** le Wi-Fi, tous les réglages (les broches reviennent aux valeurs par défaut), les scores, l’historique et la ville météo.

#### Quand le bouton sert à autre chose

- **Information affichée par le bouton** (date, température…) : un appui de 0,5 s ramène l’heure, sans réinitialisation. Relâcher, puis rappuyer.
- **Alarme qui sonne :** appui court = snooze, appui de 1 s = arrêt.

#### Depuis la page web

Les mots et les 4 coins s’affichent directement dans la couleur de l’action :

| Action | Couleur | 11x11 | 16x16 / 14x14 |
|---|---|---|---|
| Redémarrage | vert | RZ | RESET |
| Wi-Fi | orange | RZ | RESET CONFIG WIFI |
| Usine | rouge | RZ SEB | RESET CONFIG KM3L0TT |

La durée d’un palier (3 s) se règle avec `BUTTON_HOLD_MS` dans `settings.h` ; les durées ci-dessus changent en proportion.

### Mode TEST, bouton et sauvegarde (à partir de la 227.13)

- **Mode TEST** (onglet Affichage) : chenillard, lignes, colonnes, diagonales, arc-en-ciel, signature, rouge / vert / bleu / blanc, mot par mot (plaques françaises) et une LED avec son numéro. Défilement automatique à vitesse réglable, ou manuel avec la page web ou un appui court sur le bouton (1,5 s pour quitter).
- **Bouton : Wi-Fi seulement** (Système → Matériel, désactivé par défaut) : l’appui long peut effacer le Wi-Fi, mais plus faire la réinitialisation d’usine, qui reste possible depuis la page web.
- **Sauvegarde des réglages** (onglet Système) : 3 copies datées sur l’horloge, conservées après une réinitialisation d’usine, et fichier `.wcbak` à télécharger ou importer. Les copies contiennent aussi les emojis personnalisés, le nom de la ville et les scores des jeux. Le Wi-Fi et l’historique ne sont pas inclus. Le fichier contient des mots de passe : ne le partagez pas.
  - **Bouton « Voir » :** compare une copie avec les réglages actuels avant de restaurer (différences seules, ou « Tout afficher »), avec les dessins des emojis côte à côte. Les mots de passe et la clé API ne sont pas affichés.
  - **Limites de « Voir » :** les alarmes et les anniversaires sont résumés (ni mélodie, ni vibration, ni répétition, ni options par anniversaire) : « Aucune différence » ne garantit donc pas que tout est identique.
  - **Restaurer** remplace aussi les scores : un record battu depuis la copie est perdu.
  - **Anciennes copies :** elles s’affichent « sans résumé » et ne contiennent ni la ville ni les scores. Faites une nouvelle sauvegarde après la mise à jour.
  - **Compatibilité :** les anciens fichiers `.wcbak` s’importent toujours, mais les nouveaux sont refusés par un firmware plus ancien.

### Alarmes, minuteur et sons

- Alarmes et rappels (8 entrées), snooze, voyants d’alarme et de rappel (voir « Voyants d’alarme et de rappel »), sons et couleurs par entrée, bouton configurable.
- Rappels répétés : de toutes les 15 min à toutes les 4 h (ou durée personnalisée), jusqu'à une heure de fin.
- Minuteur, pomodoro et chronomètre ; son et vibration de fin au choix.
- Buzzer (actif ou passif) et vibreur indépendants, nombreux sons, mélodies et motifs, volume et puissance réglables.
- Le son et la vibration de fin du minuteur s'enregistrent avec le bouton « Enregistrer » (227.13).
- **Volume général** (227.13, Système → Matériel) : volume du buzzer passif individuel, général (identique partout) ou maximum (chaque option en est un pourcentage) ; force du vibreur individuelle ou générale. En mode général, les curseurs des options sont grisés ; leurs valeurs sont conservées.
- Sans broche déclarée dans Système → Matériel, les réglages de son ou de vibration correspondants sont grisés ou masqués sur la page web (227.13). Le choix des interrupteurs d'alarme est conservé.

### Voyants d’alarme et de rappel

| Plaque | Alarme | Rappel |
|---|---|---|
| 16x16 et 14x14 | lettre A, en bas à gauche | lettre R, en bas à droite |
| 11x11 (227.13) | point des minutes en bas à gauche | point des minutes en bas à droite |

Sur la 11x11, les voyants sont toujours en fondu :

| Situation | Point non utilisé par les minutes | Point utilisé par les minutes |
|---|---|---|
| Alarme ou rappel armé | fondu dans la couleur du voyant | fondu entre la couleur des minutes et celle du voyant, sans extinction |
| Snooze | clignotement voyant / éteint | clignotement voyant / couleur des minutes |
| Rien d’armé | éteint | minutes normales |

Si la couleur du voyant est presque celle des minutes, le point partagé varie entre l’intensité maximale et minimale du voyant.

Le menu de l’onglet des alarmes suit la plaque et utilise les mêmes réglages : affichage, voyant la nuit, intensité manuelle (max. et min.) et couleur (celle de l’horloge ou une couleur perso, commune aux deux voyants). Sur la 11x11, « Fixe » est grisé. Voyants masqués, le clignotement pendant un snooze reste. En mode nuit « Affichage éteint », avec l’option activée, seul le point de gauche reste allumé très faiblement si une alarme est armée.

### Confirmations des alarmes et rappels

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

### Snooze affiché sur la page web

Tant qu'un snooze est en attente :

- **Tuile :** elle reste active (non grisée), même pour une alarme « 1 fois », avec l'heure de reprise et le temps restant. Un rappel affiche « Rappel → 14h39 ».
- **Mini tableau de bord :** la ligne du snooze remplace la prochaine alarme ou le prochain rappel.
- **Bouton « Annuler » :** il annule le snooze (`cmd=stop`) ; l'horloge affiche NOK ou ✗.

À la fin du snooze, le bandeau disparaît et les boutons Snooze / Arrêter reviennent pendant la sonnerie.

### Fêtes et dates spéciales

- Anniversaires et dates spéciales avec son et vibration, au choix une seule fois par jour à l'heure voulue, compte à rebours et nombre de jours restants.
- Noël, Halloween et Nouvel An : vœux, feux d'artifice, décompte, animations (neige de Noël fluide, en fondu d'une LED à l'autre).

### Capteurs

- Température et humidité (DHT22, AHT20), pression (BMP280 / BME280) avec baromètre, tendance et prévision, thermomètre.
- Détection des capteurs en panne.

### Météo par Internet

- Température extérieure, ressentie, hygrométrie, vent, ciel et min / max du jour, récupérés sur [Open-Meteo](https://open-meteo.com) (gratuit, sans clé, données CC BY 4.0) toutes les 10 à 180 minutes. La position se règle dans l'onglet Météo (elle sert aussi au mode nuit et au lever / coucher du soleil).
- Température extérieure, hygrométrie extérieure, vent et conditions ont chacun leur texte défilant (styles, vitesse, unité, mots de la plaque), avec des icônes météo animées.
- Bulletin météo : il enchaîne les textes cochés (conditions, température, hygrométrie, vent, lever / coucher du soleil en option) sans répéter un texte déjà affiché dans le même créneau.
- Historique de 48 h des valeurs extérieures dans le tableau de bord ; aperçu et test avec valeurs manuelles dans les textes défilants.

### Plaques 16x16 et 14x14 : matrice V8

La plaque **14x14** (200 LED) a les mêmes lettres et les mêmes fonctions que la 16x16 : seuls les numéros des LED changent. Réglage : **Affichage → Grande 14 × 14** (en français).

La plaque 16x16 utilise la **matrice V8** (`WordClock_16x16-V8.xlsx`) : mots METEO, KM/H, MIN, MAX et EXT allumés avec les valeurs météo. **La V8 a évolué pendant la version 225** (KM/H en colonne C15, SEPT, HPA, CINQ et TIMER décalés, T de remplissage en L10 C15, SEB retiré de la 16x16) : comparez votre façade avec le fichier à jour. Détails dans [RELEASE.md](./RELEASE.md).

### Jeux

- Pendu (y compris partagé entre plusieurs téléphones), Tetris, Simon, solitaire, Mastermind, dés, dessin, avec sons, vibreur et meilleurs scores conservés. Le volume et la puissance de vibration des jeux sont mémorisés dans le navigateur, sans bouton « Enregistrer ».

### Intégrations

- **Home Assistant via MQTT** : l'horloge se déclare par découverte MQTT et apparaît comme un appareil (lumière, mode lampe, mode couleur, mode nuit, luminosité de jour et de nuit, signal Wi-Fi, redémarrage).
- [API HTTP](#api-http--commander-lhorloge) (bouton, affichage, rappels, alarmes, minuteur, notifications), notifications du téléphone avec MacroDroid, serveur REST (port 55555) et Homebridge. Voir « API HTTP : commander l'horloge » plus bas.
- Surveillance de présence : jusqu'à 3 adresses IP (par ex. vos téléphones) testées par PING 2 fois par minute. Après un nombre réglé d'échecs, les LED s'éteignent pour économiser l'énergie en votre absence.

### Diagnostic et mise à jour

- LED d'état (facultatif, Système → Matériel : interrupteur, GPIO, type LED simple ou inversée ; LED intégrée : GPIO2, inversée ; aucune par défaut).
- Diagnostic : cause du dernier redémarrage (mise sous tension, plantage, watchdog, baisse de tension...), nombre de démarrages, et si l'heure du RTC était utilisable au démarrage (révèle une pile vide).
- Mise à jour locale par fichier `.bin` (port 2022) ou par USB.
- Les réglages sont conservés lors des mises à jour (chaque nouveau réglage est stocké dans un nouvel enregistrement EEPROM placé derrière les autres).

---

### LED d'état : signaux

| Signal | Signification |
|---|---|
| 1 éclat chaque seconde | Tout va bien |
| 2 éclats | Heure NTP ancienne ou répétition (snooze) |
| 3 éclats | Pas d'heure |
| 4 éclats | Pas de Wi-Fi |
| 5 éclats | Point d'accès (hotspot) ouvert |
| Fixe | Démarrage, mise à jour ou redémarrage |
| Clignotement rapide | Alarme ou remise à zéro au bouton |

---

## Interface web

<!-- CAPTURE : interface complète sur ordinateur -->
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/webui-bureau.png?raw=true" alt="Interface web sur ordinateur">

<!-- CAPTURE : interface sur téléphone -->
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/webui-telephone.png?raw=true" alt="Interface web sur téléphone" width="320">

<!-- Thème sombre -->
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/webui-sombre.png?raw=true" alt="Interface web, thème sombre">

### Quelques écrans

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/tableau-de-bord.png?raw=true" alt="Tableau de bord" width="100%"><br>**Tableau de bord** : jauges, graphiques, historique 48 h<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/onglet-led.png?raw=true" alt="Onglet LED" width="100%"><br>**LED** : mode de couleur, couleur, luminosité<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/minidash.png?raw=true" alt="Mini Tableau de bord"><br>**Mini Tableau de bord** : jauges, capteurs<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/capteur-luminosit%C3%A9-courbe.png?raw=true" alt="Mini Dash" width="100%"><br>**LED** : Capteur de luminosité, graphique et courbe<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/onglet-alarmes.png?raw=true" alt="Alarmes et rappels" width="100%"><br>**Alarmes et rappels** : une alarme et un rappel (jusqu'à 8 entrées), anniversaires en dessous<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/onglet-nuit.png?raw=true" alt="Mode nuit" width="100%"><br>**Mode nuit** : comportement la nuit et heures de jour, jour par jour<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/onglet-textes.png?raw=true" alt="Textes" width="100%"><br>**Textes défilants** : aperçu, vitesse, date, température, hygrométrie, baromètre...<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/onglet-jeux.png?raw=true" alt="Jeux" width="100%"><br>**Jeux** : Snake, Tetris, Simon, Pendu (ici), solitaire, dés...<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/onglet-materiel.png?raw=true" alt="Matériel" width="100%"><br>**Système → Matériel** : broches de la bande LED, RTC, DHT22, buzzer, vibreur, bouton<br><br>
<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/captures/mise-a-jour.png?raw=true" alt="Mise à jour" width="100%"><br>**Système → Mise à jour** : locale ou automatique<br><br>

---

## API HTTP : commander l'horloge

L'horloge répond à des requêtes HTTP sur le port 80 : depuis un navigateur, [MacroDroid](https://www.macrodroid.com/), l'app Raccourcis (iPhone, Apple Watch), Home Assistant ou un script.

Dans les exemples, remplacez `192.168.178.50` par l'adresse de votre horloge (ou `wordclock.local`) et `VOTRE_CLE` par votre clé.

### Clé API

- **Réseau → API** : la clé, le bouton « Nouvelle clé » et les adresses prêtes à copier, classées par usage.
- La même clé figure dans **Extras → Notifications (MacroDroid)**.
- Après « Nouvelle clé », toutes vos adresses sont à mettre à jour.

| Commandes | Clé |
|---|---|
| `btn`, `led`, `rappel` | obligatoire |
| `timer`, `alarm`, `notify` | facultative sur le réseau local |

Sans clé valable, une commande qui l'exige répond `403 Forbidden: key`.

### Sécurité

- L'API est prévue pour le **réseau local**. N'ouvrez aucun port de votre box vers l'horloge ; depuis l'extérieur, passez par un VPN.
- Avec un code PIN (Système → Sécurité), l'horloge n'envoie la clé qu'à une page où le code a été saisi. Sans code, toute personne connectée à votre Wi-Fi peut la lire.
- Le code PIN reste une protection légère (4 chiffres, sans chiffrement). Le mot de passe ne protège que la mise à jour locale.
- Pour des invités, utilisez le Wi-Fi « invité » de la box.

### Bouton et affichage

| Requête | Effet |
|---|---|
| `/api/btn?key=VOTRE_CLE` | Comme un appui court sur le bouton |
| `/api/led?key=VOTRE_CLE&cmd=off` | Éteint l'horloge (aucun affichage, même programmé) et coupe le son et le vibreur |
| `/api/led?key=VOTRE_CLE&cmd=on` | Rallume l'horloge |

`/api/btn` agit selon la situation : alarme qui sonne = snooze ; horloge éteinte = rallumage ; texte qui défile = arrêt ; sinon, information suivante (ou l'heure pendant la nuit, affichage éteint).

**Attention :** après `cmd=off`, les alarmes ne vous réveillent pas.

### Rappels ponctuels : `/api/rappel`

| Requête | Effet |
|---|---|
| `/api/rappel?key=VOTRE_CLE&in=10&txt=Four` | Rappel « Four » dans 10 minutes (1 à 1439) |
| `/api/rappel?key=VOTRE_CLE&h=14&m=30&txt=Appel` | Rappel à 14h30 |
| `/api/rappel?key=VOTRE_CLE&in=45&txt=Sortir%20le%20chien` | Texte avec des espaces : écrire `%20` |
| `/api/rappel?key=VOTRE_CLE&cmd=annuler&i=2` | Annule le rappel numéro 2 |
| `/api/rappel?key=VOTRE_CLE&cmd=annuler` | Annule tous les rappels ponctuels |

Réponse à la création :

```json
{"ok":true,"i":2,"h":14,"m":30}
```

Gardez la valeur de `i` pour annuler ce rappel seul. Le texte est limité à 24 octets (un caractère accentué en compte 2). Les rappels partagent les 8 entrées avec les alarmes : un rappel ponctuel désactivé est réutilisé.

| Erreur | Cause |
|---|---|
| 400 `time` | Heure ou délai absent ou hors limites |
| 400 `i` | Le numéro n'est pas un rappel |
| 409 `full` | Les 8 entrées sont occupées |
| 503 `time` | L'horloge ne connaît pas encore l'heure (avec `in=`) |

### Alarmes : `/api/alarm`

| Requête | Effet |
|---|---|
| `/api/alarm?key=VOTRE_CLE&cmd=snooze` | Repousse l'alarme qui sonne |
| `/api/alarm?key=VOTRE_CLE&cmd=stop` | Arrête la sonnerie et annule le snooze en attente |
| `/api/alarm?key=VOTRE_CLE&cmd=off&i=0` | Désactive la 1re entrée (enregistré) |
| `/api/alarm?key=VOTRE_CLE&cmd=on&i=0` | Active la 1re entrée (enregistré) |
| `/api/alarm?key=VOTRE_CLE&cmd=test&i=0` | Teste la 1re entrée |
| `/api/alarm?key=VOTRE_CLE&cmd=buzz` | Teste le buzzer (2 s) |
| `/api/alarm?key=VOTRE_CLE&cmd=vib` | Teste le vibreur (2 s) |

`i` commence à 0. Une entrée inexistante renvoie 400 `i`.

### Minuteur, pomodoro et chronomètre : `/api/timer`

| Requête | Effet |
|---|---|
| `/api/timer?key=VOTRE_CLE&min=10` | Minuteur de 10 minutes |
| `/api/timer?key=VOTRE_CLE&sec=90` | Minuteur de 90 secondes (1 à 5940 s, soit 99 min) |
| `/api/timer?key=VOTRE_CLE&pomo=1` | Pomodoro avec les durées réglées |
| `/api/timer?key=VOTRE_CLE&cmd=stop` | Arrête le minuteur ou le pomodoro |
| `/api/timer?key=VOTRE_CLE&cmd=chrono` | Affiche le chronomètre à 00:00 |
| `/api/timer?key=VOTRE_CLE&cmd=chronopause` | Démarre ou met en pause |
| `/api/timer?key=VOTRE_CLE&cmd=chronoreset` | Remet à 00:00 |
| `/api/timer?key=VOTRE_CLE&cmd=chronostop` | Quitte le chronomètre |

Le corps JSON est accepté aussi : `{"min":10}`, `{"cmd":"stop"}`.

### Notifications : `/api/notify`

```
http://192.168.178.50/api/notify?key=VOTRE_CLE&type=whatsapp&text=MARIE
http://192.168.178.50/api/notify?key=VOTRE_CLE&type=sms&text=PAUL&repeat=2&color=ff8800
http://192.168.178.50/api/notify?key=VOTRE_CLE&type=bell&text=PORTE&sound=3&vib=1&urgent=1
http://192.168.178.50/api/notify?key=VOTRE_CLE&word=message&fx=pulse&stay=5
http://192.168.178.50/api/notify?key=VOTRE_CLE&type=clear&all=1
```

Dans l'ordre : message WhatsApp ; SMS défilant deux fois en orange ; sonnette avec son et vibration, même la nuit ; mot MESSAGE qui pulse 5 minutes (plaque 16x16) ; tout effacer.

#### Paramètres

| Paramètre | Rôle |
|-----------|------|
| `type` | Icône animée : `whatsapp`, `call`, `sms`, `mail`, `telegram`, `bell`, `outlook`, `discord`, `teams`, `instagram`, `slack`, `youtube`, `spotify`, `messenger`, `signal`, `x`, `facebook`, `linkedin`, `tiktok`, `snapchat`, `reddit`, `calendar`, `zoom`. Le nom de l'application envoyé par MacroDroid est aussi accepté. |
| `text` (ou `msg`) | Texte qui défile (60 caractères au maximum). Le texte n'est affiché que si l'option est activée pour cette application (Extras → Notifications). |
| `type=clear` (ou `callend`) | Met fin à un appel qui sonne ou à un `stay=`. Avec `all=1`, la file d'attente est aussi vidée. |
| `word` | Mots de la plaque allumés avant le texte, séparés par des virgules (4 au maximum) : `info`, `message`, `messages`, `rappel`, `alarme`, `timer`, `wifi`, `config`, `reset`, `ip`, `ok`, `nok`, `nuit`, `midi`, `minuit`. Sauf `midi` et `minuit`, ils n'existent que sur la plaque 16x16. |
| `color` | Couleur des mots et du texte : hexadécimal `RRGGBB` (par ex. `ff8800`) ou nom (`red`, `green`, `blue`, `white`, `orange`, `yellow`, `purple`, `pink`, `cyan`). Par défaut : vert. |
| `speed` | Vitesse de défilement, en ms par colonne (15 à 250). Par défaut : le réglage de la page. |
| `repeat` | Nombre de passages du texte (1 à 5). |
| `hold` | Secondes pendant lesquelles les mots restent allumés avant le texte (0 à 30, 2 par défaut). |
| `fx` | `blink` : les mots clignotent ; `pulse` : ils pulsent. Sans ce paramètre, ils restent fixes. |
| `stay` | Les mots restent allumés N minutes après le texte (1 à 60), ou jusqu'à `type=clear`. L'heure n'est pas affichée pendant ce temps. |
| `icon` | `icon=0` : pas d'animation d'icône. Sans `type`, avec seulement `word`, l'icône est déjà omise. |
| `prio` | `prio=1` : passe devant les notifications en attente. |
| `tag` | Nom court (lettres et chiffres, 8 au maximum) : une nouvelle notification de même tag remplace celle qui attend encore au lieu de s'empiler. |
| `sound` / `vib` | `sound=1` à `10` : un des dix sons de notification ; `vib=1` à `14` : un motif de vibration. Demande un buzzer / un vibreur (Système → Matériel). Une alarme qui sonne n'est jamais dérangée. |
| `night` / `urgent` | `night=skip` : rien n'est affiché la nuit (quand le mode nuit s'applique). `urgent=1` l'affiche quand même. |

Remarques :
- Tous les paramètres peuvent aussi être envoyés dans un corps JSON (POST). Si un paramètre est dans l'URL et dans le JSON, l'URL l'emporte.
- Jusqu'à 4 notifications attendent dans une file. Une notification qui attend depuis plus de 60 secondes est abandonnée.
- Réponse : `{"ok":true,"queued":<nombre en attente>,...}`.
- Les réglages **Extras → Notifications** permettent d'activer le texte pour chaque application (WhatsApp, appel, SMS, mail, Telegram, etc.).

### Configurer MacroDroid

1. Créez une macro avec le déclencheur **Notification reçue** (choisissez l'application, par exemple WhatsApp) ou **Appel entrant**.
2. Ajoutez l'action **Requête HTTP** (méthode GET).
3. Collez l'URL de l'horloge avec votre clé :
   `http://192.168.178.50/api/notify?key=VOTRE_CLE&type=whatsapp&text=MARIE`
   - `type` : soit un nom fixe de la liste (`whatsapp`, `sms`...), soit le **nom de l'application** fourni par MacroDroid. L'horloge ignore les majuscules, les espaces et la ponctuation, puis cherche un mot-clé : « WhatsApp Business » donne l'icône WhatsApp, « Microsoft Teams » l'icône Teams.
   - `text` : le nom ou le numéro à faire défiler. Pour le remplir automatiquement, utilisez le bouton « Texte magique » de MacroDroid (les variables de la notification ou de l'appel) : ses noms viennent de MacroDroid et peuvent varier selon la version, ils ne sont pas définis par l'horloge.
4. Pour un appel : un `type` contenant `call` ou `phone` fait sonner l'icône du téléphone jusqu'à `type=clear` (ou `callend`), jusqu'à une nouvelle notification, ou 45 secondes au maximum. Une deuxième macro avec le déclencheur **Appel terminé** envoie `...&type=clear`.
5. Le téléphone et l'horloge doivent être sur le même réseau.

### Affichages, lampe et mode nuit (avec la clé)

| Adresse | Effet |
|---|---|
| `/api/show?key=VOTRE_CLE&what=temp` | Affiche la température (`date`, `hum`, `sun`, `stop` de la même façon) |
| `/api/lamp?key=VOTRE_CLE&cmd=on` | Allume la lampe (`cmd=off` pour l'éteindre) |
| `/api/night?key=VOTRE_CLE&mode=1` | Mode nuit : 0 sans, 1 affichage éteint, 2 atténué |

Quand l'horloge est éteinte (`cmd=off`), les demandes d'affichage sont ignorées.

### Commandes avancées (POST, sans clé)

Ces routes servent à la page web. Elles peuvent changer d'une version à l'autre. L'adresse seule ne suffit pas : il faut envoyer le corps JSON en POST, par exemple :

```
curl -X POST -H "Content-Type: application/json" -d "{\"what\":\"temp\"}" http://wordclock.local/api/shownow
```

| Route | Corps JSON | Effet |
|---|---|---|
| `/api/shownow` | `{"what":"temp"}` | Affiche la température |
| `/api/shownow` | `{"what":"date"}` | Affiche la date |
| `/api/shownow` | `{"what":"hum"}` | Affiche l'humidité |
| `/api/shownow` | `{"what":"sun"}` | Affiche le lever et le coucher du soleil |
| `/api/shownow` | `{"what":"stop"}` | Arrête le texte en cours |
| `/api/lamp` | `{"on":true}` / `{"on":false}` | Mode lampe |
| `/api/config` | `{"night":1}` | Mode nuit : 0 sans, 1 affichage éteint, 2 atténué (enregistré) |

`temp`, `hum` et `sun` répondent 503 sans capteur ou sans position.

### Exemples d'utilisation

**Terminal**

```bash
curl "http://192.168.178.50/api/timer?key=VOTRE_CLE&min=10"

curl -X POST http://192.168.178.50/api/shownow \
  -H "Content-Type: application/json" -d '{"what":"date"}'

curl -X POST http://192.168.178.50/api/lamp \
  -H "Content-Type: application/json" -d '{"on":true}'
```

**Raccourcis (iPhone, Apple Watch)**

1. Nouveau raccourci, action « Obtenir le contenu de l'URL ».
2. Collez l'adresse, par exemple `http://192.168.178.50/api/btn?key=VOTRE_CLE`.
3. Ajoutez le raccourci à l'écran d'accueil ou à la montre.

**Home Assistant** (`configuration.yaml`)

```yaml
rest_command:
  wordclock_rappel:
    url: "http://192.168.178.50/api/rappel?key=VOTRE_CLE&in={{ minutes }}&txt={{ texte | urlencode }}"
  wordclock_date:
    url: "http://192.168.178.50/api/shownow"
    method: post
    content_type: "application/json"
    payload: '{"what":"date"}'
```

Appel dans une automatisation :

```yaml
action: rest_command.wordclock_rappel
data:
  minutes: 10
  texte: "Four"
```

### Serveur REST (port 55555)

Un second petit serveur, sans clé, pour les domotiques simples (Homebridge, etc.) :

| URL | Effet |
|-----|-------|
| `http://IP:55555/ledson` | Allume les LED |
| `http://IP:55555/ledsoff` | Éteint les LED |
| `http://IP:55555/ledstatus` | État des LED |
| `http://IP:55555/clockrestart` | Redémarre l'horloge |
| `http://IP:55555/clockwifireset` | Remet le Wi-Fi à zéro (puis redémarrage) |

### Autres routes de l'interface

La page web utilise aussi `/api/state`, `/api/hist`, `/api/lum`, `/api/config`, `/api/extras`, `/api/shownow`, `/api/lamp`, `/api/time`, `/api/emoji`, `/api/play` et d'autres. Elles peuvent changer d'une version à l'autre.

---

## Instructions de câblage

Le câblage dépend de la plaque. Choisissez le schéma qui correspond à la vôtre.

### Plaque française 11 x 11

121 LED en serpentin, départ en haut à gauche, puis les 4 LED des minutes (125 LED). Schéma vu de face.

Depuis la 227.10, les LED des minutes sont, vues de face : 121 (bas droite), 122 (bas gauche), 123 (haut gauche) et 124 (haut droite). Si vous soudez par l'arrière, la gauche et la droite sont inversées.

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_FR_11x11.png?raw=true">

### Plaque française 16 x 16

256 LED, toutes les lignes de gauche à droite (pas de serpentin). Les points des minutes sont les 4 coins de la matrice. Schéma vu de face.

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_FR_16x16.png?raw=true">

### Plaque française 14 x 14

196 LED en serpentin, départ en haut à gauche, puis les minutes 196 (haut gauche), 197 (haut droite), 198 (bas droite) et 199 (bas gauche).

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_FR_14x14.png?raw=true">

### Plaques DE / EN (10 x 11)

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/wiring1.PNG?raw=true">

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/wiring2.PNG?raw=true">

110 LED en serpentin, départ en haut à droite, puis les 4 LED des minutes (114 LED). Schéma vu de face, minutes dans l’ordre par défaut du firmware.

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/cablage_DE_EN_10x11.png?raw=true">

Si les minutes sont câblées comme sur les images ci-dessus (haut droite, bas droite, bas gauche, haut gauche), réglez l’ordre des LED des minutes sur `4,1,2,3`.

### Sens des LED

**Remarque :** respectez le sens du ruban de LED comme sur les images. Les LED portent de petites flèches qui indiquent leur sens :

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/cablage/wiring3.PNG?raw=true">

Un plan de câblage avec les noms de broches de votre carte (par ex. D6 sur le D1 mini) est aussi affiché dans l'interface web, sous Système → Matériel.

---

## Historique des versions

Pour ce fork (V6.4.1.17 à V6.4.1.227 et mises à jour 227.1 à 227.14), voir le journal détaillé : **[RELEASE.md](./RELEASE.md)**.

Les points marquants du fork :

| Versions | Contenu |
|----------|---------|
| 17 à 29 | Fusion avec N1cls 6.4.1, plaques françaises 11x11 et 16x16 |
| 30 à 49 | Alarmes, rappels, chronomètre, thermomètre |
| 50 à 79 | Vibreur, mise à jour, textes, mode nuit |
| 80 à 117 | Sons, fêtes, capteurs, baromètre, ESP32-C6 |
| 118 à 173 | Tableau de bord web, tendances, défilement |
| 174 à 220 | Fêtes, jeux, voyants, minuteur et mode nuit |
| 222 à 224 | Bouton pendant un snooze, historique enregistré avant chaque redémarrage, affichage sur téléphone en paysage |
| 225 | Météo par Internet (Open-Meteo), bulletin météo, matrice V8 de la plaque 16x16 (évolutive dans cette version), espagnol retiré |
| 226 | Son et vibration du flash de l'heure (pas quand l'affichage est éteint la nuit), décalages du lever / coucher du soleil jusqu'à ±6 h, correctif de la météo la nuit |
| 227 | Silence la nuit (seules les alarmes sonnent), son des anniversaires une fois par jour, Happy Birthday court, jeu Mastermind, réinitialisation d'usine par le bouton |

<details>
<summary>Historique de la version d'origine (1.0 à 6.4.1)</summary>

- 1.0 à 3.4 : versions initiales partagées sur Thingiverse.
- 3.5 à 3.9.3 : petites modifications et nettoyage du code.
- 4.0 : option de PING périodique d'une adresse IP (par ex. votre téléphone). Sans réponse pendant un certain temps, les LED s'éteignent pour réduire la consommation quand vous êtes absent. Le PING est envoyé 2 fois par minute ; dès que l'adresse répond à nouveau, les LED se rallument après quelques secondes.
- 4.1 : petites modifications de textes.
- 4.2 : 2 URL REST pour allumer ou éteindre les LED depuis une commande externe (domotique).
- 4.3 : 2 URL REST de plus pour un mode scintillement expérimental.
- 4.4 : test des LED au démarrage allégé pour les alimentations 5 V / 3 A, luminosité maximale ramenée à 128, note sur l'alimentation. Fonctions RESET et RESET Wi-Fi refaites.
- 4.5 : option pour revenir à une luminosité maximale de 255. Nettoyage du code. Tréma et ß corrects sur la page HTML.
- 4.6 : jusqu'à 3 adresses IP surveillées par PING. URL pour interroger l'état des LED.
- 4.7 : mini guide pour ajouter les URL REST à Homebridge (HomeKit et Siri).
- 4.8 : reconnexion Wi-Fi automatique, mise à jour en direct de la valeur à côté des 2 curseurs.
- 4.9 : choix entre 2 modes arc-en-ciel, URL vers le dépôt GitHub.
- 5.0 : interface HTML en allemand (par défaut) et en anglais.
- 5.1 : petite correction de la gestion des langues.
- 5.2 : mise à jour automatique sans ordinateur, un clic suffit, progression affichée sur l'horloge.
- 5.3 : plus besoin de RTC, le Wi-Fi étant toujours connecté.
- 5.4 : correctif de la 5.3 : sans RTC, l'heure n'était pas actualisée chaque minute.
- 5.5 : disposition anglaise, choisie via la langue de la configuration web.
- 5.6 : version de test de mise à jour, non publiée.
- 5.7 : textes de l'heure en anglais améliorés.
- 5.8 : fonction DE : « VIERTEL VOR » ou « DREIVIERTEL ».
- 5.9 : fonction de la 5.8 ajoutée à l'interface ; 2 correctifs sur la couleur et la luminosité en mode jour / nuit.
- 5.9.1, 5.9.2 : fonction DE : « VIERTEL NACH » ou « VIERTEL », puis petite correction.
- 5.9.3 : la date défile toutes les 30 minutes au lieu de toutes les 30 secondes.
- 5.9.4 : correctif du retour à la luminosité de jour toutes les 30 secondes avec le PING la nuit.
- 5.10.4 : nouvelle logique pour l'ordre des 4 LED des coins.
- 6.0.0 : nouvelle interface web avec aperçu en direct, servie compressée depuis la flash, petite API JSON. Mise à jour via les releases GitHub. Date en défilement. Bouton de test des coins. Plus de plantage à l'activation de REST.
- 6.1.0 : RTC DS3231 utilisé sans Wi-Fi, configuration Wi-Fi non bloquante, support ESP32 / S3 / C3 avec broches configurables, mode arc-en-ciel par mot, nouvelles bibliothèques (ESPping, ArduinoJson 7).
- 6.1.1 : plan de câblage dans Système → Matériel.
- 6.1.2 : sortie LED ESP32 plus robuste (annulée en 6.2.0).
- 6.2.0 : mode nuit selon lever et coucher du soleil, horaires saisis comme heures de jour.
- 6.3.0 : mode lampe.
- 6.3.1 : analyse des redémarrages.
- 6.3.2 : démarrage sans RTC corrigé, requêtes NTP dès la connexion Wi-Fi.
- 6.3.3 : état du RTC au démarrage, avertissement « vérifier la pile ».
- 6.4.0 : Home Assistant via MQTT.
- 6.4.1 : luminosité de Home Assistant = luminosité de l'heure courante, entité « Luminosité de jour », mise à jour du firmware depuis Home Assistant (ESP32 uniquement).

</details>

---

## Pour les développeurs

- La source de l'interface web est `web/index.html`. Le firmware sert une copie compressée depuis `WordClockWithWeb/webpage.h` : après une modification de la page, lancez `python3 tools/build_webpage.py` puis téléversez le sketch.
- Ouverte directement depuis le disque, la page fonctionne en mode démo.

---

## Tutoriels

### Ajouter la WordClock à Home Assistant (découverte MQTT)

**Prérequis :** Home Assistant avec un broker MQTT (par ex. l'add-on officiel « Mosquitto broker ») et l'intégration MQTT configurée.

**Étapes :**
1. Interface web de l'horloge : Réseau → Home Assistant (MQTT) → activez « Se connecter à Home Assistant ».
2. Serveur MQTT : l'adresse IP de Home Assistant (un nom comme homeassistant.local ne fonctionne pas sur toutes les puces, l'adresse IP, si), port 1883.
3. Utilisateur et mot de passe : un utilisateur Home Assistant ou un identifiant créé dans l'add-on Mosquitto. Enregistrez.
4. « Connexion : Connecté » indique que c'est réussi. L'horloge apparaît dans Home Assistant sous Paramètres → Appareils et services → MQTT, sous le nom « WordClock<n> ».

**Remarques :**
- Topics : `wordclock/<6 derniers chiffres de l'adresse MAC>/...` (affichés dans l'interface web), découverte sous `homeassistant/...`.
- Les noms des entités suivent la langue de l'horloge (Affichage → Langue).
- La luminosité de la lumière est celle de l'heure courante : la luminosité de nuit pendant les plages de nuit du mode nuit, sinon celle de jour. Les luminosités de jour et de nuit se règlent aussi séparément (entités « Luminosité de jour » et « Luminosité de nuit »).
- Les réglages modifiés dans Home Assistant (couleur, luminosité, mode couleur, mode nuit, luminosité de nuit) sont enregistrés sur l'horloge quelques secondes plus tard. Le mode lampe et l'allumage / extinction des LED ne sont pas enregistrés, comme sur l'interface web.
- Si le broker est injoignable, l'horloge réessaie après 5 s, puis de moins en moins souvent (jusqu'à toutes les 2 minutes). Chaque tentative peut figer l'affichage jusqu'à 3 secondes environ.
- L'ESP8266 n'a pas d'entité de mise à jour : utilisez la mise à jour locale.
- Pour retirer l'horloge de Home Assistant : désactivez la connexion dans l'interface web, puis supprimez l'appareil dans Home Assistant.

---

### Ajouter la WordClock à Homebridge (HomeKit et Siri)

**Remarque :** les URL REST ci-dessous fonctionnent de façon similaire dans Home Assistant ou d'autres solutions.

**Prérequis :** votre maison connectée utilise déjà [Homebridge](https://homebridge.io) et le plugin [Homebridge UI](https://github.com/oznu/homebridge-config-ui-x) pour la configuration par interface web.

**Installation :**

- Dans Homebridge, ajoutez le plugin « Homebridge Http Switch » (https://github.com/Supereg/homebridge-http-switch).

- Une fois installé, le plugin s'affiche :

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/homebridge/IMG_1647.PNG?raw=true">

- Ouvrez ses « Paramètres » et ajoutez la WordClock comme nouvel « Accessoire » :

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/homebridge/IMG_1648.PNG?raw=true">

- Ajoutez le code suivant à l'accessoire, après avoir remplacé « WordClockIP » par l'adresse IP de votre WordClock et adapté la valeur « name » :

```json
{
    "accessory": "HTTP-SWITCH",
    "name": "WordClock 2",
    "switchType": "stateful",
    "onUrl": {
        "url": "http://WordClockIP:55555/ledson",
        "method": "GET"
    },
    "offUrl": {
        "url": "http://WordClockIP:55555/ledsoff",
        "method": "GET"
    },
    "statusUrl": {
        "url": "http://WordClockIP:55555/ledstatus",
        "method": "GET"
    }
}
```

- Enregistrez, puis redémarrez Homebridge depuis l'interface.

- Après le redémarrage, vous pouvez éteindre et allumer les LED depuis Homebridge, HomeKit, des scénarios d'automatisation et Siri :

<img src="https://github.com/KM3L0TT/Wordclock/blob/master/Images/homebridge/IMG_1649.PNG?raw=true">

---

## Licence et crédits

- Licence : GPL v3.0 (indiquée en pied de l'interface web)
- Projet d'origine : [AWSW-de](https://github.com/AWSW-de) et [N1cls](https://github.com/N1cls)
- Fork 6.1.0.x à 6.2.0.8 : jffbbb2011
- Fork actuel (plaques françaises, 16x16, alarmes, jeux, capteurs, tableau de bord) : [KM3L0TT](https://github.com/KM3L0TT/Wordclock)
