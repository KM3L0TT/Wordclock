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
## WordClock KM3L0TT — V6.4.1.62 (latest)

### Fixes
- **Boot-reset loop when the push button is set on D0 / GPIO16 (ESP8266).** GPIO16 has no internal pull-up: the pin floated and triggered the Wi-Fi reset again and again.
  The button is now refused on this pin (page + firmware + API). A clock already stuck in the loop starts again after this update (a saved GPIO16 becomes "no button").
- **Night mode "Dimmed" now works with the light sensor:** during the night times the brightness is the **MIN value of the sensor** (fixed). Without sensor: the NIGHT value as before.

### New / improved
- **GPIO already used are greyed out** in the pin dropdowns (System > Hardware).
- **System > Update** and the **local update page `/update`** have more space (cards, bigger margins, dark mode).

### Upgrade
- Keeps all your settings (no EEPROM record moved).
- Local update (port 2022): upload `WordClockWithWeb.ino.bin` (firmware) — the page version needs the matching firmware.
- Automatic update: "Install now" in System > Update.

Full history since the merge of the two original forks: see [CHANGELOG.md](CHANGELOG.md).

### Fixes
- **Push button on D0 / GPIO16 (ESP8266) caused a boot-reset loop.** GPIO16 has no internal pull-up, so the pin floated, read LOW at random,
  the "hold = Wi-Fi reset" started and the clock restarted again and again. The button is now **refused on GPIO16**:
  at load (a saved GPIO16 becomes "no button", so a clock already stuck in the loop starts again after this update),
  when the button is started, and by the API (`/api/config` answers 400 `pins`). ESP32: no change.
- **Night mode "Dimmed" did nothing with the light sensor on** (the night brightness was the sensor's brightness, like the day).
  Now, during the night times, the brightness is the **MIN value of the sensor** (fixed); without sensor it is still the NIGHT value.
  The live sensor no longer moves it while the night mode is active. The hint text of the page says so.

### Web page
- **GPIO already used are greyed out** in the pin dropdowns (System > Hardware): LED, SDA, SCL, DHT22, buzzer, vibrator, button and,
  on the ESP32, the light sensor pin. The pin of the dropdown itself stays selectable, "None" is never locked, updated live.
  On the ESP8266, D0 / GPIO16 is also greyed out for the button.
- **System > Update has more air:** the two local-update links (port 2022) are separate clickable blocks, spacing between hint, install button and messages.
- **Local update page `/update` (served by the clock) redesigned with more space:** one card per upload (Firmware / FileSystem),
  title, file chooser and button on separate lines, wider page, bigger result boxes. The version detection script is unchanged.

### Also included from the unreleased `[V61]`
- Dark mode of the local update page (same colours as the web page of the clock).
- Light sensor: first reading at boot, so the auto brightness is known for the whole start and the OK / CONFIG flashes use it.

---

## V6.4.1.60
- **End of the update on the 16 x 16 plate (local + GitHub):** 1) OK (green) / NOK (red) words, 2) scrolling result text
  ("Mise à jour vers vX OK ..." / "... a échoué !!!"), 3) RESET (orange) before the reboot (not after a failed local update: the clock keeps running).

## V6.4.1.59
- **Texts of the update on the clock** (local OTA and GitHub): "Mise à jour en cours vX ..." while running, then the OK / NOK result text.
  Version shown: GitHub = tag of the release; local = read from the uploaded file (marker `@WCVER=` of firmwares V6.4.1.59 and later).
- **Local update page: clear result page** (OK / NOT OK + reason + link back, in German / English / French). The page waits for the clock
  and shows "the clock is back, version old -> new". The update form shows the installed version.
- **Fix:** an upload without any file (or an unfinished one) was treated as a success and restarted the clock; it is now a failure.
- **Web:** System > Firmware update shows an OK / NOT OK result message (progress banner during the GitHub update; banner when the version changed after a local OTA).
  Options of birthdays / countdown, emojis and free text are folded away while their switch is off.

## V6.4.1.58 — Birthdays / special dates
- **Time windows** "show from ... to ..." (message of the day and countdown, each its own; A > B = over midnight).
- **Repeat intervals:** message of the day every 30 min ... 6 h, countdown every 1 h ... 24 h, counted from the start of the window.
- **Countdown only for special dates** (never for birthdays); texts in lower case ("dans 12 jours", "demain").
- Special dates / countdown use the colour of the clock; INFO stays lit on the 16 x 16 plate.
- Texts due at the full hour wait until the hourly blink is over.
- The birthday **Test button no longer saves**: the page sends the values of the card and the clock shows them.
- Web: options of date / temperature / humidity / sunrise-sunset texts are folded away while the text is off.

## V6.4.1.57 — Alarms
- **Vibration per alarm / reminder** (pattern chosen in each card; the page value is the default of new entries).
- **SOS in Morse code** (`... --- ...`): new vibration pattern and new buzzer sound (active buzzer: on / off rhythm; passive: Morse tone).
- Button: holding it 1 s while an alarm / reminder rings **stops it at once**.
- Web: more space between and inside all boxes; alarm options in separate blocks (duration and snooze / buzzer / vibrator / A-R indicator / colours).
  The test buttons of buzzer / vibrator send the values on screen (live test, nothing saved).

## V6.4.1.56 — More sounds, vibrations and power
- Vibrator: **12 patterns** (triple pulse, continuous, long-short, fast, heartbeat, staccato, acceleration, crescendo, wave, bounce, soft pulse, double tap) and **strength 10..100 %** (PWM).
- Buzzer: **8 more sounds** (digital alarm, radar, marimba, chimes, emergency, soft wake-up, scale, fanfare) and **volume 5..100 %** for a passive buzzer.

## V6.4.1.55 — Vibrator
- **Optional vibrator**, independent of the buzzer: own switch, pattern, test and GPIO (System > Hardware, -1 = none, applied without restart).
  Works with the buzzer off or a "silent" entry ("vibrator only"). Never shares a GPIO with buzzer, button, LED or RTC.
- API: `alarm.vib`, `pins.vib`, `/api/alarm cmd "vib"` (2 s test).

## V6.4.1.54 — Sunrise / sunset text
- **New text module "Sunrise / sunset"**: on / off, interval, speed, format (long words / short words / times only), content (both / sunrise / sunset), "Show now" + preview.
  The location is shared with the night mode. (The `%s` / `%S` date codes of V53 were removed in favour of this module.)

## V6.4.1.53 → V6.4.1.50 — Date texts, light sensor display
- **V53 — Date format "own text":** template up to 64 characters with codes (`%A` weekday, `%e` day, `%B` month, `%Y` year, `%V` ISO week, `%j` day of the year, `%q` quarter ...). Scrolling texts up to 200 characters.
- **V52 — Date format in words** in the language of the clock ("Samedi 12 décembre 2026", "12 décembre", ...).
- **V51 — Button double press** (two short presses within 450 ms) cancels the snooze; a reminder's sound plays until its text ends.
- **V50 — Web status box:** new order, light sensor row, separate temperature / humidity rows with coloured bars and markers.

---

## Merged fork V6.4.1.49 and before (`[V24]` ... `[V49]`)
*Merge of jffbbb2011 V6.2.0.8 + N1cls V6.4.1, French 11 x 11 plate, new 16 x 16 plate.*

### Plates and display
- **16 x 16 plate** (French letter matrix V1 -> V4): layout of the words (LE / DIX / QUART / DEMIE / INFO / MESSAGE / RAPPEL / ALARME / RESET / OK / NOK / CONFIG / WIFI / TIMER ...),
  text window of 11 lines, lamp mode on the inner 14 x 14 matrix + 4 corners, thermometer on the letters of the plate (bulb, gauge, legend MIN / MOY / MAX).
- **French 11 x 11 plate** with the Space Age font; letters, accents (é è ê ë à â ä ç î ï ô ö ù û ü ÿ ñ ß ...) in upper and lower case, big and small full stop.
- **Thermometer** for temperature / humidity texts (bulb + gauge, number to the right).
- **"Try a time" slider** also shows the time on the clock; the preview matches the clock's random colour / rainbow seed.
- Scrolling texts: stop at once when a test button is pressed.

### Alarms, reminders, buzzer (V34 - V51)
- **Alarms and reminders** (up to 8, stored on the clock, work without Wi-Fi): on / off, time, days (no day = once), snooze (1-60 min), ringing time (10-240 s),
  bell + time pictures, blinking word ALARME / RAPPEL, own text, automatic snooze (3 times), own colours for hours / minutes / text.
- **Buzzer** (active or passive, 4 melodies, own sound per entry), GPIO set on the page (System > Hardware).
- **Indicators A (alarm) and R (reminder)** on the 16 x 16 plate: own colour or colour of the clock, steady or fade, blink while snoozed, switch to hide them.
- **Push button** (pin on the page): short press = snooze, hold 1 s = stop; no Wi-Fi reset while an alarm rings.
- **API** `/api/alarm?key=KEY&cmd=stop|snooze|test|on|off` (e.g. MacroDroid "phone alarm = clock alarm").

### Timer, stopwatch, games
- **Stopwatch** (up to 99:59, minutes on top, seconds below, corner LEDs = quarters), API `/api/timer?cmd=chrono...`.
- **Timer:** progress bar on the 16 x 16 plate, choice of the end-of-timer flash colour, own end text, saved timers with seconds.
- **Game "Dice"** (number of dice, faces, colours, a kept die blinks) in the Games tab.

### Texts, colours, festive effects
- **Christmas / New Year / Halloween:** greetings (tree + snow, fireworks + sparkles, pumpkin + ghost + bats), festive overlay on the clock itself
  (falling snow / twinkling sparkles), **Christmas colour** of the time and texts, pumpkin emoji, colour of the hourly blink.
- **Rainbow per word / per letter** also for scrolling texts; the ambient effect keeps moving during texts.
- **Version shown at startup** (own text + version), optional.
- Birthday names up to 32 bytes; free text up to 80 characters.

### Light sensor
- **Real-time auto brightness**, **curve of the auto brightness** as a setting (linear / 1.5 / square / cubic), graph with the live point,
  gauge and learned range in the status box.

### Web page
- **New tab order** (Alarms, Extras, Games, Emojis, Scrolling text, LED, Night mode, Display, Time, Network, System), alarms / birthdays in their own tab.
- **One save bar** for everything (alarms, birthdays, timer text, pomodoro included).
- **Redesigned cards** for alarms, timer and birthdays; centred buttons, equal tiles.
- Preview follows the firmware: indicators, thermometer, colour modes, ambient effects, rainbow.
- Tab bar on one line with arrows and faded edges.
- Web server stays responsive during texts and animations (`checkClient()` in every wait); about 2.2 KB of RAM freed (`F()` for Serial texts).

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
