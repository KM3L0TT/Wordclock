# WordClock - FR - KM3L0TT

This is the <b>WordClock</b> software to the thingiverse project: <a href="https://www.thingiverse.com/thing:4693081">Wordclock Wortuhr</a>. Also available for download on <a href="https://www.printables.com/de/model/311949-wordclock-2022">Prusa Printables</a>.

Feel free to add functions, ideas and everything else, which helps this project to grow! 


<hr>


<h3><b>Current version: V6.4.1.18     </b></h3>


<hr>


<img src="./Images/WordClockDE.jpeg">

Time here is 07:43 or 19:43 o'clock



<img src="./Images/AFB8EA75-64D4-4DD7-9111-3CC96E4FC5EF.jpeg">

English variant available too. Time here is 01:18 or 13:18 o'clock.


<hr>


<h3><b>Video:</b></h3>

[![DE](https://img.youtube.com/vi/_Dh8sHsFg8s/0.jpg)](https://www.youtube.com/embed/_Dh8sHsFg8s)

Music credit: Used some free music from Apple iMovie


<hr>


<h3><b>Required Hardware:</b></h3>

- ESP8266 board (NodeMCU V3 or D1 mini) or an ESP32 board (ESP32, ESP32-S3, ESP32-C3, f.e. Waveshare ESP32-S3-Zero)
- RTC (DS3231) board (optional, recommended: the clock then shows the time without WiFi too)
- 114 LEDs of an WS2812B led stripe 
- Powersupply 5V / >=3A


<hr>


<h3><b>How to setup the Arduino IDE to support the ESP8266 and select the NodeMCU board:</b></h3>

- Please use this manual: https://randomnerdtutorials.com/how-to-install-esp8266-board-arduino-ide/
- ESP8266: board "NodeMCU 1.0 (ESP-12E Module)" or "LOLIN(WEMOS) D1 R2 & mini", ESP8266 core 3.1.x
- ESP32: ESP32 core 3.x by Espressif (board manager URL https://espressif.github.io/arduino-esp32/package_esp32_index.json).
  Select the board of your chip ("ESP32 Dev Module", "ESP32S3 Dev Module" or "ESP32C3 Dev Module") and set
  - Partition Scheme: "Minimal SPIFFS (1.9MB APP with OTA/190KB SPIFFS)" - the automatic update needs it
  - USB CDC On Boot: "Enabled" (ESP32-S3 and ESP32-C3 boards with USB-C on the chip, for the serial monitor)
- First installation on an ESP32 without the Arduino IDE: flash the file <code>WordClockWithWeb.ino.&lt;CHIP&gt;.factory.bin</code>
  from the release at address 0x0, f.e. with https://espressif.github.io/esptool-js/ in Chrome or Edge.

<b>Default pins</b> (GPIO numbers, can be changed in the web interface under System &rarr; Hardware and are kept during updates):

| Chip | LED data | RTC SDA | RTC SCL |
|------|----------|---------|---------|
| ESP8266 (NodeMCU, D1 mini) | 12 (D6) | 4 (D2) | 5 (D1) |
| ESP32 | 16 | 21 | 22 |
| ESP32-S3 | 2 | 8 | 9 |
| ESP32-C3 | 10 | 8 | 9 |


<hr>


<h3><b>Required libraries:</b></h3>

Install these libraries in the Arduino IDE library manager (the ESP8266Ping library from GitHub as ZIP):

- Adafruit NeoPixel (by Adafruit)
- RTClib (by Adafruit) together with Adafruit BusIO
- WiFiManager (by tzapu / tablatronix)
- ArduinoJson (by Benoit Blanchon), version 7 or newer
- PubSubClient (by Nick O'Leary), for the Home Assistant connection via MQTT (since V6.4.0)
- ESPping (by dvarrel): https://github.com/dvarrel/ESPping (replaces ESP8266Ping since V6.1.0, works on ESP8266 and ESP32)


<hr>


<h3><b>Available functions:</b></h3>

- Note: Check the settings.h file for the latest functions
- WiFi Manager integration to avoid setting your WiFi credentials manually in the code
- The from your WiFi router received IP-address can be shown as a scrolling text to inform you about the current value
- During startup in default a LED test function is shown to check your wiring. All LEDs should light up in green color and turn off again
- Without WiFi the clock shows the time of the DS3231 RTC, also right after power-up. After each NTP sync the RTC is set again (stored as UTC, so daylight saving time also works offline). Without RTC and without WiFi the text “SET WLAN“ (DE) or “WIFI“ (EN) is shown
- The configuration is done in the integrated web interface, f.e. http://WordClock0.local or http://192.168.178.50 (depending on your settings). It shows a live preview of the clock face, works on phones and supports light and dark mode
- The LED color can be configured to a static value
- The LED intensity can be set for a day time and optional for a night mode usage
- To every new hour the hour text can flash orange to notify about the new reached hour
- Optionally the date can scroll across the clock hourly at :30 or every 30 minutes
- A time span can be selected to turn off the LEDs fully or reduce their intensity for night time usage for each day seperately
- Optional: the day times follow sunrise and sunset of your location (calculated on the clock, also without internet)
- Updates of the software can be done with the web portal as well to avoid connecting the device to Arduino IDE again. The needed .bin file is included
- During startup you can choose if the following functions should be displayed: IP-address as scrolling text, the SET WLAN/WiFi text and/or the LED test function
- The LED color can be shown as randomised 'rainbow' color changed every new minute or every word can be shown in its own random color, also changed every new minute
- You can choose if the minute LEDs in the corners should be rotated in clockwise or anti clockwise direction
- The in the internal WifiManager stored WiFi settings can be set to default on request to switch to a new WiFi router afterwards
- If the clock cannot connect to the saved WiFi at startup, it opens the setup hotspot "WordClock" for 240 seconds while it keeps showing the time. Afterwards it keeps trying the saved WiFi in the background. To enter new WiFi data, restart the clock and connect to the hotspot
- You can configure the hostname of the device that will be tried to tranfer to your routers DNS configuration to reach the web portal via DNS name too
- A restart request can be forced with the web portal as well
- Lamp mode: a switch below the clock face lights all LEDs in the set color and brightness (night brightness during the night times), also switchable from Home Assistant
- Diagnostics in the web interface: reason of the last restart (power on, crash, watchdog, power dip ...), starts since power on, and whether the RTC time was usable at startup (shows an empty RTC battery)
- The timezone and NTP-Server configuration can be configured as well to fit to your demands
- Optional you can set up to 3 IP-addresses (of f.e. your smart phones) connected on your network to be monitored via PING requests 2x per minute. After a set amount of failed PING attempts the WordClock LEDs will turn off to reduce power consumption when you are not at home
- Automatic update without the need of a computer: the web interface checks the GitHub releases of this repository and installs a newer version with one click. The download and update progress is shown on the clock display.
- Home Assistant via MQTT: the clock announces itself with MQTT discovery and appears as a device with light (on/off, brightness, color), lamp mode, color mode, night mode, day and night brightness, Wi-Fi signal, a restart button and (ESP32 only) the firmware update. Changes on the web interface show up in Home Assistant right away. See "Add WordClock to Home Assistant" below
- German and English layout variant of the WordClock. The DE/EN switch at the top right of the web interface sets the clock layout and the language of the web interface. REST command texts are always in English.



<hr>


<h3>Web configuration interface:</h3>

<img src="./Images/webui-desktop.png">

<img src="./Images/webui-phone.png" width="320">


<hr>


<h3>Wiring instructions:</h3>

<img src="./Images/wiring1.PNG">

<img src="./Images/wiring2.PNG">

<b>Note:</b> Take care of the LED strip direction as shown in the pictures. The LEDs have little arrows that will tell you their direction:

<img src="./Images/wiring3.PNG">


<hr>


<h3><b>Version history:</b></h3>

- 1.0 to 3.4: 	Initial releases shared on thingiverse
- 3.5 to 3.9.3:	Minor function changes and code cleanup
- 4.0: 		Added an option to periodically ping a IP-address of f.e. your smart phone. 
		If the IP-address does not answer for a period of time the LEDs turn off. 
		This will allow to reduce power consumption of the WordClock when you are away.
		The ping request is done 2x every minute. So if the IP-address can be reached
		again, the LEDs will turn on after a few seconds
- 4.1: 		Minor text changes
- 4.2: 		Integrated 2 REST urls to manually turn the LEDs on or off from an external control like f.e. your smart home controller
- 4.3: 		Minor text changes. Added 2 more REST urls for an experimental twinkle mode LED test
- 4.4: 		Changed the startup LED test function to reduce power consumption to fit 5V/3A power supplies, changed the maximum setting for the brightness sliders to 128 from 255. A note for the power supply check was added. The RESET and WiFI RESET function were recreated to remove an error
- 4.5: 		Added an option to apply the power supply message and to raise the maximum LED intensity again to 255. Code cleanup. Changed the HTML page settings to show german umlauts (äöüß) now correctly.
- 4.6: 		Enhanced the PING option for now up to 3 IP-addresses that can be monitored. Code cleanup. Added another url to be able to querry the status of the LEDs.
- 4.7: 		Code cleanup. Added a small How-To to add the WordClock REST urls to HomeBridge to be able to control the WordClock from HomeKit and via Siri.
- 4.8:          Added a WiFi reconnect function in case the WiFi connection gets aborted during longer usage. Added a live update of the intensity value text fields next to the 2 sliders. Smaller changes to some functions.
- 4.9:          Added a radio button selector to switch between 2 rainbow color modes. Added a URL to get to the Wordclock repository page on GitHub.
- 5.0:		Added language support for the HTML configuration interface for english and german. German language is the default.
- 5.1:		Small bugfix for the new language support function.
- 5.2:		Optional: Automatic update without the need of a computer. The configuration page will show the available version to update to and
		with a single click on the note the update will be done automatically. The download and update progress is shown on the clock display.
		<img src="./Images/update.jpeg">
- 5.3		Optional: Remove the need of an RTC board, because the WiFi is always connected for the configuration page access of the WordClock. No configuration needed. If there is no RTC detected a note is shown until the configuration page is saved once. Tested with and without an RTC on a WordClock.
- 5.4			BugFix to version 5.3 when no RTC board is used the current time was not updated every minute
- 5.5			Added language support for the english layout variant of the WordClock. The switch between the german or english layout is done by selecting the language in the web configuration.
- 5.6          Version 5.6 was used for software update tests from 5.5 to 5.5 and will not be released, because it was 5.5.
- 5.7          Thanks to a user feedback the english time texts could be updated to a more propper english.
- 5.8          Added a DE special function: Change between "VIERTEL VOR" = "0" and "DREIVIERTEL" = "1" in settings.h possible.
- 5.9          Added a DE special function from V5.8 to web interface in German language setting. 2 small bug fixes that prevented changes to color and intensity settings when the Day/Night mode setting was turned on.
- 5.9.1        Added a DE special function: Change between "VIERTEL NACH" = "0" and "VIERTEL" = "1" in settings.h possible.
- 5.9.2	   Small correction to V5.9.1 in DE language.
- 5.9.3	   Changed the scrolling text to display the date from every 30 seconds to every 30 minutes, so hour + 30 minutes on request.
- 5.9.4	   Small correction to avoid a behavior when night time was reached and the PING function was used. The display was set to day brightness every 30 seconds again.
- 5.10.4   CHange the web interface and the internal logic to configure the sequence of the 4 corner LEDs
- 6.0.0    New web interface with live preview of the clock face, served compressed from flash with a small JSON API (less RAM usage).
           Automatic update now uses the GitHub releases of this repository. Date as scrolling text hourly or every 30 minutes.
           Button to test the corner LEDs. Enabling the REST function no longer crashes the clock without a restart.
- 6.1.0    The DS3231 RTC is used when there is no WiFi: the time is shown right after power-up and the WiFi setup no longer blocks the clock.
           ESP32, ESP32-S3 and ESP32-C3 support, pins configurable in the web interface. Night mode weekdays fixed for clocks without RTC.
           Rainbow mode: every word (ES and IST included) in its own random color, new every minute.
           Web interface: preview with the letters of the front plate, current color in the random color mode.
           Library change for compiling: ESPping (works on ESP8266 and ESP32) replaces ESP8266Ping, ArduinoJson 7 is needed.
- 6.1.1    Web interface: wiring plan in System -> Hardware with the pin names of the board (f.e. D6 on the D1 mini) and of the RTC module.
- 6.1.2    ESP32: more robust LED output against flickering and wrong colors, especially with old WS2812 LEDs (5050 with 6 pins).
           Own RMT output with a large buffer (ESP32-S3: DMA), so WiFi and flash accesses no longer interrupt the data to the LEDs,
           and a bit timing within the tolerances of the old WS2812 and the newer WS2812B / SK6812 LEDs. ESP8266 unchanged.
- 6.2.0    Night mode: optional sunrise and sunset of the location as day times (location via IP as suggestion or entered by hand,
           offsets in minutes). The weekday times are entered as day times now ("on from 07:00 until 22:00"), the stored values
           and the behavior stay the same.
           ESP32: LED output of 6.1.2 reverted (Adafruit NeoPixel as in 6.1.1 again), it did not fix the wrong colors.
- 6.3.0    Lamp mode: switch next to the clock face in the web interface, all LEDs light up in the set color with the current
           brightness (night brightness during the night times). Not stored, after a restart the clock shows the time again.
- 6.3.1    System tab: analysis of restarts - reason of the last restart (power on, reset button, software, crash, watchdog,
           power dip), number of starts since power on, and how long the run before lasted and what the clock was doing when
           it ended. Also on the serial monitor at startup. Analysis only, the behavior of the clock is unchanged.
- 6.3.2    Startup without RTC: SET WLAN no longer appears a second time after the IP-address. The NTP requests now start
           when the WiFi is connected, so the time arrives while the IP-address scrolls (before, the first request was sent
           without network and the next one followed only after a long wait).
- 6.3.3    RTC at startup: the Time tab shows whether the RTC time was usable when the clock was switched on, and the status
           on the start page warns "check the battery" if the RTC was without power. Before, the RTC looked fine as soon as
           the NTP time had repaired it, although it had lost its time at every power cut.
- 6.4.0    Home Assistant via MQTT discovery: the clock appears as a device in Home Assistant (light, lamp mode, color mode,
           night mode, night brightness, Wi-Fi signal, restart). Settings on the Network tab. Needs the PubSubClient library.
- 6.4.1    Home Assistant: the brightness of the light is now the brightness of the current time - during the night times
           of the night mode the night brightness, else the day brightness (before always the day brightness, so dimming at
           night seemed to do nothing and flashed the clock). New entity "Day brightness". Switching the LEDs on at night
           (Home Assistant or REST "ledson") no longer flashes them with the day brightness first.
           Home Assistant firmware update entity (ESP32 only): shows installed and newest version, install from Home Assistant
           with the update mode "Automatic", progress in 10 % steps.

<hr>
# Changelog — WordClock KM3L0TT fork

Fork of the WordClock by [N1cls](https://github.com/N1cls) / [AWSW-de](https://github.com/AWSW-de), merging
**the fork of jffbbb2011 (V6.2.0.8)** and **N1cls V6.4.1**, with the French 11 x 11 plate (Space Age font), the new 16 x 16 plate
and many further improvements: https://github.com/KM3L0TT/Wordclock

Version numbers have 4 parts. The last number follows the internal change marker of the code (V6.4.1.62 = `[V62]`).

> **Updating:** every new setting is stored in a **new EEPROM record placed behind all the others**, so no saved setting moves.
> An update keeps your configuration (Wi-Fi, colours, alarms, birthdays, pins ...).

---
# Journal des modifications : WordClock (fork KM3L0TT)

De l'origine du fork à la version 6.4.1.220, la plus récente en premier. À partir de la 6.4.1, le numéro indiqué est le dernier chiffre de la version.

## Minuteur, mode nuit et coins (213 à 220)

- **213 à 215 – Fin du minuteur et du pomodoro :** son et vibration au choix, avec volume, puissance et test. Muet par défaut. Le texte de fin défile une fois, puis le son se coupe (30 s au maximum).
- **216 – Correctif :** « Tester les coins » suit le sens choisi (horaire, antihoraire, personnalisé).
- **217 – Correctif :** en mode nuit « affichage éteint », l'écran s'allume quand une alarme sonne (luminosité de nuit, ou min avec le capteur).
- **219 – Rappels la nuit :** en mode nuit « affichage éteint », aucun son, écran ni voyant R. Un rappel prévu la nuit est abandonné.
- **218 à 220 – Voyant A la nuit :** fixe à la luminosité 1, clignotant en snooze, sans fondu.

## Jeux (195 à 212)

- **195 à 200, 204 – Pendu :** nouvelle potence (11 erreurs), clavier AZERTY / QWERTY / ABC, mot affiché sur l'horloge, mise en page revue.
- **201 et 202 :** pendu partagé entre plusieurs téléphones.
- **203 – Dessin :** bouton Supprimer toujours visible, effacement des emojis enregistrés.
- **205 à 208 :** nouveau jeu Simon, sons et volume dans les jeux, musique de Tetris.
- **209 et 210 :** meilleurs scores conservés après redémarrage, remise à zéro ; correctif de compilation.
- **211 :** vibreur dans les jeux.
- **212 :** le solitaire remplace le Jeu de la vie.

## Fêtes, bouton, heure et voyants (174 à 194)

- **174 à 176 – Halloween :** couleur de l'heure (par lettre ou par mot), test et chauves-souris sur l'horloge.
- **177 – Correctif :** la page affiche la luminosité réelle en mode nuit.
- **178 à 184 – Nouvel An :** année animée par feux d'artifice, bouquet final, nouveau décompte blanc et rouge, répétitions dans la langue de l'horloge.
- **185, 189 à 192 :** heure du module RTC et écart avec l'horloge dans l'onglet Heure.
- **186, 194 :** en mode nuit éteint, un appui court affiche l'heure.
- **187 :** option « Voyant A la nuit ».
- **188 :** les voyants A et R suivent la luminosité de l'horloge ; intensité manuelle en option.
- **193 :** logo multicolore.

## Textes et capteurs : tendances et défilement (145 à 173)

- **145 à 149 :** tendance (+ / - / =) et mot de confort pour la température et l'humidité ; options séparées de la météo pour le baromètre.
- **150, 153, 154 :** nouvelles couleurs et échelle du thermomètre (5 à 40 °C).
- **155, 156, 159 à 161 :** « défilement avec arrêts » revu, parties enchaînées, unité du baromètre corrigée.
- **157 – Correctif :** l'historique s'enregistre aussi la nuit.
- **158 :** la décimale nulle de la température n'est plus affichée.
- **162, 165 :** mots de confort et de météo entre parenthèses, avec leur propre couleur.
- **163, 164 :** arrêts sur le jour et l'année, option année sur 2 chiffres.
- **166, 167, 171 – Correctifs :** l'aperçu de la page correspond à l'horloge.
- **168 à 170 – Page web :** correction du blocage avec les gestionnaires de mots de passe.
- **172, 173 :** aides du baromètre, navigation sur téléphone, comptes à rebours dans le mini tableau de bord.

## Tableau de bord web (118 à 144)

- **118, 122, 123 :** historique de 48 h (une valeur toutes les 5 min), utilisé aussi pour la tendance du baromètre.
- **119 :** état détaillé des capteurs et des modules RTC, source de l'heure.
- **120 :** ordre des informations du bouton revu, sortie par appui de 0,5 s.
- **120 à 141 :** graphiques, jauges, mini / maxi, tendances, couleurs et rafraîchissement en direct.
- **142, 143 :** boutons Snooze / Arrêter pendant la sonnerie.
- **144 :** thème clair / sombre, qualité du Wi-Fi.
- **146b, 151, 152 :** onglet LED et graphique de luminosité réorganisés.

## Capteurs, baromètre et plaque 16x16 (97 à 117)

- **97 :** modules RTC DS3231 et PCF8563, seuls ou ensemble.
- **98 :** compatibilité ESP32-C6.
- **99 à 102 :** capteurs AHT20 et BMP280 / BME280, nouveau module de pression et ses styles.
- **103 à 109 :** nouvelles matrices de lettres, unités allumées sur la plaque, option « Afficher l'unité ».
- **110 :** ESP32 classique, LED pilotées par I2S + DMA.
- **111 à 114 :** couleurs de la pression, baromètre avec tendance et prévision.
- **114b :** décompte du Nouvel An avec un chiffre centré et en fondu.
- **115 :** les vœux allument l'écran en mode nuit éteint.
- **116 :** détection des capteurs en panne.
- **117 :** appui court sur le bouton = information suivante.

## Sons, vibrations et fêtes (80 à 96)

- **80, 81 :** correctifs des boutons de test et du flash horaire ; effets clignotement, fondu, vague.
- **82, 83 :** son et vibration des anniversaires et dates spéciales, interrupteurs indépendants.
- **84 :** 10 sons de notification et 3 sons style Nokia.
- **85, 86, 89, 90 :** son et vibration de Noël, Nouvel An et Halloween, option minuit, son du décompte.
- **87, 88 :** grands chiffres pour le décompte, test de 15 s.
- **91, 94 :** bouton Arrêter à côté des tests.
- **92 :** couleur aléatoire du flash horaire, vibration à chaque seconde du décompte.
- **93 à 96 :** nouvelles mélodies, claquements de doigts, feux d'artifice synchronisés avec l'animation.

## Textes, réglages et mode nuit (75 à 79)

- **75 :** capteur de lumière : durée du fondu, graphique, fondu pendant les animations et les jeux.
- **76 :** luminosité figée pendant la mise à jour.
- **77, 79 :** choix des mots INFO / MESSAGE pendant chaque texte.
- **78 :** option de confirmation à l'enregistrement.
- **79b à 79d :** onglets Affichage, Textes et Nuit réorganisés.
- **79e, 79f :** horaires du mode nuit à la minute.
- **79g :** aperçu avec les valeurs du capteur.
- **79h, 79i :** jusqu'à 5 textes libres.
- **79j :** type de buzzer déplacé dans Système > Matériel.

## Matériel, stabilité et mise à jour (62 à 74)

- **62 – Correctif :** bouton interdit sur D0 / GPIO16 (ESP8266), qui provoquait des redémarrages en boucle.
- **63 :** nouveaux textes du compte à rebours.
- **64 – Correctif :** artefacts colorés avec un buzzer passif sur ESP8266.
- **65, 66 – Correctifs :** plantage au démarrage sur ESP32-WROVER ; seuls les GPIO utilisables sont proposés.
- **67 :** page web plus rapide sur ESP32.
- **68 :** broche du capteur de lumière déplacée dans Système > Matériel.
- **69, 70, 72, 73 :** affichage pendant la mise à jour revu sur la plaque 16x16.
- **71 :** une seule vitesse de défilement pour les textes.
- **74 :** délai avant la prise en compte du capteur de lumière (remplacé en 75).

## Mise à jour, sons et vibreur (50 à 61)

- **50 :** encadré d'état de la page réorganisé, capteur de lumière signalé s'il est incohérent.
- **51 :** double appui pour annuler le snooze ; le son d'un rappel n'est plus coupé pendant son texte.
- **52, 53 :** date en toutes lettres, ou format personnalisé avec codes (numéro de semaine, etc.).
- **54 :** lever et coucher du soleil dans un module à part.
- **55 à 57 :** vibreur indépendant, nouveaux sons et motifs, volume et puissance, vibration par alarme, SOS en morse.
- **57 :** un appui d'1 s arrête immédiatement une alarme.
- **58 :** compte à rebours réservé aux dates spéciales, texte à la couleur de l'horloge.
- **59, 60 :** textes affichés sur l'horloge pendant et après la mise à jour.
- **61 – Correctif :** la confirmation d'enregistrement utilise la bonne luminosité avec le capteur.

## Alarmes, rappels et chronomètre (30 à 49)

- **30 :** minuscules et accents dans les textes, noms d'anniversaire plus longs, Halloween toutes les 30 min.
- **31, 32 :** nouvelle disposition de la plaque 16x16, OK / NOK après mise à jour, enregistrement et configuration Wi-Fi.
- **33 :** chronomètre, minuteur amélioré, version au démarrage, nouvelles animations de fêtes.
- **34 à 36 :** alarmes et rappels (8 entrées), buzzer, snooze, voyants A et R, sons et couleurs par entrée, bouton configurable.
- **37, 38 :** thermomètre, arc-en-ciel sur les textes défilants.
- **39 :** option pour masquer les voyants A / R.
- **40, 41 :** affichage de la mise à jour harmonisé avec les couleurs de l'horloge.
- **42, 43 :** une seule barre d'enregistrement sur la page ; alarme « une fois » ou répétée.
- **44 :** jeu de dés, mode lampe adapté à la plaque 16x16.
- **45 :** voyant R en bas à droite.
- **46, 47 :** couleurs et clignotement du chronomètre, emoji citrouille.
- **48 :** nouvel ordre des onglets, page accessible pendant les animations.
- **49 :** courbe de luminosité réglable pour le capteur.

## Base 6.4.1 et plaques françaises (17 à 29)

- **17 :** fusion du fork 6.2.0.8 et de la version 6.4.1 de N1cls (mode lampe, nuit selon le soleil, MQTT / Home Assistant, journal des redémarrages) ; plaque française 11x11.
- **18, 19 :** plaques françaises 11x11 et 16x16 ; détection automatique du DHT22.
- **20 :** vœux d'Halloween, feux d'artifice du Nouvel An, taille des emojis.
- **21, 22 :** luminosité automatique en temps réel, sans perte de couleurs.
- **23 :** correction de la température.
- **24, 25 :** nouvelle disposition 16x16 ; « Essayer une heure » agit sur l'horloge.
- **26 :** barre d'onglets défilante.
- **28, 29 :** feux d'artifice avant le texte français, nouveau rythme des vœux.

## Avant la 6.4.1 (versions 6.1.0.x et 6.2.0.x)

- **6.1.0.x, débuts :** panneau 10x11, limite de courant, bouton de réinitialisation Wi-Fi, styles des textes, emojis, vœux de Noël et du Nouvel An, jeux, un seul firmware pour tous les panneaux.
- **6.1.0.7 :** mot de passe, minuteur et pomodoro, anniversaires, modes d'ambiance, notifications (API pour MacroDroid).
- **6.1.0.8 :** chiffres et symboles dans les textes, import d'emojis.
- **6.1.0.9 :** correctif de la mise à jour automatique (erreur -104).
- **Jusqu'à 6.2.0.5 :** nouvelles icônes d'applications, texte des notifications activable pour chaque application.
- **6.2.0.6 :** texte périodique, arc-en-ciel par mot ou par lettre, rythme de la couleur aléatoire.
- **6.2.0.7 :** les effets d'ambiance colorent aussi les textes.
- **6.2.0.8 :** correctif de la lettre Z, mise à jour plus fiable, texte libre de 80 caractères.


---

## Inherited from the fork of jffbbb2011 (V6.1.0.x -> V6.2.0.8), before the merge
- **V6.2.0.8:** Z of the scrolling font fixed; GitHub update with Wi-Fi power saving off and 3 attempts; error code of the last failed update shown on the page; interval text up to 80 characters.
- **V6.2.0.7:** ambient effects also colour the scrolling texts.
- **V6.2.0.6:** 2nd boot text becomes an interval text; rainbow per word / per letter; random mode frequency; ambient effects chosen with the colour mode.
- **V6.2.0.5:** notification text switch for every app (WhatsApp, call, SMS, mail, Telegram, Outlook, Discord, Teams, Instagram, Slack, YouTube, Spotify, Messenger, Signal, X, Facebook, LinkedIn, TikTok, Snapchat, Reddit, Calendar, Zoom).
- **V6.1.0.9:** fix of the automatic update (error -104): GitHub download redirect followed by hand.
- **V6.1.0.8:** digits and symbols in scrolling texts; emoji import in the emoji editor.
- **V6.1.0.7:** **security** (optional password for the web page, `/api` and the REST server; the local update page starts only with a password; host and Origin checks; setup hotspot password),
  **timer / pomodoro**, **birthdays and special dates**, **ambient modes** (fire, aurora, breathing, sun, ocean, candle, rainbow wave, sparkle, sunset), **notification icons**,
  **API for MacroDroid** (`/api/notify`, `/api/timer`).
- **V6.1.0.2:** Wi-Fi reset button; selectable style, speed and hold time of the floating texts; compact temperature / humidity styles.
- **V6:** one firmware for all panels (layout, row mirroring and current limit are settings).
- **V2:** new 10 x 11 panel layout, automatic current limit, row mirroring.

*Not changed: the GitHub update download does not verify the certificate (`setInsecure`).*




<h3><b>For developers:</b></h3>

- The web interface source is <code>web/index.html</code> (plain HTML, CSS and JavaScript). The firmware serves a gzipped copy
  from <code>WordClockWithWeb/webpage.h</code>, a generated file - do not edit it. The GitHub Action rebuilds it from
  <code>web/index.html</code> on every push and commits it, so changing <code>web/index.html</code> is enough.
  To try a changed page on your own clock before pushing, run <code>python3 tools/build_webpage.py</code> and upload the sketch.
  Opened directly from disk, the page runs in a demo mode with example values.
- Releases: create a GitHub release with a tag equal to <code>WORD_CLOCK_VERSION</code> (f.e. <code>V6.0.0</code>).
  The GitHub Action builds the firmware for ESP8266, ESP32, ESP32-S3 and ESP32-C3 and attaches
  <code>WordClockWithWeb.ino.&lt;CHIP&gt;.bin</code> (update file, used by the automatic update) and for the ESP32 chips
  <code>WordClockWithWeb.ino.&lt;CHIP&gt;.factory.bin</code> (complete image for the first installation) to the release.


<hr>


<h3><b>Upcomming and planned functions:</b></h3>

- Currently no further features planned... Working on an <a href="https://www.printables.com/de/model/331012-wordclock-16x16-led-matrix">ESP32 version with a 16x16 LED matrix and more smart home integration</a> as well as on a <a href="https://www.printables.com/de/model/350568-wordclock-16x16-led-matrix-2023">ESP32 version with a 16x16 LED matrix without smart functions (2023)</a> to minimize soldering work to just 3 wires and to have more performance for more features. The here used ESP8266 board really gets to its limits in some cases already...


<hr>


<h3><b>How-To's:</b></h3>


<hr>


<b>Add WordClock to Home Assistant (MQTT discovery, since V6.4.0):</b>

<b>Preconditions:</b>
- Home Assistant with a MQTT broker, f.e. the official "Mosquitto broker" add-on, and the MQTT integration set up.

<b>Steps:</b>
1. Web interface of the clock: Network -> Home Assistant (MQTT) -> switch on "Connect to Home Assistant".
2. MQTT server: the IP-address of Home Assistant (a name like homeassistant.local does not work on every chip, the IP-address always does), port 1883.
3. User and password: a Home Assistant user or a login set in the Mosquitto add-on. Save.
4. "Connection: Connected" shows that it worked. The clock now appears in Home Assistant under Settings -> Devices & services -> MQTT as "WordClock&lt;n&gt;".

<b>Notes:</b>
- Topics: wordclock/&lt;last 6 digits of the MAC&gt;/... (shown on the web interface), discovery under homeassistant/...
- The entity names follow the language of the clock (Display -> Language).
- The brightness of the light is the brightness of the current time: during the night times of the night mode the night brightness, else the day brightness. So dimming in Home Assistant always changes what the clock shows right now. Day and night brightness can also be set on their own (entities "Day brightness" and "Night brightness").
- Settings changed in Home Assistant (color, brightness, color mode, night mode, night brightness) are stored on the clock a few seconds later. Lamp mode and LEDs on/off are not stored, like on the web interface.
- If the broker cannot be reached, the clock tries again after 5 s, then less often (up to every 2 minutes). Each attempt can hold the display for up to about 3 seconds.
- Firmware update (ESP32 only): the clock asks GitHub for the newest version 30 s after connecting and then every 6 hours; Home Assistant shows a new version under Settings -> Updates. It can be installed from there if the update mode of the clock is "Automatic" (System -> Update), otherwise only the versions are shown. The ESP8266 lacks the memory for the request to GitHub next to MQTT, so it has no update entity (updates keep working via the web interface).
- To remove the clock from Home Assistant: switch off the connection on the web interface, then delete the device in Home Assistant.


<hr>


<b>Add WordClock to Homebridge and control it with HomeKit and via Siri in your smart home:</b>

<b>Note:</b>
- The here meantioned REST url functions will work similar f.e. in HomeAssistant or other solutions too.

<b>Preconditions:</b>
- Your smart home alreday runs "HomeBridge" (https://homebridge.io) and the here shown "Homebridge UI" plugin (https://github.com/oznu/homebridge-config-ui-x) to add the configuration via web interface.

<b>Setup:</b>
- In HomeBridge add the following plugin "Homebridge Http Switch" (https://github.com/Supereg/homebridge-http-switch) 

- After the installation the "Homebridge Http Switch" plugin will be shown:
<img src="./Images/IMG_1647.PNG">

- Configure its "Settings" and add the WordClock as a new "Accessory": 
<img src="./Images/IMG_1648.PNG">

- Add the following code to the accessory after changing the value "WordClockIP" to your WordClock IP-address as well as the "name" value:

<pre><code>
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

</code></pre>

- Save the changes and use the HomeBridge UI control to restart HomeBridge.

- After the HomeBridge restart your WordClock can be controlled to turn the LEDs OFF and ON in HomeBridge, HomeKit, automation scenarios and via Siri:
<img src="./Images/IMG_1649.PNG">


<hr>
