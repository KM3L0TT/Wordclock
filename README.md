# WordClock - FR - KM3L0TT

Logiciel de l'horloge à mots **WordClock**, d'après le projet Thingiverse : [Wordclock Wortuhr](https://www.thingiverse.com/thing:4693081). Également disponible sur [Prusa Printables](https://www.printables.com/de/model/311949-wordclock-2022).

Ce dépôt est un fork de [N1cls](https://github.com/N1cls) / [AWSW-de](https://github.com/AWSW-de), fusionné avec le fork de jffbbb2011 (V6.2.0.8). Il ajoute notamment les plaques françaises 11x11 (police Space Age), 14x14 et 16x16, des alarmes, des jeux, des capteurs et un tableau de bord web.

N'hésitez pas à ajouter des fonctions, des idées, et tout ce qui aide ce projet à grandir !

---

### Version actuelle : V6.4.1.245

**Nouveau (245, ESP32 avec PSRAM) :** le fichier `ESP32PSRAM` est compilé sans activer la PSRAM, pour tenir dans la mémoire flash. Même fichier de mise à jour, mêmes broches, GPIO 16 et 17 toujours refusés. Détails dans [RELEASE.md](./RELEASE.md).

**Correctifs de la 245 (et 227.14 pour ESP8266) :** en arc-en-ciel « par mot », deux mots qui se suivent ont des couleurs bien différentes. La signature SEB / KM3L0TT ondule comme l’arc-en-ciel du mode TEST. Les voyants d’alarme et de rappel ne passent plus devant le mode TEST, et leurs positions et couleurs sont corrigées (horloge et aperçu web).

**Arc-en-ciel au démarrage** (« Au démarrage », sous « Test des LED », désactivé par défaut) : 3 s d’arc-en-ciel seul, puis SEB / KM3L0TT arrive en blanc scintillant pendant que l’arc-en-ciel s’atténue ; l’arc-en-ciel s’éteint et le scintillement reste seul. Luminosité : celle du jour, ou le maximum automatique avec le capteur de lumière. Désactivé : signature arc-en-ciel, comme avant. Le mode TEST propose « Signature classique » et « Signature arc-en-ciel », quel que soit le réglage. (245 et 227.14)

**Vitesse de l’effet** (onglet LED, mode Ambiance) : curseur de −100 % (10 fois plus lent) à +100 % (3 fois plus rapide) par pas de 5 %, avec un repère au milieu pour la vitesse normale (0 %, par défaut). Il s’applique aussi aux textes colorés par l’effet, sans changer leur vitesse de défilement. Il est masqué pour « Soleil », qui suit l’heure du jour. Au ralenti, « Feu », « Bougie » et « Scintillements » passent en fondu d’un état au suivant. (245 et 227.14)

**Liste « Effet » :** elle affiche l’effet actif dès que le mode Ambiance est choisi (avant : liste vide). **Vague arc-en-ciel :** elle ne risque plus de se figer après plusieurs jours sans redémarrage. **Icônes météo :** elles gardent leurs couleurs en mode Ambiance, les mots affichés continuant de suivre l’effet (avant : nuages, soleil, pluie… étaient recolorés par l’effet). (245 et 227.14)

**Son et vibration des jeux :** en réglage général, le curseur est grisé dès l’ouverture (message sous la tuile, ou une seule fois centré si les deux sont concernés) ; sans buzzer ou sans vibreur, sa tuile est masquée et le curseur restant prend toute la ligne. **Capteur de lumière :** la plage apprise est enregistrée 1 minute après la fin de l’apprentissage, et de même quand elle s’élargit nettement ensuite ; l’état de l’enregistrement s’affiche dans Système, ligne « Capteur de lumière » : « Calibrage en cours », « Mémorisation du calibrage dans … », « Calibrage mémorisé il y a … » (pendant 1 h) puis « Calibrage OK » (avant : jusqu’à 30 minutes, et perdue en cas de redémarrage). (245 et 227.14)

**Version 244 (et 227.13 pour ESP8266) :** sur la plaque 11x11, des voyants d’alarme et de rappel sur les deux points des minutes du bas, et des styles compacts revus. Sans buzzer ou sans vibreur déclaré (Système → Matériel), le son ou la vibration ne peut plus être activé sur la page web. Le son et la vibration de la fin du minuteur et du flash de l’heure s’enregistrent avec le bouton « Enregistrer ». Détails dans [RELEASE.md](./RELEASE.md). Le volume du buzzer et la force du vibreur peuvent aussi être réglés pour toute l’horloge (Système → Matériel). La sauvegarde des réglages inclut la ville et les scores des jeux, et un bouton « Voir » compare une copie avec les réglages actuels avant de la restaurer.

**Version 243 :** capteur de lumière « Aucun » par défaut ; la luminosité automatique demande de choisir un capteur. Correction : les points des minutes s’allument de nouveau dans l’aperçu web des plaques 11x11 et DE / EN (243 et 227.12).

**Version 242 :** correction des réveils et rappels qui disparaissaient juste après leur enregistrement depuis la page web.

**Version 241 :** nouveau câblage des LED des minutes sur la plaque française 11 x 11 (121 en bas à droite, 122 en bas à gauche, 123 en haut à gauche, 124 en haut à droite). Détails dans [RELEASE.md](./RELEASE.md).

**Version 240 :** météo et mises à jour en ligne plus fiables quand la mémoire manque, état WLED sur sa propre ligne dans les onglets LED et Réseau, virgule décimale sur la page web. Détails dans [RELEASE.md](./RELEASE.md).

**ESP8266 (NodeMCU, D1 mini) : la V6.4.1.227 est la dernière version** (mise à jour 227.14 ; la 227.11 a corrigé les réveils et rappels ; nouveau câblage des minutes en 11 x 11 ; la météo passe en HTTP quand la mémoire manque ; la 227.8 a apporté la plaque 14x14). À partir de la 228, le firmware ne tient plus dans sa mémoire ; il faut une carte ESP32. Une 227 corrigée pour ESP8266 (couleurs étendues, correctifs A / R et ambiance, textes d'aide de l'onglet Système, messages de la fenêtre du code PIN, double clic pendant un snooze, effets festifs, couleurs des points des minutes, aperçu web des effets et neige de Noël fluide, liste des serveurs NTP et synchro manuelle) est jointe à la release V6.4.1.235 ; installation par la mise à jour locale ou par USB. La release V6.4.1.236 joint une 227.5 qui ajoute les rappels répétés, la LED d'état, les nouvelles fiches d'anniversaires et l'adresse `wordclock.local`. La release V6.4.1.237 joint une 227.6 qui ajoute l'API de commande. La release V6.4.1.238 joint une 227.7 qui ajoute les confirmations des alarmes et rappels sur l'horloge. La release V6.4.1.244 joint une 227.13 (voyants et styles compacts de la plaque 11x11, son et vibreur non activables sans le matériel, minuteur et flash de l'heure enregistrés avec « Enregistrer »). La release V6.4.1.245 joint une 227.14 (arc-en-ciel « par mot », signature, correctifs du mode TEST et des voyants).

Le journal complet des modifications est dans [RELEASE.md](./RELEASE.md).

---

## Aperçu

<img src="./Images/captures/plaque-11x11-fr.png" alt="WordClock plaque française 11x11" width="480">

*Plaque française 11x11 : « il est huit heures moins vingt », soit 19h40 (aperçu de l'interface web).*

<img src="./Images/captures/plaque-16x16-fr.png" alt="WordClock plaque 16x16 ou 14x14" width="480">

*Plaque 16x16 ou 14x14 (19h43) : « il est huit heures moins vingt + 3 », soit 19h43 (aperçu de l'interface web).*

<img src="./Images/captures/plaque-16x16-fr_mots.png" alt="WordClock plaque 16x16 ou 14x14" width="480">

*Plaque 16x16 ou 14x14 (19h43) : avec les mots RAPPEL, ALARME, MESSAGE et INFO...*

<img src="./Images/photos/WordClockDE.jpeg" alt="Variante allemande" width="360">

*Variante allemande (d'origine) : 07:43 ou 19:43. La variante anglaise existe aussi.*

---

## Vidéo

[![DE](https://img.youtube.com/vi/_Dh8sHsFg8s/0.jpg)](https://www.youtube.com/embed/_Dh8sHsFg8s)

Musique : musique libre de droits d'Apple iMovie.

---

## Matériel nécessaire

- Une carte ESP32 (ESP32, ESP32-S3, ESP32-C3, ESP32-C6, par ex. Waveshare ESP32-S3-Zero)
- Un module RTC (DS3231 ou PCF8563, seuls ou ensemble) : facultatif mais recommandé, l'horloge affiche alors l'heure même sans Wi-Fi
- Des LED WS2812B : 114 (plaque DE / EN), 125 (française 11x11), 200 (française 14x14) ou une matrice 16x16 (256 LED)
- Une alimentation 5 V / ≥ 3 A
- Facultatif : capteur de température / humidité (DHT22, AHT20), capteur de pression (BMP280 / BME280), capteur de lumière, buzzer, vibreur, bouton
- Facultatif : un accès Internet pour la météo (Open-Meteo, sans compte ni clé)

---

## Configurer l'IDE Arduino

- Suivez ce tutoriel : https://randomnerdtutorials.com/how-to-install-esp8266-board-arduino-ide/
- ESP8266 (jusqu’à la 227 seulement) : carte « NodeMCU 1.0 (ESP-12E Module) » ou « LOLIN(WEMOS) D1 R2 & mini », cœur ESP8266 3.1.x
- ESP32 : cœur ESP32 3.x d'Espressif (URL du gestionnaire de cartes : https://espressif.github.io/arduino-esp32/package_esp32_index.json).
  Choisissez la carte de votre puce (« ESP32 Dev Module », « ESP32S3 Dev Module » ou « ESP32C3 Dev Module ») et réglez :
  - Partition Scheme : « Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS) » (nécessaire pour la mise à jour automatique)
  - USB CDC On Boot : « Enabled » (cartes ESP32-S3 et ESP32-C3 avec USB-C sur la puce, pour le moniteur série)
- Première installation sur un ESP32 sans l'IDE Arduino : flashez le fichier `WordClockWithWeb.ino.<PUCE>.factory.bin` de la release à l'adresse 0x0, par ex. avec https://espressif.github.io/esptool-js/ dans Chrome ou Edge.

**Broches par défaut** (numéros GPIO, modifiables dans l'interface web sous Système → Matériel, conservées lors des mises à jour) :

| Puce | Données LED | RTC SDA | RTC SCL |
|------|-------------|---------|---------|
| ESP8266 (NodeMCU, D1 mini), jusqu’à la 227 | 12 (D6) | 4 (D2) | 5 (D1) |
| ESP32 | 16 | 21 | 22 |
| ESP32 avec PSRAM (WROVER) | 18 | 21 | 22 |
| ESP32-S3 | 2 | 8 | 9 |
| ESP32-C3 | 10 | 8 | 9 |

Attention sur ESP8266 : n'utilisez pas D0 / GPIO16 pour le bouton (redémarrages en boucle).

ESP32 avec PSRAM (ESP32-WROVER) : les GPIO 16 et 17 sont reliés à la PSRAM et ne peuvent pas servir de sorties. Utilisez le fichier `WordClockWithWeb.ino.ESP32PSRAM.*` de la release (LED sur le GPIO 18, DHT22 sur le GPIO 25 par défaut). Depuis la 245, le fichier de la release est compilé sans activer la PSRAM (le firmware ne tenait plus dans la flash) : la mémoire PSRAM n'est pas utilisée. Dans l'IDE Arduino, `Tools > PSRAM > Enabled` donne les mêmes broches par défaut ; si le croquis est trop gros, laissez la PSRAM désactivée et compilez avec l'option `-DWC_PSRAM_BOARD` (voir `build.yml`). Une horloge WROVER installée avec le fichier `ESP32` doit être flashée une fois avec `WordClockWithWeb.ino.ESP32PSRAM.factory.bin`.

ESP32-S3 : les broches par défaut (LED 2, SDA 8, SCL 9, bouton 4, capteur de lumière 1, DHT22 5) ne touchent pas la PSRAM, un seul firmware `ESP32S3` convient donc aux cartes avec ou sans PSRAM. Les GPIO 26 à 37 (flash, PSRAM quad et octale) ne sont jamais proposés dans Système → Matériel et sont refusés par le firmware.

---

## Bibliothèques nécessaires

À installer depuis le gestionnaire de bibliothèques de l'IDE Arduino :

| Bibliothèque | Auteur | Utilité |
|--------------|--------|---------|
| Adafruit NeoPixel | Adafruit | Tampon de pixels ; envoi des données aux LED sur ESP8266 et ESP32-S2 / S3 / C3 / C6 |
| **NeoPixelBus** | Makuna | **ESP32 classique uniquement** (WROOM / WROVER) : envoi des LED par I2S + DMA, insensible au Wi-Fi (V110) |
| Adafruit BusIO | Adafruit | Dépendance de RTClib |
| RTClib | Adafruit | Modules RTC DS3231 / PCF8563 |
| WiFiManager | tzapu / tablatronix | Configuration du Wi-Fi sans modifier le code |
| ArduinoJson | Benoit Blanchon | Version 7 ou plus récente : échanges avec l'interface web |
| PubSubClient | Nick O'Leary | Connexion MQTT à Home Assistant |
| ESPping | dvarrel | PING des téléphones (remplace ESP8266Ping) : https://github.com/dvarrel/ESPping |
| DHT sensor library | Adafruit | Capteur DHT22 / AM2302 (installez aussi « Adafruit Unified Sensor ») |
| Adafruit HTU21DF | Adafruit | Capteur GY-21 / HTU21D |

L'AHT20 et le BMP280 / BME280 sont lus directement par le code, sans bibliothèque. LittleFS (scores des jeux et historique du tableau de bord) est fourni avec les cœurs ESP8266 et ESP32.

---

## Flasher les `.bin` sans l'IDE Arduino

Les fichiers sont joints à chaque release GitHub. `<PUCE>` = `ESP32`, `ESP32PSRAM` (WROVER), `ESP32S3`, `ESP32S3N16R8` (S3 avec 16 Mo de flash et 8 Mo de PSRAM) ou `ESP32C3`.

**Horloge déjà installée (par le Wi-Fi)**

1. Ouvrez `http://wordclock.local:2022/update` (ou `http://<IP-de-l-horloge>:2022/update`). Le mot de passe de mise à jour est demandé s'il est défini.
2. Dans « Firmware », choisissez `WordClockWithWeb.ino.<PUCE>.bin` (**pas** le `.factory.bin`).
3. Envoyez le fichier et attendez le redémarrage sans couper le courant.

**ESP32 neuf (première installation par USB)**

1. Branchez la carte et ouvrez https://espressif.github.io/esptool-js/ dans Chrome ou Edge.
2. Cliquez sur « Connect » et choisissez le port série. Si la carte n'est pas détectée, maintenez le bouton **BOOT** pendant la connexion.
3. Ajoutez `WordClockWithWeb.ino.<PUCE>.factory.bin` à l'adresse **0x0**, puis cliquez sur « Program ».
4. Redémarrez la carte, puis configurez le Wi-Fi avec le hotspot « WordClock ».

Sur une horloge déjà réglée, évitez le `.factory.bin` : il peut effacer les réglages.

## Fonctions disponibles

> Consultez le fichier `settings.h` pour les fonctions les plus récentes.

### Base

- Intégration de WiFiManager : plus besoin d'écrire ses identifiants Wi-Fi dans le code.
- L'adresse IP reçue du routeur peut défiler au démarrage.
- Au démarrage, un test des LED (toutes en vert puis éteintes) vérifie le câblage. Vous choisissez ce qui s'affiche au démarrage : adresse IP, texte SET WLAN / WiFi, test des LED, version.
- **Arc-en-ciel au démarrage** (« Au démarrage », sous « Test des LED », désactivé par défaut) : 3 s d’arc-en-ciel seul, puis SEB / KM3L0TT arrive en blanc scintillant pendant que l’arc-en-ciel s’atténue ; l’arc-en-ciel s’éteint et le scintillement reste seul. Luminosité : celle du jour, ou le maximum automatique avec le capteur de lumière. Désactivé : signature arc-en-ciel, comme avant. Le mode TEST propose « Signature classique » et « Signature arc-en-ciel », quel que soit le réglage. (245)
- **Son et vibration des jeux :** en réglage général, le curseur est grisé dès l’ouverture (message sous la tuile, ou une seule fois centré si les deux sont concernés) ; sans buzzer ou sans vibreur, sa tuile est masquée et le curseur restant prend toute la ligne. (245)
- **Capteur de lumière :** la plage apprise est enregistrée 1 minute après la fin de l’apprentissage, et de même quand elle s’élargit nettement ensuite ; l’état de l’enregistrement s’affiche dans Système, ligne « Capteur de lumière » : « Calibrage en cours », « Mémorisation du calibrage dans … », « Calibrage mémorisé il y a … » (pendant 1 h) puis « Calibrage OK » (avant : jusqu’à 30 minutes, et perdue en cas de redémarrage). (245)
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
- Arc-en-ciel par mot ou par lettre, avec en option des **couleurs étendues** (des tons vifs aux pastels). En « par mot », deux mots qui se suivent sont toujours éloignés d’au moins un tiers de la roue des couleurs (correctif de la 245 et 227.14).
- Luminosité de jour et, en option, de nuit ; capteur de lumière avec courbe et durée de fondu réglables.
- Plages horaires pour éteindre ou atténuer les LED, jour par jour, à la minute. Option : jour et nuit suivent le lever et le coucher du soleil de votre position (calculés sur l'horloge, sans internet).
- Option « Silence la nuit » : pendant les heures de nuit, seules les alarmes sonnent et vibrent.
- Effets d'un WLED reçus par le réseau (DDP), sur les mots, en plein écran ou en fond : voir « WLED » plus bas.
- Mode lampe : allume toutes les LED dans la couleur et la luminosité réglées (aussi depuis Home Assistant).
- Modes d'ambiance (feu, aurore, respiration, soleil, océan, bougie, vague arc-en-ciel, scintillement, coucher de soleil).
- **Vitesse de l’effet** (onglet LED, mode Ambiance) : curseur de −100 % (10 fois plus lent) à +100 % (3 fois plus rapide) par pas de 5 %, avec un repère au milieu pour la vitesse normale (0 %, par défaut). Il s’applique aussi aux textes colorés par l’effet, sans changer leur vitesse de défilement. Il est masqué pour « Soleil », qui suit l’heure du jour. Au ralenti, « Feu », « Bougie » et « Scintillements » passent en fondu d’un état au suivant. (245 et 227.14)
- **Liste « Effet » :** elle affiche l’effet actif dès que le mode Ambiance est choisi (avant : liste vide). (245 et 227.14)
- **Vague arc-en-ciel :** elle ne risque plus de se figer après plusieurs jours sans redémarrage. (245 et 227.14)
- **Icônes météo :** elles gardent leurs couleurs en mode Ambiance, les mots affichés continuant de suivre l’effet (avant : nuages, soleil, pluie… étaient recolorés par l’effet). (245 et 227.14)

### Heure, date et textes

- Flash orange de l'heure à chaque nouvelle heure (effets clignotement, fondu, vague, couleur aléatoire).
- Son et vibration du flash de l'heure (au choix, avec volume, puissance et test, enregistrés avec le bouton « Enregistrer ») : une sonnerie et une vibration au début du flash, une fois par heure. Muet par défaut. Rien ne joue quand le mode nuit éteint l'affichage, ni pendant le test du flash, ni à minuit les 25 décembre, 1er janvier et 31 octobre (les vœux jouent à la place).
- Date en défilement toutes les heures ou toutes les 30 minutes, en toutes lettres ou au format personnalisé (numéro de semaine, etc.).
- Textes libres (jusqu'à 5), textes périodiques, emojis (avec éditeur et import), icônes de notifications.
- Sens de rotation des LED de minute dans les coins : horaire, antihoraire ou personnalisé.

### Bouton : réinitialisation

Rien n’est effacé tant que le bouton est maintenu : tout se décide au relâchement (depuis la 243 corrective, ESP32).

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
| Scores et historique | bleu | RZ | RESET INFO |
| Configuration | violet | RZ | RESET CONFIG |
| Wi-Fi | orange | RZ | RESET CONFIG WIFI |
| Usine | rouge | RZ SEB | RESET CONFIG KM3L0TT |

- **Scores et historique :** les réglages et le Wi-Fi sont conservés.
- **Configuration :** les réglages reviennent par défaut ; le Wi-Fi, les broches LED / RTC, le type de plaque, les scores et l’historique sont conservés.

La durée d’un palier (3 s) se règle avec `BUTTON_HOLD_MS` dans `settings.h` ; les durées ci-dessus changent en proportion.

### Mode TEST, bouton et sauvegarde (à partir de la 244 et 227.13)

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
- Confirmations sur l'horloge : enregistrement, snooze, arrêt et annulation du snooze (voir « Confirmations des alarmes et rappels » ci-dessous).
- Minuteur, pomodoro et chronomètre ; son et vibration de fin au choix (enregistrés avec le bouton « Enregistrer »).
- Buzzer (actif ou passif) et vibreur indépendants, nombreux sons, mélodies et motifs, volume et puissance réglables.
- **Volume général** (à partir de la 244 et de la 227.13, Système → Matériel) : volume du buzzer passif individuel, général (identique partout) ou maximum (chaque option en est un pourcentage) ; force du vibreur individuelle ou générale. En mode général, les curseurs des options sont grisés ; leurs valeurs sont conservées.
- Sans broche déclarée dans Système → Matériel, les réglages de son ou de vibration correspondants sont grisés ou masqués sur la page web (à partir de la 244). Le choix des interrupteurs d'alarme est conservé.

### Voyants d’alarme et de rappel

| Plaque | Alarme | Rappel |
|---|---|---|
| 16x16 et 14x14 | lettre A, en bas à gauche | lettre R, en bas à droite |
| 11x11 (à partir de la 244 et de la 227.13) | point des minutes en bas à gauche | point des minutes en bas à droite |

Sur la 11x11, les voyants sont toujours en fondu :

| Situation | Point non utilisé par les minutes | Point utilisé par les minutes |
|---|---|---|
| Alarme ou rappel armé | fondu dans la couleur du voyant | fondu entre la couleur des minutes et celle du voyant, sans extinction |
| Snooze | clignotement voyant / éteint | clignotement voyant / couleur des minutes |
| Rien d’armé | éteint | minutes normales |

Si la couleur du voyant est presque celle des minutes, le point partagé varie entre l’intensité maximale et minimale du voyant.

Le menu de l’onglet des alarmes suit la plaque et utilise les mêmes réglages : affichage, voyant la nuit, intensité manuelle (max. et min.) et couleur (celle de l’horloge ou une couleur perso, commune aux deux voyants). Sur la 11x11, « Fixe » est grisé. Voyants masqués, le clignotement pendant un snooze reste. En mode nuit « Affichage éteint », avec l’option activée, seul le point de gauche reste allumé très faiblement si une alarme est armée.

### Confirmations des alarmes et rappels

| Action | Affichage (plaques françaises 16x16 et 14x14) |
|---|---|
| Enregistrement d'une alarme activée | ALARME + OK + son heure |
| Enregistrement d'un rappel activé | RAPPEL + OK + son heure |
| Alarme ou rappel désactivé ou supprimé | rien |
| Snooze d'une alarme (manuel ou automatique) | ALARME + RAPPEL + OK + heure de la prochaine sonnerie |
| Snooze d'un rappel | RAPPEL + OK + heure de la prochaine sonnerie |
| Arrêt pendant la sonnerie (appui de 1 s, bouton « Arrêter » ou `cmd=stop`) | OK |
| Annulation du snooze d'une alarme (double appui ou `cmd=stop`) | ALARME + RAPPEL + NOK |
| Annulation du snooze d'un rappel (double appui ou `cmd=stop`) | RAPPEL + NOK |

Ces confirmations s'affichent même si l'option « Confirmation à l'enregistrement » est désactivée. Quand une alarme ou un rappel est enregistré désactivé, ou supprimé, rien ne s'affiche (toutes les plaques).

**Autres plaques :** un ✓ vert ou un ✗ rouge remplace les mots. Pour un enregistrement ou un snooze : ✓, puis la cloche, puis l'heure. Pour un arrêt : ✓ seul ; pour une annulation de snooze : ✗ seul. Les autres confirmations (réglages, Wi-Fi, mise à jour locale) utilisent aussi ✓ / ✗ ; la mise à jour depuis GitHub ne change pas.

Rien ne s'affiche quand les LED sont éteintes ou pendant un jeu.

### Snooze affiché sur la page web

Tant qu'un snooze est en attente :

- **Tuile :** elle reste active (non grisée), même pour une alarme « 1 fois », avec l'heure de reprise et le temps restant. Un rappel affiche « Rappel → 14h39 ».
- **Mini tableau de bord :** la ligne du snooze remplace la prochaine alarme ou le prochain rappel.
- **Bouton « Annuler » :** il annule le snooze (`cmd=stop`) ; l'horloge affiche NOK ou ✗.

À la fin du snooze, le bandeau disparaît et les boutons Snooze / Arrêter reviennent pendant la sonnerie.

### Fêtes et dates spéciales

- Anniversaires et dates spéciales avec son et vibration, au choix une seule fois par jour à l'heure voulue. Pour chaque anniversaire : vœux (« Joyeux anniversaire ») ou rappel (« Anniversaire de ... »), année de naissance facultative et affichage de l'âge.
- Noël, Halloween et Nouvel An : vœux, feux d'artifice, décompte, animations (neige de Noël fluide, en fondu d'une LED à l'autre).

### Capteurs

- Température et humidité (DHT22, AHT20), pression (BMP280 / BME280) avec baromètre, tendance et prévision, thermomètre.
- Détection des capteurs en panne.

### Capteur extérieur sans fil et alertes

- `CapteurExt/CapteurExt.ino` : ESP8266 (D1 mini), ESP32-C3 ou ESP32-S3 avec BMP280, BME280 et / ou AHT20 (bibliothèque : `Wire` seulement). Il envoie ses mesures à l'horloge par ESP-NOW.
- Flasher d'abord avec `TEST_MODE 1` (mesure toutes les 10 s), puis `TEST_MODE 0` pour la veille. Sur D1 mini, relier **D0 à RST** pour le réveil.
- Firmware du capteur fourni prêt à flasher à l'adresse 0x0, en mode batterie : `CapteurExt.<PUCE>.V<x.y.z>.bin` (sans mesure de batterie) ou `CapteurExt.<PUCE>.V<x.y.z>.BAT.bin` (avec), `<PUCE>` = ESP8266, ESP32C3 ou ESP32S3. Le D1 mini demande toujours le fil D0 → RST.
- Version du firmware du capteur (1.0.2) affichée sur la page (dont l'onglet Système) et dans le moniteur série. Depuis la 1.0.2, le capteur envoie aussi le type de sa carte (ESP8266, ESP32-C3, ESP32-S3) et, sur ESP32, la révision de la puce. Mettre à jour l'horloge avant le capteur.
- Batterie (facultatif, `BAT_PIN -1` par défaut) :
  - D1 mini : BAT+ → 100 kΩ → A0.
  - C3 / S3 : deux résistances égales en pont entre BAT+ et GND (200 kΩ, ou 1 MΩ avec 100 nF sur la broche).
  - Piles ou accus AA / AAA : convertisseur boost 3,3 V, mesure côté piles. Ne jamais les brancher sur le connecteur d'un chargeur Li-ion.
- Alertes (batterie faible, capteur extérieur muet, capteur en panne, capteur de lumière incohérent, pile RTC, NTP) : une tuile sur le mini tableau de bord les affiche toutes ; le texte défilant « Texte d'alerte » (onglet Textes défilants) a son interrupteur, son intervalle, sa vitesse, ses heures, le choix des alertes et les mots de la plaque (INFO, MESSAGE, ALARME, clignotant au choix), avec aperçu et test. Son et vibration au choix, avec volume (buzzer passif), puissance et test ; muets par défaut. Un seul cycle au début de la série d'alertes. Sans alerte active, « Afficher maintenant » ne fait rien défiler.
- Alerte « Mise à jour disponible » (ESP32) : quand une version plus récente est détectée, l'horloge fait défiler « MAJ dispo » environ 1 minute après le démarrage, puis à l'intervalle des alertes, pendant leurs heures. Elle est cochée par défaut et demande l'interrupteur « Afficher les alertes » ;
- Niveau de la batterie sur les tableaux de bord et le mini tableau de bord : tension, pourcentage estimé, jauge et repère du seuil d'alerte. La même jauge figure dans la section « Capteur extérieur » des onglets Météo et Système.
- Signal du capteur : indicateur « EXT » sur le mini tableau de bord ; signal et adresse MAC dans l'onglet Réseau.
- Badges du mini tableau de bord : quand le badge WLED et le badge EXT sont affichés, il n'y a place que pour 4 badges (Wi-Fi, EXT, NTP, WLED). Si le NTP tombe et que le RTC est utilisable, le badge RTC prend la place du NTP.
- Mesure de batterie improbable (sous 1,5 V en Li-ion / LiPo, sous 0,5 V en NiMH / alcalines, ou au-dessus de 5 V) : alerte « Vérifier capteur ext. : mesure batterie ».
- Corrections (Système → Correction des capteurs) : température des capteurs de l'horloge ; température, type de batterie et tension du capteur extérieur.
- Un capteur retiré volontairement s'efface avec le bouton « Retirer », dans la liste des capteurs (onglet Système).

**Météo et mémoire (240 et 227.9)** : la météo est demandée en HTTPS. Quand la mémoire manque, elle est demandée en HTTP simple ; la latitude et la longitude circulent alors en clair.

<img src="./Images/captures/capteurext3.png" alt="Onglet Météo : source des données, capteurs de l'horloge et capteur extérieur" width="100%"><br>**Onglet Météo** : source des données, capteurs de l'horloge, capteur extérieur (état, dernier envoi et mesures)<br><br>
<img src="./Images/captures/capteurext2.png" alt="Badges Wi-Fi, EXT, NTP et WLED avec les versions des firmwares"><br>**Mini tableau de bord** : badges et versions des firmwares de l'horloge et du capteur<br><br>

### Météo par Internet

- Température extérieure, ressentie, hygrométrie, vent, ciel et min / max du jour, récupérés sur [Open-Meteo](https://open-meteo.com) (gratuit, sans clé, données CC BY 4.0) toutes les 10 à 180 minutes. La position se règle dans l'onglet Météo (elle sert aussi au mode nuit et au lever / coucher du soleil).
- Température extérieure, hygrométrie extérieure, vent et conditions ont chacun leur texte défilant (styles, vitesse, unité, mots de la plaque), avec des icônes météo animées.
- Bulletin météo : il enchaîne les textes cochés (conditions, température, hygrométrie, vent, lever / coucher du soleil en option) sans répéter un texte déjà affiché dans le même créneau.
- Historique de 48 h des valeurs extérieures dans le tableau de bord ; aperçu et test avec valeurs manuelles dans les textes défilants.

### Plaques 16x16 et 14x14 : matrice V8

La plaque **14x14** a les mêmes lettres et les mêmes fonctions que la 16x16 (`WordClock_14x14-V8.xlsx`) : seuls les numéros des LED changent.

La plaque 16x16 utilise la **matrice V8** (`WordClock_16x16-V8.xlsx`) : mots METEO, KM/H, MIN, MAX et EXT allumés avec les valeurs météo. **La V8 a évolué pendant la version 225** (KM/H en colonne C15, SEPT, HPA, CINQ et TIMER décalés, T de remplissage en L10 C15, SEB retiré de la 16x16) : comparez votre façade avec le fichier à jour. Détails dans [RELEASE.md](./RELEASE.md).

### Fichiers des matrices

Le détail de chaque matrice (lettres, numéros des LED, câblage, impression) est dans **[Matrices.md](./Matrices.md)**.

| Plaque | Classeur Excel | Plan SVG | Gabarit A4 à l'échelle 1:1 |
|--------|----------------|----------|----------------------------|
| 11x11 | `WordClock_11x11.xlsx` | 540×540 mm | `Gabarit_Horloge_11x11_A4_taille_reelle.pdf` (avec ou sans entraxe) |
| 14x14 | `WordClock_14x14-V8.xlsx` | 540×540 mm | `Gabarit_Horloge_14x14_A4_taille_reelle.pdf` (avec ou sans entraxe) |
| 16x16 | `WordClock_16x16-V8.xlsx` | 115×115 mm | - |

Les classeurs contiennent un simulateur, le plan de la matrice, le câblage des LED et une planche à imprimer. Les classeurs et les SVG utilisent la police **Space Age**.

### Jeux

- Snake, Pendu (y compris partagé entre plusieurs téléphones), Tetris, Simon, solitaire, Mastermind, dés, dessin, avec sons, vibreur et meilleurs scores conservés. Le volume et la puissance de vibration des jeux sont mémorisés dans le navigateur, sans bouton « Enregistrer ».

### Intégrations

- **Home Assistant via MQTT** : l'horloge se déclare par découverte MQTT et apparaît comme un appareil (lumière, mode lampe, mode couleur, mode nuit, luminosité de jour et de nuit, signal Wi-Fi, redémarrage et, sur ESP32 uniquement, mise à jour du firmware). Voir « Ajouter la WordClock à Home Assistant » plus bas.
- [API HTTP](#api-http--commander-lhorloge) (bouton, affichage, rappels, alarmes, minuteur, notifications), notifications du téléphone avec MacroDroid, serveur REST (port 55555) et Homebridge. Voir « API HTTP : commander l'horloge » plus bas.
- Surveillance de présence : jusqu'à 3 adresses IP (par ex. vos téléphones) testées par PING 2 fois par minute. Après un nombre réglé d'échecs, les LED s'éteignent pour économiser l'énergie en votre absence.

### Diagnostic et mise à jour

- LED d'état (facultatif, Système → Matériel : interrupteur, GPIO, type RGB WS2812 ou LED simple, inversée ou non ; par défaut la LED intégrée de l'ESP32-S3) : cause du redémarrage, étapes du démarrage, réseau / heure, mise à jour, alarme, rappel, snooze, fin du minuteur et bouton maintenu.
- Diagnostic : cause du dernier redémarrage (mise sous tension, plantage, watchdog, baisse de tension...), nombre de démarrages, et si l'heure du RTC était utilisable au démarrage (révèle une pile vide).
- Mise à jour automatique sans ordinateur : l'interface web consulte les releases GitHub de ce dépôt et installe une version plus récente en un clic. La progression s'affiche sur l'horloge. La mise à jour locale par fichier `.bin` reste possible. Sur ESP32 (depuis la 240), la version est cherchée au démarrage et, si la mémoire manque, l'horloge redémarre avant d'installer.
- Les réglages sont conservés lors des mises à jour (chaque nouveau réglage est stocké dans un nouvel enregistrement EEPROM placé derrière les autres).

---

### LED d'état : codes couleur

Réglage dans Système → Matériel.

**Au démarrage :** d'abord la cause du redémarrage, puis les étapes.

| LED RGB | Signification |
|---|---|
| 1 éclat blanc | Mise sous tension |
| 2 éclats blancs | Redémarrage |
| 5 éclats rouges | Plantage |
| 5 éclats orange | Watchdog |
| 5 éclats violets | Tension trop faible |
| Blanc | Démarrage |
| Cyan | Animations |
| Bleu | Wi-Fi |
| 3 éclats verts | Prêt |

**En marche**

| LED RGB | Signification |
|---|---|
| Éclat vert chaque seconde | Tout va bien |
| Orange | Heure NTP ancienne |
| Orange clignotant | Pas d'heure |
| Rouge clignotant | Pas de Wi-Fi |
| Bleu clignotant | Point d'accès (hotspot) ouvert |
| Violet | Mise à jour |
| Rouge rapide | Alarme |
| Rose rapide | Rappel |
| Éclat jaune | Répétition (snooze) |
| Blanc rapide | Fin de minuterie |
| Rose | Redémarrage |

**Bouton maintenu :** blanc, orange rapide de 3 à 6 s (remise à zéro du Wi-Fi), blanc, rouge rapide de 12 à 15 s (réglages d'usine), puis blanc.

**LED simple (une seule couleur)**

| Signal | Signification |
|---|---|
| 1 éclat chaque seconde | Tout va bien |
| 2 éclats | NTP ancien ou répétition |
| 3 éclats | Pas d'heure |
| 4 éclats | Pas de Wi-Fi |
| 5 éclats | Point d'accès |
| Fixe | Démarrage, mise à jour ou redémarrage |
| Clignotement rapide | Alarme ou remise à zéro au bouton |

### WLED (effets par le réseau)

Un [WLED](https://kno.wled.ge), sur une autre carte, calcule l'effet et l'envoie à l'horloge en **DDP** (UDP, port 4048). L'horloge mélange ces couleurs à son propre affichage.

**Côté WLED** (version 0.13 ou plus récente) : Config → LED Preferences, sortie de type « DDP RGB (Network) », avec l'adresse IP de l'horloge et son nombre de LED. Quand l'effet est activé, l'onglet Réseau affiche le port, l'adresse, le nombre de LED, la taille de la matrice (en 2D) et l'état de la réception.

**Côté horloge** (onglet LEDs, section WLED, réglages enregistrés immédiatement) :

| Réglage | Choix |
|---------|-------|
| Effet WLED | Désactivé (par défaut), couleurs sur les mots, plein écran, ou fond (les mots gardent la couleur de l'horloge) |
| Disposition | Matrice (2D) : l'image est lue ligne par ligne depuis le haut à gauche. Ordre des LED (1D) : elle suit le câblage de la bande. En 2D, déclarez dans WLED une matrice simple (sans serpentin), largeur x hauteur : 14x14 (plaques 14x14 et 16x16, départ en haut à gauche, horizontal ; une matrice 16x16 est aussi acceptée, son tour est alors coupé), 11x11 (plaque française) ou 11x10 (DE / EN) |
| Luminosité des couleurs WLED | **Horloge** (par défaut) : capteur et jour / nuit atténuent aussi les couleurs de WLED. **WLED seul** : elles sont affichées telles que reçues |
| Luminosité minimale des lettres | Mode « couleurs sur les mots » : garde les lettres lisibles quand l'effet est sombre |
| Luminosité du fond | Mode « fond » avec « Horloge » : abaisse le fond par rapport aux lettres. Masqué avec « WLED seul » : le fond est affiché tel que WLED l'envoie |

- WLED pilote uniquement les lettres, en 2D comme en 1D : les 196 lettres de la plaque 14x14, le 14x14 central de la plaque 16x16 (bordure éteinte), 121 LED (11x11) ou 110 LED (DE / EN). Les 4 LED des minutes restent éteintes en « plein écran » et gardent la couleur de l'horloge en « fond ». En « couleurs sur les mots », elles gardent la couleur de l'horloge sur les plaques 14x14 et 16x16 (les coins ne reçoivent jamais WLED) et prennent celle de l'effet sur les autres plaques.
- Plaque 14x14 : en « Ordre des LED (1D) », déclarez dans WLED une bande de 196 LED. L'effet suit le serpentin des lettres : ligne 1 de gauche à droite, ligne 2 de droite à gauche, etc.
- Sans paquet pendant 2,5 s, l'horloge revient à son affichage normal.
- Avec « Horloge », les deux luminosités se cumulent : mettez WLED à 100 % pour que seule l'horloge règle.
- Avec « WLED seul », un affichage éteint reste éteint, et en mode « fond » les mots gardent la luminosité de l'horloge. La luminosité minimale des lettres s'applique toujours (0 % pour laisser WLED décider seul).
- La limite de courant de l'horloge s'applique dans tous les cas : vérifiez-la avant de monter WLED à fond.
- Effet désactivé : le port 4048 est fermé.

---

## Interface web

<!-- CAPTURE : interface complète sur ordinateur -->
<img src="./Images/captures/webui-bureau.png" alt="Interface web sur ordinateur">

<!-- Thème sombre -->
<img src="./Images/captures/webui-sombre.png" alt="Interface web, thème sombre">

<!-- CAPTURE : interface sur téléphone -->
<img src="./Images/captures/webui-telephone.png" alt="Interface web sur téléphone" width="320">

### Quelques écrans

<img src="./Images/captures/tableau-de-bord.png" alt="Tableau de bord" width="100%"><br>**Tableau de bord** : jauges, graphiques, historique 48 h<br><br>
<img src="./Images/captures/minidash.png" alt="Mini tableau de bord"><br>**Mini tableau de bord** : jauges, capteurs<br><br>
<img src="./Images/captures/onglet-alarmes.png" alt="Alarmes et rappels" width="100%"><br>**Alarmes et rappels** : une alarme et un rappel (jusqu'à 8 entrées), anniversaires en dessous<br><br>
<img src="./Images/captures/onglet-extras.png" alt="Onglet Extras" width="100%"><br>**Extras** : minuteur, pomodoro, chronomètre<br><br>
<img src="./Images/captures/onglet-jeux.png" alt="Jeux" width="100%"><br>**Jeux** : Snake (ici), Tetris, Simon, Pendu, solitaire, dés...<br><br>
<img src="./Images/captures/onglet-emojis.png" alt="Onglet Emojis" width="100%"><br>**Emojis** : emojis, éditeur et import<br><br>
<img src="./Images/captures/onglet-textes.png" alt="Textes" width="100%"><br>**Textes défilants** : aperçu, vitesse, date, température, hygrométrie, baromètre...<br><br>
<img src="./Images/captures/onglet-led.png" alt="Onglet LED" width="100%"><br>**LED** : mode de couleur, couleur, luminosité<br><br>
<img src="./Images/captures/capteur-luminosité-courbe.png" alt="Capteur de luminosité" width="100%"><br>**LED** : capteur de luminosité, graphique et courbe<br><br>
<img src="./Images/captures/onglet-nuit.png" alt="Mode nuit" width="100%"><br>**Mode nuit** : comportement la nuit et heures de jour, jour par jour<br><br>
<img src="./Images/captures/onglet-affichage.png" alt="Onglet Affichage" width="100%"><br>**Affichage** : type d'horloge, effets, flash de l'heure<br><br>
<img src="./Images/captures/onglet-heure.png" alt="Onglet Heure" width="100%"><br>**Heure** : heure NTP et heure du module RTC<br><br>
<img src="./Images/captures/onglet-meteo.png" alt="Onglet Météo" width="100%"><br>**Météo** : position, actualisation, capteurs<br><br>
<img src="./Images/captures/onglet-reseau.png" alt="Onglet Réseau" width="100%"><br>**Réseau** : Wi-Fi, API, WLED<br><br>
<img src="./Images/captures/onglet-systeme.png" alt="Onglet Système" width="100%"><br>**Système** : informations, sécurité, correction des capteurs<br><br>
<img src="./Images/captures/onglet-materiel.png" alt="Matériel" width="100%"><br>**Système → Matériel** : broches de la bande LED, RTC, DHT22, buzzer, vibreur, bouton<br><br>
<img src="./Images/captures/mise-a-jour.png" alt="Mise à jour" width="100%"><br>**Système → Mise à jour** : locale ou automatique<br><br>

---

## API HTTP : commander l'horloge

L'horloge répond à des requêtes HTTP sur le port 80 : depuis un navigateur, [MacroDroid](https://www.macrodroid.com/), l'app Raccourcis (iPhone, Apple Watch), Home Assistant ou un script.

Dans les exemples, remplacez `192.168.178.50` par l'adresse de votre horloge (ou `wordclock.local`) et `VOTRE_CLE` par votre clé.

### Clé API

- **Réseau → API** : la clé, le bouton « Nouvelle clé » et les adresses prêtes à copier, classées par usage.
- La même clé figure dans **Extras → Notifications (MacroDroid)**.
- Après « Nouvelle clé », toutes vos adresses sont à mettre à jour.

| Commandes | ESP32 (238) | ESP8266 (227.9) |
|---|---|---|
| `btn`, `led`, `rappel` | clé obligatoire | clé obligatoire |
| `timer`, `alarm`, `notify` | clé obligatoire | clé facultative sur le réseau local |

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

### Affichages, lampe et mode nuit (avec la clé, ESP32)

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

`/api/wled` lit (GET) ou modifie (POST, corps JSON) les réglages WLED : `mode` (0 désactivé, 1 mots, 2 plein écran, 3 fond), `order` (0 matrice, 1 ordre des LED), `min` et `bg` (0 à 100 %), `bri` (0 horloge, 1 WLED seul).

**WLED par une adresse :** `/api/wled?key=VOTRE_CLE&mode=0` à `3` (désactivé, mots, plein écran, fond).

**WLED plus fluide :** pendant la réception WLED, les capteurs I2C (AHT20, BMP280 / BME280, GY-21) sont mesurés sans mettre l'animation en attente, à un rythme au moins aussi élevé.

La page web utilise aussi `/api/state`, `/api/hist`, `/api/lum`, `/api/config`, `/api/extras`, `/api/shownow`, `/api/lamp`, `/api/time`, `/api/emoji`, `/api/play` et d'autres. Elles servent à l'interface et peuvent changer d'une version à l'autre : ne vous appuyez pas dessus dans vos automatisations.

---

## Instructions de câblage

Le câblage dépend de la plaque. Choisissez le schéma qui correspond à la vôtre.

### Plaque française 11 x 11

121 LED en serpentin, départ en haut à gauche, puis les 4 LED des minutes (125 LED) : 121 (bas droite), 122 (bas gauche), 123 (haut gauche) et 124 (haut droite), à partir de la V6.4.1.241. Schéma vu de face : si vous soudez par l'arrière, la gauche et la droite sont inversées.

<img src="./Images/cablage/cablage_FR_11x11.png">

### Plaque française 14 x 14

196 LED en serpentin, départ en haut à gauche, puis les 4 LED des minutes : 196 (haut gauche), 197 (haut droite), 198 (bas droite) et 199 (bas gauche), soit 200 LED. Schéma vu de face : si vous soudez par l'arrière, la gauche et la droite sont inversées.

<img src="./Images/cablage/cablage_FR_14x14.png">

Dans l'interface web, en français : **Affichage → Type d'horloge → Grande 14 × 14**.

### Plaque française 16 x 16

256 LED, toutes les lignes de gauche à droite (pas de serpentin). Les points des minutes sont les 4 coins de la matrice. Schéma vu de face.

<img src="./Images/cablage/cablage_FR_16x16.png">

### Plaques DE / EN (10 x 11)

<img src="./Images/cablage/wiring1.PNG">

<img src="./Images/cablage/wiring2.PNG">

110 LED en serpentin, départ en haut à droite, puis les 4 LED des minutes (114 LED). Schéma vu de face, minutes dans l’ordre par défaut du firmware.

<img src="./Images/cablage/cablage_DE_EN_10x11.png">

Si les minutes sont câblées comme sur les images ci-dessus (haut droite, bas droite, bas gauche, haut gauche), réglez l’ordre des LED des minutes sur `4,1,2,3`.

### Sens des LED

**Remarque :** respectez le sens du ruban de LED comme sur les images. Les LED portent de petites flèches qui indiquent leur sens :

<img src="./Images/cablage/wiring3.PNG">

Un plan de câblage avec les noms de broches de votre carte (par ex. D6 sur le D1 mini) est aussi affiché dans l'interface web, sous Système → Matériel.

---

## Historique des versions

Pour ce fork (V6.4.1.17 à V6.4.1.245), voir le journal détaillé : **[RELEASE.md](./RELEASE.md)**.

Les points marquants du fork :

| Versions | Contenu |
|----------|---------|
| 17 à 29 | Fusion avec N1cls 6.4.1, plaques françaises 11x11 et 16x16 |
| 30 à 49 | Alarmes, rappels, chronomètre, thermomètre |
| 50 à 79 | Vibreur, mise à jour, textes, mode nuit |
| 80 à 117 | Sons, fêtes, capteurs, baromètre, ESP32-C6 |
| 118 à 173 | Tableau de bord web, tendances, défilement |
| 174 à 220 | Fêtes, jeux, voyants, minuteur et mode nuit |
| 221 | Firmware ESP32 avec PSRAM (ESP32-WROVER) |
| 222 à 224 | Bouton pendant un snooze, historique enregistré avant chaque redémarrage, affichage sur téléphone en paysage |
| 225 | Météo par Internet (Open-Meteo), bulletin météo, matrice V8 de la plaque 16x16 (évolutive dans cette version), espagnol retiré |
| 226 | Son et vibration du flash de l'heure (pas quand l'affichage est éteint la nuit), décalages du lever / coucher du soleil jusqu'à ±6 h, correctif de la météo la nuit |
| 227 | Silence la nuit (seules les alarmes sonnent), son des anniversaires une fois par jour, Happy Birthday court, jeu Mastermind, réinitialisation d'usine par le bouton |
| 228 | Anniversaires : vœux ou rappel, âge ; symboles de tendance moins lumineux ; textes défilants moins saccadés quand la page web est consultée |
| 229 | Capteur extérieur sans fil (ESP-NOW) avec batterie, alertes (tuile et texte défilant), prévisions min / max d'hygrométrie et de pression |
| 230 | Version du capteur dans l'onglet Système, corrections du mini tableau de bord, du libellé de batterie et de la compilation du capteur |
| 231 | Jauge de batterie dans les onglets Météo et Système, explication des alertes, signal du capteur extérieur, capteur 1.0.2 (type de carte et révision) |
| 232 | Couleurs étendues de l'arc-en-ciel, A / R dans le cercle de couleurs, page web plus légère |
| 233 | Capteurs de l'horloge et leurs mesures dans l'onglet Météo, textes d'aide de l'onglet Système, messages de la fenêtre du code PIN |
| 234 | Double appui pendant un snooze, A / R et couleurs festives pendant les effets, neige de Noël fluide |
| 235 | Liste des serveurs NTP et synchronisation manuelle |
| 236 | WLED (DDP), rappels répétés, LED d'état |
| 237 | API de commande, rien ne s'affiche quand l'horloge est éteinte |
| 238 | Confirmations des alarmes et rappels, snooze sur la page web |
| 239 | Grande plaque française 14x14 (200 LED) |
| 240 | Météo ESP32 en HTTP quand la mémoire manque pour le HTTPS ; mises à jour en ligne : recherche au démarrage, installation après redémarrage si besoin ; état WLED sur sa propre ligne (onglets LED et Réseau) ; 4 badges au plus ; virgule décimale |
| 241 | Plaque française 11 x 11 : nouveau câblage des LED des minutes |
| 242 | Correction : réveils et rappels qui disparaissaient après l’enregistrement |
| 243 | Capteur de lumière « Aucun » par défaut |
| 244 | Son et vibration non activables sans buzzer ou vibreur ; minuteur et flash de l'heure enregistrés avec « Enregistrer » ; volume général du buzzer (ou volume maximum) et force générale du vibreur |
| 245 | ESP32 avec PSRAM : firmware compilé sans PSRAM activée (place en flash) ; option « Arc-en-ciel au démarrage » ; test de la signature corrigé ; sons et vibrations des jeux corrigés ; plage du capteur de lumière enregistrée après 1 minute ; vitesse réglable des effets d’ambiance, liste « Effet », vague arc-en-ciel et icônes météo corrigées |
| 235 | Liste des serveurs NTP et bouton « Synchroniser maintenant » |
| 236 | Effets WLED par DDP, rappels répétés, LED d'état, nouvelles fiches d'anniversaires, adresse `wordclock.local` |
| 237 | API de commande (bouton, affichage, rappels) et tuile « API », clé obligatoire ; correctifs WLED (clignotement, saccades) |
| 238 | Confirmations des alarmes et rappels sur l'horloge (enregistrement, snooze, arrêt, annulation) ; animations WLED plus fluides avec des capteurs I2C ; snooze en attente affiché sur la page web |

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

- La source de l'interface web est `web/index.html` (HTML, CSS et JavaScript simples). Le firmware sert une copie sans les commentaires, compressée (gzip), depuis `WordClockWithWeb/webpage.h`, un fichier généré qu'il ne faut pas modifier. Une GitHub Action le régénère depuis `web/index.html` à chaque push et le commit : modifier `web/index.html` suffit.
  Pour essayer une page modifiée sur votre horloge avant de pousser, lancez `python3 tools/build_webpage.py` puis téléversez le sketch. L'en-tête de `webpage.h` indique la date et l'heure de sa génération.
  Ouverte directement depuis le disque, la page fonctionne en mode démo avec des valeurs d'exemple.
- Releases : créez une release GitHub dont le tag est égal à `WC_VERSION_STR` (par ex. `V6.4.1.245`).
  La GitHub Action compile le firmware pour ESP32, ESP32 avec PSRAM (`ESP32PSRAM`), ESP32-S3 et ESP32-C3 et joint `WordClockWithWeb.ino.<PUCE>.bin` (fichier de mise à jour, utilisé par la mise à jour automatique) et, pour les puces ESP32, `WordClockWithWeb.ino.<PUCE>.factory.bin` (image complète pour la première installation).
  Elle compile aussi le capteur et joint `CapteurExt.<PUCE>.V<x.y.z>.bin` et `CapteurExt.<PUCE>.V<x.y.z>.BAT.bin` (ESP8266, ESP32C3, ESP32S3).
- Numérotation : 4 parties. Le dernier numéro suit le marqueur interne du code (V6.4.1.62 = `[V62]`).

---

## Fonctions prévues

Aucune nouvelle fonction n'est prévue pour l'instant. Le projet d'origine travaille sur une [version ESP32 avec matrice LED 16x16 et davantage de domotique](https://www.printables.com/de/model/331012-wordclock-16x16-led-matrix) ainsi que sur une [version ESP32 avec matrice 16x16 sans fonctions connectées (2023)](https://www.printables.com/de/model/350568-wordclock-16x16-led-matrix-2023), pour réduire les soudures à 3 fils et gagner en performances. La carte ESP8266 atteint déjà ses limites dans certains cas.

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
- Mise à jour du firmware (ESP32 uniquement) : l'horloge interroge GitHub 30 s après la connexion puis toutes les 6 heures ; Home Assistant affiche une nouvelle version sous Paramètres → Mises à jour. Elle peut être installée de là si le mode de mise à jour de l'horloge est « Automatique » (Système → Mise à jour), sinon seules les versions sont affichées. L'ESP8266 manque de mémoire pour la requête GitHub en plus du MQTT : il n'a pas d'entité de mise à jour (la mise à jour par l'interface web fonctionne toujours).
- Pour retirer l'horloge de Home Assistant : désactivez la connexion dans l'interface web, puis supprimez l'appareil dans Home Assistant.

---

### Ajouter la WordClock à Homebridge (HomeKit et Siri)

**Remarque :** les URL REST ci-dessous fonctionnent de façon similaire dans Home Assistant ou d'autres solutions.

**Prérequis :** votre maison connectée utilise déjà [Homebridge](https://homebridge.io) et le plugin [Homebridge UI](https://github.com/oznu/homebridge-config-ui-x) pour la configuration par interface web.

**Installation :**

- Dans Homebridge, ajoutez le plugin « Homebridge Http Switch » (https://github.com/Supereg/homebridge-http-switch).

- Une fois installé, le plugin s'affiche :

<img src="./Images/homebridge/IMG_1647.PNG">

- Ouvrez ses « Paramètres » et ajoutez la WordClock comme nouvel « Accessoire » :

<img src="./Images/homebridge/IMG_1648.PNG">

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

<img src="./Images/homebridge/IMG_1649.PNG">

---

## Licence et crédits

- Licence : GPL v3.0 (indiquée en pied de l'interface web)
- Projet d'origine : [AWSW-de](https://github.com/AWSW-de) et [N1cls](https://github.com/N1cls)
- Fork 6.1.0.x à 6.2.0.8 : jffbbb2011
- Fork actuel (plaques françaises, 16x16, alarmes, jeux, capteurs, tableau de bord) : [KM3L0TT](https://github.com/KM3L0TT/Wordclock)

*Remarque de sécurité : le téléchargement de la mise à jour GitHub ne vérifie pas le certificat (`setInsecure`).*