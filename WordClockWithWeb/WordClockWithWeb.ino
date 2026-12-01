// ###########################################################################################################################################
// #
// # WordClock code for the thingiverse WordClock project: https://www.thingiverse.com/thing:4693081
// #
// # Code by https://github.com/N1cls and https://github.com/AWSW-de
// # Fork: merge of the fork of https://github.com/jffbbb2011 (V6.2.0.8) and N1cls V6.4.1, with the French 11 x 11 and 16 x 16 plates
// # and further improvements (1-wire temperature sensor, buzzer, light sensor ...): https://github.com/KM3L0TT/Wordclock
// #
// # Released under license: GNU General Public License v3.0 https://github.com/N1cls/Wordclock/blob/master/LICENSE.md
// #
// ###########################################################################################################################################
// ###########################################################################################################################################
// # [FORK] V6.4.1.56 (the last number follows the internal change marker, V6.4.1.56 = [V56]; before: V6.4.1.49 = [V49])
// # [FORK] V6.4.1.62 = [V62] (the last number follows the internal change marker)
// #   [V62] PUSH BUTTON FORBIDDEN ON D0 / GPIO16 (ESP8266). The GPIO16 has no internal pull-up (INPUT_PULLUP is ignored by the core): without an external resistor the pin floats, reads LOW at random, the "hold = WiFi reset" starts and the clock restarts in a loop (boot-reset loop). New btnPinAllowed(): the button pin is refused on GPIO16 at load (a saved GPIO16 becomes -1 = no button, so a clock already caught in the loop starts again after the update), in setupResetButton() and in the API /api/config (error 400 "pins"). ESP32: no change.
// #   [V62] NIGHT MODE "DIMMED" WITH THE LIGHT SENSOR: it did nothing (curIntensityNight() returned the brightness of the sensor, like the day). Now, during the night times, the brightness is the MIN value of the sensor (Min slider, "dark") fixed; without sensor it is still the NIGHT value of the page. lumTick() leaves the brightness alone while the night mode is active.
// #   [V62] LOCAL UPDATE PAGE (web page /update, port 2022): MORE AIR. One card per upload (Firmware / FileSystem) with the title, the file chooser and the button on separate lines (full width), bigger margins, line-height 1.6, width 420 -> 520 px; the <hr> / <br> separators are gone. The result page (OK / NOT OK / waiting) has bigger boxes and spacing. The version script (@WCVER, data-ver) is unchanged.
// # [FORK] V6.4.1.60 = [V60] (texts: "Mise à jour [vX] réussie..." / "Échec mise à jour [vX] !", scroll speed = speed of the other texts, OK/NOK alone -> text alone -> RESET alone) END OF THE UPDATE ON THE 16 x 16 PLATE (local + GitHub): 1) OK (green) / NOK (red) words, 2) scrolling result text ("Mise à jour vers vX OK ..." / "... a échoué !!!"), 3) RESET (orange) before the reboot (not after a failed local update: the clock keeps running). otaScrollEnd(), otaDrawFrame().
// # [FORK] V6.4.1.59 (the last number follows the internal change marker, V6.4.1.59 = [V59]; before: V6.4.1.49 = [V49])
// #   [V59] TEXTS OF THE UPDATE ON THE CLOCK (local OTA and GitHub update, scrolling text, 25 ms per column as before): while it runs "Mise à jour en cours v6.4.1.59 ..."; at the end "Mise à jour vers v6.4.1.59 OK ..." (RESET + OK + full bar stay lit on the French 16 x 16 plate) or "Mise à jour vers v6.4.1.59 a échoué !!!" (NOK). The text scrolls once at the end (about 5 s), then the clock restarts (OK) or shows the time again (local failure).
// #         Version shown: GitHub update = tag of the release; local update = read from the uploaded file (marker "@WCVER=...;" of firmwares V6.4.1.59 and later; older files / FileSystem: no version in the text). GitHub update on the other plates (arrows) is unchanged. otaMsg(), otaDrawFrame(), otaScrollEnd(), otaScanVer().
// #   [V59] LOCAL UPDATE (web page /update, port 2022): RESULT PAGE. After the upload the page now says clearly OK ("Update successful", then it waits for the clock and shows "the clock is back, version old -> new") or NOT OK ("Update failed" + reason + link back); texts in German / English / French (language of the clock). The old plain-text answer is gone. FIX: an upload without any file (or an unfinished one) was treated as a success and restarted the clock: now it is a failure (otaLocalDone is only set when Update.end() succeeded). The update form shows the installed version.
// #   [V58] COUNTDOWN: the texts are now in lower case ("dans 12 jours", "demain", "in 12 days" ...). The countdown only exists for SPECIAL DATES: a birthday never gets one any more (it would give "JOYEUX ANNIV name DANS 12 JOURS"); the web page hides the option for birthdays and the firmware ignores it (JSON, saved mask, test button, timer).
// #   [V58] SPECIAL DATES and COUNTDOWN: the text now has the colour of the clock (same display as the date text: rainbow / Christmas colour / ambient effect follow). Birthdays keep their own colours. 16 x 16: the word INFO stays lit during these texts (not for birthdays: cake emoji).
// #   [V58] The countdown / birthday texts due at the full hour wait until the hourly blink is over (first 10 s of the hour), so the blink is not hidden.
// #   [V58] The repeat intervals (message of the day AND countdown) are counted from the START of their time window (window 08:00 - 20:00 with 2 h: 08:00, 10:00, 12:00 ...; with 24 h the countdown shows once a day when the window opens).
// #   [V58] REPEAT INTERVALS: message of the day every 30 min / 1 / 2 / 3 / 4 / 5 / 6 h (bdayEvery up to 24 x 15 min); countdown every 1 / 2 / 3 / 4 / 5 / 6 / 8 / 12 / 24 h.
// #   [V58] TIME WINDOWS (web page: "Plage horaire d'affichage", one for the message of the day, one for the countdown; JSON bdayFrom / bdayTo and bdayCd.from / to): the texts only appear from hour A to hour B (0..24 = all day, A > B = over midnight). Outside, a due text waits until the window opens. In the last record cdRec (ext 0x58), old records = all day.
// #   [V58] TEST BUTTON OF THE BIRTHDAYS: no longer saves anything; the page sends the values of the card (d, m, k, c, n) with {"what":"bday"} and the clock shows them. Test of a special date with countdown: shows ONLY the countdown text (the message of the day if the date is today); without countdown: the message of the day.
// #   [V57] Button: holding it 1 s while an alarm / reminder rings stops it AT ONCE (before: only on the release); the button is then ignored until released (no WiFi reset countdown).
// #   [V57] VIBRATION PER ALARM / REMINDER (vbCfg.ep[], JSON list[].vib: pattern 0..12, 13 = none; the pattern of the page is the default of new entries); record vbRec grows (VB_EXT 0x57), existing entries keep the pattern used until now.
// #   [V57] SOS IN MORSE CODE (... --- ...): new vibration pattern 12 and new entry / buzzer sound 13. ACTIVE buzzer: on / off in Morse rhythm; PASSIVE buzzer: Morse tone (2000 Hz, volume setting applies).
// #         Unit 90 ms (dot 1, dash 3, letter gap 3, pause 7) = one cycle of 34 units (3.06 s). The buzzer and the vibrator now each loop on their own unit and cycle length (125 ms x 16 steps, SOS 90 ms x 34). No saved setting moves.
// #   [V56] MORE SOUNDS / VIBRATIONS + POWER: the vibrator has 12 patterns (triple pulse, continuous, long - short, fast, heartbeat, staccato, acceleration, crescendo, wave, bounce, soft pulse, double tap; 125 ms steps,
// #         each step has its own strength), the buzzer 8 more sounds (values 5..12 of the entry sound; 4 stays "silent"), steps of 125 ms. POWER: vibrator strength 10..100 % (PWM on its pin) and, for a PASSIVE buzzer,
// #         volume 5..100 % (the duty cycle of the tone is reduced; an ACTIVE buzzer has its own oscillator and cannot change its volume). Record vbRec grows (ext marker VB_EXT): no saved setting moves.
// # [FORK] V6.4.1.55 (the last number follows the internal change marker, V6.4.1.55 = [V55]; before: V6.4.1.49 = [V49])
// #   [V55] OPTIONAL VIBRATOR (vibration motor / module), INDEPENDENT of the buzzer: own switch, own pattern (3 pulses / continuous / long - short / fast) and own GPIO (web page System > Hardware "Vibrator",
// #         default VIBRATOR_PIN of settings.h, -1 = none; applied at once, no restart). It vibrates while an alarm rings and during the pictures of a reminder, EVEN IF the buzzer is off or the sound of the entry
// #         is "silent" (so "vibrator only" works). It never shares the GPIO with the buzzer, the button, the LED data line or the RTC. Drive a motor through a transistor / module, never straight from the GPIO.
// #         EEPROM: new record vbRec (VB_OFFSET) behind ALL other records (after ssRec): no saved setting moves. Web: alarm.vib {on,pat,pin,ok}, pins.vib of /api/config, /api/alarm cmd "vib" = 2 s test.
// # [FORK] V6.4.1.54 (the last number follows the internal change marker, V6.4.1.54 = [V54]; before: V6.4.1.49 = [V49])
// #   [V54] SUNRISE / SUNSET as a MODULE OF ITS OWN (web page Texts > Sunrise / sunset, between Humidity and Free text): on / off, interval 30 s - 1 h, speed, format (long words / short words / times only)
// #         and content (sunrise + sunset / sunrise only / sunset only), "Show now" + preview. It scrolls "Lever 07:42 - Coucher 17:05" in the language of the clock (INFO stays lit on the 16 x 16 plate).
// #         The codes %s / %S of the date template (V53) were REMOVED (they were a workaround): use this module instead. The LOCATION (latitude / longitude) is the SAME as the one of the night mode
// #         (record sunRec): it can be set in both places (Night mode and Texts > Sunrise / sunset, both fields follow each other, "Locate via IP" in both). The offsets and the switch
// #         "follow sunrise / sunset" stay in the night mode only. EEPROM: new record ssRec (SS_OFFSET) behind ALL other records (after dfRec): no saved setting moves.
// #         Web: key sunTxt {on,int,speed,fmt,what} of /api/config, test {"what":"sun"} of /api/shownow (answer 503 "sun" while no location is set).
// # [FORK] V6.4.1.49 (marked "[V24]" ... "[V49]"; the last number follows the internal change marker, V6.4.1.49 = [V49]; fork V6.2.0.8 + N1cls V6.4.1 merged, French 11 x 11 plate with the Space Age font, new 16 x 16 plate) - https://github.com/KM3L0TT
// #   [V53] Date format "own text" (web page Texts > Date, list "Format" > last choice): a template of up to 64 characters with date codes, f.e. "Semaine %V - %A %e %B" (codes: %A %a weekday, %d %e %E day, %B %b month, %m month number, %Y %y year, %V %v ISO week number, %j day of the year, %r days left in the year, %u weekday number, %q quarter, %H %M time, %s %S sunrise / sunset of the night mode location). Own record dfRec (DF_OFFSET, behind ALL other records: no saved setting moves), web key txt.dateTpl. The choice "day + month without year" was removed: dateFmt 4 is now the own text (an empty template shows "12 décembre" like the old format 4). Scrolling texts: up to 200 characters.
// #   [V52] Date format (web page Texts > Date, list "Format"): numeric (as before) or text in the language of the clock: "Samedi 12 décembre 2026", "12 décembre 2026", "Sam 12 déc 2026", "12 décembre". Stored in the former reserved byte of txtRec (dateFmt), web key txt.dateFmt; old records = numeric. The text formats always scroll (the style "stops / pages" only applies to the numeric format).
// #   [V51] Button: DOUBLE PRESS (two short presses within 450 ms) cancels the recall (snooze) of alarms / reminders and lights RAPPEL + NOK (red): works while an alarm / reminder rings (stop, no snooze) and while a snooze is waiting. A single short press now snoozes 450 ms after the release (it waits to see whether a second press follows). Buzzer: the sound of a REMINDER is no longer cut when its text scrolls (it plays until the text ends, like an alarm).
// #   [V49] Light sensor: the curve of the auto brightness is now a setting (web key lum.curve 0..3 = exponent 1 / 1.5 / 2 / 3 applied to the position in the learned range; the square stays the default). EEPROM: stored in the former "reserved" byte of lumRec (curve1 = curve + 1, 0 = older record = square), so the record keeps its size and old settings stay valid.
// #   [V48] Web page (web/index.html): new tab order (Alarms, Extras, Games, Emojis, Scrolling text, LED, Night mode, Display, Time, Network, System); the alarms / reminders and the birthdays / special dates have their own tab "Alarms" (before: in Extras); the tab "Play" is now called "Games". Firmware: checkClient() (used by every wait: serviceDelay / textDelay / fxWait) now also serves the update server (httpServer) and MDNS.update(), so the web page / http://WordClock<n>.local keep answering while date / temperature / humidity texts and other animations run. RAM: the text of every Serial.print / Serial.println("...") is now read from flash with F() (about 2.2 KB of RAM freed, no change of behaviour).
// #   [V47] Pumpkin emoji (16): the yellow face (eyes, nose, mouth) is dimmer (new emoji colour 'y' = 80 / 55 / 0, see emojiColor()) so that it stands out better from the orange body; the other emojis keep the normal yellow 'Y'.
// #   [V47] Stopwatch paused: the digits blink FAST (CHR_BLINK_MS = 250 ms on / 250 ms off, was 500 / 500); the 2nd serviceDelay of loop() now also runs at 5 ms while paused (was delayval = 250 ms: the blink beat against the refresh). The word TIME, the corner LEDs and the bar stay lit. Version raised to V6.4.1.47.
// #   [V45] 16 x 16 plate, LETTER MATRIX V4: the W at the bottom right (L15 C15) is now an R (written r on the plate): it is the REMINDER indicator (W_RAPPEL_R), lit while a reminder is armed / snoozed, same overlay, colour, fade and blinking as the A of the alarms (L15 C02, unchanged). The R of RAPPEL (L03 C02) is no longer an indicator (it stays the MAX dot of the thermometer legend). Web page (same version): the preview follows (letter r, reminder indicator); the stopwatch buttons are really centred (flex instead of an auto-fill grid); Play > Dice: new setting "Display" = dots or digits (dots only up to 6 faces, saved in the browser). The XLS simulator and the SVG plate are V4.
// #   [V44] Web page: new game "Dice" in the Play tab (number of dice, faces, colour of each die, a kept die blinks; runs in the page, the pictures use /api/play); saved timers, stopwatch and "ringing now" buttons all have the same tile size, the buttons of the stopwatch, alarms / reminders and birthdays are centred. Firmware: LAMP MODE on the 16 x 16 plate now lights the inner 14 x 14 matrix + the 4 corner LEDs only (the rest of the outer ring stays off, like the texts and games); the other plates are unchanged.
// #   [V43] Web page: alarms / reminders - a new entry is "once"; select "Once / Recurring", the day boxes only for a recurring entry (Monday to Friday to start with). No change in the firmware (d = 0 was already "once").
// #   [V42] Web page (web/index.html): ONE save bar for everything. The bar at the bottom (N unsaved changes + Save / Discard) now also counts and saves the Extras sections alarms / reminders, birthdays,
// #         timer end text and pomodoro (their own Save buttons are gone). Only the security group keeps its own button. No change in the firmware, the page still uses /api/config and /api/extras.
// #   [V41] GitHub update (automatic update / REST /esphttpupdate / web page / Home Assistant) on the 16 x 16 plate: SAME display as the local update (web page /update): scrolling text "Mise à jour...", words INFO MESSAGE and progress bar
// #         that follows the download (colour style of the clock, brightness of the clock unchanged), then RESET + OK (green) + full bar; on an error RESET + NOK (red). New otaDrawSuccess() / otaDrawFailure(), used by both updates;
// #         update_started / update_progress / update_finished / update_error use them when plate16() (the 11 x 11 plate keeps the arrows).
// #   [V40] Local OTA update (web page /update, 16 x 16 and other plates): the scrolling text "Mise à jour...", the words INFO MESSAGE and the progress bar (also the full bar at the end) use the COLOUR STYLE OF THE CLOCK
// #         (single colour / random colour = colour of the clock, rainbow per word = every part its own colour, rainbow per letter = every letter / bar LED its own colour, Christmas colour of the time) instead of orange / cyan / green. OK / NOK stay green / red.
// #   [V39] 1. NEW switch "hide the A / R" (web page: Extras > Alarms, JSON alarm.a.off, al2Rec.indOff behind the new marker AL2_EXT4): the A (alarm) and the R of RAPPEL (reminder) of the 16 x 16 plate that show an ARMED alarm / reminder
// #            stay off. The blinking while an alarm is snoozed stays (alIndicator() / alDrawIndicators() / alIndTick()). Older records: indicators shown as before. EEPROM: no new record, the field sits in al2Rec (older records are completed at the start).
// #         2. Web page preview: the A / R of the preview follow the switch (alIndCells() returns nothing when it is on) and the preview is repainted at once when the switch is changed.
// #         3. Also in V39: colour of the hourly blink (web page: Display > Effects, record bkRec) and CHRISTMAS COLOUR of the time and of all scrolling texts (web page: Texts, record behind bkRec, test {"what":"xmascolor"}); both records are behind ALL other records.
// #   [V38] 1. RAINBOW "per word" / "per letter" also for the scrolling texts: every word / letter / digit group (date DD, MM, YYYY, IP digits, temperature number, unit sign) has its own colour. The text of an alarm / reminder in "colour of the clock" follows the rainbow mode too,
// #            the end text of a timer has ONE colour in "per word" (scrMsgOne). 2. The ambient effect keeps moving while a text / temperature / humidity stays on (ambTextTick()); the gauge of the thermometer is protected from it (ambKeep).
// #         3. 16 x 16 plate: THERMOMETER 2 rows lower, on the letters of the plate: bulb L13-L15 / C02-C04 (white, 60 %), gauge in column C03 from the M (L14) up to L02, unused part of the gauge white (20 %), legend = 3 dots in column C02:
// #            R (L03) = MAX, K (L07) = MOY, B (L11) = MIN. Scale calibrated on the legend (humidity 20 % = B ... 80 % = R). All TXT_BAR16_* / TXT_BAR_* values are #defines.
// #   [V37] 1. THERMOMETER (temperature / humidity as scrolling text): the number is shifted to the right of a bulb (ball = temperature, square = humidity) + gauge in the 3 left columns. 2. Text window of the 16 x 16 plate / French 11 x 11 plate: 11 lines.
// #         3. A test button of the web page stops the running animation / scrolling text at once (animAbortReq, textDelay()). 4. Web page: the alarms are loaded at the start, so the A / R appear in the preview without opening the Extras tab first.
// #   [V36] 1. Alarms: own colour for the MINUTES of the time (the colour of the hours stays tMode). 2. The push button of the alarms / WiFi reset can be changed on the web page (System > Hardware, -1 = none, kept during updates; BUTTON_PIN of settings.h = default).
// #         3. An alarm nobody stopped snoozes by itself AL_AUTO_MAX (3) times, then it stops; when it rings AGAIN the word RAPPEL blinks too. 4. A / R: no dithering while steady (no flicker at 1..5 %) and the hue stays right at very low intensity.
// #         5. Web page: a new tab starts at the top of the page; the pin check knows the button pin.
// #   [V34] NEW: ALARMS AND REMINDERS (web page: Extras > Alarms; up to 8 entries stored on the clock, so they work without WiFi / without the web page).
// #         [V34 add-on] a. BUZZER: switch it on and choose the type on the web page (Extras > Alarms: classic ACTIVE buzzer or PASSIVE buzzer with 4 melodies, test button); its GPIO is set in System > Hardware
// #            (BUZZER_PIN in settings.h is only the default, -1 = none). b. The A of the 16 x 16 plate: own colour or colour of the clock, steady or FADE (min / max intensity in %), it BLINKS while an alarm is snoozed.
// #         c. The ringing alarm shows the bell and the time CENTRED (same size and place, 7 x 10 LEDs); the word ALARME (reminder: RAPPEL) blinks (11 x 11 plate: the bell / time blinks).
// #         d. [V35] Per entry: own ringing sound (melody / rhythm 1-4, or silent) - the own text now ALTERNATES with the bell / time pictures (the option "time + text + time" was removed). Colour of the time and of the text: fixed colours, colour of the clock or own colour.
// #            The R of the word RAPPEL (16 x 16) is lit while a reminder is armed (like the A for the alarms, same settings); while an alarm is snoozed the words RAPPEL + ALARME blink. A / R / the words have their OWN intensity,
// #            independent of the brightness of the clock (day / night / light sensor), and a smoother fade (gamma + dithering). EEPROM: new record al2Rec behind alRec.
// #         1. Every entry: on / off, time, days (Monday ... Sunday; no day = once, then it switches itself off) and a kind. Alarm = the bell and the alarm time (hours over minutes) blink, on the 16 x 16 plate also the word ALARME,
// #            until stop; button of the clock (BUTTON_PIN): short press = snooze, hold 1 s = stop (while an alarm rings the button does NOT start the WiFi reset); web page / API: snooze, stop. Snooze time (1-60 min, default 9)
// #            and ringing time (10-240 s, default 60 s, then the alarm stops by itself) are settings. Reminder = word RAPPEL (16 x 16), bell, then the text (up to 24 bytes, accents allowed; empty = REMINDER / RAPPEL ...) scrolls twice.
// #         2. 16 x 16 plate: the A in the bottom left corner (L15 C02, W_ALARM_A) is lit on the clock while at least one alarm is armed. Optional ACTIVE buzzer: BUZZER_PIN in settings.h (-1 = none, default).
// #         3. Checked once per minute from loop() (alTick()), also while the display is off at night; a test button per entry on the web page; an alarm that is due while the clock is busy with a text is not lost (it rings right after).
// #         4. API (key in the URL like /api/timer): /api/alarm?key=KEY&cmd=stop | snooze | test&i=0..7 | on&i=0..7 | off&i=0..7 (i = number of the entry, first = 0; on / off: e.g. a MacroDroid macro "phone alarm = clock alarm").
// #         5. EEPROM: new record alRec (AL_OFFSET, 248 bytes) behind ALL other records, so no saved setting moves (update from V6.4.1.33 keeps everything). /api/extras: new key "alarm" {snooze, ring, list[{on,h,m,d,k,t}]}.
// #   [V33] 1. NEW stopwatch (counts up from 00:00, max. 99:59): web page Extras > Stopwatch (Show / Start-Pause / Reset / Stop) and /api/timer?cmd=chrono | chronopause | chronoreset | chronostop. Minutes on top, seconds below, blue while counting and orange while paused, the 4 corner LEDs = quarters of the current minute; ~30 pictures per second while counting. 16 x 16 plate: the bar of line L14 runs in milliseconds (CHR_BAR_MS) and the word TIME (the first 4 letters of TIMER) is lit. A timer replaces the stopwatch. The stopwatch is left automatically (the clock shows the time again) when it has not been used for 2 minutes: not counting and no button of the web page pressed (CHR_IDLE_MS).
// #         2. Timer: 16 x 16 plate: progress bar on line L14 (full at the start, then emptying), the word TIMER is lit, the two numbers are right-aligned on the 14 inner columns and the end-of-timer flash only uses the inner 14 x 14 LEDs + the 4 corners. Colour of the end-of-timer flash can be chosen (green, red, blue, orange, white, purple, colour of the clock, random: xt.tmrFlash, web key "tflash"). Own text at the end of a plain timer (up to 40 bytes, new record tdRec, web key "ttxt"; empty = standard word). Saved timers now have minutes AND seconds (1 s .. 99 min) and are shown first on the web page.
// #         3. Version at startup (web page: Display > At startup, new record bvRec): after the boot text the clock scrolls "<own text> vx.x.x.x" once (empty text = "vx.x.x.x"). Default: off.
// #         4. Christmas / New Year / Halloween: Christmas = tree emoji, then falling snow behind the text; Halloween = pumpkin (new emoji number 16, selectable in the web page, emoji mask now 17 bits), text, ghost after every language, bats behind the letters; greetings in upper / lower case with accents. NEW: festive overlay on the clock itself, falling snow (Christmas 24.-25.12.) or twinkling sparkles (New Year 01.01.) between the letters of the time, in the first 15 minutes of the day or all day (option "festAll"), also over the ambient modes; test from the web page ({"what":"fest"}, 30 s).
// #         5. EEPROM: the new records tdRec (TD_OFFSET) and bvRec (BV_OFFSET) are behind ALL other records and tmrFlash uses the former pad byte of xtRec, so no saved setting moves (update from V6.4.1.32 keeps everything).
// #         6. Fix: the stopwatch variables (chrOn, chrRun, chrT0, chrAcc) are declared at the top of the file (error "'chrOn' was not declared in this scope" in serviceDelay()).
// #   [V32] OTA: OK (green) / NOK (red) is shown at the end of the update (local upload: words OK / NOK of line L04 next to RESET; GitHub update: OK / NOK next to RESET). Scrolling texts: the full stop is a big dot (4 pixels) after a capital letter and a small dot (1 pixel) everywhere else (small letter, digit, symbol, start of the text). Saving a setting on the web page flashes OK twice on the clock (flashSaveOk()). WiFi at the start / end of the WiFi configuration hotspot: CONFIG WIFI + OK / NOK (showWifiResult()).
// #   [V31] 16 x 16 plate: lines INFO MESSAGE (now L14) and KM3L0TT (now L12) swapped, text window moved down one line (PLATE16_Y0 = 2) = centred on the matrix; RAPPEL (C02-C07) + ALARME (C09-C14) (L03), RESET (C07-C11) + NOK / OK (L04), CONFIG + WIFI (L10), TIMER (L12), alarm A (L15 C02); OTA bar and OTA RESET now come from the word table (W_OTABAR / W_RESET), no fixed positions; the word TIMER is lit while the timer runs (the countdown moves up to end above it).
// #   [V30] 1. Halloween (31.10.): the greeting runs ONLY every 30 minutes, all day from 00:00 to 24:00 (no 2-minute rhythm). Christmas and New Year are unchanged.
// #         2. 16 x 16 plate: QUART and DEMIE swapped in line L13 (QUART C03-C07, DEMIE C10-C14, FR_TAB[1]); letter plan of the 16 x 16 plate added below the 11 x 11 plan.
// #            The web page preview and the Excel simulator (v18) use the same layout.
// #         3. Scrolling texts (boot text, interval text, birthdays, notifications) can use lowercase letters a-z: they are shown as typed (no forced upper case).
// #         4. Accented letters, capital and small (é è ê ë à â ä ç î ï ô ö ù û ü ÿ ñ Ñ ß É È À Ç Ô Ü ...): texts stay UTF-8, toCells() / cellColumns() draw base letter + accent.
// #            The accent of a capital uses the free rows ABOVE the letter (baseline unchanged; the text of birthdays / notifications / greetings now sits 1 row higher so that
// #            the cedilla fits below it). Limits are counted in BYTES: an accented letter counts 2 (birthday name 32, interval text 80, boot text 20).
// #         4b. Birthday names up to 32 bytes (was 12): the first 12 bytes stay in bdayRec.name, the rest is in the new record bdxRec at the END of the EEPROM (BDX_OFFSET), so no other saved setting moves.
// #         5. Web page: 16 x 16 LED numbering and minute-LED corner order now identical to the firmware (p16(), corner16[]); light sensor help simplified (LDR / TEMT6000).
// #   [V29] greetings: every 2 min from 00:00 to 00:14, then every 30 min. [V28] New Year: fireworks also before the French text.
// #   [V25] "Try a time" slider also shows the time on the clock. [V24] 16 x 16 letter layout: LE / DIX / QUART / DEMIE / INFO / MESSAGE moved, new word MESSAGES.
// #   [V23] temperature correction. [V22] brightness applied by show(). [V21] real-time auto brightness. [V20] Halloween greeting, New Year fireworks, emoji size on the small plate.
// # [FORK] Layout version (10 x 11 panel) with the improvements of the fork V6.1.0.2 merged in. Own version numbers have 4 parts
// #   (V6.1.0.1, V6.1.0.2, ...), see parseVersion() / compareVersions(). Update source: UPDATE_REPO in settings.h.
// # [FORK] V6.2.0.8 (marked "[V16 CHANGE n]"):
// #   1. The letter Z of the scrolling font was mirrored (columns in the wrong order): fixed (fontZ).
// #   2. Update from GitHub: WiFi power saving is switched off during the download, up to 3 attempts (pause 3 s) before the red error is shown.
// #   3. The error code (and the WiFi signal) of the last failed update is stored (xt.updErr / xt.updRssi) and sent to the web page (/api/state: updErr, updRssi).
// #   4. The interval text (free text) can have up to 80 characters (was 20): stored in xt.cusText, web key "cusText". Boot text 1 keeps 20 characters.
// # [FORK] V6.2.0.7 (marked "[V15 CHANGE n]"):
// #   1. Ambient mode: the effect (fire, aurora, ...) now also colours the scrolling texts (date, temperature, humidity, own interval text, boot text).
// #      Before, the effects only worked on the time picture, so every text was shown in the single colour. Other modes were not affected.
// # [FORK] V6.2.0.6 (marked "[V14 CHANGE n]"):
// #   1. The 2nd boot text is now an INTERVAL TEXT (web tab Display: on/off, interval 30 s - 1 h, speed), like date / temperature / humidity. Only text 1 is still shown at startup.
// #   2. Rainbow mode has 2 variants: every WORD or every LETTER in its own colour (xt.rbSub).
// #   3. Random mode: how often the colour changes - every minute / 5 minutes / hour / only at start (xt.rndEvery).
// #   4. Ambient effects are chosen together with the colour mode (web tab LEDs, key "amb" of /api/config); an effect uses the single colour as base.
// # [FORK] V6.2.0.5 (marked "[V13 CHANGE n]"):
// #   1. Notifications: the scrolling text (name / number) can now be switched on / off for EVERY app (WhatsApp, call, SMS, mail, Telegram, bell, Outlook, Discord,
// #      Teams, Instagram, Slack, YouTube, Spotify, Messenger, Signal, X, Facebook, LinkedIn, TikTok, Snapchat, Reddit, Calendar, Zoom): tab "Extras".
// #      Before, only the first 6 types had a switch and every other app followed the "bell" switch. The bit numbers of the first 6 types are unchanged.
// # [FORK] V6.1.0.9: FIX of the automatic update (error -104): the GitHub download redirect is now followed by hand in resolveDownloadUrl(),
// #   the HTTP code of every hop is printed on the serial monitor. Nothing else changed.
// # [FORK] V6.1.0.8 (marked "[V8 CHANGE n]"):
// #   1. The scrolling texts (birthdays, notifications, boot texts) now also show digits 0-9 and the symbols . , : ! ? - + / ( ) & # @ ' (getGlyph()).
// #   2. Notification texts (name / number of the caller or sender) can be switched off per type (WhatsApp, call, SMS, mail, Telegram, bell): tab "Extras".
// #   3. Web page: emoji import in the emoji editor (type / paste an emoji or load an image -> converted to 11 x 10 LEDs, then edit / preview / save).
// # [FORK] V6.1.0.7 (marked "[V7 CHANGE n]" in the code):
// #   1. SECURITY: optional password (user "admin") for the web page, the whole /api and the REST server on port 55555 (there also ?key=<API key>);
// #      the local update page (port 2022) now starts ONLY if a password is set; host check (against DNS rebinding) and Origin check for POST
// #      (against malicious web pages); optional password for the "WordClock" setup hotspot (min. 8 characters). All in the web tab "Extras".
// #   2. NEW: timer / countdown and pomodoro (25/5), birthdays and special dates (list of 16, shown every 15-240 min on the day), ambient modes
// #      (fire, aurora, breathing, sun = warm and dim at night, sunrise / sunset calculated from latitude / longitude, no API), notification icons
// #      (WhatsApp, phone call, SMS, mail, Telegram, bell) with optional scrolling text.
// #   3. NEW API for MacroDroid / automations (API key in the URL, see tab "Extras"):
// #        /api/notify?key=KEY&type=whatsapp|call|sms|mail|telegram|bell&text=NAME   (type=clear ends the ringing phone)
// #        /api/timer?key=KEY&min=10  (or sec=, pomo=1, cmd=stop)
// #        /api/alarm?key=KEY&cmd=stop|snooze|test|on|off|buzz  (&i=0..7 = entry)   [V34]
// #   Not changed: the update download from GitHub still does not verify the certificate (setInsecure).
// # [FORK] V6.1.0.2: WiFi reset button (BUTTON_PIN / BUTTON_HOLD_MS in settings.h): checkResetButton() is called from serviceDelay().
// # [FORK] Floating texts (date / temperature / humidity): selectable style, speed and hold time (txtRec, stored in the EEPROM);
// #   temperature / humidity styles 2 = "compact" (small 3x5 digits + small unit) and 3 = "compact + colour bar" (TXT_BAR_TEMP_MIN / MAX).
// #
// # [V6] ONE FIRMWARE FOR ALL PANELS: the panel layout (standard / big), the row mirroring and the current limit are settings now
// #   (web page: System > Layout, stored in the EEPROM as layRec). Default = standard layout, so existing clocks behave exactly as before.
// #   Marked with "[V6 CHANGE]" in the code.
// #
// # [V2] CHANGES compared to the original WordClock_merged code (every change below is also marked with "[V2 CHANGE]" in the code):
// #   1. NEW PANEL LAYOUT (10 rows x 11 columns, bigger clock): all LED numbers of the German words (and Spanish, which uses the same
// #      words) were moved to the new letter positions. The letters of "SET WLAN" and "RESET" were moved as well.
// #      Panel:  ESMISTEFÜNF / ZEHNZWANZIG / NACHVIERTEL / VORNACHHALB / EINSINKZWEI / DREIEANVIER / FÜNFNISECHS /
// #              SIEBENIACHT / NEUNZEHNELF / ZWÖLFKABUHR
// #   2. DREIVIERTEL does not exist on the new panel -> the option was removed (DEspecial1 is always 0, :45 = "VIERTEL VOR").
// #   3. LED_ROW_MIRROR: direction change for a strip that was soldered the other way round (top row starts on the LEFT side).
// #   4. MAX_LED_CURRENT_MA: automatic current limit (reduces the brightness if too many LEDs are on at the same time).
// #   5. File names: were renamed to _V2 in V2; [V3 CHANGE 5] the ORIGINAL names are used again (WordClockWithWeb/WordClockWithWeb.ino, webpage.h, web/index.html, tools/build_webpage.py) so that the GitHub workflow of the fork works.
// #      Note: the automatic update now looks in UPDATE_REPO (settings.h) - set it to the repository that holds the V2 releases.
// ###########################################################################################################################################
/*
      ___           ___           ___           ___           ___           ___       ___           ___           ___     
     /\__\         /\  \         /\  \         /\  \         /\  \         /\__\     /\  \         /\  \         /\__\    
    /:/ _/_       /::\  \       /::\  \       /::\  \       /::\  \       /:/  /    /::\  \       /::\  \       /:/  /    
   /:/ /\__\     /:/\:\  \     /:/\:\  \     /:/\:\  \     /:/\:\  \     /:/  /    /:/\:\  \     /:/\:\  \     /:/__/     
  /:/ /:/ _/_   /:/  \:\  \   /::\~\:\  \   /:/  \:\__\   /:/  \:\  \   /:/  /    /:/  \:\  \   /:/  \:\  \   /::\__\____ 
 /:/_/:/ /\__\ /:/__/ \:\__\ /:/\:\ \:\__\ /:/__/ \:|__| /:/__/ \:\__\ /:/__/    /:/__/ \:\__\ /:/__/ \:\__\ /:/\:::::\__\
 \:\/:/ /:/  / \:\  \ /:/  / \/_|::\/:/  / \:\  \ /:/  / \:\  \  \/__/ \:\  \    \:\  \ /:/  / \:\  \  \/__/ \/_|:|~~|~   
  \::/_/:/  /   \:\  /:/  /     |:|::/  /   \:\  /:/  /   \:\  \        \:\  \    \:\  /:/  /   \:\  \          |:|  |    
   \:\/:/  /     \:\/:/  /      |:|\/__/     \:\/:/  /     \:\  \        \:\  \    \:\/:/  /     \:\  \         |:|  |    
    \::/  /       \::/  /       |:|  |        \::/__/       \:\__\        \:\__\    \::/  /       \:\__\        |:|  |    
     \/__/         \/__/         \|__|         ~~            \/__/         \/__/     \/__/         \/__/         \|__|    
*/


// ###########################################################################################################################################
// # Includes:
// #
// # You will need to add the following libraries to your Arduino IDE to use the project:
// # - Adafruit BusIO                 // by Adafruit:                     https://github.com/adafruit/Adafruit_BusIO
// # - Adafruit NeoPixel              // by Adafruit:                     https://github.com/adafruit/Adafruit_NeoPixel
// # - RTClib                         // by Adafruit:                     https://github.com/adafruit/RTClib
// # - WiFiManager                    // by tablatronix / tzapu:          https://github.com/tzapu/WiFiManager
// # - ESPping                        // by dvarrel:                      https://github.com/dvarrel/ESPping
// # - ArduinoJson (version 7)        // by Benoit Blanchon:              https://github.com/bblanchon/ArduinoJson
// # - DHT sensor library             // by Adafruit (also install "Adafruit Unified Sensor"): https://github.com/adafruit/DHT-sensor-library
// #
// # Boards: ESP8266 (NodeMCU, D1 mini) with ESP8266 core 3.1.x, or ESP32 / ESP32-S3 / ESP32-C3 with ESP32 core 3.x.
// # ESP32: select the partition scheme "Minimal SPIFFS (1.9MB APP with OTA)", the automatic update needs it.
// #
// ###########################################################################################################################################
#if defined(ESP32)
// ESP32: the libraries have other names, but the same functions. The aliases below let the rest of the code use the ESP8266 names.
#include <WiFi.h>                                   // Used to connect the ESP32 to your WiFi
#include <WebServer.h>                              // Used for the internal webserver
#include <ESPmDNS.h>                                // Used for the internal update function
#include <HTTPUpdate.h>                             // Used for the http update function
#include <HTTPUpdateServer.h>                       // Used for the internal update function
#include <HTTPClient.h>                             // Used to check for updates
#include <esp_sntp.h>                               // Used to notice successful NTP time syncs
#include <driver/gpio.h>                            // Used to check the configured GPIO pins
typedef WebServer ESP8266WebServer;                 // Same interface as on the ESP8266
typedef HTTPUpdateServer ESP8266HTTPUpdateServer;   // Same interface as on the ESP8266
#define ESPhttpUpdate httpUpdate                    // Same interface as on the ESP8266
#define ESP_WDT_FEED() yield()                      // The ESP32 has no ESP.wdtFeed()
#else
#include <ESP8266WiFi.h>              // Used to connect the ESP8266 NODE MCU to your WiFi
#include <ESP8266WebServer.h>         // Used for the internal webserver
#include <ESP8266mDNS.h>              // Used for the internal update function
#include <ESP8266httpUpdate.h>        // Used for the http update function
#include <ESP8266HTTPUpdateServer.h>  // Used for the internal update function
#include <ESP8266HTTPClient.h>        // Used to check for updates
#include <coredecls.h>                // Used to notice successful NTP time syncs
#define ESP_WDT_FEED() ESP.wdtFeed()  // Reset watchdog timer
#endif
#include <WiFiClientSecure.h>         // Used for the HTTPS connection to the GitHub releases (update function)
#include <DNSServer.h>                // Used for name resolution for the internal webserver
#include <WiFiManager.h>              // Used for the WiFi Manager option to be able to connect the WordClock to your WiFi without code changes
#include <EEPROM.h>                   // Used to store the in the internal configuration page set configuration on the ESP internal storage
#include <Adafruit_NeoPixel.h>        // Used to drive the NeoPixel LEDs
#include <time.h>                     // Used to get the time from the internet
#include <sys/time.h>                 // Used to set the time from the RTC
#include <Wire.h>                     // Used to connect the RTC board
#include "Adafruit_HTU21DF.h"         // Used to read temperature and humidity from the GY-21 / HTU21D sensor board (I2C, shares the bus with the RTC)
#include "RTClib.h"                   // Date and time functions using a DS3231 RTC connected via I2C and Wire lib
#include <ESPping.h>                  // Used to send ping requests to a IP-address (of your smart phone) to detect if you have left your home
#include <ArduinoJson.h>              // Used for the data exchange between the configuration page and the WordClock
#include <PubSubClient.h>             // Used for the MQTT connection to Home Assistant
#include <DHT.h>                      // AM2302 / DHT22 temperature and humidity sensor
#include "settings.h"                 // Settings are stored in a seperate file to make to code better readable and to be able to switch to other settings faster
#include "webpage.h"                  // Configuration page (gzipped), generated from web/index.html by tools/build_webpage.py  [V3 CHANGE 5] name reverted from webpage_V2.h (GitHub fork)

// [V33] Stopwatch state - declared here (before first use in loop / delay code); see "Stopwatch" section further down
bool chrOn = false;         // the stopwatch is shown instead of the time
bool chrRun = false;        // true = counting, false = paused
unsigned long chrT0 = 0;    // millis() when it was started / resumed
unsigned long chrAcc = 0;   // milliseconds counted before the last start / resume
unsigned long chrIdle0 = 0; // millis() of the last use (counting, or a button of the web page): the stopwatch is left after CHR_IDLE_MS without use

// [V34] Alarms and reminders (web page: Extras > Alarms; /api/alarm?cmd=stop | snooze | test&i=N | on&i=N | off&i=N).
// BUZZER_PIN: optional ACTIVE buzzer (a module with its own oscillator: + to the pin, - to GND); -1 = no buzzer. Can be set in settings.h.
#ifndef BUZZER_PIN
#define BUZZER_PIN -1
#endif
#if defined(ESP8266) && defined(__has_include)
#if __has_include(<core_esp8266_waveform.h>)
#include <core_esp8266_waveform.h>  // [V56] startWaveform() / stopWaveform(): PWM of the vibrator and volume of a passive buzzer on the ESP8266
#define AL_HAS_WAVEFORM 1
#endif
#endif
// [V55] VIBRATOR_PIN: optional vibration motor (through a transistor / driver module, active HIGH); -1 = none. Independent of the buzzer. Can be set in settings.h.
#ifndef VIBRATOR_PIN
#define VIBRATOR_PIN -1
#endif
#define AL_MAX 8                // number of alarms / reminders
#define AL_MAGIC 0x5743414CUL   // "WCAL"
struct alEntry {
  uint8_t on;     // 1 = armed
  uint8_t h, m;   // time of the day
  uint8_t days;   // bit 0 = Monday ... bit 6 = Sunday; 0 = once (switches itself off after it has rung)
  uint8_t kind;   // 0 = alarm (rings until stop / snooze), 1 = reminder (the text scrolls twice)
  char txt[25];   // text of a reminder (UTF-8, 24 bytes; empty = the word REMINDER of the language)
};
struct alRec {  // own record behind ALL other records (AL_OFFSET, after bvRec), so no saved setting moves
  uint32_t magic;
  uint8_t snooze;  // minutes (1..60)
  uint8_t ring;    // ringing time in seconds (10..240), then the alarm stops by itself
  uint8_t n;       // number of entries in use (0..AL_MAX)
  uint8_t pad;
  alEntry e[AL_MAX];
} alCfg;
int alRing = -1;                  // index of the alarm that rings at the moment (-1 = none)
bool alStopReq = false;           // set by the button / the web page: stop the ringing alarm
bool alSnoozeReq = false;         // set by the button / the web page: snooze the ringing alarm
int alSnoozeIdx = -1;             // alarm that waits for the end of its snooze (-1 = none)
unsigned long alSnoozeUntil = 0;  // millis() when the snoozed alarm rings again
int alTestIdx = -1;               // test request from the web page (runs in alTick(), not in the web handler)
int alLastDay = -1;               // day (month * 32 + day) of the last check
int alLastMod = -1;               // minute of the day of the last check
bool alBtnDown = false;           // button state while an alarm rings (short = snooze, 1 s = stop)
unsigned long alBtnT0 = 0;
#define AL_DBL_MS 450UL           // [V51] two short presses within this time = double press (cancels the recall of alarms / reminders)
unsigned long alBtnPendT = 0;     // [V51] ringing: release time of a first short press that waits to see whether a second one follows (0 = none)
bool alBtnIsSecond = false;       // [V51] the press that is held now is the second one of a double press
bool alBtnLongDone = false;       // [V57] the 1 s hold has already stopped the alarm (it stops at 1 s, without waiting for the release)
bool alBtnWaitRel = false;        // [V57] after that stop: the button is ignored until it is released (otherwise the WiFi reset countdown would start)
bool alDblReq = false;            // [V51] double press while ringing: stop + cancel the recall (no snooze), then RAPPEL + NOK
unsigned long alIdleRelT = 0;     // [V51] idle (snooze waiting): release time of the last short press (0 = none)
#define AL2_MAGIC 0x57434132UL  // "WCA2"
struct al2Rec {                   // [V34] buzzer + "A" indicator settings: own record behind alRec, so no saved setting moves
  uint32_t magic;
  int16_t bzPin;                  // GPIO of the buzzer, -1 = none (web page System > Hardware; default BUZZER_PIN of settings.h)
  uint8_t bzOn;                   // 1 = buzzer switched on (web page Extras > Alarms)
  uint8_t bzType;                 // 0 = active buzzer (classic: on / off), 1 = passive buzzer (tone generator, melody)
  uint8_t bzMel;                  // melody of the passive buzzer 0..3
  uint8_t aMode;                  // A of the 16 x 16 plate: 0 = steady, 1 = fade (breathing)
  uint8_t aMin;                   // A: intensity in percent (1..100), minimum of the fade
  uint8_t aMax;                   // A: intensity in percent (1..100), steady value / maximum of the fade
  uint8_t aUse;                   // A: 0 = colour of the clock, 1 = own colour
  uint8_t aR, aG, aB;             // A: own colour
  uint8_t rsv[AL_MAX];            // [V35] was scr[] (option "time + text + time", removed): kept so that the record layout does not move
  uint8_t ext;                    // [V35] AL2_EXT = the fields below are valid (older records: they are set to the defaults at the start)
  uint8_t mel[AL_MAX];            // [V35] per entry: ringing sound 0..3 (melody of a passive / rhythm of an active buzzer), 4 = silent
  uint8_t tMode, tR, tG, tB;      // [V35] colour of the time (0 = default: hours orange, minutes grey; 1 green, 2 red, 3 blue, 4 white, 5 purple, 6 colour of the clock, 7 own)
  uint8_t xMode, xR, xG, xB;      // [V35] colour of the scrolling text (0 = orange, 1..7 as above)
  uint8_t ext2;                   // [V36] AL2_EXT2 = the fields below are valid (older records: they are set to the defaults at the start)
  uint8_t mMode, mR, mG, mB;      // [V36] colour of the MINUTES of the time (0 = grey, 1 green, 2 red, 3 blue, 4 white, 5 purple, 6 colour of the clock, 7 own); tMode / tR.. = HOURS
  uint8_t ext3;                   // [V36] AL2_EXT3 = btnPin is valid (older records: the default BUTTON_PIN of settings.h)
  int16_t btnPin;                 // [V36] GPIO of the push button (snooze / stop of the alarms, WiFi reset), -1 = none (web page System > Hardware)
  uint8_t ext4;                   // [FORK] AL2_EXT4 = indOff is valid (older records: indicators shown)
  uint8_t indOff;                 // [FORK] 1 = the A / R of the 16 x 16 plate that show an armed alarm / reminder are switched off (snooze blinking stays); 0 = shown
} al2;
#define AL2_EXT4 0x38
#define AL2_EXT3 0x37
#define AL2_EXT 0x35
#define AL2_EXT2 0x36
unsigned long alRingT0 = 0;       // millis() when the ringing started (rhythm of the buzzer)
int alBzStep = -1;                // last step (250 ms) of the rhythm / melody
int alScrollWord = -1;            // [V35] word (W_RAPPEL / W_ALARME) that blinks while the text of a ringing alarm / reminder scrolls (-1 = none)
#define AL_AUTO_MAX 3                // [V36] number of automatic snoozes of an alarm nobody stopped, then it stops by itself
uint8_t alAutoCnt = 0;            // [V36] automatic snoozes already done for the alarm that rings now
bool alAgain = false;             // [V36] the alarm rings AGAIN after a snooze: the word RAPPEL blinks too (besides ALARME)
int alBzIdx = -1;                 // [V35] entry whose sound plays right now (alarm: while it rings, reminder: during its pictures), -1 = none
bool alBzTestReq = false;         // "test the buzzer" from the web page (runs in alTick(), not in the web handler)
bool alIndReady = false;          // the buffer holds the picture of the clock (the A may fade / blink live)


bool layoutBig = false;       // false = standard panel (original letter plate) / French small 16 x 16 matrix, true = big panel (new letter positions) / French 11 x 11 plate
// [V18] French plates: layoutBig = true -> 11 x 11 matrix + 4 minute LEDs (LED 0..120, 121..124); layoutBig = false -> small 16 x 16 matrix (256 LEDs,
// progressive from the top left (LED = row * 16 + column, every row left -> right, see p16()), the 4 minute LEDs are the 4 corners of the matrix). Everything that is drawn pixel by pixel (texts, emojis, games)
// uses ledXY() with an 11 x 11 window, which sits PLATE16_X0 / PLATE16_Y0 LEDs away from the top left corner of the 16 x 16 matrix.
inline bool plate16() { return switchLangWeb == 3 && !layoutBig; }
inline int plateCols() { return plate16() ? 16 : 11; }
inline int matrixEnd() { return plate16() ? 256 : MINUTE_LED_BASE; }  // LEDs below this number belong to the letter matrix
inline int p16(int row, int col) { return row * 16 + col; }  // LED index on the 16 x 16 progressive matrix (row and col 0-based from top-left, left-to-right)
int minLed(int k) {
  if (plate16()) {
    static const int corner16[4] = { 0, 15, 255, 240 };  // Haut-Gauche, Haut-Droite, Bas-Droite, Bas-Gauche
    return corner16[k & 3];
  }
  return MINUTE_LED_BASE + (k & 3);
}




// ###########################################################################################################################################
// # French words for the 11 x 11 matrix (language 2):
// #
// # Front plate (line 0 = top, column 0 = left):
// #
// #   01234567890
// # 0 ILNESTRZERO
// # 1 DEUXPDOUZEJ
// # 2 QUATRETROIS
// # 3 NEUFUNESEPT
// # 4 HUITSIXCINQ
// # 5 MIDIXMINUIT
// # 6 ONZERHEURES
// # 7 MOINSGBDIXU
// # 8 JLETJQUARTE
// # 9 VINGT-CINQD
// #10 KETSUDEMIEB
// #
// # LED wiring (serpentine): LED 0 = line 0 / column 0 ("I" of IL), line 0 runs left -> right,
// # LED 11 = line 1 / column 10 ("J" of DEUXPDOUZEJ), line 1 runs right -> left, and so on.
// # LED 0..120 = matrix, LED 121..124 = the 4 minute LEDs (MINUTE_LED_BASE in settings.h).
// #
// # Every word is a line plus start and end column. The LEDs of a word are consecutive, so FR_SET() lights the LED range from start to end.
// #
// # French words for the 16 x 16 matrix (small plate, FR_TAB[1]): line and column are 0-based in the table (L13 C03 = { 12, 2, ... }).
// # Corners (*) = the 4 minute LEDs: L01 C01, L01 C16, L16 C16, L16 C01.
// #
// #     0123456789012345     (column - 1)
// # L01 *              *
// # L02  IPILBESTPZERO%    IP (C02-C03) IL (C04-C05) EST (C07-C09) ZERO (C11-C14) ° (C14) % (C15)   [V31] also the OTA progress bar (C02-C15)
// # L03  RAPPELFALARMEC    RAPPEL (C02-C07) ALARME (C09-C14) C (C15)  [V31] one free cell between the two words
// # L04  QDEUXRESETJNOK    DEUX (C03-C06) RESET (C07-C11) NOK (C13-C15) OK (C14-C15)  [V31] one free cell between RESET and NOK
// # L05  VQUATREYTROISZ    QUATRE (C03-C08) TROIS (C10-C14)
// # L06  HNEUFGUNENSEPT    NEUF (C03-C06) UNE (C08-C10) SEPT (C12-C15)
// # L07  KHUITCSIXLCINQ    HUIT (C03-C06) SIX (C08-C10) CINQ (C12-C15)
// # L08  AMIDIXPMINUITR    MIDI (C03-C06) DIX (C05-C07) MINUIT (C09-C14) NUIT (C11-C14)
// # L09  SONZETUHEURESA    ONZE (C03-C06) HEURE(S) (C09-C13/C14) S (C02)
// # L10  ECONFIGEWIFIMN    CONFIG (C03-C08) WIFI (C10-C13) E (C02)  [V31]
// # L11  BMOINSETLEDIXM    MOINS (C03-C07) ET (C08-C09) LE (C10-C11) DIX (C12-C14) B (C02)
// # L12  TIMERCKM3L0TTY    TIMER (C02-C06) KM3L0TT (C08-C14)  [V31] swapped with L14
// # L13  OQUARTZUDEMIEV    QUART (C03-C07) DEMI(E) (C10-C13/C14)  [V30] swapped
// # L14  TMESSAGESINFOP    MESSAGE(S) (C03-C09/C10) INFO (C11-C14)  [V31] swapped with L12
// # L15  AFVINGT-CINQHR    A = alarm indicator (C02) VINGT (C04-C08) VINGT-CINQ (C04-C13) CINQ (C10-C13)  [V31]   R = reminder indicator (C15) [V45] (was W)
// # L16 *              *
// #
// # LED numbering: progressive, LED = line * 16 + column (0-based from the top left, every line runs left -> right, see p16()).
// # Every word is again a line plus start and end column; the 16 x 16 words are in FR_TAB[1] below.
// ###########################################################################################################################################

#define FR_COLS 11

// LED number of a field (line, column): 11 x 11 plate or (small plate, FR_TAB[1]) 16 x 16 matrix, both serpentine from the top left
#define FR_LED(row, col) frLed((row), (col))
inline int frLed(int row, int col) {
  return plate16() ? p16(row, col) : (row * FR_COLS + (((row % 2) == 0) ? col : (FR_COLS - 1 - col)));
}

// Switch a word on / off (setLED / setLEDHour are defined below)
#define FR_SET(w, on) setLED(FR_LED((w).row, (w).c0), FR_LED((w).row, (w).c1), (on))
#define FR_SET_HOUR(w, on) setLEDHour(FR_LED((w).row, (w).c0), FR_LED((w).row, (w).c1), (on))
#define FR_LETTER(row, col, on) setLED(FR_LED((row), (col)), FR_LED((row), (col)), (on))

// Word table: [0] = 11 x 11 plate (big), [1] = 16 x 16 matrix (small, see the letter plan below). The words are the same on both plates.
enum FrId {
  W_IL, W_EST, W_MOINS, W_ET, W_LE, W_HEURE, W_HEURES,
  W_CINQ, W_DIX, W_QUART, W_VINGT, W_VINGT_CINQ, W_DEMI, W_DEMIE, W_MIDI, W_MINUIT,
  W_H1, W_H2, W_H3, W_H4, W_H5, W_H6, W_H7, W_H8, W_H9, W_H10, W_H11,  // UNE .. ONZE
  // Mots spéciaux & extras de la matrice 16x16
  W_ZERO, W_DEG, W_C, W_NOK, W_ALARME, W_NUIT,  // [V31] W_NOK = was W_F, W_ALARME = was W_DOUZE (both were unused)
  W_CONFIG, W_WIFI, W_RESET, W_IP, W_RAPPEL, W_INFO, W_MESSAGE, W_P, W_TIMER, W_KM3L0TT,  // [V31] W_TIMER = was W_JOUR (unused)
  W_SEB_S, W_SEB_E, W_SEB_B,
  W_PCT,  // % sign (16 x 16 only)
  W_MESSAGES,  // [V24] MESSAGES (16 x 16 only)
  W_OK,        // [V31] OK = the last two letters of NOK (16 x 16 only)
  W_ALARM_A,   // [V31] the A in the bottom left corner = alarm indicator (16 x 16 only)
  W_RAPPEL_R,  // [V45] the R at the bottom right (L15 C15) = reminder indicator (16 x 16 only; [V35] it was the R of RAPPEL)
  W_OTABAR,    // [V31] OTA progress bar: one line of LEDs, the bar grows from c0 to c1 (16 x 16 only)
  W_COUNT
};

const FrWord FR_TAB[2][W_COUNT] = {
  {  // [0] Plaque 11 x 11 (grande plaque)
    { 0, 0, 1 }, { 0, 3, 5 }, { 7, 0, 4 }, { 8, 2, 3 }, { 8, 1, 2 }, { 6, 5, 9 }, { 6, 5, 10 },
    { 9, 6, 9 }, { 7, 7, 9 }, { 8, 5, 9 }, { 9, 0, 4 }, { 9, 0, 9 }, { 10, 5, 8 }, { 10, 5, 9 }, { 5, 0, 3 }, { 5, 5, 10 },
    { 3, 4, 6 }, { 1, 0, 3 }, { 2, 6, 10 }, { 2, 0, 5 }, { 4, 7, 10 }, { 4, 4, 6 }, { 3, 7, 10 }, { 4, 0, 3 }, { 3, 0, 3 }, { 5, 2, 4 }, { 6, 0, 3 },
    // Mots spéciaux 16x16 (inactifs sur 11x11)
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 6, 10, 10 }, { 8, 10, 10 }, { 10, 10, 10 }, { 0, 0, 0 }, { 0, 0, 0 },
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }  // [V31] W_OK, W_ALARM_A, [V35] W_RAPPEL_R, W_OTABAR (16 x 16 only)
  },
  {  // [1] Matrice 16 x 16 : ligne = L - 1, colonne = C - 1
    { 1, 3, 4 },    // W_IL         (L02 C04-C05)
    { 1, 6, 8 },    // W_EST        (L02 C07-C09)
    { 10, 2, 6 },   // W_MOINS      (L11 C03-C07)
    { 10, 7, 8 },   // W_ET         (L11 C08-C09)
    { 10, 9, 10 },  // W_LE         (L11 C10-C11)  [V24]
    { 8, 8, 12 },   // W_HEURE      (L09 C09-C13)
    { 8, 8, 13 },   // W_HEURES     (L09 C09-C14)
    { 14, 9, 12 },  // W_CINQ       (L15 C10-C13)
    { 10, 11, 13 }, // W_DIX        (L11 C12-C14)  [V24]
    { 12, 2, 6 },   // W_QUART      (L13 C03-C07)  [V30] swapped with DEMIE
    { 14, 3, 7 },   // W_VINGT      (L15 C04-C08)
    { 14, 3, 12 },  // W_VINGT_CINQ (L15 C04-C13)
    { 12, 9, 12 },  // W_DEMI       (L13 C10-C13)  [V30]
    { 12, 9, 13 },  // W_DEMIE      (L13 C10-C14)  [V30]
    { 7, 2, 5 },    // W_MIDI       (L08 C03-C06)
    { 7, 8, 13 },   // W_MINUIT     (L08 C09-C14)
    { 5, 7, 9 },    // W_H1 UNE     (L06 C08-C10)
    { 3, 2, 5 },    // W_H2 DEUX    (L04 C03-C06)
    { 4, 9, 13 },   // W_H3 TROIS   (L05 C10-C14)
    { 4, 2, 7 },    // W_H4 QUATRE  (L05 C03-C08)
    { 6, 11, 14 },  // W_H5 CINQ    (L07 C12-C15)
    { 6, 7, 9 },    // W_H6 SIX     (L07 C08-C10)
    { 5, 11, 14 },  // W_H7 SEPT    (L06 C12-C15)
    { 6, 2, 5 },    // W_H8 HUIT    (L07 C03-C06)
    { 5, 2, 5 },    // W_H9 NEUF    (L06 C03-C06)
    { 7, 4, 6 },    // W_H10 DIX    (L08 C05-C07)
    { 8, 2, 5 },    // W_H11 ONZE   (L09 C03-C06)
    // Mots spéciaux & extras
    { 1, 10, 13 },  // W_ZERO       (L02 C11-C14)
    { 1, 13, 13 },  // W_DEG (°)    (L02 C14)
    { 2, 14, 14 },  // W_C          (L03 C15)
    { 3, 12, 14 },  // W_NOK        (L04 C13-C15)  [V31] was W_F
    { 2, 8, 13 },   // W_ALARME     (L03 C09-C14)  [V31] was W_DOUZE
    { 7, 10, 13 },  // W_NUIT       (L08 C11-C14)
    { 9, 2, 7 },    // W_CONFIG     (L10 C03-C08)  [V31]
    { 9, 9, 12 },   // W_WIFI       (L10 C10-C13)  [V31]
    { 3, 6, 10 },   // W_RESET      (L04 C07-C11)  [V31] shifted left: C12 stays free between RESET and NOK
    { 1, 1, 2 },    // W_IP         (L02 C02-C03)
    { 2, 1, 6 },    // W_RAPPEL     (L03 C02-C07)  [V31] shifted left: C08 stays free between RAPPEL and ALARME
    { 13, 10, 13 }, // W_INFO       (L14 C11-C14)  [V31]
    { 13, 2, 8 },   // W_MESSAGE    (L14 C03-C09)  [V31]
    { 13, 14, 14 }, // W_P          (L14 C15)      [V31]
    { 11, 1, 5 },   // W_TIMER      (L12 C02-C06)  [V31] was W_JOUR
    { 11, 7, 13 },  // W_KM3L0TT    (L12 C08-C14)  [V31]
    { 8, 1, 1 },    // W_SEB_S      (L09 C02)
    { 9, 1, 1 },    // W_SEB_E      (L10 C02)
    { 10, 1, 1 },   // W_SEB_B      (L11 C02)
    { 1, 14, 14 },  // W_PCT (%)    (L02 C15)
    { 13, 2, 9 },   // W_MESSAGES   (L14 C03-C10)  [V31]
    { 3, 13, 14 },  // W_OK         (L04 C14-C15)  [V31]
    { 14, 1, 1 },   // W_ALARM_A    (L15 C02)      [V31]
    { 14, 14, 14 }, // W_RAPPEL_R   (L15 C15)      [V45] the R at the bottom right (was the R of RAPPEL, L03 C02)
    { 1, 1, 14 }    // W_OTABAR     (L02 C02-C15)  [V31]
  }
};

inline const FrWord& frW(int id) { return FR_TAB[plate16() ? 1 : 0][id]; }
#define FR_IL frW(W_IL)
#define FR_EST frW(W_EST)
#define FR_MOINS frW(W_MOINS)
#define FR_ET frW(W_ET)
#define FR_LE frW(W_LE)
#define FR_HEURE frW(W_HEURE)
#define FR_HEURES frW(W_HEURES)
#define FR_CINQ frW(W_CINQ)
#define FR_DIX frW(W_DIX)
#define FR_QUART frW(W_QUART)
#define FR_VINGT frW(W_VINGT)
#define FR_VINGT_CINQ frW(W_VINGT_CINQ)  // VINGT-CINQ with the hyphen, one word
#define FR_DEMI frW(W_DEMI)              // DEMI without the E (no longer used for the time, kept for the word table)
#define FR_DEMIE frW(W_DEMIE)            // "midi et demie", "minuit et demie", "trois heures et demie"
#define FR_MIDI frW(W_MIDI)
#define FR_MINUIT frW(W_MINUIT)
#define FR_HOURS_AT(h) frW(W_H1 + (h) - 1)  // h = 1..11

#if defined(ESP32)
SET_LOOP_TASK_STACK_SIZE(24 * 1024);
#endif


#if defined(ESP32)
// Adafruit NeoPixel puts the whole RMT buffer for the LEDs (125 LEDs: about 12 KB, 256 LEDs: about 25 KB) on the stack of the calling task,
// more than the default 8 KB of the Arduino loop task. The HTTPS connection to GitHub needs stack as well.
SET_LOOP_TASK_STACK_SIZE(40 * 1024);  // [V18] 256 LEDs (16 x 16 plate) need about 25 KB of RMT buffer
#endif


// ###########################################################################################################################################
// # Version number of the code:
// ###########################################################################################################################################
#define WC_VERSION_STR "V6.4.1.62"
const char* WORD_CLOCK_VERSION = WC_VERSION_STR;  // [V60] end of the update on the 16 x 16 plate: OK / NOK, then the result text, then RESET only if OK (reboot); no progress bar at the end; running text time based. [V59] version raised to V6.4.1.59 (texts of the update on the clock, result page of the local update). // [V58] countdown of the birthdays / special dates: texts in lower case, only for special dates (not for birthdays). [V57] SOS in Morse code (vibration pattern 12, buzzer sound 13). [V56] 12 vibration patterns, 8 more buzzer sounds, vibrator power + passive buzzer volume. [V55] optional VIBRATOR independent of the buzzer (own switch / pattern / GPIO, record vbRec). [V54] sunrise / sunset as a module of its own (Texts tab, own record ssRec, location shared with the night mode; codes %s / %S of the date template removed). [V53] date format "own text" with date codes (ISO week number ...). [V52] date format as text (web page Texts > Date: format list, e.g. Samedi 12 décembre 2026). [V51] double press of the button cancels the recall of alarms / reminders (RAPPEL + NOK); the buzzer of a reminder keeps playing while its text scrolls. [V49] light sensor: curve of the auto brightness read from lum.curve (exponent 1 / 1.5 / 2 / 3, default square). [V47] stopwatch paused: the digits blink faster (CHR_BLINK_MS). [V46] alarms / reminders: the snooze survives a save (once-only entries), the other A / R letter keeps fading during a snooze, RAPPEL / ALARME / INFO / MESSAGE / degree sign / C follow the rainbow per letter, the C no longer takes the colour of the last digit. [V45] 16 x 16 matrix V4: reminder indicator = the R at the bottom right (L15 C15, was the W); web page: stopwatch buttons centred, dice display dots / digits. [V44] web page: dice game (Play tab), same-size tiles, centred buttons; lamp mode on the 16 x 16 plate = 14 x 14 matrix + 4 corners. [V43] web page: new alarm / reminder = once, select Once / Recurring. [V42] web page: one save bar for everything (Extras sections included). [V41] GitHub update on the 16 x 16 plate: same display as the local update (text, INFO MESSAGE, progress bar, RESET + OK / NOK). [V40] local OTA update in the colour style of the clock (text, INFO MESSAGE, bar). [V39] switch "hide the A / R" (web page Extras > Alarms, al2Rec.indOff) + web preview in sync. [V38] rainbow on the texts, 16 x 16 thermometer. [V37] thermometer bulb + gauge, test buttons stop the texts. [V36] minutes colour, button pin on the web page, auto snooze. [V34] ALARMS and REMINDERS (web page Extras > Alarms, /api/alarm, button: short = snooze / 1 s = stop, optional buzzer BUZZER_PIN, the A of the 16 x 16 plate shows an armed alarm). [V33] stopwatch (web page Extras + /api/timer?cmd=chrono...), timer: bar on L14 / flash colour / own end text / minutes + seconds presets, version shown at startup, Christmas snow + New Year sparkles on the clock, Halloween pumpkin / ghost / bats, pumpkin emoji (16). [V32] OK / NOK at the end of the OTA update (local upload and GitHub update), "OK" flashes on the clock when a setting is saved on the web page, OK / NOK at the end of the WiFi configuration. [V31] 16 x 16 plate: INFO MESSAGE / KM3L0TT lines swapped (text window centred, PLATE16_Y0 = 2), new words RAPPEL ALARME / RESET NOK OK / CONFIG WIFI / TIMER / alarm A, OTA bar on the word table (top line). [V30] lowercase + accented letters in scrolling texts, Halloween greeting every 30 min, QUART / DEMIE swapped on the 16 x 16 plate. [V29] greetings: every 2 min from 00:00 to 00:14, then every 30 min. [V28] New Year greeting: fireworks also before the French text. [V25] "Try a time" slider of the web page now also shows the time on the clock. [V24] new 16 x 16 plate letter layout: LE / DIX (minutes) / QUART / DEMIE / INFO / MESSAGE moved, new word MESSAGES, OTA screen uses the word table. Older: [V17] merge: fork V6.2.0.8 + N1cls V6.4.1 (lamp mode, sun night mode, MQTT / Home Assistant, restart log) + French 11x11 plate with the Space Age font. Older:  [V16] update: 3 download attempts, no WiFi power saving, last error shown in the web page; free text up to 80 characters; letter Z fixed. Older: [V15] the ambient effect also runs on the scrolling texts (date, temperature, humidity, own text, boot text). Older: [V14] interval text (boot text 2), rainbow per word / per letter, random colour interval, ambient mode in the colour mode. Older: [V13] the text (name / number) of a notification can be switched on / off for EVERY app (23 types, was 6), see xtRec.ntfOff32 and showNotify(). Older: [V12] ten more app icons (Signal, Outlook, X, Facebook, LinkedIn, TikTok, Snapchat, Reddit, Calendar, Zoom). Older: [V11] new app icons (WhatsApp, Telegram, Gmail redrawn; Discord, Teams, Instagram, Slack, YouTube, Spotify, Messenger added; the type may be an app name). Older: [V10 FIX] hostname number (WordClock<n>) is applied at boot before the WiFi connects and the clock restarts after changing it. Older notes: was "V6.2.0.1". [V6 CHANGE 1] was "V6.1.0.5" - ONE firmware for the standard and the big panel (web page: System > Layout). Older notes: [V5 CHANGE 4] was "V6.1.0.4" - emojis, Christmas / New Year greetings, Play tab (games). Older notes: [V4 CHANGE 5] was "V6.1.0.3" - date separator setting. Older notes:  // [V3 CHANGE 4] was "V6.1.0.2" - must be exactly the GitHub release tag. V6.1.0.3 = fix: temperature / humidity / date timers (see V3 CHANGE 1-3).
// [V59] Marker inside the firmware file: the local update reads it from the uploaded .bin (otaScanVer) to show "Mise à jour vers vX.X.X.X" on the clock. Referenced by otaOwnVer(), so the linker keeps it.
const char WC_VER_MARK[] = "@WCVER=" WC_VERSION_STR ";";


// ###########################################################################################################################################
// # Old LED numbers (10 x 11 matrix of the original plate) -> LED numbers of the 11 x 11 matrix:
// # The update display (arrows) still uses the old numbers. While a LegacyLedMapGuard exists, setLED() converts them:
// # the old strip started at the top right, the new one starts at the top left, so every row is mirrored.
// ###########################################################################################################################################
int ledXY(int x, int y);
bool legacyLedMap = false;
struct LegacyLedMapGuard {
  LegacyLedMapGuard() { legacyLedMap = true; }
  ~LegacyLedMapGuard() { legacyLedMap = false; }
};
static inline int legacyLedIdx(int n) {
  if (legacyLedMap && n >= 0 && n < 110) {
    if (plate16()) return ledXY(10 - (n % 11), 10 - (n / 11));  // 16 x 16 plate: through the 11 x 11 window
    return (n / 11) * 11 + 10 - (n % 11);
  }
  return n;
}


// ###########################################################################################################################################
// # Declartions and variables used in the functions:
// ###########################################################################################################################################
// [V22] The brightness is no longer written into the pixel buffer (Adafruit setBrightness() rescales the buffer in place and loses precision:
// at brightness 2..5 every change shifted the colours until the next redraw). The buffer now always holds the FULL colours; show() applies the
// brightness on the way out (copy -> scale -> send -> restore). A brightness change is therefore lossless and can be done in real time.
class WCPixels : public Adafruit_NeoPixel {
 public:
  using Adafruit_NeoPixel::Adafruit_NeoPixel;
  uint8_t briReq = 255;  // brightness requested by the clock program (0 = off .. 255)
  float fine = 0;        // precise (fractional) value of the auto brightness ...
  int fineFor = -1;      // ... valid while briReq equals this integer (-1 = none)
  // [V35] "Overlay" LEDs (the A / R / words of the alarms): written by show() AFTER the brightness of the clock has been applied, with their own absolute
  // value (0..255 per colour, fractions allowed). So their intensity does not depend on the brightness of the clock, and a fade has the full 8 bit resolution:
  // the fraction is dithered over the pictures (error feedback). They are only lit while the display is on (briReq > 0).
  struct Ovl { int16_t led; float v[3]; float err[3]; };
  Ovl ovl[16] = {};
  uint8_t ovlN = 0;
  bool ovlDither = false;  // [V36] true only while the A / R fade: a steady A / R is NOT dithered (no flicker at very low intensity)
  void ovlClear() { ovlN = 0; }  // the dither errors are kept (the same LEDs come back in the same order)
  void ovlSet(int led, float r, float g, float b) {  // led = physical LED number
    if (led < 0 || led >= (int)numPixels()) return;
    for (uint8_t i = 0; i < ovlN; i++)
      if (ovl[i].led == led) { ovl[i].v[0] = r; ovl[i].v[1] = g; ovl[i].v[2] = b; return; }
    if (ovlN >= 16) return;
    ovl[ovlN].led = (int16_t)led;
    ovl[ovlN].v[0] = r; ovl[ovlN].v[1] = g; ovl[ovlN].v[2] = b;
    ovlN++;
  }
  // [V36] At very low intensity (1..5 %) the three channels used to be rounded / dithered independently: the colour changed (hue) and the LED crackled.
  // Now the STRONGEST channel is quantised (steady: rounded, at least 2 so that the ratio can still be shown; fading: dithered with error feedback)
  // and the other channels follow it with the same ratio, so the hue stays the same whatever the intensity.
  void ovlApply() {
    for (uint8_t i = 0; i < ovlN; i++) {
      float m = max(ovl[i].v[0], max(ovl[i].v[1], ovl[i].v[2]));
      uint8_t o[3] = { 0, 0, 0 };
      if (m > 0.0f) {
        if (m > 255.0f) m = 255.0f;
        int q;
        if (ovlDither) {
          float a = ovl[i].err[0] + m;
          q = (int)a;
          ovl[i].err[0] = a - (float)q;
        } else {
          q = (m < 0.5f) ? 0 : (int)(m + 0.5f);
          if (q == 1 && m >= 0.5f) q = 2;
        }
        if (q > 255) q = 255;
        if (q > 0) {
          const float sc = (float)q / m;
          for (int c = 0; c < 3; c++) {
            float x = ovl[i].v[c] * sc + 0.5f;
            if (x > 255.0f) x = 255.0f;
            o[c] = (uint8_t)x;
          }
        }
      }
      Adafruit_NeoPixel::setPixelColor(ovl[i].led, o[0], o[1], o[2]);
    }
  }
  void setBrightness(uint8_t b) { briReq = b; }  // the base class stays at full brightness (its buffer is never rescaled)
  uint8_t getBrightness() const { return briReq; }
  float outFactor() const {  // 0..1, same scale as Adafruit: (b + 1) / 256, 0 = off
    if (briReq == 0) return 0.0f;
    float eb = (fineFor == (int)briReq) ? fine : (float)briReq;
    float k = (eb + 1.0f) / 256.0f;
    return k > 1.0f ? 1.0f : k;
  }
  void show() {
    const float k = outFactor();
    const bool ov = (ovlN > 0 && briReq > 0);  // [V35] overlay LEDs (A / R / words of the alarms)
    if (k >= 0.9999f && !ov) { Adafruit_NeoPixel::show(); return; }
    static uint8_t bk[NUMPIXELS * 3];
    uint8_t *buf = getPixels();
    const int n = min((int)numPixels(), (int)NUMPIXELS) * 3;
    memcpy(bk, buf, n);
    if (k < 0.9999f)
      for (int i = 0; i < n; i++) buf[i] = (uint8_t)(buf[i] * k + 0.5f);
    if (ov) ovlApply();
    Adafruit_NeoPixel::show();
    memcpy(buf, bk, n);
  }
};
WCPixels pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);  // LED strip settings (the pin can be changed on the configuration page)

// [V2 CHANGE 3] LED_ROW_MIRROR: the whole code works with the LED numbering of the original build (top row runs from RIGHT to LEFT, then snake).
// 1 = the strip was soldered the other way round (top row starts at the LEFT side) -> every row is mirrored when the pixel is written.
// 0 = original wiring (top row starts at the RIGHT side).
// [V6 CHANGE 2] No longer a #define: runtime settings (layRec, web page System > Layout), loaded in readEEPROM() / applyLay().
bool ledMirror = false;       // true = every row of the matrix is mirrored when the pixel is written
uint16_t maxCurrentMA = 0;    // automatic current limit in mA, 0 = off
inline int L(int bigLed, int stdLed) { return layoutBig ? bigLed : stdLed; }  // LED number depending on the panel layout

inline int physLED(int i) {
  if (ledMirror && i >= 0 && i < matrixEnd()) {  // only the letter matrix, the 4 minute LEDs of the 11 x 11 plate are not mirrored
    const int w = plateCols();
    int row = i / w;
    return row * w + w - 1 - (i - row * w);
  }
  return i;
}
// [V2 CHANGE 3] setPx() replaces every pixels.setPixelColor() call in this file, so that the row mirroring is applied in ONE place.
inline void setPx(int i, uint32_t color) {
  pixels.setPixelColor(physLED(i), color);
}
inline void setPx(int i, uint8_t r, uint8_t g, uint8_t b) {
  pixels.setPixelColor(physLED(i), r, g, b);
}

// [V2 CHANGE 4] MAX_LED_CURRENT_MA: automatic current limit. Before every update the clock estimates the current of all LEDs (about 20 mA per color
// channel at full value, 1 mA idle per LED, 114 LEDs all white = approx. 7 A). If the estimate is above the limit, the brightness of all
// LEDs is reduced by the same factor for this update only (the colors stay the same). 0 = limit off.
// Choose it a bit below the rating of your power supply (e.g. 3000 for a 5 V / 4 A supply).
// [V6 CHANGE 2] maxCurrentMA (see above) replaces the old #define MAX_LED_CURRENT_MA.

// [V2 CHANGE 4] showLimited() replaces every pixels.show() call in this file (the limit is applied in ONE place).
// [V15 CHANGE 1] ambText = a scrolling text is being drawn: showLimited() lets the ambient effect colour this frame (ambTextHook(), defined with the other ambient code).
bool ambText = false;
// [FORK] Christmas colour for ALL texts: xmasText = a text is drawn now while the Christmas colour of the time is active (set by AmbTextScope / XmasTextScope).
// setLED() then colours every unit (txtUnit) with xmasColorFor(). Defined here because AmbTextScope (below) needs it.
bool xmasText = false;
bool xmasTimeOn();
// [V38] Rainbow "per word": colour unit of the pixels drawn now by a text function. -1 = the whole text has ONE colour; >= 0 = every unit (digit, IP character, word
// INFO / unit sign ...) has its own colour (hue = base + unit * golden angle, so neighbours always differ). See setLED().
// [V38] LEDs that the ambient effect must NOT recolour (physical index): the temperature / humidity gauge keeps its own colours. Cleared by dunkel().
bool ambKeep[NUMPIXELS];
inline void setPxKeep(int i, uint32_t color) {
  setPx(i, color);
  const int ph = physLED(i);
  if (ph >= 0 && ph < NUMPIXELS) ambKeep[ph] = true;
}
int txtUnit = -1;
int txtUnitBase = 0;          // first unit number of the digits (the unit sign after the number continues the numbering)
bool txtDigitsMulti = false;  // temperature / humidity: every digit its own colour
struct DigitsScope {          // set in showCurrentTemp() / showCurrentHumidity(), cleared automatically
  DigitsScope() { txtDigitsMulti = true; txtUnitBase = 0; }
  ~DigitsScope() { txtDigitsMulti = false; txtUnitBase = 0; txtUnit = -1; }
};
bool ambHold = false;  // [V38] true while ambTextTick() repaints the SAME text picture: ambTextHook() keeps ambBase (the buffer already holds the recoloured picture)
void ambTextHook();
void ambTextTick();
struct AmbTextScope {  // set at the start of a text function, cleared automatically when it ends (also at an early return)
  AmbTextScope() { ambText = true; xmasText = xmasTimeOn(); }  // [FORK] every scrolling text follows the Christmas colour too
  ~AmbTextScope() { ambText = false; xmasText = false; }
};

void showLimited() {
  ambTextHook();  // [V15 CHANGE 1] only does something while a scrolling text runs in ambient mode
  if (maxCurrentMA > 0) {
  uint8_t *buf = pixels.getPixels();
  const int numLeds = pixels.numPixels();
  const int numBytes = numLeds * 3;
  uint32_t sum = 0;
  for (int i = 0; i < numBytes; i++) sum += buf[i];
  const float kb = pixels.outFactor();  // [V22] the buffer holds full colours, the brightness is applied by show(): estimate with it
  const float sumS = (float)sum * kb;
  float estimate = sumS * 20.0f / 255.0f + numLeds;  // estimated current in mA
  if (estimate > maxCurrentMA && sum > 0) {
    static uint8_t backup[NUMPIXELS * 3];
    memcpy(backup, buf, numBytes);
    float factor = ((float)maxCurrentMA - numLeds) * 255.0f / 20.0f / sumS;
    if (factor < 0.0f) factor = 0.0f;
    for (int i = 0; i < numBytes; i++) buf[i] = (uint8_t)(buf[i] * factor);
    pixels.show();
    memcpy(buf, backup, numBytes);  // restore: the next update starts again with the unlimited values
    return;
  }
  }
  pixels.show();
}
RTC_DS3231 rtc;                                                                      // rtc communication object
unsigned long lastRequest = 0;                                                       // Variable to control RTC requests: millis() when the time was last read from the RTC
Adafruit_HTU21DF htu = Adafruit_HTU21DF();  // GY-21 / HTU21D communication object (temperature & humidity)
int htuStarted = 0;                          // Variable to control whether the HTU21D has been initialized
String bootText1 = DEFAULT_BOOTTEXT1;        // 1st scrolling text shown at boot (configurable via web page)
String bootText2 = DEFAULT_BOOTTEXT2;        // 2nd scrolling text shown at boot (configurable via web page)
bool triggerShowDateNow = false;             // Flag set by the "Show now" button on the web page - Date
bool triggerShowTempNow = false;             // Flag set by the "Show now" button on the web page - Temperature
bool triggerShowHumidityNow = false;         // Flag set by the "Show now" button on the web page - Humidity
bool triggerShowSunNow = false;              // [V54] Flag set by the "Show now" button on the web page - Sunrise / sunset
int rtcStarted = 0;                                                                  // Variable to control whether RTC has been initialized
bool rtcTimeValid = false;                                                           // RTC holds a usable time (battery ok)
enum rtcReadResults { RTC_READ_NONE, RTC_READ_OK, RTC_READ_LOSTPOWER, RTC_READ_INVALID, RTC_READ_MISSING };
uint8_t rtcLastRead = RTC_READ_NONE;                                                 // Result of the last rtcReadTime()
uint8_t rtcStartRead = RTC_READ_NONE;                                                // Result at startup: stays visible after the NTP time repaired the RTC
bool timeValid = false;                                                              // The clock knows the time (NTP, RTC or set on the configuration page)
const time_t MIN_VALID_TIME = 1704067200;                                            // 2024-01-01 - anything earlier means "time not set yet"
volatile bool ntpSyncPending = false;                                                // Set by the NTP callback, handled in handleTime()
unsigned long lastNtpSync = 0;                                                       // millis() of the last successful NTP sync (0 = never)
int delayval = 250;                                                                  // delay in milliseconds
int iYear, iMonth, iDay, iHour, iMinute, iSecond, iWeekDay;                          // variables for RTC-module read time:
String timeZone = DEFAULT_TIMEZONE;                                                  // Time server settings
String ntpServer = DEFAULT_NTP_SERVER;                                               // Time server settings
String UpdatePath = "-";                                                             // Update via Hostname
String UpdatePathIP = "-";                                                           // Update via IP-address
ESP8266HTTPUpdateServer httpUpdater;                                                 // Update server
std::unique_ptr<ESP8266WebServer> server1;                                           // REST function web server
WiFiManager wifiManager;                                                             // WiFi Manager (setup hotspot "WordClock")
unsigned long wifiUpSince = 0;  // [FIX] millis() of the last WiFi connection (0 = never): after 20 s without time the clock shows HEURE + NOK
bool portalActive = false;                                                           // WiFi Manager setup hotspot is open
bool servicesStarted = false;                                                        // Configuration page, REST and update functions are running
bool wasConnected = false;                                                           // WiFi state of the last loop pass
bool ipShown = false;                                                                // IP-address was shown after the first connection
bool rndDone = false;  // [V14 CHANGE 3] random colour: a colour was drawn since start / since the mode was switched on

// Start log for the analysis of restarts (System tab): kept in memory that survives a restart, but not a power cut.
// Nothing here changes the behavior of the clock, it only records what happened.
enum bootStages { STAGE_NONE, STAGE_SETUP, STAGE_LEDTEST, STAGE_WIFI, STAGE_SERVICES, STAGE_SHOWIP, STAGE_RUN, STAGE_RTC, STAGE_PING, STAGE_UPDATE };
struct bootLogRec {
  uint32_t magic;   // BOOT_MAGIC if the record is valid
  uint32_t boots;   // Starts since the power was switched on
  uint32_t upSec;   // Seconds since the start, updated with every loop pass
  uint32_t stage;   // What the clock was doing (bootStages)
};
const uint32_t BOOT_MAGIC = 0x57434231;  // "WCB1"
#if defined(ESP32)
RTC_NOINIT_ATTR bootLogRec bootLog;      // RTC memory, not initialized at a restart
#else
bootLogRec bootLog;                      // Copy of the record in the RTC user memory
const uint32_t BOOT_RTC_OFFSET = 40;     // In 4 byte blocks; the first 32 blocks are used by OTA updates
#endif
bool prevRunKnown = false;               // The clock restarted without a power cut: the values of the run before are known
uint32_t prevRunSec = 0;                 // How long the run before lasted
uint32_t prevRunStage = STAGE_NONE;      // What the clock was doing when the run before ended
int lastColorMinute = -1;                                                            // Minute of the last random colors (RainBow variants)
uint32_t rainbowSeed = 0;                                                            // RainBow variant 1: random colors of the words, new every minute
int simClockMin = -1;               // [V25] "Try a time" of the web page: minutes after midnight shown on the clock, -1 = real time
unsigned long simClockUntil = 0;    // [V25] the test ends by itself 5 minutes after the last slider move
int rainbowWordNr = -1;                                                              // RainBow variant 1: number of the word set by showCurrentTime(), -1 = not in showCurrentTime()
uint16_t rainbowWordHues[16];                                                        // RainBow variant 1: colors of the words set before in this minute
int PING_ATTEMPTSIP1 = PING_TIMEOUTNUM;                                              // 1st IP-addres attempts of missed PING requests
int PING_ATTEMPTSIP2 = PING_TIMEOUTNUM;                                              // 2nd IP-addres attempts of missed PING requests
int PING_ATTEMPTSIP3 = PING_TIMEOUTNUM;                                              // 3rd IP-addres attempts of missed PING requests
bool PingStatusIP1 = true;                                                           // Status flag 1st IP-address - PING function
bool PingStatusIP2 = true;                                                           // Status flag 2nd IP-address - PING function
bool PingStatusIP3 = true;                                                           // Status flag 3rd IP-address - PING function
bool LEDsON = true;                                                                  // Global flag to turn LEDs on or off - Used for the PING function
bool RESTmanLEDsON = true;                                                           // Global flag to turn LEDs manually on or off - Used for the REST function
bool UpdateAvailable = false;                                                        // Global flag to check for avaiable updates
String AvailableVersion = "-";                                                       // Global string to check for avaiable updates
bool NightModeActive = false;                                                        // Global flag to track if Night Mode is currently active - used for PING function
bool lampMode = false;                                                               // Lamp mode: all LEDs on in the set color (switched on the configuration page, not stored)


// ###########################################################################################################################################
// # Parameter record to store to the EEPROM of the ESP:
// ###########################################################################################################################################
struct parmRec {
  int pRed;
  int pGreen;
  int pBlue;
  int pIntensity;
  int pIntensityNight;
  int pShowDate;
  char pdisplayonmaxMO;
  char pdisplayonminMO;
  char pdisplayonmaxTU;
  char pdisplayonminTU;
  char pdisplayonmaxWE;
  char pdisplayonminWE;
  char pdisplayonmaxTH;
  char pdisplayonminTH;
  char pdisplayonmaxFR;
  char pdisplayonminFR;
  char pdisplayonmaxSA;
  char pdisplayonminSA;
  char pdisplayonmaxSU;
  char pdisplayonminSU;
  int pdisplayoff;
  int puseNightLEDs;
  int puseupdate;
  int puseresturl;
  int ppowersupply;
  int puseledtest;
  int pusesetwlan;
  int puseshowip;
  int pswitchRainBow;
  int pswitchLangWeb;
  int pswitchLEDOrder;
  int puseCustomMinuteOrder;
  int pMinuteOrder1;
  int pMinuteOrder2;
  int pMinuteOrder3;
  int pMinuteOrder4;
  int pwchostnamenum;
  int pDCWFlag;
  int puseRTC;
  int pBlinkTime;
  int pPING_IP_ADDR1_O1;
  int pPING_IP_ADDR1_O2;
  int pPING_IP_ADDR1_O3;
  int pPING_IP_ADDR1_O4;
  int pPING_IP_ADDR2_O1;
  int pPING_IP_ADDR2_O2;
  int pPING_IP_ADDR2_O3;
  int pPING_IP_ADDR2_O4;
  int pPING_IP_ADDR3_O1;
  int pPING_IP_ADDR3_O2;
  int pPING_IP_ADDR3_O3;
  int pPING_IP_ADDR3_O4;
  int pPING_TIMEOUTNUM;
  int pPING_DEBUG_MODE;
  int pPING_USEMONITOR;
  int pDEspecial1;
  char pTimeZone[50];
  char pNTPServer[50];
  int pShowDateIntervalSec;
  int pUseHTU21;
  int pShowTemp;
  int pShowTempIntervalSec;
  int pShowHumidity;
  int pShowHumidityIntervalSec;
  int pUseBootText;
  char pBootText1[21];
  char pBootText2[21];
  int pCheckSum;  // This checkSum is used to find out whether we have valid parameters
} parameter;


// ###########################################################################################################################################
// # Hardware settings (GPIO pins), stored behind the parameter record so that the existing settings stay valid.
// # They can be changed on the configuration page (System -> Hardware) and are kept during updates.
// ###########################################################################################################################################
struct hwRec {
  uint32_t magic;
  int16_t ledPin;  // LED strip data
  int16_t sdaPin;  // RTC SDA
  int16_t sclPin;  // RTC SCL
  uint8_t rtcUtc;  // 1 = the RTC holds UTC (V6.1.0 and newer), 0 = local time (older versions)
  uint8_t reserved;
} hw;
#define HW_MAGIC 0x57434831UL  // "WCH1"
#define HW_OFFSET (((sizeof(parameter) + 3) / 4) * 4)
// ###########################################################################################################################################
// # [TEXT STYLES] Settings of the floating texts (date / temperature / humidity), stored behind the hardware record so that all
// # existing settings stay valid. Configured on the web page (tab "Floating texts").
// ###########################################################################################################################################
struct txtRec {
  uint32_t magic;
  uint8_t dateStyle;  // 0 = scroll, 1 = scroll with stops, 2 = fixed pages
  uint8_t tempStyle;  // 0 = scroll, 1 = scroll with stops, 2 = compact (small number + small unit), 3 = compact + colour bar  [V2: was 2 = two-line]
  uint8_t humStyle;   // same as tempStyle (0..3)
  uint8_t tempDec;    // 1 = temperature with one decimal (scroll styles)
  uint8_t dateYear;   // 1 = show the year
  uint8_t dateSep;    // [V4 CHANGE 1] date separator in the scroll style: 0 = ".", 1 = ",", 2 = "-", 3 = "/" (was a reserved byte, so old EEPROM data stays valid = 0 = ".")
  uint8_t dateFmt;    // [V52] date format: 0 = numeric (DD.MM.YYYY with dateSep), 1 = weekday + day + month + year (Samedi 12 décembre 2026), 2 = day + month + year (12 décembre 2026), 3 = short weekday + day + short month + year (Sam 12 déc 2026), 4 = [V53] own text with date codes (template in dfCfg.tpl; empty = day + month name, 12 décembre). Was a reserved byte (always 0): old EEPROM data stays valid = numeric
  uint8_t reserved1;
  uint16_t dateSpeed;  // milliseconds per column (smaller = faster)
  uint16_t tempSpeed;
  uint16_t humSpeed;
  uint16_t holdMs;  // time a stopped group / page stays on the display
} txt;
#define TXT_MAGIC 0x57435431UL  // "WCT1"
#define TXT_OFFSET (HW_OFFSET + ((sizeof(hwRec) + 3) / 4) * 4)
// ###########################################################################################################################################
// # [V5 CHANGE 1+2] Settings of the emojis and the holiday greetings, stored behind the floating text record (own magic number,
// # so all older settings stay valid). Configured on the web page (tab "Emojis").
// ###########################################################################################################################################
struct fxRec {
  uint32_t magic;
  uint8_t emojiOn;        // 1 = show an emoji every emojiIntSec seconds
  uint8_t emojiMode;      // 0 = in order, 1 = random
  uint8_t greetOn;        // 1 = Christmas / New Year / Halloween greeting
  uint8_t customUsed;     // bit 0..3 = custom emoji slot is filled
  uint16_t emojiIntSec;   // interval in seconds
  uint16_t emojiMask;     // bit 0..11 = built-in emoji selected, bit 12..15 = custom emoji selected
  uint8_t custom[4][196]; // custom emojis, RGB332, row by row from the top left (10 rows x 11, French big plate: 11 x 11, French small plate: 14 x 14)
} fx;
#define FX_MAGIC 0x57434631UL  // "WCF1"
#define FX_OFFSET (TXT_OFFSET + ((sizeof(txtRec) + 3) / 4) * 4)

// ###########################################################################################################################################
// # [V6 CHANGE 1] Panel layout, row mirroring and current limit (web page: System > Layout). Own record with own magic number behind the fxRec.
// ###########################################################################################################################################
struct layRec {
  uint32_t magic;
  uint8_t layout;    // 0 = standard panel, 1 = big panel
  uint8_t mirror;    // 1 = mirror the rows (strip soldered the other way round)
  uint16_t maxMA;    // current limit in mA, 0 = off
} lay;
#define LAY_MAGIC 0x57434C31UL  // "WCL1"
#define LAY_OFFSET (FX_OFFSET + ((sizeof(fxRec) + 3) / 4) * 4)


// ###########################################################################################################################################
// # [V7 CHANGE 1] Extras: password, hotspot password, API key, birthdays, ambient mode. Own record with own magic number behind the layRec.
// ###########################################################################################################################################
struct bdayRec {
  uint8_t used, d, m, kind;  // kind: 0 = birthday (greeting + name), 1 = special date (only the text)
  char name[13];
};
struct xtRec {
  uint32_t magic;
  char pass[33];     // password of the web page / API / update page (user "admin"), empty = no protection
  char apPass[33];   // password of the "WordClock" setup hotspot (min. 8 characters), empty = open hotspot
  char token[17];    // API key for MacroDroid (/api/notify, /api/timer)
  uint8_t ambMode;   // 0 = off, 1 = fire, 2 = aurora, 3 = breathing, 4 = sun (warm / dim at night), 5 = ocean, 6 = candle, 7 = rainbow wave, 8 = sparkle, 9 = sunset
  uint8_t bdayOn;
  uint8_t bdayEvery; // repeat interval in units of 15 minutes ([V58] 1..24 = up to 6 h)
  uint8_t ntfOff;    // [V8] bit set = no text (name) for that notification type: 0 WhatsApp, 1 call, 2 SMS, 3 mail, 4 Telegram, 5 bell
  float lat, lon;
  bdayRec bday[16];
  uint8_t pomoWork, pomoBrk, pomoLng, tmrFlash;  // [V9] pomodoro minutes: work / short break / long break (appended at the END, old records stay valid); [V33] tmrFlash = end-of-timer flash colour (was the unused pad byte, see tmrFlashColor())
  // [V13 CHANGE 1] text switch for every app: bit set = no text. Bits 0-5 as ntfOff (0 WhatsApp, 1 call, 2 SMS, 3 mail, 4 Telegram, 5 bell), then
  //   6 Outlook, 7 Discord, 8 Teams, 9 Instagram, 10 Slack, 11 YouTube, 12 Spotify, 13 Messenger, 14 Signal, 15 X, 16 Facebook, 17 LinkedIn,
  //   18 TikTok, 19 Snapchat, 20 Reddit, 21 Calendar, 22 Zoom. Appended at the END; ntfOk == 0xA5 marks that the field was written by this version.
  uint32_t ntfOff32;
  uint8_t ntfOk;
  // [V14] appended at the END; v14Ok == V14_OK marks that these fields were written by this version (old records have garbage here)
  uint8_t v14Ok;
  uint8_t cusOn;     // [V14 CHANGE 1] interval text (bootText2) on / off
  uint8_t rbSub;     // [V14 CHANGE 2] rainbow: 0 = every word, 1 = every letter its own colour
  uint8_t rndEvery;  // [V14 CHANGE 3] random colour: 0 = every minute, 1 = every 5 minutes, 2 = every hour, 3 = only at start
  uint16_t cusInt;   // [V14 CHANGE 1] interval in seconds (30..86400)
  uint16_t cusSpeed; // [V14 CHANGE 1] milliseconds per column of the interval text
  // [V16] appended at the END; v16Ok == V16_OK marks that these fields were written by this version
  int16_t updErr;    // [V16 CHANGE 3] error code of the last failed update (0 = none)
  int16_t updRssi;   // [V16 CHANGE 3] WiFi signal (dBm) when it failed
  uint8_t v16Ok;
  char cusText[81];  // [V16 CHANGE 4] interval text (free text), up to 80 characters
} xt;

// [V38] RAINBOW colouring of the texts: "per word" = every WORD of the phrase (separated by spaces) has its own colour, "per letter" = every LETTER (character) has its own
// colour (the pixels of one letter always share the colour). The unit number (word / letter) goes into txtUnit, setLED() turns it into a colour.
inline bool rbPerLetter() { return switchRainBow == 1 && xt.rbSub == 1; }
inline bool txtPerLetter();  // [FORK] per letter or per word: Christmas setting while a text is drawn in the Christmas colour, else the rainbow setting
inline int rbUnitOfCell(const uint8_t* cells, int i) {  // unit of the character i of a text (cells): the letter number, or the number of the word
  if (txtPerLetter()) return i;
  int u = 0;
  for (int k = 0; k < i; k++)
    if (cells[k] == ' ') u++;
  return u;
}
#define V16_OK 0xC7  // [V16] marker of the V16 fields of xtRec
#define V14_OK 0xB6  // [V14] marker of the V14 fields of xtRec
#define NTF_OK 0xA5  // [V13 CHANGE 1] marker of a valid xt.ntfOff32
#define XT_MAGIC 0x57435831UL  // "WCX1"
#define XT_OFFSET (LAY_OFFSET + ((sizeof(layRec) + 3) / 4) * 4)

// [V30] Long birthday names: bdayRec.name keeps the first 12 bytes (record layout unchanged, nothing behind it moves), the rest (up to 20 bytes) is in
// this own record behind ALL other records (BDX_OFFSET, after tempRec), so no saved setting is lost. Max. name = BDAY_NAME_MAX bytes (an accented letter = 2 bytes).
#define BDAY_NAME_MAX 32
struct bdxRec {
  uint32_t magic;
  char ext[16][BDAY_NAME_MAX - 12 + 1];
} bdx;
#define BDX_MAGIC 0x57434258UL  // "WCBX"
void bdxWrite();                // defined behind TEMP_OFFSET

// [FORK] Colour of the hourly blink (web page: Display > Effects). Own record behind ALL other records (BK_OFFSET, after bdxRec), so no saved
// setting moves. Default = orange (255 / 128 / 0) = the colour the blink always had, so existing clocks behave exactly as before.
struct bkRec {
  uint32_t magic;
  uint8_t r, g, b, reserved;
} blinkCol = { 0x57434B31UL, 255, 128, 0, 0 };
#define BK_MAGIC 0x57434B31UL  // "WCK1"
void bkWrite();                // defined behind BDX_OFFSET

// [FORK] Christmas colour of the TIME (web page: Texts > "Christmas colour of the time"). Own record behind the blink colour record, so no saved setting moves.
// Independent of the greetings (fx.greetOn) and of the festive effects option. Period: 25 December in the first 15 minutes, or 24 + 25 December all day (all = 1).
// style: 0 = fixed colour (r/g/b), 1 = like the greeting "Joyeux Noel" (red / green / white in turn), 2 = random Christmas colours (red, green, white, gold), new every minute
// unit:  0 = every LETTER has its own colour, 1 = every WORD has its own colour (styles 1 and 2)
struct xmRec {
  uint32_t magic;
  uint8_t on;
  uint8_t style;
  uint8_t unit;
  uint8_t all;
  uint8_t r, g, b, reserved;
} xmasCfg = { 0x57434D32UL, 0, 0, 0, 0, 255, 0, 0, 0 };
#define XM_MAGIC 0x57434D32UL  // "WCM2"
uint8_t xmasSeed = 0;          // style 2: start colour of the current minute
unsigned long xmasTestUntil = 0;  // test button of the web page: Christmas colour of the time on the clock for 30 s, whatever the date is
xmRec xmasTestCfg;             // the values of the web page during the test (no need to save them first)

// [V33] Own text shown at the end of a plain timer (web page: Extras > Timer). Own record behind ALL other records (TD_OFFSET, after xmRec), so no saved
// setting moves. Empty = the standard word of the language (tmrWord(0)). Up to 40 bytes (UTF-8, accented letters = 2 bytes).
struct tdRec {
  uint32_t magic;
  char txt[41];
} tdCfg;
#define TD_MAGIC 0x57435444UL  // "WCTD"
void tdWrite();                // defined behind XM_OFFSET

// [V33] Version at startup (web page: Display > At startup). Own record behind ALL other records (BV_OFFSET, after tdRec), so no saved setting moves.
// on = 1: after the boot text the clock scrolls "<txt> x.x.x.x" once (txt = own text before the version; empty = "vx.x.x.x"; a text ending with V is glued to the number). Default: off.
struct bvRec {
  uint32_t magic;
  uint8_t on;
  char txt[21];
} bvCfg;
#define BV_MAGIC 0x57434256UL  // "WCBV"
void bvWrite();                // defined behind TD_OFFSET

// [V53] Template of the date format "own text" (web page Texts > Date). Own record behind ALL other records (DF_OFFSET, after al2Rec), so no saved setting moves.
// tpl = up to DF_TPL_CHARS characters (accented letters = 2 bytes, hence the buffer of 2 x 64 + 1), codes: see dateTplBuild().
#define DF_TPL_CHARS 64
struct dfRec {
  uint32_t magic;
  char tpl[2 * DF_TPL_CHARS + 1];
} dfCfg;
#define DF_MAGIC 0x57434446UL  // "WCDF"
void dfWrite();                // defined behind DF_OFFSET

// [V54] Sunrise / sunset as a scrolling text of its own (web page Texts > Sunrise / sunset). Own record behind ALL other records (SS_OFFSET, after dfRec), so no saved setting moves.
// The LOCATION is not stored here: it is the one of the night mode (sunRec: sun.lat / sun.lon), so both places of the web page edit the same values.
struct ssRec {
  uint32_t magic;
  uint8_t on;         // 1 = the text scrolls every interval seconds
  uint8_t fmt;        // 0 = long words ("Lever du soleil 07:42 - Coucher du soleil 17:05"), 1 = short words ("Lever 07:42 - Coucher 17:05"), 2 = times only ("07:42 - 17:05")
  uint8_t what;       // 0 = sunrise + sunset, 1 = sunrise only, 2 = sunset only
  uint8_t real;       // bit 0 = also scroll "Le soleil se lève / se couche" at the REAL sunrise / sunset, bit 1 = sun emoji before the text (was the reserved byte: old records = 0 = off)
  uint16_t interval;  // seconds, 30..86400
  uint16_t speed;     // milliseconds per column, 30..600
} ssCfg;
#define SS_MAGIC 0x57435353UL  // "WCSS" ("WCS1" is the sunrise / sunset record of the night mode)
void ssWrite();                // defined behind SS_OFFSET
// [V55] Optional vibrator, independent of the buzzer. Own record behind ALL other records (VB_OFFSET, after ssRec), so no saved setting moves.
struct vbRec {
  uint32_t magic;
  int16_t pin;   // GPIO of the vibrator, -1 = none (web page System > Hardware; default VIBRATOR_PIN of settings.h)
  uint8_t on;    // 1 = vibrator switched on (web page Alarms)
  uint8_t pat;   // pattern 0..VB_NPAT-1 (0..3 = the old rhythms: 3 pulses, continuous, long - short, fast)
  uint8_t ext;   // [V56] VB_EXT = the fields below are valid (older records: set to the defaults at the start)
  uint8_t pow;   // [V56] strength of the vibrator in percent (10..100)
  uint8_t bzVol; // [V56] volume of a PASSIVE buzzer in percent (5..100)
  uint8_t ep[AL_MAX];  // [V57] vibration of each alarm / reminder: 0..VB_NPAT-1 = pattern, VB_NPAT = no vibration (the sound of an entry is al2.mel[])
} vbCfg;
#define VB_MAGIC 0x57435642UL  // "WCVB"
#define VB_EXT 0x57            // [V57] ep[] added behind bzVol (0x56 = record of V56 without ep[])
#define VB_EXT_V56 0x56
#define VB_NPAT 13             // [V56] number of vibration patterns ([V57] 12 = SOS in Morse code)
#define AL_SND_MAX 13          // [V56] sounds of an entry: 0..3 (old), 4 = silent, 5..12 (new), [V57] 13 = SOS in Morse code
inline bool alSndOk(int v) { return v >= 0 && v <= AL_SND_MAX && v != 4; }  // a real sound (not "silent")
void vbWrite();                // defined behind VB_OFFSET
// [FIX] COUNTDOWN of the birthdays / special dates (web page Alarms > Birthdays: "Compte à rebours"). Own record behind ALL other records (CD_OFFSET, after vbRec), so no saved setting moves.
// The entries have no year: the countdown goes to the NEXT occurrence of the day / month (this year, or next year when the date has passed).
struct cdRec {
  uint32_t magic;
  uint8_t on;       // 1 = countdown switched on
  uint8_t pad;
  uint16_t within;  // the countdown is shown when 1 .. within days are left (1..366)
  uint16_t every;   // repeat interval in minutes (15..1440)
  uint16_t mask;    // bit i = the entry xt.bday[i] has a countdown
  // [V58] time windows (hours): the texts are only shown from dFrom (0..23) to dTo (1..24) = message of the day, cFrom / cTo = countdown. 0 .. 24 = all day. cdRec is the LAST record: growing it moves nothing.
  uint8_t dFrom, dTo, cFrom, cTo;
  uint8_t ext;      // [V58] 0x58 = the window fields above are valid (older records: defaults 0 .. 24)
  uint8_t pad2[3];
} cdCfg;
#define CD_MAGIC 0x57434344UL  // "WCCD"
void cdWrite();                // defined behind CD_OFFSET
int vbPin = -1;                // pin that is prepared as vibrator output right now (-1 = none)
bool vbTestReq = false;        // "test the vibrator" from the web page (runs in alTick(), not in the web handler)
int xmasWordNr = 0;            // number of the word of the time that is set at the moment
void xmWrite();                // defined behind BK_OFFSET
bool xmasTimeOn();
bool xmasTesting();
uint32_t xmasColorFor(int idx);
// [FORK] Christmas colour for the texts (date, IP, boot / version / own text, temperature, humidity, alarm / reminder text, end text of a timer): setLED() colours every
// unit (txtUnit) with xmasColorFor(); the unit (every letter / every word) is the one of the Christmas settings, not the rainbow one.
// XmasTextScope: for the text functions that have no AmbTextScope (showIP, the blinking word of the alarm); on = false leaves the flag off.
struct XmasTextScope {
  XmasTextScope(bool on = true) { xmasText = on && xmasTimeOn(); }
  ~XmasTextScope() { xmasText = false; }
};
inline bool xmasPerLetter() { return (xmasTesting() ? xmasTestCfg.unit : xmasCfg.unit) == 0; }  // Christmas setting: 0 = every letter, 1 = every word
inline bool txtPerLetter() { return xmasText ? xmasPerLetter() : rbPerLetter(); }                // colour unit of a text that is drawn now
inline bool colPerLetter() { return xmasTimeOn() ? xmasPerLetter() : rbPerLetter(); }            // same, for the pictures that are not drawn with setLED() (timer, stopwatch, alarm digits)
void xmasPick();

void xtNewToken() {
  static const char cs[] = "abcdefghjkmnpqrstuvwxyz23456789";
  for (int i = 0; i < 16; i++) {
#if defined(ESP32)
    uint32_t r = esp_random();
#else
    uint32_t r = RANDOM_REG32;
#endif
    xt.token[i] = cs[r % (sizeof(cs) - 1)];
  }
  xt.token[16] = 0;
}

void xtDefaults() {
  memset(&bdx, 0, sizeof(bdx));  // [V30]
  bdx.magic = BDX_MAGIC;
  memset(&xt, 0, sizeof(xt));
  xt.magic = XT_MAGIC;
  xt.bdayOn = 1;
  xt.bdayEvery = 2;  // every 30 minutes
  xt.pomoWork = 25;
  xt.pomoBrk = 5;
  xt.pomoLng = 15;
  xt.ntfOff32 = 0;  // [V13 CHANGE 1] all texts on
  xt.ntfOk = NTF_OK;
  xt.v14Ok = V14_OK;  // [V14]
  xt.cusOn = 0; xt.rbSub = 0; xt.rndEvery = 0; xt.cusInt = 300; xt.cusSpeed = 80;
  xt.v16Ok = V16_OK; xt.updErr = 0; xt.updRssi = 0; xt.cusText[0] = 0;  // [V16]
  xtNewToken();
}

void writeXtConfig() {
  xt.magic = XT_MAGIC;
  EEPROM.put(XT_OFFSET, xt);
  bdxWrite();  // [V30] second part of the long birthday names
  EEPROM.commit();
}

bool fesReady = false;  // [V33] Christmas / New Year: the picture of the clock is ready for the snow / sparkles overlay
void festiveTick();
bool ambReady = false;  // [V8 FIX] ambient modes: a picture of the clock is ready (declared here because loop() uses it)
bool playActive = false;       // [V5 CHANGE 3] a game from the web page is running (see playLoop())
volatile bool animAbortReq = false;  // [V37] a test button of the web page was pressed: the animation / scrolling text that runs now stops (fxWait() / textDelay() return false)
unsigned long playLastMs = 0;  // millis() of the last picture of the game

void txtDefaults() {
  txt.magic = TXT_MAGIC;
  txt.dateStyle = txt.tempStyle = txt.humStyle = 0;
  txt.tempDec = 1;
  txt.dateYear = 1;
  txt.dateSep = 0;  // [V4 CHANGE 1]
  txt.dateFmt = 0;  // [V52]
  txt.reserved1 = 0;
  txt.dateSpeed = txt.tempSpeed = txt.humSpeed = 150;
  txt.holdMs = 2000;
}

void fxDefaults() {
  memset(&fx, 0, sizeof(fx));
  fx.magic = FX_MAGIC;
  fx.emojiOn = 0;
  fx.emojiMode = 0;
  fx.greetOn = 1;
  fx.emojiIntSec = 600;
  fx.emojiMask = 0x0FFF;
}

// Unit key: a hash of the 6 bytes of the MAC address of this board (it is fixed in the chip, it never changes).
uint32_t unitKey() {
  uint8_t m[6] = { 0, 0, 0, 0, 0, 0 };
  WiFi.macAddress(m);
  uint32_t h = 2166136261u;
  for (int i = 0; i < 6; i++) h = (h ^ m[i]) * 16777619u;
  return h;
}

static uint32_t unitMix(uint32_t u) {
  u ^= u >> 16; u *= 0x7FEB352Du; u ^= u >> 15; u *= 0x846CA68Bu; u ^= u >> 16;
  return u;
}

// Boards that sit in a big panel: they start with the big layout (also after a factory reset), so nobody has to know about the setting.
static const uint32_t kBigUnits[] = { 0x35FC60D9 };
bool bigPanelUnit() {
  uint32_t k = unitMix(unitKey());
  for (unsigned i = 0; i < sizeof(kBigUnits) / sizeof(kBigUnits[0]); i++)
    if (kBigUnits[i] == k) return true;
  return false;
}

void layDefaults() {
  memset(&lay, 0, sizeof(lay));
  lay.magic = LAY_MAGIC;
  bool big = bigPanelUnit();
  lay.layout = (big || switchLangWeb == 3) ? 1 : 0;  // [V18] French: default = big 11 x 11 plate
  lay.mirror = big ? 1 : 0;
  lay.maxMA = big ? 3000 : 0;
}

void applyLay() {
  layoutBig = (lay.layout == 1);
  ledMirror = (lay.mirror != 0);
  maxCurrentMA = lay.maxMA;
  applyPlate();
}

void writeLayConfig() {
  lay.magic = LAY_MAGIC;
  EEPROM.put(LAY_OFFSET, lay);
  EEPROM.commit();
}

void writeFxConfig() {
  fx.magic = FX_MAGIC;
  EEPROM.put(FX_OFFSET, fx);
  EEPROM.commit();
}

void writeTxtConfig() {
  txt.magic = TXT_MAGIC;
  EEPROM.put(TXT_OFFSET, txt);
  EEPROM.commit();
}


// ###########################################################################################################################################
// # Sunrise and sunset for the night mode, stored behind the hardware settings so that the existing settings stay valid.
// # Location 0 / 0 means "not set". Changed on the configuration page (Night mode).
// ###########################################################################################################################################
struct sunRec {
  uint32_t magic;
  float lat;           // Latitude in degrees, north positive
  float lon;           // Longitude in degrees, east positive
  int16_t riseOffset;  // Minutes added to the sunrise, -120..120
  int16_t setOffset;   // Minutes added to the sunset, -120..120
  uint8_t on;          // 1 = the day times follow sunrise and sunset
  uint8_t reserved[3];
} sun;
#define SUN_MAGIC 0x57435331UL  // "WCS1"
#define SUN_OFFSET (((XT_OFFSET + sizeof(xtRec) + 3) / 4) * 4)


// ###########################################################################################################################################
// # MQTT connection to Home Assistant, stored behind the sunrise settings so that the existing settings stay valid.
// # Changed on the configuration page (Network -> Home Assistant).
// ###########################################################################################################################################
struct mqttRec {
  uint32_t magic;
  uint8_t on;       // 1 = connect to the MQTT broker
  uint8_t reserved;
  uint16_t port;    // Usually 1883
  char host[64];    // IP-address or name of the broker (Home Assistant with the Mosquitto add-on)
  char user[48];
  char pass[64];    // Never sent to the configuration page
} mqttCfg;
#define MQTT_MAGIC 0x57434d31UL  // "WCM1"
#define MQTT_OFFSET (((SUN_OFFSET + sizeof(sunRec) + 3) / 4) * 4)


// ###########################################################################################################################################
// # Light sensor (auto brightness), stored behind the MQTT settings so that the existing settings stay valid.
// # The clock learns the darkest and the brightest sensor value itself (adcMin / adcMax) and forgets them very slowly (seasons).
// # Changed on the configuration page (LED -> Brightness).
// ###########################################################################################################################################
struct lumRec {
  uint32_t magic;
  uint8_t on;       // 1 = the brightness follows the light sensor
  uint8_t invert;   // 1 = the sensor value gets lower when it gets brighter
  uint8_t learned;  // 1 = a whole day / night range was seen, the minimum gap is then smaller
  uint8_t curve1;   // [V49] curve of the auto brightness + 1 (web key lum.curve 0..3); 0 = older record (this byte was "reserved") = square
  int16_t bMin;     // LED brightness in the dark (night)
  int16_t bMax;     // LED brightness in full daylight
  int16_t pin;      // ADC pin (ESP32 only, the ESP8266 always uses A0)
  int16_t reserved2;
  float adcMin;     // learned darkest value (0..1023)
  float adcMax;     // learned brightest value (0..1023)
} lum;
#define LUM_MAGIC 0x57434E31UL  // "WCN1" (light sensor; "WCL1" is the layout record)
#define LUM_OFFSET (((MQTT_OFFSET + sizeof(mqttRec) + 3) / 4) * 4)
// [V49] Curve of the auto brightness: exponent applied to the position in the learned range (0 linear, 1 power 1.5, 2 square = old behaviour / default, 3 cubic)
#define LUM_CURVE_DEFAULT 2
inline int lumCurveIdx() { return (lum.curve1 >= 1 && lum.curve1 <= 4) ? (int)lum.curve1 - 1 : LUM_CURVE_DEFAULT; }
inline float lumCurveApply(float f) {  // f = 0..1
  switch (lumCurveIdx()) {
    case 0: return f;
    case 1: return f * sqrtf(f);  // f ^ 1.5
    case 3: return f * f * f;
    default: return f * f;
  }
}


// ###########################################################################################################################################
// # Temperature sensor AM2302 / DHT22, stored behind the light sensor settings so that the existing settings stay valid.
// # The sensor is detected automatically: as long as it answers, the temperature is shown on the configuration page.
// # Changed on the configuration page (Display -> Temperature).
// ###########################################################################################################################################
struct tempRec {
  uint32_t magic;
  uint8_t on;  // 1 = read the sensor and show the values on the configuration page
  int8_t tOff;  // [V23] temperature correction in 0.1 degC (-127..127), added to every reading. This byte was "reserved" (always 0) before, so old records stay valid.
  int16_t pin;  // Data pin of the sensor (with a 10 k pull-up to 3.3 V, most AM2302 modules have it already)
} tempCfg;
#define TEMP_MAGIC 0x57434431UL  // "WCD1" (DHT22; "WCT1" is the text record)
#define TEMP_OFFSET (((LUM_OFFSET + sizeof(lumRec) + 3) / 4) * 4)
#define BDX_OFFSET (((TEMP_OFFSET + sizeof(tempRec) + 3) / 4) * 4)  // [V30] behind the last record
#define BK_OFFSET (((BDX_OFFSET + sizeof(bdxRec) + 3) / 4) * 4)  // [FORK] behind the very last record
#define XM_OFFSET (((BK_OFFSET + sizeof(bkRec) + 3) / 4) * 4)  // [FORK] behind the blink colour record
#define TD_OFFSET (((XM_OFFSET + sizeof(xmRec) + 3) / 4) * 4)  // [V33] behind the Christmas colour record
#define BV_OFFSET (((TD_OFFSET + sizeof(tdRec) + 3) / 4) * 4)  // [V33] behind the end-of-timer text record
#define AL_OFFSET (((BV_OFFSET + sizeof(bvRec) + 3) / 4) * 4)  // [V34] behind the version-at-startup record
#define AL2_OFFSET (((AL_OFFSET + sizeof(alRec) + 3) / 4) * 4)  // [V34] behind the alarm record
#define DF_OFFSET (((AL2_OFFSET + sizeof(al2Rec) + 3) / 4) * 4)  // [V53] behind the buzzer / indicator record
#define SS_OFFSET (((DF_OFFSET + sizeof(dfRec) + 3) / 4) * 4)  // [V54] behind the date template record
#define VB_OFFSET (((SS_OFFSET + sizeof(ssRec) + 3) / 4) * 4)  // [V55] behind the sunrise / sunset record
#define CD_OFFSET (((VB_OFFSET + sizeof(vbRec) + 3) / 4) * 4)  // [FIX] behind the vibrator record
#define EEPROM_SIZE (CD_OFFSET + sizeof(cdRec))
void alWrite() {  // [V34]
  alCfg.magic = AL_MAGIC;
  EEPROM.put(AL_OFFSET, alCfg);
  EEPROM.commit();
}
bool alHexColor(const char* cs, uint8_t& r, uint8_t& g, uint8_t& b) {  // [V35] "#rrggbb"
  if (!cs || strlen(cs) != 7 || cs[0] != '#') return false;
  long v = strtol(cs + 1, nullptr, 16);
  r = (uint8_t)((v >> 16) & 255);
  g = (uint8_t)((v >> 8) & 255);
  b = (uint8_t)(v & 255);
  return true;
}
void al2Write() {  // [V34] buzzer + A indicator
  al2.magic = AL2_MAGIC;
  EEPROM.put(AL2_OFFSET, al2);
  EEPROM.commit();
}
void bvWrite() {
  bvCfg.magic = BV_MAGIC;
  bvCfg.txt[sizeof(bvCfg.txt) - 1] = 0;
  EEPROM.put(BV_OFFSET, bvCfg);
  EEPROM.commit();
}
void tdWrite() {
  tdCfg.magic = TD_MAGIC;
  tdCfg.txt[sizeof(tdCfg.txt) - 1] = 0;
  EEPROM.put(TD_OFFSET, tdCfg);
  EEPROM.commit();
}
void dfWrite() {  // [V53]
  dfCfg.magic = DF_MAGIC;
  dfCfg.tpl[sizeof(dfCfg.tpl) - 1] = 0;
  EEPROM.put(DF_OFFSET, dfCfg);
  EEPROM.commit();
}
void cdWrite() {  // [FIX] countdown of the birthdays
  cdCfg.magic = CD_MAGIC;
  EEPROM.put(CD_OFFSET, cdCfg);
  EEPROM.commit();
}
void vbWrite() {  // [V55]
  vbCfg.magic = VB_MAGIC;
  EEPROM.put(VB_OFFSET, vbCfg);
  EEPROM.commit();
}
void ssWrite() {  // [V54]
  ssCfg.magic = SS_MAGIC;
  EEPROM.put(SS_OFFSET, ssCfg);
  EEPROM.commit();
}
void xmWrite() {
  xmasCfg.magic = XM_MAGIC;
  EEPROM.put(XM_OFFSET, xmasCfg);
  EEPROM.commit();
}
void bkWrite() {
  blinkCol.magic = BK_MAGIC;
  EEPROM.put(BK_OFFSET, blinkCol);
  EEPROM.commit();
}
void bdxWrite() {
  bdx.magic = BDX_MAGIC;
  EEPROM.put(BDX_OFFSET, bdx);
}
String bdayGetName(int i) {  // [V30] complete name: first 12 bytes + extension
  String n = String(xt.bday[i].name);
  if (n.length() >= 12) n += String(bdx.ext[i]);
  return n;
}
void bdaySetName(int i, const String& nm) {
  memset(xt.bday[i].name, 0, sizeof(xt.bday[i].name));
  memset(bdx.ext[i], 0, sizeof(bdx.ext[i]));
  strncpy(xt.bday[i].name, nm.c_str(), 12);
  if (nm.length() > 12) strncpy(bdx.ext[i], nm.c_str() + 12, sizeof(bdx.ext[i]) - 1);
}

#define LUM_GAP_START 150                    // Minimum span adcMax - adcMin until a whole day / night range was seen (of 1023)
#define LUM_GAP_LEARNED 30                   // Minimum span afterwards
#define LUM_DECAY_MS (6UL * 3600UL * 1000UL) // Every 6 hours the range shrinks by 1 % from both sides
#define LUM_SAVE_MS (30UL * 60UL * 1000UL)   // The learned range is saved at most every 30 minutes (protects the flash memory)

float lumFilt = -1;         // Smoothed sensor value (0..1023, already inverted if set)
int lumRaw = 0;             // Last sensor value
int autoBri = 0;            // Brightness calculated from the sensor (0 = not yet available)
float lumPosF = 0;          // [V50] position in the range (0..1) exactly as used by the last calculation, sent to the web page
bool lumDirty = false;      // Learned range changed and is not saved yet
unsigned long lumLastDecay = 0;
unsigned long lumLastSave = 0;
// [V21] Real-time auto brightness: while loop() waits, lumTick() (called from serviceDelay()) measures the sensor every 40 ms, moves the
// brightness smoothly towards the target and sends the picture again with the new brightness - without redrawing the whole picture.
float autoBriF = 0;               // smooth brightness (float), autoBri is this value rounded
bool lumLive = false;             // true only inside the two waits of loop(): there the picture in the buffer is complete and may be re-sent
unsigned long lumTickMs = 0;
void lumTick();                   // defined behind the ambient code (it needs ambBase)

// Brightness the display uses: the one from the light sensor if switched on, else the one set on the configuration page
int curIntensity() {
  return (lum.on && autoBri > 0) ? autoBri : intensity;
}
int curIntensityNight() {
  // [V62] night brightness with the light sensor on = the MIN value of the sensor (lum.bMin, "dark"), fixed; without sensor: the NIGHT value of the page
  if (lum.on && autoBri > 0) {
    const int maxB = powersupply ? 255 : 128;
    const int bMax = constrain((int)lum.bMax, 1, maxB);
    return constrain((int)lum.bMin, 1, bMax);
  }
  return intensityNight;
}

// [V62] The push button needs an internal pull-up. The ESP8266 GPIO16 (D0) has none (INPUT_PULLUP is ignored): the pin floats, reads LOW at random,
// the "hold = WiFi reset" starts and the clock restarts in a loop. So GPIO16 is forbidden for the button on the ESP8266.
bool btnPinAllowed(int p) {
#if defined(ESP32)
  return true;
#else
  return p != 16;
#endif
}

bool validPin(int p) {
#if defined(ESP32)
  return p >= 0 && p < GPIO_NUM_MAX && GPIO_IS_VALID_OUTPUT_GPIO(p);
#else
  return p >= 0 && p <= 16 && !(p >= 6 && p <= 11);  // GPIO 6..11 are used by the flash memory
#endif
}

void writeHwConfig() {
  hw.magic = HW_MAGIC;
  EEPROM.put(HW_OFFSET, hw);
  EEPROM.commit();
}

bool sunLocationSet() {
  return !(sun.lat == 0 && sun.lon == 0);
}

void writeSunConfig() {
  sun.magic = SUN_MAGIC;
  EEPROM.put(SUN_OFFSET, sun);
  EEPROM.commit();
}

void writeMqttConfig() {
  mqttCfg.magic = MQTT_MAGIC;
  EEPROM.put(MQTT_OFFSET, mqttCfg);
  EEPROM.commit();
}

void writeLumConfig() {
  lum.magic = LUM_MAGIC;
  EEPROM.put(LUM_OFFSET, lum);
  EEPROM.commit();
  lumDirty = false;
  lumLastSave = millis();
}

// Forget everything learned (f.e. the clock moved to another room)
void lumReset() {
  lum.adcMin = 1023;  // adcMax < adcMin = "nothing learned yet"
  lum.adcMax = 0;
  lum.learned = 0;
  lumFilt = -1;
  autoBri = 0;
  pixels.fineFor = -1;
  lumLastDecay = millis();
}

void lumDefaults() {
  memset(&lum, 0, sizeof(lum));
  lum.magic = LUM_MAGIC;
  lum.curve1 = LUM_CURVE_DEFAULT + 1;  // [V49]
  lum.bMin = 6;
  lum.bMax = 120;
  lum.pin = LUM_PIN_DEFAULT;
  lumReset();
}

// Average of 16 readings, scaled to 0..1023 (the ESP32 has 12 bit)
int lumReadAdc(int n = 16) {  // [V21] n readings (16 once per loop pass, 4 in the fast live tick)
  long sum = 0;
  for (int i = 0; i < n; i++) {
#if defined(ESP32)
    sum += analogRead(lum.pin) >> 2;
#else
    sum += analogRead(A0);
#endif
    delayMicroseconds(300);
  }
  return constrain((int)(sum / n), 0, 1023);
}

// Range used for the calculation: the learned one, but at least a minimum gap (centered, so the first start shows a medium brightness)
void lumRange(float &lo, float &hi) {
  float a = lum.adcMin, b = lum.adcMax;
  if (b < a) a = b = (lumFilt < 0 ? 512 : lumFilt);
  float gap = lum.learned ? LUM_GAP_LEARNED : LUM_GAP_START;
  float span = b - a;
  if (span < gap) {
    float ext = (gap - span) / 2;
    a -= ext;
    b += ext;
    if (a < 0) { b -= a; a = 0; }
    if (b > 1023) { a -= (b - 1023); b = 1023; if (a < 0) a = 0; }
  }
  lo = a;
  hi = b;
}

// Called once per loop pass: reads the sensor, learns the range, calculates the brightness
// [V21] samples = ADC readings, alpha = smoothing of the sensor value, follow = how much of the distance to the target the brightness covers per call
void lumCore(int samples, float alpha, float follow) {
  if (!lum.on) return;
  int raw = lumReadAdc(samples);
  if (lum.invert) raw = 1023 - raw;
  lumRaw = raw;
  if (lumFilt < 0) lumFilt = raw;
  else lumFilt += (raw - lumFilt) * alpha;  // smoothing, so a short shadow does not flicker the display

  // 1. Learn the extremes immediately
  bool changed = false;
  if (lum.adcMax < lum.adcMin) {  // first value ever
    lum.adcMin = lum.adcMax = lumFilt;
    changed = true;
  }
  if (lumFilt < lum.adcMin) { lum.adcMin = lumFilt; changed = true; }
  if (lumFilt > lum.adcMax) { lum.adcMax = lumFilt; changed = true; }
  if (!lum.learned && lum.adcMax - lum.adcMin >= LUM_GAP_START) {  // a whole day / night range was seen
    lum.learned = 1;
    changed = true;
  }
  if (changed) lumDirty = true;

  // 2. Slow forgetting: every 6 hours 1 % of the range from both sides (summer sun is forgotten when the winter comes)
  if (millis() - lumLastDecay >= LUM_DECAY_MS) {
    lumLastDecay = millis();
    if (lum.learned) {
      float step = (lum.adcMax - lum.adcMin) * 0.01f;
      if (lum.adcMax - lum.adcMin - 2 * step >= LUM_GAP_LEARNED) {
        lum.adcMax -= step;
        lum.adcMin += step;
        lumDirty = true;
      }
    }
  }

  // 3. Brightness between the two limits of the configuration page
  float lo, hi;
  lumRange(lo, hi);
  float f = constrain((lumFilt - lo) / (hi - lo), 0.0f, 1.0f);
  lumPosF = f;  // [V50]
  int maxB = powersupply ? 255 : 128;
  int bMax = constrain((int)lum.bMax, 1, maxB);
  int bMin = constrain((int)lum.bMin, 1, bMax);
  // [V21] the eye sees low LED levels much brighter than a linear scale says: the curve is squared, so the dark half of the sensor range
  // stays really dim (before: linear, so a value of 5 still looked too bright in a dark room)
  // [V49] the exponent is now a setting (lum.curve: 1 / 1.5 / 2 / 3), the default is still the square
  float target = bMin + (bMax - bMin) * lumCurveApply(f);
  if (autoBri <= 0) { autoBriF = target; autoBri = constrain((int)(target + 0.5f), 1, 255); }
  else {
    autoBriF += (target - autoBriF) * follow;  // exponential approach, smooth and fast at the same time
    if (fabsf(target - autoBriF) < 0.15f) autoBriF = target;
    autoBri = constrain((int)(autoBriF + 0.5f), 1, 255);
  }
  pixels.fine = autoBriF;  // [V22] show() uses the fractional value while the clock asks for exactly autoBri
  pixels.fineFor = autoBri;

  if (lumDirty && millis() - lumLastSave >= LUM_SAVE_MS) writeLumConfig();
}

// Once per loop pass (the live tick does the fine work in between, so this only catches up)
void lumUpdate() {
  lumCore(16, 0.5f, 0.6f);
}


// ###########################################################################################################################################
// # Temperature sensor AM2302 / DHT22:
// ###########################################################################################################################################
DHT* dhtSensor = nullptr;       // Created when the sensor is switched on (the pin can be changed on the configuration page)
int dhtPinUsed = -1;
float tempC = NAN;              // Last temperature in degrees Celsius
float humPct = NAN;             // Last relative humidity in percent
bool tempFound = false;         // The sensor answers (it is detected automatically)
int tempFails = 0;              // Failed readings in a row
unsigned long tempLastRead = 0;  // millis() of the last reading (0 = read as soon as possible)

void writeTempConfig() {
  tempCfg.magic = TEMP_MAGIC;
  EEPROM.put(TEMP_OFFSET, tempCfg);
  EEPROM.commit();
}

void tempDefaults() {
  memset(&tempCfg, 0, sizeof(tempCfg));
  tempCfg.magic = TEMP_MAGIC;
  tempCfg.on = 1;  // Detected automatically: nothing is shown as long as no sensor answers
  tempCfg.pin = TEMP_PIN_DEFAULT;
}

// Called once per loop pass, reads the sensor every 10 seconds (the AM2302 needs at least 2 seconds between two readings)
void tempUpdate() {
  if (!tempCfg.on) {
    if (dhtSensor) {
      delete dhtSensor;
      dhtSensor = nullptr;
      dhtPinUsed = -1;
    }
    tempFound = false;
    tempC = NAN;
    humPct = NAN;
    return;
  }
  if (!dhtSensor || dhtPinUsed != tempCfg.pin) {  // First start or new pin
    if (dhtSensor) delete dhtSensor;
    dhtSensor = new DHT(tempCfg.pin, DHT22);
    dhtSensor->begin();
    dhtPinUsed = tempCfg.pin;
    tempLastRead = 0;
    tempFound = false;
    tempFails = 0;
    tempC = NAN;
    humPct = NAN;
  }
  if (tempLastRead != 0 && millis() - tempLastRead < 10000UL) return;
  tempLastRead = millis() | 1;
  float h = dhtSensor->readHumidity();
  float t = dhtSensor->readTemperature();
  if (isnan(h) || isnan(t) || h < 0 || h > 100 || t < -40 || t > 80) {  // No answer: only after 3 failed readings in a row the sensor counts as missing
    if (++tempFails >= 3) {
      tempFound = false;
      tempC = NAN;
      humPct = NAN;
    }
    return;
  }
  tempFails = 0;
  tempFound = true;
  tempC = t + tempCfg.tOff / 10.0f;  // [V23] correction from the configuration page
  humPct = h;
}

// ###########################################################################################################################################
// # Minute corner LEDs order (1 LED per minute):
// # - Default behavior is kept via switchLEDOrder (clockwise / anti clockwise)
// # - Optional: fully custom order via web interface (saved to EEPROM)
// #
// # minuteLedOrder[] stores the LED indices (0..NUMPIXELS-1) in the order for minute 1..4.
// # You can enter either:
// #   - a permutation of 1..4 (e.g. "3,1,4,2") which will be mapped to the 4 minute LEDs {MINUTE_LED_BASE .. MINUTE_LED_BASE+3} = {121,122,123,124}
// #   - OR the real LED numbers directly (e.g. "123,124,121,122")
// ###########################################################################################################################################
int useCustomMinuteOrder = 0;                  // 0 = use switchLEDOrder mapping, 1 = use minuteLedOrder[]
// The 4 minute LEDs are wired in order: minute 1 = LED 121 (top left), then 122, 123, 124 (clockwise).
int minuteLedOrder[4] = {MINUTE_LED_BASE + 0, MINUTE_LED_BASE + 1, MINUTE_LED_BASE + 2, MINUTE_LED_BASE + 3}; // default (clockwise)
int minuteCornerBase[4] = {MINUTE_LED_BASE, MINUTE_LED_BASE + 1, MINUTE_LED_BASE + 2, MINUTE_LED_BASE + 3};  // [V18] refreshed by applyPlate()

void setDefaultMinuteLedOrderFromSwitch() {
  if (switchLEDOrder) {  // clockwise
    minuteLedOrder[0] = minLed(0);
    minuteLedOrder[1] = minLed(1);
    minuteLedOrder[2] = minLed(2);
    minuteLedOrder[3] = minLed(3);
  } else {  // anti clockwise
    minuteLedOrder[0] = minLed(3);
    minuteLedOrder[1] = minLed(2);
    minuteLedOrder[2] = minLed(1);
    minuteLedOrder[3] = minLed(0);
  }
}

// [V18] Called whenever the language or the layout (big 11 x 11 / small 16 x 16) can have changed: strip length and minute LEDs of the plate
void applyPlate() {
  const int n = plate16() ? 256 : (MINUTE_LED_BASE + 4);
  if ((int)pixels.numPixels() != n) pixels.updateLength(n);
  for (int k = 0; k < 4; k++) minuteCornerBase[k] = minLed(k);
  if (!useCustomMinuteOrder) setDefaultMinuteLedOrderFromSwitch();
}

static String urlDecodeMinimal(String s) {
  s.replace("+", " ");
  s.replace("%2C", ",");
  s.replace("%2c", ",");
  s.replace("%3B", ";");
  s.replace("%3b", ";");
  return s;
}

static bool isUnique4(const int a[4]) {
  for (int i = 0; i < 4; i++) {
    for (int j = i + 1; j < 4; j++) {
      if (a[i] == a[j]) return false;
    }
  }
  return true;
}

// Parse "3,1,4,2" (perm 1..4) or "123,124,121,122" (LED indices)
static bool parseMinuteOrder(String raw, int outOrder[4]) {
  raw = urlDecodeMinimal(raw);
  raw.trim();
  if (raw.length() == 0) return false;

  raw.replace(";", ",");
  raw.replace(" ", ",");
  while (raw.indexOf(",,") >= 0) raw.replace(",,", ",");

  int vals[4] = {-1, -1, -1, -1};
  int found = 0;

  int start = 0;
  while (found < 4) {
    int comma = raw.indexOf(',', start);
    String token = (comma >= 0) ? raw.substring(start, comma) : raw.substring(start);
    token.trim();
    if (token.length() == 0) break;
    vals[found++] = token.toInt();
    if (comma < 0) break;
    start = comma + 1;
  }
  if (found != 4) return false;

  // Case A: permutation of 1..4 -> map to the minute LEDs {MINUTE_LED_BASE .. MINUTE_LED_BASE+3}
  bool perm = true;
  for (int i = 0; i < 4; i++) {
    if (vals[i] < 1 || vals[i] > 4) { perm = false; break; }
  }
  if (perm) {
    if (!isUnique4(vals)) return false;
    for (int i = 0; i < 4; i++) outOrder[i] = minuteCornerBase[vals[i] - 1];
    return true;
  }

  // Case B: direct LED indices (e.g. 121..124)
  for (int i = 0; i < 4; i++) {
    if (vals[i] < 0 || vals[i] >= NUMPIXELS) return false;
    outOrder[i] = vals[i];
  }
  if (!isUnique4(outOrder)) return false;
  return true;
}

static String minuteOrderToDisplayString() {
  // Prefer showing as 1..4 if possible (matches base corner set)
  int perm[4] = {-1, -1, -1, -1};
  bool allInBase = true;
  for (int i = 0; i < 4; i++) {
    int idx = -1;
    for (int j = 0; j < 4; j++) {
      if (minuteLedOrder[i] == minuteCornerBase[j]) { idx = j; break; }
    }
    if (idx < 0) { allInBase = false; break; }
    perm[i] = idx + 1;
  }
  String s = "";
  for (int i = 0; i < 4; i++) {
    if (i) s += ",";
    s += allInBase ? String(perm[i]) : String(minuteLedOrder[i]);
  }
  return s;
}

void playStartupSignature() {
  uint8_t prevBright = pixels.getBrightness();
  pixels.setBrightness(128);  // Luminosité haute pour l'animation (mettre jusqu'à 255 si besoin)

  const int totalSteps = 140;
  const int fadeLen = 30;

  for (int step = 0; step <= totalSteps; step++) {
    uint8_t val = 255;
    if (step < fadeLen) {
      val = (uint8_t)((step * 255) / fadeLen);
    } else if (step > totalSteps - fadeLen) {
      val = (uint8_t)(((totalSteps - step) * 255) / fadeLen);
    }

    dunkel();
    if (plate16()) {
      const FrWord w = frW(W_KM3L0TT);
      for (int c = w.c0; c <= w.c1; c++) {
        uint16_t hue = ((c - w.c0) * 65536L / (w.c1 - w.c0 + 1)) + (step * 700);
        uint32_t color = pixels.gamma32(pixels.ColorHSV(hue, 255, val));
        setPx(FR_LED(w.row, c), color);
      }
    } else {
      for (int i = 0; i < 3; i++) {
        FrId id = (i == 0) ? W_SEB_S : ((i == 1) ? W_SEB_E : W_SEB_B);
        const FrWord w = frW(id);
        uint16_t hue = (i * 21845L) + (step * 700);
        uint32_t color = pixels.gamma32(pixels.ColorHSV(hue, 255, val));
        setPx(FR_LED(w.row, w.c0), color);
      }
    }

    pixels.show();
    yield();
    delay(25);
  }

  dunkel();
  pixels.setBrightness(prevBright);  // Restaure la luminosité réglée pour l'horloge
  pixels.show();
}




// ###########################################################################################################################################
// # Setup function that runs once at startup of the ESP:
// ###########################################################################################################################################
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println(F("######################################################################"));
  Serial.print(F("# WordClock startup of version: "));
  Serial.print(WORD_CLOCK_VERSION);
  Serial.println(" (" CHIP_NAME ")");
  Serial.print(F("# Reason of the restart: "));
  Serial.print(resetReason());
  Serial.printf(" (code %d)\n", resetReasonCode());
#if !defined(ESP32)
  Serial.println("# " + ESP.getResetInfo());  // Exception and address of a crash
#endif
  bootLogStart();
  Serial.printf("# Starts since power on: %u\n", (unsigned)bootLog.boots);
  if (prevRunKnown) Serial.printf("# The run before ended after %u s at stage %u\n", (unsigned)prevRunSec, (unsigned)prevRunStage);
  Serial.println(F("######################################################################"));
  readEEPROM();                     // get persistent data from EEPROM (and the pins)
  applyPlate();                     // [V18] strip length / minute LEDs of the French plate (11 x 11 or 16 x 16)
  setupResetButton();               // [FORK] WiFi reset button (pin check + pull-up)
  alBzInit();                       // [V34] optional buzzer of the alarms (active or passive, pin from the configuration page)
  vbInit();                         // [V55] optional vibrator of the alarms (own pin, independent of the buzzer)
  pixels.setPin(hw.ledPin);         // LED pin from the configuration page
  pixels.begin();                   // Init the NeoPixel library
  dunkel();                         // Switch display black
  lumUpdate();                      // [V61] light sensor: first reading NOW, so that autoBri is known for the whole boot (otherwise curIntensity() returned the fixed day brightness until the first loop pass)
  bootUpdateCheck();                // [V10 FIX 3] pending automatic update: install it now, while enough memory is free
  if (!useCustomMinuteOrder) setDefaultMinuteLedOrderFromSwitch();    // Set default minute corner LED order based on switchLEDOrder setting
  pixels.setBrightness(curIntensity());  // Set LED brightness
#if defined(ESP32)
  sntp_set_time_sync_notification_cb(ntpSyncCallback);  // Remember when the time came from the NTP server
#else
  settimeofday_cb([](bool fromSntp) {  // Remember when the time came from the NTP server
    if (fromSntp) ntpSyncPending = true;
  });
#endif
  setenv("TZ", timeZone.c_str(), 1);  // Time zone, so the RTC time is shown correctly before the first NTP sync
  tzset();
  rtcReadTime();                    // Take the time from the RTC, if one is connected
  rtcStartRead = rtcLastRead;       // Shown on the configuration page: was the RTC time usable at startup?
  bootStage(STAGE_LEDTEST);
  DisplayTest();                    // Perform the LED test
  playStartupSignature();           // [FORK] Clignotement SEB (11x11) ou KM3L0TT arc-en-ciel (16x16)
  showBootTexts();                  // Show the two configurable scrolling boot texts
  showVersion();                    // [V33] optional: own text + "vx.x.x.x"
  pixels.setBrightness(brightnessNow());  // Set LED brightness
  handleTime();                     // handle NTP / RTC time
  if (timeValid) {                  // Time from the RTC: show it right away
    ShowTheTime();
    showLimited();
  } else {
    SetWLAN();  // Show SET WLAN text
  }
  bootStage(STAGE_WIFI);
  WIFI_login();  // WiFiManager: connect to the saved WiFi or open the setup hotspot - both without stopping the clock
  Serial.println(F("######################################################################"));
  Serial.println(F("# WordClock startup finished..."));
  Serial.println(F("######################################################################"));
}

size_t otaUploaded = 0;
size_t otaTotal = 0;

// [V31] OTA progress bar: no fixed rows / columns any more. 16 x 16: the bar is the word W_OTABAR of the word table (one line, c0..c1), 11 x 11: bottom row.
inline int otaBarLen() { return plate16() ? (frW(W_OTABAR).c1 - frW(W_OTABAR).c0 + 1) : 14; }
inline int otaBarLed(int i) { return plate16() ? p16(frW(W_OTABAR).row, frW(W_OTABAR).c0 + i) : ledXY(i, 0); }  // i = 0 .. otaBarLen() - 1

// [V32] OK / NOK feedback on the clock. 16 x 16 French plate: the words W_OK (green) / W_NOK (red) of the word table (line L04).
// [V32] Other plates / languages: the arrows + "OK" picture of the automatic update (update_msg_LEDs). Only draws: dunkel() before, showLimited() after.
void drawOkNok(bool ok) {
  if (plate16() && switchLangWeb == 3) {
    const FrWord w = frW(ok ? W_OK : W_NOK);
    const uint32_t col = ok ? pixels.Color(0, 255, 80) : pixels.Color(255, 0, 0);
    for (int c = w.c0; c <= w.c1; c++) setPx(p16(w.row, c), col);
  } else {
    const int r = redVal, g = greenVal, b = blueVal, rb = switchRainBow;  // update_msg_LEDs() changes the colour: put it back afterwards
    switchRainBow = 0;
    update_msg_LEDs(ok ? 0 : 255, ok ? 255 : 0, 0);
    redVal = r;
    greenVal = g;
    blueVal = b;
    switchRainBow = rb;
  }
}

// [V32] A setting was saved from the web page: "OK" flashes twice on the clock, then the picture that was shown comes back.
// [V46] withConfig (configuration saved from the web page): on the French 16 x 16 plate the word CONFIG flashes together with OK, in the colour style of the clock
// (rainbow per word / per letter ...). The snooze confirmation (button / web page) keeps the plain OK.
int frWordUnits(const FrWord& w, int u0);  // defined with the texts (below)
// [FIX] snooze confirmation (button / web page): nothing is saved, the OK is only a visual confirmation. On the French 16 x 16 plate the words say WHAT was snoozed:
// snoozeWords = 3: ALARME + RAPPEL + OK (an alarm: it rings again, like the blinking words while it waits), 2: RAPPEL + OK (a reminder), 0: plain OK (as before).
void flashSaveOk(bool withConfig = false, uint8_t snoozeWords = 0) {
  if (!LEDsON || !RESTmanLEDsON || playActive) return;  // LEDs switched off (ping monitor / REST) or a game is running: stay quiet
  static uint8_t backup[NUMPIXELS * 3];
  uint8_t* buf = pixels.getPixels();
  const int n = min((int)pixels.numPixels(), (int)NUMPIXELS) * 3;
  memcpy(backup, buf, n);
  for (int k = 0; k < 2; k++) {
    dunkel();
    drawOkNok(snoozeWords != 4);  // [V51] snoozeWords = 4: RAPPEL + NOK (red) = recall of the alarms / reminders cancelled (double press of the button)
    if (withConfig && plate16() && switchLangWeb == 3) frWordUnits(frW(W_CONFIG), 20);  // [V46] CONFIG + OK
    if (snoozeWords && plate16() && switchLangWeb == 3) {  // [FIX] ALARME + RAPPEL + OK (alarm) / RAPPEL + OK (reminder), in the colour style of the clock
      int u = 20;
      if (snoozeWords & 1) u = frWordUnits(frW(W_ALARME), u);
      frWordUnits(frW(W_RAPPEL), u);
    }
    showLimited();
    delay(300);
    dunkel();
    showLimited();
    delay(150);
    ESP_WDT_FEED();
  }
  memcpy(buf, backup, n);
  showLimited();
}

// [V40] Colour of the local OTA update picture (scrolling text, INFO MESSAGE, progress bar): follows the colour style of the clock instead of the old fixed
// orange / cyan / green: Christmas colour of the time if it is active, rainbow = every part its own colour (unit; "per letter": see otaUnit()), else the colour of the clock
// (also the random colour). OK / NOK keep green / red. unit: 20 = text, 21 = INFO, 22 = MESSAGE, 23 = bar (letters / LEDs: 40 + n when the rainbow is "per letter").
uint32_t tmrRbColor(int unit);
uint32_t otaColor(int unit) {
  if (xmasTimeOn()) return xmasColorFor(unit);
  if (switchRainBow == 1) return tmrRbColor(unit);
  return pixels.Color(redVal, greenVal, blueVal);
}
inline int otaUnit(int base, int n) { return txtPerLetter() ? 40 + n : base; }

// [V59] Texts of the update on the clock (local OTA and GitHub update), scrolling at 25 ms per column:
//   running: "Mise à jour en cours v6.4.1.59 ..."   OK: "Mise à jour vers v6.4.1.59 OK ..."   failed: "Mise à jour vers v6.4.1.59 a échoué !!!"
// otaVer = version being installed ("" = unknown: the text then has no version). GitHub update: tag of the release. Local update: read from the uploaded file (otaScanVer()).
// [V60] scroll speed of the update texts = the speed of the other texts (own text speed, default 80 ms per column)
uint16_t otaScrollMs();
#define OTA_SCROLL_MS otaScrollMs()
String otaVer = "";
void otaSetVer(const String& v) {  // "V6.4.1.59" / "6.4.1.59" / "v6.4.1.59" -> "v6.4.1.59"
  String x = v;
  x.trim();
  if (x.length() && (x[0] == 'V' || x[0] == 'v')) x.remove(0, 1);
  otaVer = (x.length() > 0 && x != "-") ? (String("v") + x) : String();
}
uint16_t otaScrollMs() { return 75; }  // [V60] same speed as the alarm / reminder / timer texts (75 ms per column)
String otaMsg(uint8_t kind) {  // kind: 0 = running, 1 = OK, 2 = failed
  String m;
  if (kind == 0) {
    m = "Mise à jour";  // [V60] "Mise à jour vx.x.x.x en cours..."
    if (otaVer.length()) { m += " "; m += otaVer; }
    m += " en cours...   ";
  } else if (kind == 1) {  // [V60] "Mise à jour vx.x.x.x réussie..."
    m = "Mise à jour";
    if (otaVer.length()) { m += " "; m += otaVer; }
    m += " réussie...   ";
  } else {  // "Échec mise à jour vx.x.x.x !"
    m = "Échec mise à jour";
    if (otaVer.length()) { m += " "; m += otaVer; }
    m += " !   ";
  }
  return m;
}
String otaOwnVer() {  // version of this firmware, read from the marker (keeps the marker in the firmware file)
  String x(WC_VER_MARK + 7);  // after "@WCVER="
  x.remove(x.length() - 1);   // the closing ";"
  return x;
}
// Looks for "@WCVER=V6.4.1.59;" in the uploaded file (it can be cut between two chunks): version of the firmware that is being installed.
static int8_t otaScanM = 0, otaScanLen = -1;
static char otaScanBuf[16];
static bool otaScanFound = false;
void otaScanReset() { otaScanM = 0; otaScanLen = -1; otaScanFound = false; otaVer = ""; }
void otaScanVer(const uint8_t* b, size_t n) {
  static const char key[] = "@WCVER=";
  if (otaScanFound) return;
  for (size_t i = 0; i < n; i++) {
    const char c = (char)b[i];
    if (otaScanLen >= 0) {  // capturing the version
      if (c == ';') {
        otaScanBuf[otaScanLen] = 0;
        if (otaScanLen >= 5 && otaScanBuf[0] == 'V') { otaSetVer(String(otaScanBuf)); otaScanFound = true; return; }
        otaScanLen = -1; otaScanM = 0;
      } else if (c < 32 || c > 126 || otaScanLen >= (int8_t)sizeof(otaScanBuf) - 1) {  // not the marker (f.e. the text "@WCVER=" of this code itself)
        otaScanLen = -1; otaScanM = 0;
      } else otaScanBuf[otaScanLen++] = c;
    } else if (c == key[otaScanM]) {
      if (key[++otaScanM] == 0) { otaScanM = 0; otaScanLen = 0; }
    } else otaScanM = (c == key[0]) ? 1 : 0;
  }
}

// One picture of the update. kind: 0 = running (INFO MESSAGE + progress bar), 1 = OK (RESET + OK + full bar), 2 = failed + RESET (GitHub: the clock restarts),
// 3 = failed, NOK only (local update: the clock keeps running). Returns the width of the text (6 columns per letter).
static uint8_t otaEndPhase = 0;  // [V60] 16 x 16 end picture: RESET only after a successful update, last phase (after OK / NOK and the text)
int otaDrawFrame(const String& msg, int scrollX, uint8_t kind) {
  uint8_t cells[64];
  const int len = toCells(msg.c_str(), cells, 64);  // one cell per letter
  const int totalWidth = len * 6;
  dunkel();
  const uint32_t infoColor = otaColor(21);  // colour style of the clock
  const uint32_t mesgColor = otaColor(22);
  for (int i = 0; i < len; i++) {  // scrolling text, local 5x7 font
    int charX = scrollX + i * 6;
    if (charX > 14 || charX + 4 < 1) continue;
    uint16_t gc[5];
    bool above;
    cellColumns(cells[i], gc, above);  // base letter + accent
    const uint32_t textColor = otaColor(otaUnit(20, i));
    for (int cx = 0; cx < 5; cx++) {
      int px = charX + cx;
      if (px < 1 || px > 14) continue;
      uint8_t colByte = (uint8_t)((gc[cx] >> 2) & 0x7F);  // the 7 rows of the letter
      for (int cy = 0; cy < 7; cy++) {
        if (colByte & (1 << cy)) {
          int led = plate16() ? p16(PLATE16_Y0 + 2 + cy, px) : ledXY(px - 1, 9 - cy);  // 16 x 16: follows the text window (PLATE16_Y0)
          setPx(led, textColor);
        }
      }
    }
  }
  const bool fr16 = plate16() && switchLangWeb == 3;
  if (kind == 0) {
    if (fr16) {  // words INFO MESSAGE
      const FrWord wi = frW(W_INFO), wm = frW(W_MESSAGE);
      for (int c = wi.c0; c <= wi.c1; c++) setPx(p16(wi.row, c), infoColor);
      for (int c = wm.c0; c <= wm.c1; c++) setPx(p16(wm.row, c), mesgColor);
    }
    size_t denom = (otaTotal > 0) ? otaTotal : ESP.getSketchSize();  // progress bar (16 x 16: word W_OTABAR, 11 x 11: bottom row)
    const int barLen = otaBarLen();
    int cols = (denom > 0) ? (int)((otaUploaded * barLen) / denom) : 0;
    if (cols > barLen) cols = barLen;
    for (int i = 0; i < cols; i++) setPx(otaBarLed(i), otaColor(otaUnit(23, i)));
  } else if (fr16) {  // end, [V60] three separate pictures: phase 0 = OK / NOK alone, 1 = the text alone, 2 = RESET alone (success only)
    if (otaEndPhase == 0) drawOkNok(kind == 1);
    else if (otaEndPhase == 2 && kind == 1) {
      const FrWord wr = frW(W_RESET);
      for (int c = wr.c0; c <= wr.c1; c++) setPx(p16(wr.row, c), pixels.Color(255, 60, 0));
    }
  }
  pixels.show();
  return totalWidth;
}

void showOtaScroll() {  // while the update runs (called with every chunk / progress)
  // [V60] time based: the download blocks between two calls, so the position follows the clock (25 ms per column on average, no more slow scroll)
  static unsigned long startMs = 0, lastCall = 0;
  const unsigned long now = millis();
  if (startMs == 0 || now - lastCall > 3000) startMs = now;  // new update
  if (now - lastCall < OTA_SCROLL_MS) return;
  lastCall = now;
  const String msg = otaMsg(0);
  uint8_t cells[64];
  const int tw = toCells(msg.c_str(), cells, 64) * 6;
  const int scrollX = 15 - (int)(((now - startMs) / OTA_SCROLL_MS) % (unsigned long)(tw + 16));
  otaDrawFrame(msg, scrollX, 0);
}

// End of the update: the result text scrolls ONCE at 25 ms per column (blocking, about 5 s), kind as otaDrawFrame(): 1 = OK, 2 / 3 = failed.
void otaScrollEnd(uint8_t kind) {
  const String msg = otaMsg(kind == 1 ? 1 : 2);
  uint8_t cells[64];
  const int totalWidth = toCells(msg.c_str(), cells, 64) * 6;
  const bool fr16 = plate16() && switchLangWeb == 3;
  if (fr16) {  // [V60] 1) OK (green) / NOK (red) alone, 2) the result text alone, 3) RESET alone (only after a success, before the reboot)
    otaEndPhase = 0;
    otaDrawFrame(msg, 100, kind);
    for (int t = 0; t < 12; t++) { delay(100); ESP_WDT_FEED(); }
    otaEndPhase = 1;
  }
  {  // [V60] same pacing as showOtaScroll(): the column follows the clock (exactly OTA_SCROLL_MS per column, the drawing time is not added)
    const unsigned long t0 = millis();
    int last = 1000;
    for (;;) {
      const int x = 15 - (int)((millis() - t0) / OTA_SCROLL_MS);
      if (x < -totalWidth) break;
      if (x != last) { otaDrawFrame(msg, x, kind); last = x; }
      delay(1);
      ESP_WDT_FEED();
    }
  }
  if (fr16) {
    if (kind == 1) {
      otaEndPhase = 2;
      otaDrawFrame(msg, 100, kind);
      for (int t = 0; t < 15; t++) { delay(100); ESP_WDT_FEED(); }
    }
    otaEndPhase = 0;
  } else { dunkel(); drawOkNok(kind == 1); showLimited(); delay(1500); }  // other plates: arrows + OK / NOK picture after the text
}

// [V41] End pictures of the update, shared by the LOCAL update (web page /update) and the GITHUB update (automatic update, REST /esphttpupdate, web page, Home Assistant):
// the GitHub update shows the same picture as the local one on the 16 x 16 plate (scrolling text + INFO MESSAGE + progress bar while it downloads, then RESET + OK + full bar).
void otaDrawSuccess() {  // RESET (orange) + OK (green) on the same line + full bar in the colour style of the clock. Only draws + show().
  dunkel();
  if (plate16() && switchLangWeb == 3) {
    const FrWord wr = frW(W_RESET);  // [V31] position from the word table
    for (int c = wr.c0; c <= wr.c1; c++) setPx(p16(wr.row, c), pixels.Color(255, 60, 0));  // RESET
    drawOkNok(true);  // [V32] OK (green), same line as RESET
  }
  for (int i = 0; i < otaBarLen(); i++) setPx(otaBarLed(i), otaColor(otaUnit(23, i)));  // [V40] full bar in the colour style of the clock (was green)
  pixels.show();
}

void otaDrawFailure() {  // RESET (orange, same as the success picture) + NOK (red). Only for the GitHub update (the clock restarts afterwards). Only draws + show().
  dunkel();
  if (plate16() && switchLangWeb == 3) {
    const FrWord wr = frW(W_RESET);
    for (int c = wr.c0; c <= wr.c1; c++) setPx(p16(wr.row, c), pixels.Color(255, 60, 0));  // RESET
  }
  drawOkNok(false);  // NOK (red)
  pixels.show();
}


// [V59] Result page of the local update (web page /update): OK / NOT OK message in the language of the clock (0 = DE, 3 = FR, others = EN)
enum { OTA_T_OK, OTA_T_REBOOT, OTA_T_WAIT, OTA_T_BACK, OTA_T_SAME, OTA_T_TIMEOUT, OTA_T_KO, OTA_T_KOHINT, OTA_T_REASON, OTA_T_LINK, OTA_T_NOFILE, OTA_T_COUNT };
static const char* otaT(uint8_t k) {
  static const char* const TXT[OTA_T_COUNT][3] = {
    { "Update erfolgreich", "Update successful", "Mise à jour réussie" },
    { "Die Uhr startet neu …", "The clock is restarting…", "L'horloge redémarre…" },
    { "Warte auf die Uhr … bitte nicht vom Strom trennen.", "Waiting for the clock… please do not unplug it.", "Attente de l'horloge… ne pas la débrancher." },
    { "Die Uhr ist wieder da. Version", "The clock is back. Version", "L'horloge est de retour. Version" },
    { "Die Uhr ist wieder da (Version unverändert):", "The clock is back (same version):", "L'horloge est de retour (même version) :" },
    { "Keine Antwort der Uhr nach 90 s. Stromversorgung und WLAN prüfen, dann diese Seite neu laden.", "No answer from the clock after 90 s. Check the power and the WiFi, then reload this page.", "Pas de réponse de l'horloge après 90 s. Vérifier l'alimentation et le WiFi, puis recharger cette page." },
    { "Update fehlgeschlagen", "Update failed", "Mise à jour échouée" },
    { "Die Uhr läuft weiter mit der alten Version.", "The clock keeps running with the old version.", "L'horloge continue avec l'ancienne version." },
    { "Grund", "Reason", "Cause" },
    { "Zurück", "Back", "Retour" },
    { "keine Datei empfangen oder Übertragung unvollständig", "no file received or transfer incomplete", "aucun fichier reçu ou transfert incomplet" }
  };
  const uint8_t l = (switchLangWeb == 0) ? 0 : (switchLangWeb == 3) ? 2 : 1;
  return TXT[k < OTA_T_COUNT ? k : 0][l];
}
static bool otaLocalDone = false;  // [V59] true only when the upload was written AND Update.end() succeeded (no file / unfinished upload = failure)
String otaErrText() {              // reason of a failed update (the Update library keeps it)
  const uint8_t c = Update.getError();
#if defined(ESP32)
  return String(Update.errorString()) + " (" + String(c) + ")";
#else
  return String("code ") + String(c);
#endif
}
String otaResultPage(bool ok, const String& reason) {
  String h;
  h.reserve(2600);
  h += F("<!DOCTYPE html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><meta name='color-scheme' content='dark'><title>WordClock OTA</title>"
         "<style>:root{color-scheme:dark}body{font-family:sans-serif;max-width:520px;margin:48px auto;padding:0 16px;line-height:1.6;background:#0d1014;color:#e6e9ed}h3{margin:0 0 28px;font-size:22px}p{margin:24px 0}[hidden]{display:none!important}"  // [V61] dark mode
         ".b{padding:18px 20px;border-radius:10px;border-left:6px solid #98a1ac;margin:20px 0;font-size:16px;background:#151a20;color:#e6e9ed}"
         ".ok{background:#12261b;border-color:#4cc47f;color:#b6ecca}.ko{background:#301a19;border-color:#f0716a;color:#f6b9b5}a{color:#f0962a}</style></head><body><h3>WordClock OTA Update</h3>");
  if (ok) {
    h += "<div class='b ok'><b>&#10004; "; h += otaT(OTA_T_OK); h += "</b><br>"; h += otaT(OTA_T_REBOOT); h += "</div>";
    h += "<div class='b' id='w'>"; h += otaT(OTA_T_WAIT); h += "</div>";
    h += "<div class='b ok' id='n' hidden>"; h += otaT(OTA_T_BACK); h += " <b id='o'>"; h += WORD_CLOCK_VERSION; h += "</b> &rarr; <b id='nv'></b></div>";
    h += "<div class='b ok' id='s' hidden>"; h += otaT(OTA_T_SAME); h += " <b id='sv'></b></div>";
    h += "<div class='b ko' id='t' hidden>"; h += otaT(OTA_T_TIMEOUT); h += "</div>";
    // the page asks /update until the clock answers again (it restarted); the version is in the update form (data-ver)
    h += R"WC(<script>
var t0=Date.now(),down=false,old=document.getElementById('o').textContent;
function g(i){return document.getElementById(i)}
function poll(){
 fetch('/update',{cache:'no-store',credentials:'same-origin'}).then(function(r){if(!r.ok)throw 0;return r.text()}).then(function(x){
  var m=x.match(/data-ver='([^']*)'/);if(!m)throw 0;var v=m[1];
  if(v!==old){g('w').hidden=true;g('nv').textContent=v;g('n').hidden=false;return}
  if(!down)throw 0;
  g('w').hidden=true;g('sv').textContent=v;g('s').hidden=false;
 }).catch(function(e){
  if(e instanceof TypeError)down=true;
  if(Date.now()-t0>90000){g('w').hidden=true;g('t').hidden=false}else setTimeout(poll,2000);
 });
}
setTimeout(poll,3000);
</script>)WC";
  } else {
    h += "<div class='b ko'><b>&#10006; "; h += otaT(OTA_T_KO); h += "</b><br>"; h += otaT(OTA_T_REASON); h += " : "; h += reason; h += "</div>";
    h += "<div class='b'>"; h += otaT(OTA_T_KOHINT); h += "</div>";
    h += "<p><a href='/update'>&larr; "; h += otaT(OTA_T_LINK); h += "</a></p>";
  }
  h += "</body></html>";
  return h;
}

void startLocalUpdateServer() {
  static bool updaterReady = false;
  if (!xt.pass) {
    Serial.println(F("Local update server NOT started: set a password first (web page > Extras > Security)."));
    return;
  }
  if (!updaterReady) {
    // Page HTML identique à ESP8266HTTPUpdateServer avec Firmware + FileSystem
    httpServer.on("/update", HTTP_GET, []() {
      if (!httpServer.authenticate("admin", xt.pass)) return httpServer.requestAuthentication();
      httpServer.send(200, "text/html; charset=utf-8", String(
        "<!DOCTYPE html><html><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><meta name='color-scheme' content='dark'><title>WordClock OTA</title>"
        // [V61] dark mode (same colours as the web page of the clock)
        // [V62] more air: one card per upload (title, file chooser, button on its own line), bigger margins, line-height
        "<style>:root{color-scheme:dark}body{font-family:sans-serif;max-width:520px;margin:48px auto;padding:0 16px;line-height:1.6;background:#0d1014;color:#e6e9ed}"
        "h3{margin:0 0 28px;font-size:22px}"
        "form{background:#151a20;border:1px solid #29313b;border-radius:12px;padding:22px 20px;margin:0 0 24px;display:flex;flex-direction:column;gap:16px}"
        "form b{display:block;font-size:15px}"
        "input[type=file],input[type=submit]{font:inherit;color:#e6e9ed;background:#0d1014;border:1px solid #29313b;border-radius:8px;padding:12px 14px;box-sizing:border-box;width:100%}"
        "input[type=file]::file-selector-button{font:inherit;color:#e6e9ed;background:#1b2128;border:1px solid #29313b;border-radius:6px;padding:6px 12px;margin-right:14px;cursor:pointer}"
        "input[type=submit]{background:#f0962a;border-color:#f0962a;color:#1b1104;font-weight:600;cursor:pointer;padding:13px 14px}</style></head>"
        "<body>"
        "<h3>WordClock OTA Update</h3>"
        "<form method='POST' action='/update' enctype='multipart/form-data'>"
        "<b>Firmware (.bin) :</b><input type='file' name='firmware'><input type='submit' value='Update Firmware'></form>"
        "<form method='POST' action='/update' enctype='multipart/form-data'>"
        "<b>FileSystem (LittleFS .bin) :</b><input type='file' name='filesystem'><input type='submit' value='Update FileSystem'></form>"
        // [V60] the page reads the version in the chosen file and sends it with the upload (?ver=), so the clock shows it from the first second
        "<script>var fi=document.querySelector('input[name=firmware]');fi.onchange=function(){var f=this.files[0],fm=this.form;fm.action='/update';if(!f)return;var r=new FileReader();r.onload=function(){var m=/@WCVER=(V[0-9.]+);/.exec(r.result);if(m)fm.action='/update?ver='+m[1];};r.readAsBinaryString(f);};</script>")
        + "<p style='color:#98a1ac;font-size:13px;margin:8px 4px 0'>Version: <span data-ver='" + otaOwnVer() + "'>" + otaOwnVer() + "</span></p></body></html>");   // [V59] the version is read by the result page (data-ver)
    });

    // POST /update gérant Firmware (U_FLASH) ET FileSystem (U_FS) avec animation LED
    httpServer.on("/update", HTTP_POST, []() {
      if (!httpServer.authenticate("admin", xt.pass)) return httpServer.requestAuthentication();
      const bool ok = otaLocalDone && !Update.hasError();   // [V59] no file / unfinished upload = failure (before: success + restart)
      httpServer.send(200, "text/html; charset=utf-8", otaResultPage(ok, ok ? String() : (Update.hasError() ? otaErrText() : String(otaT(OTA_T_NOFILE)))));   // [V59] OK / NOT OK page
      if (ok) {
        otaScrollEnd(1);  // [V59] "Mise à jour vers vX OK ..." (RESET + OK + full bar), then restart
        ESP.restart();
      } else {  // [V32] update failed: NOK (red) for 3 seconds, the clock keeps running and shows the time again
        otaUploaded = 0;
        otaScrollEnd(3);  // [V59] "Mise à jour ... a échoué !!!" (NOK), then the clock shows the time again
      }
    }, []() {
      if (!httpServer.authenticate("admin", xt.pass)) return;
      HTTPUpload& upload = httpServer.upload();
      if (upload.status == UPLOAD_FILE_START) {
        WiFiUDP::stopAll();
        otaLocalDone = false;   // [V59]
        otaScanReset();         // [V59] the version of the file is read while it arrives
        if (httpServer.hasArg("ver")) {  // [V60] version sent by the page (read in the file before the upload)
          String v = httpServer.arg("ver");
          bool okv = v.length() > 0 && v.length() < 24;
          for (unsigned i = 0; okv && i < v.length(); i++) okv = (v[i] >= '0' && v[i] <= '9') || v[i] == '.' || v[i] == 'V' || v[i] == 'v';
          if (okv) otaSetVer(v);
        }
        otaUploaded = 0;
        otaTotal = httpServer.hasHeader("Content-Length") ? (size_t)httpServer.header("Content-Length").toInt() : 0;
        if (upload.name == "filesystem") {
          size_t fsSize = ((size_t)&_FS_end - (size_t)&_FS_start);
          close_all_fs();
          Update.begin(fsSize, U_FS);
        } else {
          uint32_t maxSketchSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
          Update.begin(maxSketchSpace, U_FLASH);
        }
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        otaScanVer(upload.buf, upload.currentSize);  // [V59]
        if (Update.write(upload.buf, upload.currentSize) == upload.currentSize) {
          otaUploaded += upload.currentSize;
          showOtaScroll();
        }
      } else if (upload.status == UPLOAD_FILE_END) {
        otaLocalDone = Update.end(true) && !Update.hasError();   // [V59] only a finished + checked upload counts as OK
      }
      yield();
    });

    MDNS.addService("http", "tcp", 2022);
    updaterReady = true;
  }
  httpServer.begin();
  UpdatePath = "http://" + String(wchostname + wchostnamenum) + ".local:2022/update";
  UpdatePathIP = "http://" + WiFi.localIP().toString() + ":2022/update";
}








// ###########################################################################################################################################
// # Loop function which runs all the time after the startup was done:
// ###########################################################################################################################################
// [FIX] French 16 x 16 plate: CONFIG WIFI BLINKS while the setup hotspot is open and NO WiFi is saved in the memory (the clock must be configured).
// With a saved WiFi that is only out of reach (router off) the words stay lit steadily: the clock keeps trying the saved WiFi by itself.
bool setupBlinkPhase = false;  // toggles at every picture while blinking
// [FIX] French 16 x 16 plate: the WiFi works but there is still no time after 20 s (no internet, no NTP, no RTC time): HEURE + NOK instead of CONFIG WIFI.
bool noTimeWifiOk() {
  return plate16() && WiFi.status() == WL_CONNECTED && !portalActive && !timeValid && wifiUpSince != 0 && millis() - wifiUpSince > 20000UL;
}
bool setupBlinkActive() {
  return plate16() && portalActive && !timeValid && !lampMode && WiFi.SSID().length() == 0;
}

void loop() {

  httpServer.handleClient();

  ESP_WDT_FEED();  // Reset watchdog timer
  if (playActive) {  // [V5 CHANGE 3] a game from the web page is running: only show its pictures
    playLoop();
    return;
  }
  bootStage(STAGE_RUN);  // Start log: normal operation, with the current run time

  // Check WiFi connection - the clock keeps running without WiFi, the time then comes from the RTC:
  WIFI_check();
  // Check, whether something has been entered on Config Page
  checkClient();
  ESP_WDT_FEED();  // Reset watchdog timer
  handleTime();    // handle NTP / RTC time
  lumLive = true;  // [V21] the buffer holds a complete picture: the auto brightness may change it live
  serviceDelay((chrOn && (chrRun || chrAcc > 0)) ? 5 : (setupBlinkActive() ? 250 : 750));  // [V33] stopwatch counting: ~30 pictures per second instead of 1. [V46] also while paused (blinking digits, V47: faster): with 100 ms steps the on / off times were uneven
  lumLive = false;
  ambReady = false;  // [V7] ShowTheTime() takes a new snapshot for the ambient modes
  fesReady = false;  // [V33]
  alIndReady = false;  // [V34] ShowTheTime() draws the A again
  pixels.ovlClear();   // [V35]
  lumUpdate();  // Light sensor: learn the range and calculate the brightness
  tempUpdate();  // Temperature sensor: read every 10 seconds
  alTick();      // [V34] alarms / reminders (runs also when the display is off, needs a valid time)

  if (lampMode) {  // Lamp mode: all LEDs on instead of the time
    showLamp();
  } else if (!timeValid) {  // Neither NTP nor RTC delivered a time yet: show that WiFi is needed
    pixels.setBrightness(curIntensity());
    dunkel();
    SetWLAN();
  } else {
    // RainBow effects - new colors every new minute (one loop pass takes longer than a second, so "iSecond == 0" could be skipped):
    if (iMinute != lastColorMinute) {
      lastColorMinute = iMinute;
      rainbowSeed = random(0x7FFFFFFF);  // RainBow variant 1: new random colors for the words
      xmasPick();                        // [FORK] Christmas colour of the time, style 2: new colours every minute
      if (switchRainBow == 2) {          // RainBow variant 2 effect active - one random color for all words
        // [V14 CHANGE 3] only when due: every minute / 5 minutes / hour / only once (xt.rndEvery); the first colour is always drawn at once
        bool due = !rndDone;
        if (xt.rndEvery == 0) due = true;
        else if (xt.rndEvery == 1 && iMinute % 5 == 0) due = true;
        else if (xt.rndEvery == 2 && iMinute == 0) due = true;
        if (due) {
          rndDone = true;
          redVal = random(255);
          greenVal = random(255);
          blueVal = random(255);
        }
      }
    }

    // Show the display only during the set Min/Max time if option is set
    if (displayoff) {
      int displayonMin, displayonMax;
      nightTimesToday(displayonMin, displayonMax);
      DayNightMode(displayonMin, displayonMax);
    } else {
      pixels.setBrightness(curIntensity());  // DAY brightness
      ShowTheTime();
    }
  }

  ESP_WDT_FEED();  // Reset watchdog timer
  lumLive = true;  // [V21]
  serviceDelay((chrOn && (chrRun || chrAcc > 0)) ? 5 : delayval);  // [V33] [V47] also while PAUSED: with delayval (250 ms) the picture was refreshed only every ~260 ms, which beat against the blink (6 regular blinks, then a longer pause)
  lumLive = false;
  ESP_WDT_FEED();  // Reset watchdog timer

  // Web update start:
  if (servicesStarted) {
    httpServer.handleClient();
#if !defined(ESP32)
    MDNS.update();
#endif
  }

  // PING function:
  if (PING_USEMONITOR == 1 && WiFi.status() == WL_CONNECTED) PingIP();

  if (LEDsON == true && RESTmanLEDsON == true && !playActive && !(xt.ambMode && ambReady)) showLimited();  // This sends the updated pixel color to the hardware.
}


// ###########################################################################################################################################
// # Try to read settings from FLASH - initialize if WLAN ID read from flash is invalid:
// ###########################################################################################################################################
void readEEPROM() {
  //Serial.print("Copy ");
  //Serial.print(sizeof(parameter));
  //Serial.println(" bytes from flash memory to EPROM buffer: ");

  // initialize space to read parameter and hardware settings
  EEPROM.begin(EEPROM_SIZE);
  delay(10);

  // [V6 CHANGE 1] Layout settings first, the rest of the settings depends on them:
  EEPROM.get(LAY_OFFSET, lay);
  if (lay.magic != LAY_MAGIC || lay.layout > 1 || lay.maxMA > 10000) layDefaults();
  applyLay();

  // Copy bytes from EEPROM
  byte* p = (byte*)(void*)&parameter;

  int check = 0;
  for (int L = 0; L < sizeof(parameter); ++L) {
    byte b = EEPROM.read(L);

    // Don't take the checkSum itself into account
    if (L < sizeof(parameter) - sizeof(parameter.pCheckSum))
      check = check + b;

    *p++ = b;
    /*  Serial.print(F("Read FLASH Byte "));
      Serial.print(L);
      Serial.print(F(" = "));
      Serial.println(b);  */
  }

  // Check checksum
  //Serial.print("Compare checksums: ");
  //Serial.print(check);
  //Serial.print("/");
  //Serial.println(parameter.pCheckSum);

  if (check == parameter.pCheckSum) {
    // Serial.println("Checksum does match. Get parameter values from EEPROM");
    redVal = parameter.pRed;
    greenVal = parameter.pGreen;
    blueVal = parameter.pBlue;
    showDate = parameter.pShowDate;
    showDateIntervalSec = parameter.pShowDateIntervalSec;
    useHTU21 = parameter.pUseHTU21;
    showTemp = parameter.pShowTemp;
    showTempIntervalSec = parameter.pShowTempIntervalSec;
    showHumidity = parameter.pShowHumidity;
    showHumidityIntervalSec = parameter.pShowHumidityIntervalSec;
    if (showDateIntervalSec < 30 || showDateIntervalSec > 86400) showDateIntervalSec = 60;
    if (showTempIntervalSec < 30 || showTempIntervalSec > 86400) showTempIntervalSec = 300;
    if (showHumidityIntervalSec < 30 || showHumidityIntervalSec > 86400) showHumidityIntervalSec = 300;
    useBootText = parameter.pUseBootText;
    parameter.pBootText1[20] = 0;
    parameter.pBootText2[20] = 0;
    bootText1 = String(parameter.pBootText1);
    bootText2 = String(parameter.pBootText2);
    displayoff = parameter.pdisplayoff;
    useNightLEDs = parameter.puseNightLEDs;
    displayonmaxMO = parameter.pdisplayonmaxMO;
    displayonminMO = parameter.pdisplayonminMO;
    displayonmaxTU = parameter.pdisplayonmaxTU;
    displayonminTU = parameter.pdisplayonminTU;
    displayonmaxWE = parameter.pdisplayonmaxWE;
    displayonminWE = parameter.pdisplayonminWE;
    displayonmaxTH = parameter.pdisplayonmaxTH;
    displayonminTH = parameter.pdisplayonminTH;
    displayonmaxFR = parameter.pdisplayonmaxFR;
    displayonminFR = parameter.pdisplayonminFR;
    displayonmaxSA = parameter.pdisplayonmaxSA;
    displayonminSA = parameter.pdisplayonminSA;
    displayonmaxSU = parameter.pdisplayonmaxSU;
    displayonminSU = parameter.pdisplayonminSU;
    wchostnamenum = parameter.pwchostnamenum;
    useupdate = parameter.puseupdate;
    useresturl = parameter.puseresturl;
    powersupply = parameter.ppowersupply;
    useledtest = parameter.puseledtest;
    usesetwlan = parameter.pusesetwlan;
    useshowip = parameter.puseshowip;
    switchRainBow = parameter.pswitchRainBow;
    switchLangWeb = parameter.pswitchLangWeb;
    switchLEDOrder = parameter.pswitchLEDOrder;
    
     useCustomMinuteOrder = parameter.puseCustomMinuteOrder;
    // Load custom minute order if enabled and valid; otherwise fall back to default mapping
    int tmpOrder[4] = {parameter.pMinuteOrder1, parameter.pMinuteOrder2, parameter.pMinuteOrder3, parameter.pMinuteOrder4};
    bool tmpOk = true;
    for (int k = 0; k < 4; k++) {
      if (tmpOrder[k] < 0 || tmpOrder[k] >= NUMPIXELS) { tmpOk = false; break; }
    }
    if (useCustomMinuteOrder && tmpOk && isUnique4(tmpOrder)) {
      for (int k = 0; k < 4; k++) minuteLedOrder[k] = tmpOrder[k];
    } else {
      useCustomMinuteOrder = 0;
      setDefaultMinuteLedOrderFromSwitch();
    }
        
    blinkTime = parameter.pBlinkTime;
    DEspecial1 = layoutBig ? 0 : parameter.pDEspecial1;  // [V6 CHANGE 3] DREIVIERTEL only exists on the standard panel
    dcwFlag = parameter.pDCWFlag;
    useRTC = parameter.puseRTC;
    intensity = parameter.pIntensity;
    intensityNight = parameter.pIntensityNight;
    PING_IP_ADDR1_O1 = parameter.pPING_IP_ADDR1_O1;
    PING_IP_ADDR1_O2 = parameter.pPING_IP_ADDR1_O2;
    PING_IP_ADDR1_O3 = parameter.pPING_IP_ADDR1_O3;
    PING_IP_ADDR1_O4 = parameter.pPING_IP_ADDR1_O4;
    PING_IP_ADDR2_O1 = parameter.pPING_IP_ADDR2_O1;
    PING_IP_ADDR2_O2 = parameter.pPING_IP_ADDR2_O2;
    PING_IP_ADDR2_O3 = parameter.pPING_IP_ADDR2_O3;
    PING_IP_ADDR2_O4 = parameter.pPING_IP_ADDR2_O4;
    PING_IP_ADDR3_O1 = parameter.pPING_IP_ADDR3_O1;
    PING_IP_ADDR3_O2 = parameter.pPING_IP_ADDR3_O2;
    PING_IP_ADDR3_O3 = parameter.pPING_IP_ADDR3_O3;
    PING_IP_ADDR3_O4 = parameter.pPING_IP_ADDR3_O4;
    PING_TIMEOUTNUM = parameter.pPING_TIMEOUTNUM;
    PING_DEBUG_MODE = parameter.pPING_DEBUG_MODE;
    PING_USEMONITOR = parameter.pPING_USEMONITOR;
    String ntp(parameter.pNTPServer);
    ntpServer = ntp;
    String tz(parameter.pTimeZone);
    timeZone = tz;
  } else {
    Serial.println(F("Checksum does not match. New program version or new installed ESP detected..."));
  }

  // Hardware settings (pins), use the defaults from settings.h if none are stored yet:
  EEPROM.get(HW_OFFSET, hw);
  if (hw.magic != HW_MAGIC || !validPin(hw.ledPin) || !validPin(hw.sdaPin) || !validPin(hw.sclPin)) {
    hw.magic = HW_MAGIC;
    hw.ledPin = PIN;
    hw.sdaPin = SDA_PIN;
    hw.sclPin = SCL_PIN;
    hw.rtcUtc = 0;
    hw.reserved = 0;
  }

  // Floating text settings (styles, speeds), use the defaults if none are stored yet:
  EEPROM.get(TXT_OFFSET, txt);
  if (txt.magic != TXT_MAGIC || txt.dateStyle > 2 || txt.dateSep > 3 /* [V4 CHANGE 1] */ || txt.tempStyle > 3 || txt.humStyle > 3 ||  /* [V2] 3 = compact + bar */ txt.dateSpeed < 30 || txt.dateSpeed > 600 || txt.tempSpeed < 30 || txt.tempSpeed > 600 || txt.humSpeed < 30 || txt.humSpeed > 600 || txt.holdMs < 300 || txt.holdMs > 6000) txtDefaults();
  if (txt.dateFmt > 4) txt.dateFmt = 0;  // [V52] invalid -> numeric

  // [V5] Emoji / greeting settings, use the defaults if none are stored yet:
  EEPROM.get(FX_OFFSET, fx);
  if (fx.magic != FX_MAGIC || fx.emojiMode > 1 || fx.emojiIntSec < 30 || fx.emojiIntSec > 43200) fxDefaults();

  // [V7] Extras (password, API key, birthdays, ambient mode):
  EEPROM.get(XT_OFFSET, xt);
  if (xt.magic != XT_MAGIC || xt.ambMode > 9 || xt.bdayEvery < 1 || xt.bdayEvery > 24) {
    xtDefaults();
    writeXtConfig();
  }
  xt.pass[32] = xt.apPass[32] = xt.token[16] = 0;
  // [V9] pomodoro minutes were added later: an old record has garbage / 0 there -> use the defaults without touching the rest
  if (xt.pomoWork < 1 || xt.pomoWork > 99) xt.pomoWork = 25;
  if (xt.pomoBrk < 1 || xt.pomoBrk > 99) xt.pomoBrk = 5;
  if (xt.pomoLng < 1 || xt.pomoLng > 99) xt.pomoLng = 15;
  if (xt.tmrFlash > 7) xt.tmrFlash = 0;  // [V33] 0 = green (like before)
  // [V13 CHANGE 1] an old record has garbage behind the pomodoro bytes: take over the 6 old switches (ntfOff) and set the marker
  if (xt.ntfOk != NTF_OK || xt.ntfOff32 > 0x7FFFFFUL) {
    xt.ntfOff32 = xt.ntfOff & 63;
    xt.ntfOk = NTF_OK;
    writeXtConfig();
  }
  // [V14] old record: garbage behind ntfOk -> defaults (interval text off, rainbow per word, random every minute, speed 80 ms like the old boot text)
  if (xt.v14Ok != V14_OK || xt.cusOn > 1 || xt.rbSub > 1 || xt.rndEvery > 3 || xt.cusInt < 30 || xt.cusInt > 86400 || xt.cusSpeed < 30 || xt.cusSpeed > 600) {
    xt.v14Ok = V14_OK; xt.cusOn = 0; xt.rbSub = 0; xt.rndEvery = 0; xt.cusInt = 300; xt.cusSpeed = 80;
    writeXtConfig();
  }
  // [V16] old record: garbage behind cusText -> no update error; the free text starts with the old boot text 2 (it was the interval text since V14)
  if (xt.v16Ok != V16_OK) {
    xt.v16Ok = V16_OK; xt.updErr = 0; xt.updRssi = 0;
    strlcpy(xt.cusText, bootText2.c_str(), sizeof(xt.cusText));
    writeXtConfig();
  }
  xt.cusText[sizeof(xt.cusText) - 1] = 0;
  // Sunrise and sunset settings, switched off if none are stored yet:
  EEPROM.get(SUN_OFFSET, sun);
  if (sun.magic != SUN_MAGIC || !(sun.lat >= -90 && sun.lat <= 90) || !(sun.lon >= -180 && sun.lon <= 180)
      || sun.riseOffset < -120 || sun.riseOffset > 120 || sun.setOffset < -120 || sun.setOffset > 120) {
    memset(&sun, 0, sizeof(sun));
    sun.magic = SUN_MAGIC;
  }

  // MQTT connection to Home Assistant, switched off if none is stored yet:
  EEPROM.get(MQTT_OFFSET, mqttCfg);
  if (mqttCfg.magic != MQTT_MAGIC || mqttCfg.on > 1) {
    memset(&mqttCfg, 0, sizeof(mqttCfg));
    mqttCfg.magic = MQTT_MAGIC;
    mqttCfg.port = 1883;
  }
  mqttCfg.host[sizeof(mqttCfg.host) - 1] = 0;
  mqttCfg.user[sizeof(mqttCfg.user) - 1] = 0;
  mqttCfg.pass[sizeof(mqttCfg.pass) - 1] = 0;
  if (mqttCfg.port == 0) mqttCfg.port = 1883;

  // Light sensor, switched off if none is stored yet:
  EEPROM.get(LUM_OFFSET, lum);
  if (lum.magic != LUM_MAGIC || lum.on > 1 || lum.invert > 1 || lum.bMin < 1 || lum.bMin > 255 || lum.bMax < 1 || lum.bMax > 255
      || lum.pin < 0 || lum.pin > 48 || !(lum.adcMin >= 0 && lum.adcMin <= 1023) || !(lum.adcMax >= 0 && lum.adcMax <= 1023)) {
    lumDefaults();
  }
  if (lum.curve1 > 4) lum.curve1 = 0;  // [V49] invalid -> treated as the default (square)
  lumLastDecay = millis();

  // Temperature sensor, switched on (automatic detection) if none is stored yet:
  EEPROM.get(TEMP_OFFSET, tempCfg);
  if (tempCfg.magic != TEMP_MAGIC || tempCfg.on > 1 || tempCfg.pin < 0 || tempCfg.pin > 48) {
    tempDefaults();
  }
  tempCfg.on = 1;  // [V19] the 1-wire sensor is always on (auto detection); only its pin is configurable (System > Hardware)

  // [V30] second part of the long birthday names (own record at the very end, empty if none is stored yet):
  EEPROM.get(BDX_OFFSET, bdx);
  if (bdx.magic != BDX_MAGIC) {
    memset(&bdx, 0, sizeof(bdx));
    bdx.magic = BDX_MAGIC;
  }
  for (int i = 0; i < 16; i++) bdx.ext[i][sizeof(bdx.ext[i]) - 1] = 0;

  // [FORK] colour of the hourly blink (orange if none is stored yet):
  EEPROM.get(BK_OFFSET, blinkCol);
  if (blinkCol.magic != BK_MAGIC) {
    blinkCol.magic = BK_MAGIC;
    blinkCol.r = 255; blinkCol.g = 128; blinkCol.b = 0; blinkCol.reserved = 0;
  }

  // [FORK] Christmas colour of the time (off if none is stored yet):
  EEPROM.get(XM_OFFSET, xmasCfg);
  if (xmasCfg.magic != XM_MAGIC || xmasCfg.on > 1 || xmasCfg.style > 2 || xmasCfg.unit > 1 || xmasCfg.all > 1) {
    memset(&xmasCfg, 0, sizeof(xmasCfg));
    xmasCfg.magic = XM_MAGIC;
    xmasCfg.r = 255;
  }

  // [V33] own end-of-timer text (none if nothing is stored yet):
  EEPROM.get(TD_OFFSET, tdCfg);
  if (tdCfg.magic != TD_MAGIC) {
    memset(&tdCfg, 0, sizeof(tdCfg));
    tdCfg.magic = TD_MAGIC;
  }
  tdCfg.txt[sizeof(tdCfg.txt) - 1] = 0;

  // [V33] version at startup (off if nothing is stored yet):
  EEPROM.get(BV_OFFSET, bvCfg);
  if (bvCfg.magic != BV_MAGIC || bvCfg.on > 1) {
    memset(&bvCfg, 0, sizeof(bvCfg));
    bvCfg.magic = BV_MAGIC;
  }
  bvCfg.txt[sizeof(bvCfg.txt) - 1] = 0;

  // [V53] template of the date format "own text" (empty if nothing is stored yet):
  EEPROM.get(DF_OFFSET, dfCfg);
  if (dfCfg.magic != DF_MAGIC) {
    memset(&dfCfg, 0, sizeof(dfCfg));
    dfCfg.magic = DF_MAGIC;
  }
  dfCfg.tpl[sizeof(dfCfg.tpl) - 1] = 0;

  // [V54] sunrise / sunset text (off, short words, every hour if nothing is stored yet):
  EEPROM.get(SS_OFFSET, ssCfg);
  if (ssCfg.magic != SS_MAGIC || ssCfg.on > 1 || ssCfg.fmt > 2 || ssCfg.what > 2 || ssCfg.interval < 30 || ssCfg.interval > 86400 || ssCfg.speed < 30 || ssCfg.speed > 600) {
    memset(&ssCfg, 0, sizeof(ssCfg));
    ssCfg.magic = SS_MAGIC;
    ssCfg.fmt = 1;
    ssCfg.interval = 3600;
    ssCfg.speed = 150;
  }
  if (ssCfg.real > 3) ssCfg.real = 0;

  // [V55] vibrator (off; pin = VIBRATOR_PIN of settings.h, pattern 0 if nothing is stored yet):
  EEPROM.get(VB_OFFSET, vbCfg);
  if (vbCfg.magic != VB_MAGIC) {
    memset(&vbCfg, 0, sizeof(vbCfg));
    vbCfg.magic = VB_MAGIC;
    vbCfg.pin = VIBRATOR_PIN;
    vbCfg.on = (VIBRATOR_PIN >= 0) ? 1 : 0;
  }
  if (vbCfg.pin < -1 || vbCfg.pin > 48) vbCfg.pin = -1;
  vbCfg.on = vbCfg.on ? 1 : 0;
  if (vbCfg.pat >= VB_NPAT) vbCfg.pat = 0;
  if (vbCfg.ext != VB_EXT) {
    if (vbCfg.ext != VB_EXT_V56) {  // [V56] power / volume added behind the old record: full power, full volume
      vbCfg.pow = 100;
      vbCfg.bzVol = 100;
    }
    for (int i = 0; i < AL_MAX; i++) vbCfg.ep[i] = vbCfg.pat;  // [V57] every entry keeps the pattern that was used until now
    vbCfg.ext = VB_EXT;
  }
  for (int i = 0; i < AL_MAX; i++) if (vbCfg.ep[i] > VB_NPAT) vbCfg.ep[i] = vbCfg.pat;
  vbCfg.pow = (uint8_t)constrain((int)vbCfg.pow, 10, 100);
  vbCfg.bzVol = (uint8_t)constrain((int)vbCfg.bzVol, 5, 100);

  // [FIX] countdown of the birthdays (off, 30 days before, every 2 hours if nothing is stored yet):
  EEPROM.get(CD_OFFSET, cdCfg);
  if (cdCfg.magic != CD_MAGIC || cdCfg.on > 1 || cdCfg.within < 1 || cdCfg.within > 366 || cdCfg.every < 15 || cdCfg.every > 1440) {
    memset(&cdCfg, 0, sizeof(cdCfg));
    cdCfg.magic = CD_MAGIC;
    cdCfg.within = 30;
    cdCfg.every = 120;
  }
  if (cdCfg.ext != 0x58 || cdCfg.dFrom > 23 || cdCfg.cFrom > 23 || cdCfg.dTo > 24 || cdCfg.cTo > 24) {  // [V58] older record: no window = all day
    cdCfg.dFrom = cdCfg.cFrom = 0;
    cdCfg.dTo = cdCfg.cTo = 24;
    cdCfg.ext = 0x58;
  }

  // [V34] alarms (none, snooze 9 minutes, ringing 60 seconds if nothing is stored yet):
  EEPROM.get(AL_OFFSET, alCfg);
  if (alCfg.magic != AL_MAGIC) {
    memset(&alCfg, 0, sizeof(alCfg));
    alCfg.magic = AL_MAGIC;
    alCfg.snooze = 9;
    alCfg.ring = 60;
  }
  alCfg.snooze = (uint8_t)constrain((int)alCfg.snooze, 1, 60);
  alCfg.ring = (uint8_t)constrain((int)alCfg.ring, 10, 240);
  if (alCfg.n > AL_MAX) alCfg.n = 0;
  for (int i = 0; i < AL_MAX; i++) {
    alCfg.e[i].txt[sizeof(alCfg.e[i].txt) - 1] = 0;
    if (alCfg.e[i].h > 23 || alCfg.e[i].m > 59 || alCfg.e[i].kind > 1 || alCfg.e[i].on > 1) memset(&alCfg.e[i], 0, sizeof(alEntry));
  }

  // [V34] buzzer + A indicator (buzzer pin of settings.h, A steady in the colour of the clock, if nothing is stored yet):
  EEPROM.get(AL2_OFFSET, al2);
  if (al2.magic != AL2_MAGIC) {
    memset(&al2, 0, sizeof(al2));
    al2.magic = AL2_MAGIC;
    al2.bzPin = BUZZER_PIN;
    al2.bzOn = (BUZZER_PIN >= 0) ? 1 : 0;
    al2.aMin = 15;
    al2.aMax = 100;
    al2.aR = 255;
    al2.aG = 150;
    al2.aB = 0;
  }
  if (al2.bzPin < -1 || al2.bzPin > 48) al2.bzPin = -1;
  al2.bzOn = al2.bzOn ? 1 : 0;
  if (al2.bzType > 1) al2.bzType = 0;
  if (!alSndOk(al2.bzMel)) al2.bzMel = 0;  // [V56] 0..3 or 5..12
  if (al2.aMode > 1) al2.aMode = 0;
  al2.aUse = al2.aUse ? 1 : 0;
  al2.aMax = (uint8_t)constrain((int)al2.aMax, 1, 100);
  al2.aMin = (uint8_t)constrain((int)al2.aMin, 1, (int)al2.aMax);
  if (al2.ext != AL2_EXT) {  // [V35] fields added behind the old record (the old "time + text + time" bytes are no longer used)
    memset(al2.rsv, 0, sizeof(al2.rsv));
    memset(al2.mel, 0, sizeof(al2.mel));
    al2.tMode = 0;
    al2.tR = 255; al2.tG = 150; al2.tB = 0;
    al2.xMode = 0;
    al2.xR = 255; al2.xG = 150; al2.xB = 0;
    al2.ext = AL2_EXT;
  }
  for (int i = 0; i < AL_MAX; i++)
    if (al2.mel[i] > AL_SND_MAX) al2.mel[i] = 0;  // [V56] 4 = silent, 5..12 = new sounds
  if (al2.ext2 != AL2_EXT2) {  // [V36] separate colour for the minutes (default: grey, like the old default)
    al2.mMode = 0;
    al2.mR = 110; al2.mG = 110; al2.mB = 110;
    al2.ext2 = AL2_EXT2;
  }
  if (al2.ext3 != AL2_EXT3) {  // [V36] the button pin can be changed on the web page: the first value is the BUTTON_PIN of settings.h
    al2.btnPin = (int16_t)BUTTON_PIN;
    al2.ext3 = AL2_EXT3;
  }
  if (al2.btnPin < -1 || al2.btnPin > 48) al2.btnPin = -1;
  if (al2.btnPin >= 0 && !btnPinAllowed(al2.btnPin)) al2.btnPin = -1;   // [V62] saved on GPIO16 (D0, no pull-up): button switched off, no more reset loop
  if (al2.ext4 != AL2_EXT4) {  // [FORK] indicator switch: older records show the A / R as before
    al2.indOff = 0;
    al2.ext4 = AL2_EXT4;
  }
  al2.indOff = al2.indOff ? 1 : 0;
  if (al2.tMode > 7) al2.tMode = 0;
  if (al2.xMode > 7) al2.xMode = 0;
  if (al2.mMode > 7) al2.mMode = 0;
}


// ###########################################################################################################################################
// # Write current parameter settings to flash:
// ###########################################################################################################################################
void writeEEPROM() {
  //Serial.println("Write parameter into EEPROM");
  parameter.pRed = redVal;
  parameter.pGreen = greenVal;
  parameter.pBlue = blueVal;
  parameter.pIntensity = intensity;
  parameter.pIntensityNight = intensityNight;
  parameter.pDCWFlag = dcwFlag;
  parameter.puseRTC = useRTC;
  parameter.pBlinkTime = blinkTime;
  parameter.pDEspecial1 = DEspecial1;
  ntpServer.toCharArray(parameter.pNTPServer, sizeof(parameter.pNTPServer));
  timeZone.toCharArray(parameter.pTimeZone, sizeof(parameter.pTimeZone));
  parameter.pShowDate = showDate;
  parameter.pShowDateIntervalSec = showDateIntervalSec;
  parameter.pUseHTU21 = useHTU21;
  parameter.pShowTemp = showTemp;
  parameter.pShowTempIntervalSec = showTempIntervalSec;
  parameter.pShowHumidity = showHumidity;
  parameter.pShowHumidityIntervalSec = showHumidityIntervalSec;
  parameter.pUseBootText = useBootText;
  memset(parameter.pBootText1, 0, sizeof(parameter.pBootText1));
  memset(parameter.pBootText2, 0, sizeof(parameter.pBootText2));
  bootText1.toCharArray(parameter.pBootText1, sizeof(parameter.pBootText1));
  bootText2.toCharArray(parameter.pBootText2, sizeof(parameter.pBootText2));
  parameter.pdisplayoff = displayoff;
  parameter.puseNightLEDs = useNightLEDs;
  parameter.pdisplayonmaxMO = displayonmaxMO;
  parameter.pdisplayonminMO = displayonminMO;
  parameter.pdisplayonmaxTU = displayonmaxTU;
  parameter.pdisplayonminTU = displayonminTU;
  parameter.pdisplayonmaxWE = displayonmaxWE;
  parameter.pdisplayonminWE = displayonminWE;
  parameter.pdisplayonmaxTH = displayonmaxTH;
  parameter.pdisplayonminTH = displayonminTH;
  parameter.pdisplayonmaxFR = displayonmaxFR;
  parameter.pdisplayonminFR = displayonminFR;
  parameter.pdisplayonmaxSA = displayonmaxSA;
  parameter.pdisplayonminSA = displayonminSA;
  parameter.pdisplayonmaxSU = displayonmaxSU;
  parameter.pdisplayonminSU = displayonminSU;
  parameter.pwchostnamenum = wchostnamenum;
  parameter.puseupdate = useupdate;
  parameter.puseresturl = useresturl;
  parameter.ppowersupply = powersupply;
  parameter.puseledtest = useledtest;
  parameter.pusesetwlan = usesetwlan;
  parameter.puseshowip = useshowip;
  parameter.pswitchRainBow = switchRainBow;
  parameter.pswitchLangWeb = switchLangWeb;
  parameter.pswitchLEDOrder = switchLEDOrder;
  parameter.puseCustomMinuteOrder = useCustomMinuteOrder;
  parameter.pMinuteOrder1 = minuteLedOrder[0];
  parameter.pMinuteOrder2 = minuteLedOrder[1];
  parameter.pMinuteOrder3 = minuteLedOrder[2];
  parameter.pMinuteOrder4 = minuteLedOrder[3];
  parameter.pPING_IP_ADDR1_O1 = PING_IP_ADDR1_O1;
  parameter.pPING_IP_ADDR1_O2 = PING_IP_ADDR1_O2;
  parameter.pPING_IP_ADDR1_O3 = PING_IP_ADDR1_O3;
  parameter.pPING_IP_ADDR1_O4 = PING_IP_ADDR1_O4;
  parameter.pPING_IP_ADDR2_O1 = PING_IP_ADDR2_O1;
  parameter.pPING_IP_ADDR2_O2 = PING_IP_ADDR2_O2;
  parameter.pPING_IP_ADDR2_O3 = PING_IP_ADDR2_O3;
  parameter.pPING_IP_ADDR2_O4 = PING_IP_ADDR2_O4;
  parameter.pPING_IP_ADDR3_O1 = PING_IP_ADDR3_O1;
  parameter.pPING_IP_ADDR3_O2 = PING_IP_ADDR3_O2;
  parameter.pPING_IP_ADDR3_O3 = PING_IP_ADDR3_O3;
  parameter.pPING_IP_ADDR3_O4 = PING_IP_ADDR3_O4;
  parameter.pPING_TIMEOUTNUM = PING_TIMEOUTNUM;
  parameter.pPING_DEBUG_MODE = PING_DEBUG_MODE;
  parameter.pPING_USEMONITOR = PING_USEMONITOR;

  // calculate checksum
  byte* p = (byte*)(void*)&parameter;
  parameter.pCheckSum = 0;
  for (int L = 0; L < sizeof(parameter) - sizeof(parameter.pCheckSum); ++L) {
    byte b = *p++;
    parameter.pCheckSum = parameter.pCheckSum + b;
  }
  // Write data to EEPROM
  p = (byte*)(void*)&parameter;
  for (int L = 0; L < sizeof(parameter); ++L) {
    byte b = *p++;
    EEPROM.write(L, b);
    // Serial.print("Write FLASH Byte ");
    // Serial.print(L);
    // Serial.print(" = ");
    // Serial.println(b);
  }
  EEPROM.commit();
}


// ###########################################################################################################################################
// # Check for HTML respond from Client logged on to Web page:
// ###########################################################################################################################################
// Answers waiting requests of the configuration page, the REST functions and the WiFi Manager hotspot.
void checkClient() {
  if (portalActive) wifiManager.process();
  if (servicesStarted) {
    server.handleClient();
    // [V48] the update server and mDNS (http://WordClock<n>.local) used to be served only by loop() between two passes: while a text / animation
    // (date, temperature, humidity, ...) ran for several seconds they did not answer. Now every wait (serviceDelay / textDelay / fxWait) serves them too.
    httpServer.handleClient();
#if !defined(ESP32)
    MDNS.update();
#endif
  }
  if (useresturl && server1) server1->handleClient();
  if (servicesStarted) mqttLoop();  // Home Assistant: commands, state, reconnect
}

// Delay that keeps the configuration page and the REST functions responsive:
void serviceDelay(unsigned long ms) {
  unsigned long start = millis();
  do {
    checkClient();
    checkResetButton();  // [FORK] WiFi reset button, polled every ~5 ms
    alBzTick();          // [V34] buzzer: rhythm / melody while an alarm rings
    alIndTick();         // [V34] the A fades / blinks (snooze) while the loop waits
    ambientTick();       // [V7] ambient modes
    festiveTick();       // [V33] Christmas snow / New Year sparkles on the clock
    lumTick();           // [V21] auto brightness in real time
    delay(5);
  } while (millis() - start < ms);
}

// [V37] Delay for the scrolling texts (IP, date, temperature, humidity, own text, boot texts): the web page, the REST functions and the button
// stay responsive while a text runs. Before, these texts used a plain delay(), so the configuration page did not answer until the text was finished.
// Only the client / button / buzzer are serviced here, the picture of the text itself is not touched (no ambient / auto-brightness repaint).
// [V37] Returns false when a test button of the web page asked to stop the text (animAbortReq): the caller then leaves its loop.
bool textDelay(unsigned long ms) {
  unsigned long start = millis();
  do {
    checkClient();
    checkResetButton();
    alBzTick();
    if (animAbortReq) return false;
    ambTextTick();  // [V38] the ambient effect keeps moving while a text / temperature / humidity stays on
    delay(5);
  } while (millis() - start < ms);
  return !animAbortReq;
}


// ###########################################################################################################################################
// # Read current date & time from RTC:
// ###########################################################################################################################################
// Sets the clock of the ESP from the RTC, so the WordClock shows the time without WiFi.
bool rtcReadTime() {
  if (!checkRTC()) {
    rtcLastRead = RTC_READ_MISSING;
    return false;
  }
  if (rtc.lostPower()) {  // The RTC was without power (battery empty?), so its time is not usable
    if (lastRequest == 0) Serial.println(F("rtcReadTime() - RTC lost its time (battery empty?) - waiting for NTP"));
    rtcLastRead = RTC_READ_LOSTPOWER;
    rtcTimeValid = false;
    lastRequest = millis() | 1;
    return false;
  }
  uint32_t t = rtc.now().unixtime();
  if (!hw.rtcUtc) {  // Versions before V6.1.0 stored the local time in the RTC: convert it to UTC
    time_t local = (time_t)t;
    struct tm tmLocal;
    gmtime_r(&local, &tmLocal);
    tmLocal.tm_isdst = -1;
    t = (uint32_t)mktime(&tmLocal);
  }
  lastRequest = millis() | 1;
  if ((time_t)t < MIN_VALID_TIME) {
    Serial.println(F("rtcReadTime() - RTC time is before 2024 - waiting for NTP"));
    rtcLastRead = RTC_READ_INVALID;
    rtcTimeValid = false;
    return false;
  }
  rtcLastRead = RTC_READ_OK;
  rtcTimeValid = true;
  timeval tv = { (time_t)t, 0 };
  settimeofday(&tv, nullptr);
  Serial.println(F("rtcReadTime() - get time from RTC"));
  return true;
}


// ###########################################################################################################################################
// # Show the IP-address on the display:
// ###########################################################################################################################################
void showIP() {
  XmasTextScope xmasScope;  // [FORK] Christmas colour of the time: the IP-address follows it
  IPAddress ip = WiFi.localIP();
  Serial.print(F("Displaying IP address "));
  Serial.println(ip);

  for (int x = txtCols(); x > -75; x--) {
    bootStage(STAGE_SHOWIP);  // Start log: keeps the run time current while the IP-address scrolls
    dunkel();
    int ipUnit = 0;  // [V38] rainbow "per word": every digit / dot of the IP-address its own colour, the word IP too
    txtUnit = 20;
    if (plate16()) FR_SET(frW(W_IP), 1);  // [FORK] Allume le mot "IP" sur la matrice 16x16 pendant le défilement
    int offSet = x;
    // Loop over 4 bytes of IP Address
    for (int idx = 0; idx < 4; idx++) {
      uint8_t octet = ip[idx];
      // per letter: every digit / dot its own colour; per word: every group of digits AND every dot (xxx . xxx . xxx . xxx = 7 colours)
      txtUnit = txtPerLetter() ? ipUnit++ : idx * 2;
      printAt(octet / 100, offSet, 2);
      octet = octet % 100;
      offSet = offSet + 6;
      txtUnit = txtPerLetter() ? ipUnit++ : idx * 2;
      printAt(octet / 10, offSet, 2);
      offSet = offSet + 6;
      txtUnit = txtPerLetter() ? ipUnit++ : idx * 2;
      printAt(octet % 10, offSet, 2);
      offSet = offSet + 6;
      // add delimiter between octets
      if (idx < 3) {
        txtUnit = txtPerLetter() ? ipUnit++ : idx * 2 + 1;
        setLED(ledXY(offSet, 2), ledXY(offSet, 2), -1);  //sets point
        offSet++;
      }
    }
    txtUnit = -1;
    showLimited();
    if (!textDelay(150)) break;  // set speed of timeshift [V37]
  }
}


// ###########################################################################################################################################
// #  Switch off all LEDs:
// ###########################################################################################################################################
void dunkel() {
  pixels.ovlClear();  // [V35] a new picture: the overlay LEDs (A / R / words of the alarms) are set again by alIndicator()
  memset(ambKeep, 0, sizeof(ambKeep));  // [V38] a new picture: nothing is protected from the ambient effect any more
  for (int i = 0; i < NUMPIXELS; i++) {
    setPx(i, pixels.Color(0, 0, 0));  // Switch off all LEDs
  }
}


// ###########################################################################################################################################
// # Switch on default Text "ES IST" / "IT IS" / "IL EST": (DE, EN or FR depending on the set web configuration language)
// ###########################################################################################################################################
void defaultText() {
  if (switchLangWeb == 3) {  // FR
    FR_SET(FR_IL, 1);        // IL
    FR_SET(FR_EST, 1);       // EST
  } else if (switchLangWeb == 1) {  // EN
    setLED(9, 10, 1);        // IT
    setLED(6, 7, 1);         // IS
  } else {                   // DE
    setLED(9, 10, 1);        // ES
    setLED(5, 7, 1);         // IST
  }
}


// [V17] Pictures (emojis, icons, game frames): the French plate has 11 rows, the others 10 (shown in the lower 10 rows of the matrix).
// [V19] The small 16 x 16 plate shows texts, pictures and games on its inner 14 x 14 LEDs (the border = the 4 minute LEDs and the outer rows / columns stay dark).
inline int txtCols() { return plate16() ? 14 : 11; }   // columns of the scrolling texts
inline int imgCols() { return plate16() ? 14 : 11; }   // columns of pictures / game frames
inline int imgRows() { return plate16() ? 14 : (switchLangWeb == 3 ? 11 : 10); }
inline int imgY(int r) { return imgRows() - 1 - r; }  // row from the top -> y for ledXY()
int ledXY(int x, int y);
inline int imgLed(int c, int r) { return plate16() ? p16(r + 1, c + 1) : ledXY(c, imgY(r)); }  // picture pixel (column, row from the top) -> LED number
// The built-in pictures are 11 x 10: on the 11-row plate the middle row (5) is shown twice, on the 14 x 14 plate they are enlarged
inline int imgSrcRow(int r) { return plate16() ? (r * 10) / 14 : ((imgRows() == 11 && r > 5) ? r - 1 : r); }
inline int imgSrcCol(int c) { return plate16() ? (c * 11) / 14 : c; }

// ###########################################################################################################################################
// # Convert x/y coordinates into LED number return -1 for invalid coordinate:
// ###########################################################################################################################################
int ledXY(int x, int y) {
  // x = 0 is the left column, y = 0 is the bottom row (y counts upwards, like the digit font expects)
  // 11 x 11 matrix, serpentine from the top left: LED 0 = top left, row 0 runs left -> right, row 1 right -> left, ...
  // If outside panel return -1
  if ((x < 0) || (x >= txtCols()) || (y < 0) || (y > 10))
    return -1;
  int row = 10 - y;  // row counted from the top
  if (plate16()) return p16(row + PLATE16_Y0, x + PLATE16_X0);  // [V19] 16 x 16 plate: text window of 14 columns
  int ledNr = row * 11;
  if ((row % 2) == 0)
    ledNr = ledNr + x;
  else
    ledNr = ledNr + 10 - x;
  return ledNr;
}


// ###########################################################################################################################################
// # Sets, where the numbers from 1 to 9 are printed:
// ###########################################################################################################################################
void printAt(int ziffer, int x, int y) {
  switch (ziffer) {
    case 0:                                 //number 0
      setLEDLine(x + 1, x + 3, y + 6, -1);  //-1 is true, so switchOn
      for (int yd = 1; yd < 6; yd++) {
        setLED(ledXY(x, y + yd), ledXY(x, y + yd), -1);
        setLED(ledXY(x + 4, y + yd), ledXY(x + 4, y + yd), -1);
      }
      setLEDLine(x + 1, x + 3, y, -1);
      break;

    case 1:  //number 1
      setLED(ledXY(x + 3, y + 5), ledXY(x + 3, y + 5), -1);
      setLED(ledXY(x + 2, y + 4), ledXY(x + 2, y + 4), -1);
      for (int yd = 0; yd <= 6; yd++) {
        setLED(ledXY(x + 4, y + yd), ledXY(x + 4, y + yd), -1);
      }
      break;

    case 2:  //number 2
      for (int d = 1; d <= 4; d++) {
        setLED(ledXY(x + d, y + d), ledXY(x + d, y + d), -1);
      }
      setLEDLine(x, x + 4, y, -1);
      setLED(ledXY(x, y + 5), ledXY(x, y + 5), -1);
      setLED(ledXY(x + 4, y + 5), ledXY(x + 4, y + 5), -1);
      setLEDLine(x + 1, x + 3, y + 6, -1);
      break;

    case 3:  //number 3
      for (int yd = 1; yd <= 2; yd++) {
        setLED(ledXY(x + 4, y + yd + 3), ledXY(x + 4, y + yd + 3), -1);
        setLED(ledXY(x + 4, y + yd), ledXY(x + 4, y + yd), -1);
      }
      for (int yd = 0; yd < 7; yd = yd + 3) {
        setLEDLine(x + 1, x + 3, y + yd, -1);
      }
      setLED(ledXY(x, y + 1), ledXY(x, y + 1), -1);
      setLED(ledXY(x, y + 5), ledXY(x, y + 5), -1);
      break;

    case 4:  //number 4
      for (int d = 0; d <= 3; d++) {
        setLED(ledXY(x + d, y + d + 3), ledXY(x + d, y + d + 3), -1);
      }
      for (int yd = 0; yd <= 3; yd++) {
        setLED(ledXY(x + 3, y + yd), ledXY(x + 3, y + yd), -1);
      }
      setLEDLine(x, x + 4, y + 2, -1);
      break;

    case 5:  //number 5
      setLEDLine(x, x + 4, y + 6, -1);
      setLED(ledXY(x, y + 5), ledXY(x, y + 5), -1);
      setLED(ledXY(x, y + 4), ledXY(x, y + 4), -1);
      setLEDLine(x, x + 3, y + 3, -1);
      setLED(ledXY(x + 4, y + 2), ledXY(x + 4, y + 2), -1);
      setLED(ledXY(x + 4, y + 1), ledXY(x + 4, y + 1), -1);
      setLEDLine(x, x + 3, y, -1);
      break;

    case 6:  //number 6
      for (int d = 0; d <= 3; d++) {
        setLED(ledXY(x + d, y + d + 3), ledXY(x + d, y + d + 3), -1);
      }
      for (int yd = 0; yd < 4; yd = yd + 3) {
        setLEDLine(x + 1, x + 3, y + yd, -1);
      }
      setLED(ledXY(x, y + 1), ledXY(x, y + 1), -1);
      setLED(ledXY(x, y + 2), ledXY(x, y + 2), -1);
      setLED(ledXY(x + 4, y + 1), ledXY(x + 4, y + 1), -1);
      setLED(ledXY(x + 4, y + 2), ledXY(x + 4, y + 2), -1);
      break;

    case 7:  //number 7
      for (int yd = 0; yd <= 6; yd++) {
        setLED(ledXY(x + 3, y + yd), ledXY(x + 3, y + yd), -1);
      }
      setLEDLine(x + 1, x + 4, y + 3, -1);
      setLEDLine(x, x + 3, y + 6, -1);
      break;

    case 8:  //number 8
      for (int yd = 1; yd <= 2; yd++) {
        setLED(ledXY(x + 4, y + yd + 3), ledXY(x + 4, y + yd + 3), -1);
        setLED(ledXY(x + 4, y + yd), ledXY(x + 4, y + yd), -1);
        setLED(ledXY(x, y + yd + 3), ledXY(x, y + yd + 3), -1);
        setLED(ledXY(x, y + yd), ledXY(x, y + yd), -1);
      }
      for (int yd = 0; yd < 7; yd = yd + 3) {
        setLEDLine(x + 1, x + 3, y + yd, -1);
      }
      break;

    case 9:  //number 9
      for (int d = 0; d <= 3; d++) {
        setLED(ledXY(x + d + 1, y + d), ledXY(x + d + 1, y + d), -1);
      }
      for (int yd = 4; yd <= 5; yd++) {
        setLED(ledXY(x, y + yd), ledXY(x, y + yd), -1);
        setLED(ledXY(x + 4, y + yd), ledXY(x + 4, y + yd), -1);
      }
      setLEDLine(x + 1, x + 3, y + 6, -1);
      setLEDLine(x + 1, x + 4, y + 3, -1);
      break;
  }
}


// ###########################################################################################################################################
// # Turns on the outer four LEDs (one per minute):
// ###########################################################################################################################################
// [V9] In the rainbow / random modes every corner LED gets its own colour (4 hues spread over the colour circle, new every minute).
// The web page calculates the same hues (rbRandom(seed, 777)), so the preview shows the same corner colours.
uint32_t cornerColor(int idx) {
  if (switchRainBow != 1) return pixels.Color(redVal, greenVal, blueVal);  // [V19] random colour (mode 2): the minute LEDs have the colour of the words
  uint16_t hue = (uint16_t)((rainbowRandom(777) & 0xFFFF) + idx * 16384);
  return pixels.gamma32(pixels.ColorHSV(hue));
}

void showMinutes(int minutes) {
  int minMod = (minutes % 5);

  // If custom is disabled, ensure the default mapping matches the selected direction
  if (!useCustomMinuteOrder) setDefaultMinuteLedOrderFromSwitch();

  for (int i = 1; i < 5; i++) {
    int ledNr = minuteLedOrder[i - 1];

    if (minMod < i)
      setPx(ledNr, pixels.Color(0, 0, 0));
    else if (xmasTimeOn())  // [FORK] Christmas colour: the minute LEDs get it too
      setPx(ledNr, xmasColorFor(ledNr));
    else if (switchRainBow == 1)  // RainBow variant 1: every minute LED gets its own random color, like the words (they are counted after the words)
      setPx(ledNr, pixels.gamma32(pixels.ColorHSV(rainbowHue(ledNr))));
    else
      setPx(ledNr, cornerColor(i - 1));
  }
}


// ###########################################################################################################################################
// # 5x7 pixel font (classic column-major GLCD font layout), one entry per supported letter - each letter is 5 columns wide,
// # bit 0 of a column byte is the TOP pixel of the letter and bit 6 is the BOTTOM pixel (matching the y+6=top / y=bottom
// # convention already used by printAt() above). Only the letters actually needed for the boot texts are defined; add more
// # rows here (and in getGlyph() below) if you want to scroll other letters:
// ###########################################################################################################################################
const byte fontA[5] = { 0x7E, 0x11, 0x11, 0x11, 0x7E };
const byte fontB[5] = { 0x7F, 0x49, 0x49, 0x49, 0x36 };
const byte fontC[5] = { 0x3E, 0x41, 0x41, 0x41, 0x22 };
const byte fontD[5] = { 0x7F, 0x41, 0x41, 0x41, 0x3E };
const byte fontE[5] = { 0x7F, 0x49, 0x49, 0x49, 0x41 };
const byte fontF[5] = { 0x7F, 0x09, 0x09, 0x09, 0x01 };
const byte fontG[5] = { 0x3E, 0x41, 0x49, 0x49, 0x7A };
const byte fontH[5] = { 0x7F, 0x08, 0x08, 0x08, 0x7F };
const byte fontI[5] = { 0x00, 0x41, 0x7F, 0x41, 0x00 };
const byte fontJ[5] = { 0x20, 0x40, 0x41, 0x3F, 0x01 };
const byte fontK[5] = { 0x7F, 0x08, 0x14, 0x22, 0x41 };
const byte fontL[5] = { 0x7F, 0x40, 0x40, 0x40, 0x40 };
const byte fontM[5] = { 0x7F, 0x02, 0x0C, 0x02, 0x7F };
const byte fontN[5] = { 0x7F, 0x04, 0x08, 0x10, 0x7F };
const byte fontO[5] = { 0x3E, 0x41, 0x41, 0x41, 0x3E };
const byte fontP[5] = { 0x7F, 0x09, 0x09, 0x09, 0x06 };
const byte fontQ[5] = { 0x3E, 0x41, 0x51, 0x21, 0x5E };
const byte fontR[5] = { 0x7F, 0x09, 0x19, 0x29, 0x46 };
const byte fontS[5] = { 0x46, 0x49, 0x49, 0x49, 0x31 };
const byte fontT[5] = { 0x01, 0x01, 0x7F, 0x01, 0x01 };
const byte fontU[5] = { 0x3F, 0x40, 0x40, 0x40, 0x3F };
const byte fontV[5] = { 0x1F, 0x20, 0x40, 0x20, 0x1F };
const byte fontW[5] = { 0x3F, 0x40, 0x38, 0x40, 0x3F };
const byte fontX[5] = { 0x63, 0x14, 0x08, 0x14, 0x63 };
const byte fontY[5] = { 0x07, 0x08, 0x70, 0x08, 0x07 };
const byte fontZ[5] = { 0x61, 0x51, 0x49, 0x45, 0x43 };  // [V16 CHANGE 1] was { 0x43, 0x45, 0x49, 0x51, 0x61 } = mirrored Z
const byte fontPercent[5] = { 0x23, 0x13, 0x08, 0x64, 0x62 };  // '%' symbol, used for the humidity display


// ###########################################################################################################################################
// # Looks up the 5x7 glyph for a letter. Returns nullptr for a space (or any letter that is not defined above), which simply
// # leaves that character's column blank when scrolling:
// ###########################################################################################################################################
// [V8 CHANGE 1] Digits and symbols for the scrolling texts (classic 5x7 font, bit 0 = top row, same format as fontA ...).
static const struct { char c; byte d[5]; } EXTRA_GLYPHS[] = {
  { '0', { 0x3E, 0x51, 0x49, 0x45, 0x3E } }, { '1', { 0x00, 0x42, 0x7F, 0x40, 0x00 } }, { '2', { 0x42, 0x61, 0x51, 0x49, 0x46 } },
  { '3', { 0x21, 0x41, 0x45, 0x4B, 0x31 } }, { '4', { 0x18, 0x14, 0x12, 0x7F, 0x10 } }, { '5', { 0x27, 0x45, 0x45, 0x45, 0x39 } },
  { '6', { 0x3C, 0x4A, 0x49, 0x49, 0x30 } }, { '7', { 0x01, 0x71, 0x09, 0x05, 0x03 } }, { '8', { 0x36, 0x49, 0x49, 0x49, 0x36 } },
  { '9', { 0x06, 0x49, 0x49, 0x29, 0x1E } }, { '.', { 0x00, 0x60, 0x60, 0x00, 0x00 } }, { ',', { 0x00, 0xA0, 0x60, 0x00, 0x00 } },
  { ':', { 0x00, 0x36, 0x36, 0x00, 0x00 } }, { '!', { 0x00, 0x00, 0x5F, 0x00, 0x00 } }, { '?', { 0x02, 0x01, 0x51, 0x09, 0x06 } },
  { '-', { 0x08, 0x08, 0x08, 0x08, 0x08 } }, { '+', { 0x08, 0x08, 0x3E, 0x08, 0x08 } }, { '/', { 0x20, 0x10, 0x08, 0x04, 0x02 } },
  { '(', { 0x00, 0x1C, 0x22, 0x41, 0x00 } }, { ')', { 0x00, 0x41, 0x22, 0x1C, 0x00 } }, { '&', { 0x36, 0x49, 0x55, 0x22, 0x50 } },
  { '#', { 0x14, 0x7F, 0x14, 0x7F, 0x14 } }, { '@', { 0x32, 0x49, 0x79, 0x41, 0x3E } }, { '\'', { 0x00, 0x05, 0x03, 0x00, 0x00 } },
  // [V30] lowercase letters a-z (classic 5x7 font)
  { 'a', { 0x20, 0x54, 0x54, 0x54, 0x78 } }, { 'b', { 0x7F, 0x48, 0x44, 0x44, 0x38 } }, { 'c', { 0x38, 0x44, 0x44, 0x44, 0x20 } },
  { 'd', { 0x38, 0x44, 0x44, 0x48, 0x7F } }, { 'e', { 0x38, 0x54, 0x54, 0x54, 0x18 } }, { 'f', { 0x08, 0x7E, 0x09, 0x01, 0x02 } },
  { 'g', { 0x0C, 0x52, 0x52, 0x52, 0x3E } }, { 'h', { 0x7F, 0x08, 0x04, 0x04, 0x78 } }, { 'i', { 0x00, 0x44, 0x7D, 0x40, 0x00 } },
  { 'j', { 0x20, 0x40, 0x44, 0x3D, 0x00 } }, { 'k', { 0x7F, 0x10, 0x28, 0x44, 0x00 } }, { 'l', { 0x00, 0x41, 0x7F, 0x40, 0x00 } },
  { 'm', { 0x7C, 0x04, 0x78, 0x04, 0x78 } }, { 'n', { 0x7C, 0x08, 0x04, 0x04, 0x78 } }, { 'o', { 0x38, 0x44, 0x44, 0x44, 0x38 } },
  { 'p', { 0x7C, 0x14, 0x14, 0x14, 0x08 } }, { 'q', { 0x08, 0x14, 0x14, 0x18, 0x7C } }, { 'r', { 0x7C, 0x08, 0x04, 0x04, 0x08 } },
  { 's', { 0x48, 0x54, 0x54, 0x54, 0x20 } }, { 't', { 0x04, 0x3F, 0x44, 0x40, 0x20 } }, { 'u', { 0x3C, 0x40, 0x40, 0x20, 0x7C } },
  { 'v', { 0x1C, 0x20, 0x40, 0x20, 0x1C } }, { 'w', { 0x3C, 0x40, 0x30, 0x40, 0x3C } }, { 'x', { 0x44, 0x28, 0x10, 0x28, 0x44 } },
  { 'y', { 0x0C, 0x50, 0x50, 0x50, 0x3C } }, { 'z', { 0x44, 0x64, 0x54, 0x4C, 0x44 } },
};
bool isTextChar(char c) {  // characters the scrolling font can draw (besides A-Z and space; [V30] includes a-z)
  for (unsigned i = 0; i < sizeof(EXTRA_GLYPHS) / sizeof(EXTRA_GLYPHS[0]); i++)
    if (EXTRA_GLYPHS[i].c == c) return true;
  return false;
}
const byte* extraGlyph(char c) {
  for (unsigned i = 0; i < sizeof(EXTRA_GLYPHS) / sizeof(EXTRA_GLYPHS[0]); i++)
    if (EXTRA_GLYPHS[i].c == c) return EXTRA_GLYPHS[i].d;
  return nullptr;
}

const byte* getGlyph(char c) {
  switch (c) {
    case 'A': return fontA;
    case 'B': return fontB;
    case 'C': return fontC;
    case 'D': return fontD;
    case 'E': return fontE;
    case 'F': return fontF;
    case 'G': return fontG;
    case 'H': return fontH;
    case 'I': return fontI;
    case 'J': return fontJ;
    case 'K': return fontK;
    case 'L': return fontL;
    case 'M': return fontM;
    case 'N': return fontN;
    case 'O': return fontO;
    case 'P': return fontP;
    case 'Q': return fontQ;
    case 'R': return fontR;
    case 'S': return fontS;
    case 'T': return fontT;
    case 'U': return fontU;
    case 'V': return fontV;
    case 'W': return fontW;
    case 'X': return fontX;
    case 'Y': return fontY;
    case 'Z': return fontZ;
    default: return extraGlyph(c);  // [V8] digits and symbols; space / unsupported character -> nullptr = blank column
  }
}


// ###########################################################################################################################################
// # Draws one 5x7 font letter with its bottom-left corner at (x, y):
// ###########################################################################################################################################
void printLetterAt(const byte* colData, int x, int y) {
  if (colData == nullptr) return;  // space -> nothing to draw
  for (int col = 0; col < 5; col++) {
    byte bits = colData[col];
    for (int row = 0; row < 7; row++) {
      if (bits & (1 << row)) {
        setLED(ledXY(x + col, y + 6 - row), ledXY(x + col, y + 6 - row), -1);
      }
    }
  }
}


// ###########################################################################################################################################
// # [V30] Accented letters (Latin-1: a e i o u y c n and capitals, e.g. é è ê ë à â ä ç î ï ô ö ù û ü ÿ ñ Ñ ß). The texts stay UTF-8 everywhere (EEPROM, web page);
// # toCells() turns a UTF-8 text into one "cell" per letter (ASCII = itself, accented letter = second UTF-8 byte 0x80..0xBF, '~' = old N-tilde = 0xD1's code 0x91),
// # cellColumns() builds the 5 columns of a cell: base letter + accent. Accent rows: the 2 free rows ABOVE a capital (11-row and 16 x 16 plate; the
// # 10-row panel has only 1), inside the free top rows of a small letter, cedilla in the row below the baseline. The text baseline is not moved.
// ###########################################################################################################################################
const char ACC_BASE[64] = {  // [V30] Latin-1 letters U+00C0..U+00FF: base letter (0 = not drawn)
  'A', 'A', 'A', 'A', 'A', 'A', 0, 'C', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I',
  0, 'N', 'O', 'O', 'O', 'O', 'O', 0, 'O', 'U', 'U', 'U', 'U', 'Y', 0, 's',
  'a', 'a', 'a', 'a', 'a', 'a', 0, 'c', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i',
  0, 'n', 'o', 'o', 'o', 'o', 'o', 0, 'o', 'u', 'u', 'u', 'u', 'y', 0, 'y',
};
const uint8_t ACC_KIND[64] = {  // accent: 0 none, 1 grave, 2 acute, 3 circumflex, 4 tilde, 5 diaeresis, 6 ring, 7 cedilla, 8 sharp s
  1, 2, 3, 4, 5, 6, 0, 7, 1, 2, 3, 5, 1, 2, 3, 5,
  0, 4, 1, 2, 3, 4, 5, 0, 0, 1, 2, 3, 5, 2, 0, 8,
  1, 2, 3, 4, 5, 6, 0, 7, 1, 2, 3, 5, 1, 2, 3, 5,
  0, 4, 1, 2, 3, 4, 5, 0, 0, 1, 2, 3, 5, 2, 0, 5,
};
const uint8_t ACC_PAT[7][2] = { { 0, 0 }, { 0x02, 0x04 }, { 0x08, 0x04 }, { 0x04, 0x0A }, { 0x06, 0x19 }, { 0x00, 0x0A }, { 0x00, 0x04 } };  // [far row, near row] per column bit (diaeresis and ring only use the near row)
const byte GLYPH_SZ[5] = { 0x7E, 0x01, 0x49, 0x56, 0x20 };  // sharp s

// [V32] Full stop in the scrolling texts: only after a CAPITAL letter (also accented) it is the big dot (2 x 2 LEDs = 4 pixels);
// [V32] after a small letter, a digit, a symbol or at the start of the text it is a small dot (1 LED). The small dot is the internal cell 0x01 (the IP-address already has 1 LED dots).
const uint8_t CELL_SMALL_DOT = 0x01;
bool isCapitalLetterCell(uint8_t c) {
  if (c >= 'A' && c <= 'Z') return true;
  if (c >= 0x80 && c <= 0xBF) return ACC_BASE[c - 0x80] >= 'A' && ACC_BASE[c - 0x80] <= 'Z';
  return false;
}

int toCells(const char* s, uint8_t* out, int maxCells) {
  const uint8_t* p = (const uint8_t*)s;
  int n = 0;
  while (*p && n < maxCells) {
    uint8_t c = *p++;
    if (c == '.') {  // [V32] big dot only after a capital letter, otherwise small: look at the last cell before the dot(s)
      int k = n - 1;
      while (k >= 0 && (out[k] == '.' || out[k] == CELL_SMALL_DOT)) k--;
      out[n++] = (k >= 0 && isCapitalLetterCell(out[k])) ? '.' : CELL_SMALL_DOT;
    } else if (c < 0x80) out[n++] = (c == '~') ? 0x91 : c;
    else if (c == 0xC3 && *p >= 0x80 && *p <= 0xBF) out[n++] = *p++;
    else if (c == 0xC5 && (*p == 0x92 || *p == 0x93)) {  // OE / oe ligature -> two letters
      bool big = (*p == 0x92);
      p++;
      out[n++] = big ? 'O' : 'o';
      if (n < maxCells) out[n++] = big ? 'E' : 'e';
    } else while ((*p & 0xC0) == 0x80) p++;  // any other multi-byte character: skipped
  }
  return n;
}

// Columns of a cell: bit (r + 2) of a column = glyph row r (0 = top row of the 7 rows, r = -2 / -1 = above, r = 7 = below the baseline)
void cellColumns(uint8_t cell, uint16_t col[5], bool& above) {
  above = false;
  for (int c = 0; c < 5; c++) col[c] = 0;
  if (cell == CELL_SMALL_DOT) {  // [V32] small dot: 1 LED on the baseline, in the middle of the cell
    col[2] = ((uint16_t)0x40) << 2;
    return;
  }
  char b = (char)cell;
  int kind = 0;
  if (cell >= 0x80) {
    if (cell > 0xBF) return;
    b = ACC_BASE[cell - 0x80];
    kind = ACC_KIND[cell - 0x80];
    if (!b) return;
  }
  const byte* g = (kind == 8) ? GLYPH_SZ : getGlyph(b);
  if (!g) return;
  const bool capital = (b >= 'A' && b <= 'Z');
  const bool accent = (kind >= 1 && kind <= 6);
  for (int c = 0; c < 5; c++) {
    byte bits = g[c];
    if (accent && !capital) bits &= 0xFC;  // small letter: the top 2 rows (i dot) are free for the accent
    col[c] = ((uint16_t)bits) << 2;
  }
  if (accent) {
    const int rFar = capital ? -2 : 0, rNear = capital ? -1 : 1;
    for (int c = 0; c < 5; c++) {
      if (ACC_PAT[kind][0] & (1 << c)) col[c] |= (1 << (rFar + 2));
      if (ACC_PAT[kind][1] & (1 << c)) col[c] |= (1 << (rNear + 2));
    }
    if (capital) above = true;
  }
  if (kind == 7) col[2] |= (1 << 9);  // cedilla: one LED below the baseline
}

void printCellAt(uint8_t cell, int x, int y) {  // bottom-left corner of the 5x7 letter at (x, y)
  uint16_t col[5];
  bool above;
  cellColumns(cell, col, above);
  for (int c = 0; c < 5; c++)
    for (int bit = 0; bit < 10; bit++)
      if (col[c] & (1 << bit)) {
        int row = y + 6 - (bit - 2);
        if (row < 0 || row >= imgRows()) continue;  // above / below the panel (10-row panel: only 1 free row above the letters)
        int led = ledXY(x + c, row);
        if (led >= 0) setLED(led, led, -1);
      }
}

// ###########################################################################################################################################
// # Scrolls an arbitrary text (letters A-Z, a-z, accented letters, digits, symbols) across the display once, using the same scrolling technique
// # as showIP() / showCurrentDate(). Unsupported characters are simply shown as a blank column - see getGlyph() above:
// ###########################################################################################################################################
// [V19] 16 x 16 plate: static words / symbols that stay lit while a text scrolls (bit 1 = INFO, 2 = MESSAGE, 4 = degree sign, 8 = C, 16 = %)
uint8_t txtDecor = 0;
int txtDecorN = -1;  // [V46] number of colour units (letters / words) the text that is shown now uses, -1 = unknown: the decor then starts at unit 20
// [V46] Draws a word of the 16 x 16 plate as part of a text: rainbow "per letter" (or Christmas per letter) = every LETTER of the word its own colour (units u0, u0 + 1 ...),
// otherwise the whole word has ONE colour (unit u0). Returns the first unit that is still free. Also used for the blinking words RAPPEL / ALARME.
int frWordUnits(const FrWord& w, int u0) {
  const bool pl = txtPerLetter();
  for (int c = w.c0; c <= w.c1; c++) {
    txtUnit = pl ? u0 + (c - w.c0) : u0;
    setLED(FR_LED(w.row, c), FR_LED(w.row, c), 1);
  }
  txtUnit = -1;
  return u0 + (pl ? (w.c1 - w.c0 + 1) : 1);
}
void txtDecorPaint() {
  if (!txtDecor || !plate16()) return;
  // [V46] The units continue right AFTER the units of the text (digits, letters ...): the golden angle between neighbours keeps them apart, so f.e. the C of the temperature
  // never has the colour of the last digit (before: fixed units 20..23, 22 had almost the hue of unit 1). Per letter: INFO, MESSAGE and the degree sign / C are coloured letter by letter.
  int u = (txtDecorN >= 0) ? txtDecorN : 20;
  if (txtDecor & 1) u = frWordUnits(frW(W_INFO), u);
  if (txtDecor & 2) u = frWordUnits(frW(W_MESSAGE), u);
  if (txtDecor & 4) u = frWordUnits(frW(W_DEG), u);
  if (txtDecor & 8) u = frWordUnits(frW(W_C), txtPerLetter() ? u : u - 1);  // per word: the degree sign and the C share ONE colour
  if (txtDecor & 16) u = frWordUnits(frW(W_PCT), u);
}

// [V14 CHANGE 1] speedMs = milliseconds per column (was fixed 80); showScrollText() keeps the old behaviour
void showScrollTextSpeed(const char* text, int speedMs) {
  const int charWidth = 6;  // 5 pixel wide letter + 1 pixel gap
  uint8_t cells[200];  // [V30] one cell per letter (UTF-8 accented letters = 1 cell). [V53] 200 (was 96): a template of 64 characters can expand to more
  const int numChars = toCells(text, cells, 200);
  const int totalWidth = numChars * charWidth;
  const int yBase = 2;  // [V30] baseline unchanged: the accent of a capital uses the free rows above the letter
  txtDecorN = (numChars > 0) ? (txtPerLetter() ? numChars : rbUnitOfCell(cells, numChars - 1) + 1) : 0;  // [V46] INFO / MESSAGE continue after the units of the text

  for (int x = txtCols(); x > -(totalWidth + txtCols()); x--) {
    dunkel();
    txtDecorPaint();
    for (int i = 0; i < numChars; i++) {
      if (switchRainBow == 1 || xmasText) txtUnit = rbUnitOfCell(cells, i);  // [V38] every word / every letter its own colour ([FORK] also in the Christmas colour)
      printCellAt(cells[i], x + i * charWidth, yBase);
    }
    txtUnit = -1;
    showLimited();
    if (!textDelay(speedMs)) break;  // set speed of timeshift [V37]
  }
  txtDecorN = -1;
  dunkel();
  showLimited();
}
void showScrollText(const char* text) {
  showScrollTextSpeed(text, 80);
}


// ###########################################################################################################################################
// # Shows the two configurable scrolling boot texts (bootText1 and bootText2 - settable on the web configuration page) once at startup:
// ###########################################################################################################################################
void showBootTexts() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  if (!useBootText) return;

  if (bootText1.length() > 0) {
    String bt1 = bootText1;
    Serial.println("Show boot text 1: " + bt1);
    showScrollText(bt1.c_str());
  }

  // [V14 CHANGE 1] boot text 2 is no longer shown at startup: it is the interval text now (showCustomText(), tab Display)
}

// [V33] Scrolls "<own text> vx.x.x.x" once at startup (web page: Display > At startup).
void showVersion() {
  if (!bvCfg.on) return;
  AmbTextScope ambScope;
  String v = WORD_CLOCK_VERSION;
  if (v.length() && (v[0] == 'V' || v[0] == 'v')) v.remove(0, 1);  // "V6.4.1.46" -> "6.4.1.46"
  String msg = "";
  if (!bvCfg.txt[0]) msg = "v";                        // no own text: "v6.4.1.46"
  else {
    msg = bvCfg.txt;                                   // own text first: no "v" of its own, the person writes it if wanted
    char last = msg[msg.length() - 1];
    if (last != 'v' && last != 'V') msg += " ";        // text ends with V / v: glued to the number ("Word Clock V6.4.1.46")
  }
  msg += v;
  Serial.println("Show version: " + msg);
  showScrollText(msg.c_str());
}


// ###########################################################################################################################################
// # Sets, where the special symbols (C, H, minus sign, decimal point) for the sensor display are printed - same 5x7 grid as printAt():
// ###########################################################################################################################################
void printSymbolAt(char symbol, int x, int y) {
  switch (symbol) {
    case 'C':  // Celsius - like a "0" digit but open on the right side
      setLEDLine(x + 1, x + 3, y + 6, -1);
      for (int yd = 1; yd <= 5; yd++) {
        setLED(ledXY(x, y + yd), ledXY(x, y + yd), -1);
      }
      setLEDLine(x + 1, x + 3, y, -1);
      break;

    case '%':  // Percent (humidity)
      printLetterAt(fontPercent, x, y);
      break;

    case '-':  // Minus sign (negative temperature)
      setLEDLine(x, x + 4, y + 3, -1);
      break;

    case '.':  // Decimal point
      setLED(ledXY(x, y), ledXY(x, y), -1);
      break;

    // [V4 CHANGE 2] Date separators, drawn at x = the column AFTER the empty column behind the digit (x counts from the left of the glyph):
    case '\x01':  // dot, one pixel away from the digit
      setLED(ledXY(x, y), ledXY(x, y), -1);
      break;

    case '\x02':  // comma: dot + tail down-left
      setLED(ledXY(x + 1, y), ledXY(x + 1, y), -1);
      setLED(ledXY(x, y - 1), ledXY(x, y - 1), -1);
      break;

    case '\x03':  // hyphen (3 wide, middle of the 7 rows)
      setLEDLine(x, x + 2, y + 3, -1);
      break;

    case '\x04':  // slash (3 wide, rises to the right)
      for (int yd = 0; yd <= 6; yd++) {
        int xd = (yd <= 1) ? 0 : (yd <= 4) ? 1 : 2;
        setLED(ledXY(x + xd, y + yd), ledXY(x + xd, y + yd), -1);
      }
      break;
  }
}


// ###########################################################################################################################################
// # [TEXT STYLES] Floating texts (date / temperature / humidity) with selectable style, speed and hold time.
// # Style 0 = scroll (as before), 1 = scroll with stops (every group scrolls in, stops, scrolls out),
// # 2 = fixed pages (date: day / month as pages; temperature & humidity: COMPACT = small 3x5 number + small unit below) [V2],
// # 3 = (temperature & humidity only) COMPACT + COLOUR BAR in the two left columns [V2].
// # The settings are configured on the web page (tab "Floating texts") and stored behind the hardware record (txtRec).
// # The same drawing logic exists in web/index.html (preview) - keep both in sync.
// ###########################################################################################################################################
#define TXT_VIS txtCols()  // visible columns of the panel

// Advance (columns) per character: digits and symbols are 5 wide + 1 gap. The decimal point sits in the gap of the character before it.
// [V4 CHANGE 2] Date separators (placeholder characters, so the temperature decimal point '.' is NOT changed): each one has ONE EMPTY column
// before it (the 6th column of the digit) and one after it:  \x01 = dot (1 col), \x02 = comma (2 cols), \x03 = hyphen (3 cols), \x04 = slash (3 cols).
int txtAdv(char c) {
  if (c == '\x01') return 2;
  if (c == '\x02') return 3;
  if (c == '\x03' || c == '\x04') return 4;
  if (c == '.') return 1;
  if (c == 'C') return 5;
  return 6;
}

int textWidth(const char* s) {
  int w = 0;
  for (; *s; s++) w += txtAdv(*s);
  return (w > 0) ? w - 1 : 0;
}

// Draws a text of digits, '.', '-', 'C' and '%' with its bottom-left corner at (x, y). Parts outside the panel are ignored.
void drawText(const char* s, int x, int y) {
  int k = txtUnitBase;  // per letter: counts every character (digit / separator)
  int w = txtUnitBase;  // per word: counts the words of the date: DD, separator, MM, separator, YYYY (every separator is a word of its own)
  bool prevSep = false;
  const char* s0 = s;
  for (; *s; s++, k++) {
    char c = *s;
    const bool dateSep = (c >= '\x01' && c <= '\x04');  // date separator placeholders (the temperature '.' is NOT one)
    if (s != s0 && dateSep != prevSep) w++;  // digits -> separator or separator -> digits: a new word, a new colour
    prevSep = dateSep;
    if (txtDigitsMulti) txtUnit = txtPerLetter() ? k : w;  // [V38] per letter: every digit / sign its colour; per word: every group (date: DD, MM, YYYY - same as the styles 1 / 2; temperature: the whole number)
    if (c >= '0' && c <= '9') printAt(c - '0', x, y);
    else if (c == '.') printSymbolAt('.', x - 1, y);
    else printSymbolAt(c, x, y);
    x += txtAdv(c);
  }
  txtUnit = -1;
}

void txtFrame(const char* s, int x, int y) {
  dunkel();
  txtDecorPaint();
  drawText(s, x, y);
  showLimited();
}

void txtBlank() {
  dunkel();
  txtDecorPaint();
  showLimited();
}

// Scrolls a text from the right edge completely out to the left:
void txtScrollThrough(const char* s, int speed) {
  int w = textWidth(s);
  for (int x = TXT_VIS - 1; x >= -w; x--) {
    txtFrame(s, x, 2);
    if (!textDelay(speed)) return;  // [V37]
  }
}

// One group of a text. style 1: scrolls in, stops (hold time), scrolls out. style 2: appears, stays (hold time), disappears.
// A group wider than the panel (f.e. the year) cannot stop and scrolls through at the set speed.
void txtShowSegment(const char* s, int style, int speed) {
  int w = textWidth(s);
  if (w > TXT_VIS) {
    txtScrollThrough(s, speed);
    return;
  }
  int x0 = (TXT_VIS - w) / 2;
  if (style == 1) {
    for (int x = TXT_VIS - 1; x > x0; x--) {
      txtFrame(s, x, 2);
      if (!textDelay(speed)) return;  // [V37]
    }
  }
  txtFrame(s, x0, 2);
  if (!textDelay(txt.holdMs)) return;  // [V37]
  if (style == 1) {
    for (int x = x0 - 1; x >= -w; x--) {
      txtFrame(s, x, 2);
      if (!textDelay(speed)) return;  // [V37]
    }
  } else {
    txtBlank();
    textDelay(150);  // [V37]
  }
}

// ---------------------------------------------------------------------------------------------------------------------------------------------
// [V2] COMPACT layout (styles 2 and 3) for temperature / humidity.
// Panel = 11 columns (x 0..10) x 10 rows (y 0..9, y = 0 is the bottom row).
//   rows 5..9 : number in a small 3x5 font (3 columns per character + 1 gap column)
//   row  4    : gap
//   rows 1..3 : small 5x3 unit symbol (degree + C, or %)
//   style 3   : columns 0..1 = colour bar (whole height), column 2 = gap, number + unit centred in columns 3..10
// ---------------------------------------------------------------------------------------------------------------------------------------------

// [V2] Range of the temperature bar in degrees C (bar empty-ish / blue at MIN or below, full / red at MAX or above):
#define TXT_BAR_TEMP_MIN 10.0f
#define TXT_BAR_TEMP_MAX 35.0f

// [V2] 3x5 font: 5 rows (top first), 3 bits per row (bit 2 = left column). Index 0..9 = digits, 10 = minus sign.
const uint8_t TXT_FONT3X5[11][5] = {
  { 0b111, 0b101, 0b101, 0b101, 0b111 },  // 0
  { 0b010, 0b110, 0b010, 0b010, 0b111 },  // 1
  { 0b111, 0b001, 0b111, 0b100, 0b111 },  // 2
  { 0b111, 0b001, 0b111, 0b001, 0b111 },  // 3
  { 0b101, 0b101, 0b111, 0b001, 0b001 },  // 4
  { 0b111, 0b100, 0b111, 0b001, 0b111 },  // 5
  { 0b111, 0b100, 0b111, 0b101, 0b111 },  // 6
  { 0b111, 0b001, 0b001, 0b010, 0b010 },  // 7
  { 0b111, 0b101, 0b111, 0b101, 0b111 },  // 8
  { 0b111, 0b101, 0b111, 0b001, 0b111 },  // 9
  { 0b000, 0b000, 0b111, 0b000, 0b000 }   // -
};

// [V2] Width in columns of a text in the 3x5 font (every character is 3 wide, 1 gap column between them):
int txtSmallWidth(const char* s) {
  int n = strlen(s);
  return (n > 0) ? n * 4 - 1 : 0;
}

// [V2] Draws a text of digits / '-' in the 3x5 font. x = left column, yTop = top row of the characters:
void txtDrawSmall(const char* s, int x, int yTop) {
  int k = 0;
  for (; *s; s++, x += 4, k++) {
    if (txtDigitsMulti) txtUnit = txtPerLetter() ? k : 0;  // [V38] per letter: every digit; per word: the number
    int idx = -1;
    if (*s >= '0' && *s <= '9') idx = *s - '0';
    else if (*s == '-') idx = 10;
    if (idx < 0) continue;
    for (int r = 0; r < 5; r++) {
      for (int c = 0; c < 3; c++) {
        if (TXT_FONT3X5[idx][r] & (4 >> c)) {
          int led = ledXY(x + c, yTop - r);
          setLED(led, led, -1);
        }
      }
    }
  }
  txtUnit = -1;
}

// Small 5x3 unit symbols (the old version always drew them at x = 3, y = 0). [V2] now with a free position:
// x0 = left column, yBottom = bottom row of the symbol (it is 3 rows high). Top row first in the patterns:
void txtSmallUnit(char unit, int x0, int yBottom) {
  static const char* const pct[3] = { "XX..X", "..X..", "X..XX" };
  static const char* const deg[3] = { "X.XXX", "..X..", "..XXX" };
  const char* const* g = (unit == '%') ? pct : deg;
  if (txtDigitsMulti) txtUnit = txtPerLetter() ? 10 : 1;  // [V38] the unit sign has its own colour
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 5; c++) {
      if (g[r][c] == 'X') setLED(ledXY(x0 + c, yBottom + 2 - r), ledXY(x0 + c, yBottom + 2 - r), -1);
    }
  }
  txtUnit = -1;
}

// [V2] Colour of the bar. Temperature: blue (cold) -> green (normal, middle of the range) -> red (hot).
// Humidity: orange (too dry, < 30 %) -> green (comfortable, 40..60 %) -> blue (too humid, > 70 %).
// hueDeg is the colour wheel angle: 0 = red, 30 = orange, 120 = green, 240 = blue.
uint32_t txtBarColor(bool isTemp, float v) {
  float hueDeg;
  if (isTemp) {
    float frac = (v - TXT_BAR_TEMP_MIN) / (TXT_BAR_TEMP_MAX - TXT_BAR_TEMP_MIN);
    if (frac < 0.0f) frac = 0.0f;
    if (frac > 1.0f) frac = 1.0f;
    hueDeg = 240.0f * (1.0f - frac);
  } else {
    if (v <= 30.0f) hueDeg = 30.0f;
    else if (v < 40.0f) hueDeg = 30.0f + (v - 30.0f) * 9.0f;    // 30 -> 120 over 10 %
    else if (v <= 60.0f) hueDeg = 120.0f;
    else if (v < 70.0f) hueDeg = 120.0f + (v - 60.0f) * 11.0f;  // 120 -> 230 over 10 %
    else hueDeg = 230.0f;
  }
  uint16_t hue = (uint16_t)(hueDeg * 65535.0f / 360.0f);
  return pixels.gamma32(pixels.ColorHSV(hue, 255, 255));  // same colour handling as the rainbow mode
}

// [V37] THERMOMETER in the 3 left columns: a bulb at the bottom (3 x 3: ball for the temperature, square for the humidity) and a gauge of 1 column
// (the middle one) above it, over the FULL height: dim "track" (TXT_BAR_TRACK_PCT percent of the colour) with the bright part rising from the bulb up
// to the value (temperature: MIN..MAX, humidity: 0..100 %). The bulb is always lit in the colour of the value.
// Full height = 11 rows (French 11 x 11 plate), 10 rows on the other panels: bulb = 3 rows, gauge = the rest.
// [V38] 16 x 16 plate: the thermometer sits 2 rows LOWER than the text window, on the letters of the plate:
//   bulb  = L13-L15, C02-C04   ball (temperature): Q / T M E / F      square (humidity): O Q U / T M E / A F V
//   gauge = column C03 (scale calibrated on the legend: the fill ends on B at MIN, on K at MOY, on R at MAX), starts at the M of MESSAGE (L14, centre of the bulb) and rises up to L02 (TXT_BAR16_TOP): 13 cells. The cells M and Q belong to the bulb:
//           when they are not filled yet they stay white (the bulb stays a solid ball / square), when the level reaches them they take the colour of the value
//   legend = 3 coloured dots in column C02 (left of the gauge), at fixed lines for the temperature AND the humidity: R of RAPPEL (L03) = MAX, K (L07) = MOY, B (L11) = MIN.
//            temperature: red / green / blue, humidity: blue / green / orange (same colours as the gauge, TXT_BAR_LEGEND_PCT percent of the brightness)
#define TXT_BAR_TRACK_PCT 14   // brightness of the unused part of the gauge, in percent of the colour of the value (0 = no track)
#define TXT_BAR_LEGEND_PCT 40  // [V38] brightness of the 3 legend dots (16 x 16 only), in percent of their colour (0 = no legend)
#define TXT_BAR16_BULB_PCT 60   // [V38] 16 x 16: the bulb is WHITE at this brightness (percent of full white)
#define TXT_BAR16_TRACK_PCT 20  // [V38] 16 x 16: the unused part of the gauge (background) is WHITE at this brightness (light)
#define TXT_BAR16_ROW0 12      // [V38] 16 x 16: first (top) line of the bulb, 0-based (12 = L13). The bulb covers 3 lines: L13, L14, L15
#define TXT_BAR16_LEG_MAX 2    // [V38] 16 x 16: line of the legend dot MAX (0-based, 2 = L03, the R of RAPPEL)
#define TXT_BAR16_LEG_MID 6    // [V38] 16 x 16: line of the legend dot MOY (6 = L07, the K of KHUIT)
#define TXT_BAR16_LEG_MIN 10   // [V38] 16 x 16: line of the legend dot MIN (10 = L11, the B of BMOINS)
#define TXT_BAR_HUM_MIN 20.0f  // [V38] 16 x 16: humidity (%) at the legend dot MIN (B): orange = dry. The gauge fill ends on B at this value
#define TXT_BAR_HUM_MAX 80.0f  // [V38] 16 x 16: humidity (%) at the legend dot MAX (R): blue = humid. MOY (K) is the middle of MIN and MAX
#define TXT_BAR16_START 13     // [V38] 16 x 16: first (bottom) line of the gauge, 0-based (13 = L14 = the M of MESSAGE, centre of the bulb)
#define TXT_BAR16_TOP 1        // [V38] 16 x 16: top line of the gauge, 0-based (1 = L02)
// Bulb, top row first (X = lit): ball for the temperature, square for the humidity. Change the patterns here if you prefer another shape.
static const char* const TXT_BULB_TEMP[3] = { ".X.", "XXX", ".X." };
static const char* const TXT_BULB_HUM[3] = { "XXX", "XXX", "XXX" };

static uint32_t txtDimColor(uint32_t c, int pct) {  // [V38] a colour at pct percent of its brightness (a lit channel never drops to 0)
  uint8_t r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
  r = r ? max(1, (r * pct) / 100) : 0;
  g = g ? max(1, (g * pct) / 100) : 0;
  b = b ? max(1, (b * pct) / 100) : 0;
  return pixels.Color(r, g, b);
}

void txtDrawBar(bool isTemp, float v) {
  float frac = isTemp ? (v - TXT_BAR_TEMP_MIN) / (TXT_BAR_TEMP_MAX - TXT_BAR_TEMP_MIN) : v / 100.0f;
  if (frac < 0.0f) frac = 0.0f;
  if (frac > 1.0f) frac = 1.0f;
  const bool is16 = plate16();
  const int rows = is16 ? 11 : imgRows();
  const int stem = is16 ? (TXT_BAR16_START - TXT_BAR16_TOP + 1) : (rows - 3);  // cells of the gauge (16 x 16: L14 .. L02 = 13, it starts inside the bulb)
  // [V38] 16 x 16: the scale is calibrated on the legend: the fill ends exactly on B (L11) at the MIN value, on K (L07) at the MOY value and on R (L03) at the MAX value
  // (linear in between and beyond: the cells M..B are below MIN, L02 is above MAX). Temperature: TXT_BAR_TEMP_MIN..MAX, humidity: TXT_BAR_HUM_MIN..MAX.
  const float lo = isTemp ? TXT_BAR_TEMP_MIN : TXT_BAR_HUM_MIN, hi = isTemp ? TXT_BAR_TEMP_MAX : TXT_BAR_HUM_MAX;
  int hh = (int)lroundf(frac * (float)stem);
  if (is16) {
    const int nMin = TXT_BAR16_START - TXT_BAR16_LEG_MIN + 1, nMax = TXT_BAR16_START - TXT_BAR16_LEG_MAX + 1;  // cells lit at MIN (M..B = 4) and at MAX (M..R = 12)
    hh = (int)lroundf((float)nMin + (float)(nMax - nMin) * (v - lo) / (hi - lo));
  }
  const int h = constrain(hh, 0, stem);  // 0 = only the bulb is lit
  const uint32_t color = txtBarColor(isTemp, v);
  const uint32_t white = pixels.Color(255, 255, 255);
  const uint32_t bulbCol = is16 ? txtDimColor(white, TXT_BAR16_BULB_PCT) : color;  // [V38] 16 x 16: white bulb, white light background; the filled part keeps the colour of the value
  const uint32_t track = is16 ? txtDimColor(white, TXT_BAR16_TRACK_PCT) : ((TXT_BAR_TRACK_PCT > 0) ? txtDimColor(color, TXT_BAR_TRACK_PCT) : 0);  // other plates: dim track in the colour of the value
  const char* const* bulb = isTemp ? TXT_BULB_TEMP : TXT_BULB_HUM;
  for (int y = 0; y < 3; y++) {  // bulb: rows 0..2 from the bottom, columns 0..2
    for (int x = 0; x < 3; x++) {
      if (bulb[2 - y][x] != 'X') continue;
      int led = is16 ? p16(TXT_BAR16_ROW0 + 2 - y, PLATE16_X0 + x) : ledXY(x, y);  // [V38] 16 x 16: L13-L15, C02-C04
      if (led >= 0) setPxKeep(led, bulbCol);
    }
  }
  for (int k = 0; k < stem; k++) {  // gauge: middle column, k = 0 is the first cell above the bulb
    int led = is16 ? p16(TXT_BAR16_START - k, PLATE16_X0 + 1) : ledXY(1, 3 + k);  // [V38] 16 x 16: column C03, k = 0 is the M (L14)
    if (led < 0) continue;
    if (k < h) setPxKeep(led, color);
    else if (is16 && TXT_BAR16_START - k >= TXT_BAR16_ROW0) continue;  // [V38] M / Q: part of the bulb, it stays white until the level reaches it
    else if (track) setPxKeep(led, track);
  }
  if (is16 && TXT_BAR_LEGEND_PCT > 0) {  // [V38] legend: 3 dots in column C02 at FIXED lines, the same for the temperature and the humidity: R (L03) = MAX, K (L07) = MOY, B (L11) = MIN
    const float rep[3] = { lo, (lo + hi) / 2.0f, hi };  // MIN, MOY, MAX: blue / green / red (temperature), orange / green / blue (humidity)
    const int legRow[3] = { TXT_BAR16_LEG_MIN, TXT_BAR16_LEG_MID, TXT_BAR16_LEG_MAX };
    for (int i = 0; i < 3; i++)
      setPxKeep(p16(legRow[i], PLATE16_X0), txtDimColor(txtBarColor(isTemp, rep[i]), TXT_BAR_LEGEND_PCT));
  }
}

// [V2] Compact layout, replaces txtShowTwoLine(). Returns false if the number does not fit (then the caller scrolls it).
// raw = the value for the bar (temperature in C, humidity in %).
bool txtShowCompact(const char* num, char unit, bool withBar, float raw) {
  int w = txtSmallWidth(num);
  int areaX = withBar ? 3 : 0;   // first column of the area for number + unit [V37] the thermometer uses the 3 left columns
  int areaW = withBar ? txtCols() - 3 : txtCols();  // columns of that area
  if (w > areaW && withBar) {    // 3 characters do not fit next to the thermometer: layout without it
    withBar = false;
    areaX = 0;
    areaW = txtCols();
  }
  if (w > areaW) return false;
  dunkel();
  txtDecorPaint();
  txtDrawSmall(num, areaX + (areaW - w) / 2, 9);        // digits in rows 5..9
  if (!(plate16() && (unit == 'C' || unit == '%'))) txtSmallUnit(unit, areaX + (areaW - 5) / 2, 1);  // unit in rows 1..3 (16 x 16: the lit C of the plate is the unit)
  if (withBar) txtDrawBar(unit == 'C', raw);
  showLimited();
  textDelay(txt.holdMs);  // [V37]
  txtBlank();
  return true;
}

// Temperature / humidity: numScroll = number for the scroll styles (may have a decimal), numInt = integer for the compact styles,
// [V2] raw = value for the colour bar (unit 'C' = temperature in C, otherwise humidity in %)
void txtShowValue(int style, int speed, const char* numScroll, const char* numInt, char unit, float raw) {
  if (style == 2 || style == 3) {  // [V2] 2 = compact, 3 = compact + bar
    if (txtShowCompact(numInt, unit, style == 3, raw)) return;
    style = 1;  // does not fit: fall back to scroll with stops
  }
  if (style == 1) {
    char u[2] = { unit, 0 };
    txtShowSegment(numScroll, 1, speed);
    txtUnitBase = txtPerLetter() ? (int)strlen(numScroll) : 1;  // [V38] the unit sign gets the next colour
    if (!(plate16() && (unit == 'C' || unit == '%'))) txtShowSegment(u, 1, speed);
    txtUnitBase = 0;  // 16 x 16: the lit C of the plate is the unit
    return;
  }
  char buf[16];
  if (plate16() && (unit == 'C' || unit == '%')) snprintf(buf, sizeof(buf), "%s", numScroll);
  else snprintf(buf, sizeof(buf), "%s%c", numScroll, unit);
  txtScrollThrough(buf, speed);
}

// ###########################################################################################################################################
// # Show current date on clock:
// ###########################################################################################################################################
// [V52] DATE AS TEXT: names of the weekdays (0 = Sunday, like iWeekDay) and months in DE / EN / ES / FR (UTF-8, accents are drawn by toCells()).
// Formats (txt.dateFmt): 1 = "Samedi 12 décembre 2026", 2 = "12 décembre 2026", 3 = "Sam 12 déc 2026" (3 letters), 4 = [V53] own text (template, see dateTplBuild()).
// The option "year" (txt.dateYear) also hides the year of the formats 1..3. French: the 1st is "1er". German: "12. Dezember". Spanish: "sábado 12 de diciembre de 2026".
static const char* const DATE_WD[4][7] = {
  { "Sonntag", "Montag", "Dienstag", "Mittwoch", "Donnerstag", "Freitag", "Samstag" },
  { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" },
  { "Domingo", "Lunes", "Martes", "Miércoles", "Jueves", "Viernes", "Sábado" },
  { "Dimanche", "Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi" }
};
static const char* const DATE_MO[4][12] = {
  { "Januar", "Februar", "März", "April", "Mai", "Juni", "Juli", "August", "September", "Oktober", "November", "Dezember" },
  { "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December" },
  { "enero", "febrero", "marzo", "abril", "mayo", "junio", "julio", "agosto", "septiembre", "octubre", "noviembre", "diciembre" },
  { "janvier", "février", "mars", "avril", "mai", "juin", "juillet", "août", "septembre", "octobre", "novembre", "décembre" }
};
static void dateAppendChars(char* out, size_t cap, const char* s, int maxChars) {  // appends at most maxChars UTF-8 characters of s (maxChars <= 0: all)
  size_t n = strlen(out);
  int chars = 0;
  for (const uint8_t* p = (const uint8_t*)s; *p && n + 5 < cap;) {
    if ((*p & 0xC0) != 0x80) {
      if (maxChars > 0 && chars >= maxChars) break;
      chars++;
    }
    out[n++] = (char)*p++;
  }
  out[n] = 0;
}
void dateTextBuild(char* out, size_t cap, int fmt, int year, bool withYear) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const int wd = constrain(iWeekDay, 0, 6), mo = constrain(iMonth - 1, 0, 11);
  const bool shortN = (fmt == 3);
  const int nc = shortN ? 3 : 0;
  out[0] = 0;
  if (fmt == 1 || fmt == 3) {
    dateAppendChars(out, cap, DATE_WD[l][wd], nc);
    dateAppendChars(out, cap, " ", 0);
  }
  char dn[8];
  if (l == 3 && iDay == 1 && !shortN) snprintf(dn, sizeof(dn), "1er");
  else snprintf(dn, sizeof(dn), "%d%s", iDay, (l == 0 && !shortN) ? "." : "");
  dateAppendChars(out, cap, dn, 0);
  dateAppendChars(out, cap, (l == 2 && !shortN) ? " de " : " ", 0);
  dateAppendChars(out, cap, DATE_MO[l][mo], nc);
  if (withYear) {
    dateAppendChars(out, cap, (l == 2 && !shortN) ? " de " : " ", 0);
    char yb[8];
    snprintf(yb, sizeof(yb), "%04d", year % 10000);
    dateAppendChars(out, cap, yb, 0);
  }
}

// [V53] DATE TEMPLATE (format "own text"): the text is copied, the codes with % are replaced by the date of today (language of the clock):
//   %A weekday (Samedi)   %a weekday, 3 letters (Sam)   %d day 01-31   %e day 1-31   %E day as in the text formats (1er / 12. / 12)
//   %B month (décembre)   %b month, 3 letters (déc)     %m month 01-12 %Y year 2026  %y year 26
//   %V ISO week number 01-53   %v the same without 0   %j day of the year 1-366   %r days left in the year   %u weekday number 1 (Monday) - 7 (Sunday)
//   %q quarter 1-4   %H hour 00-23   %M minute 00-59
//   (an unknown code is dropped; [V54] the former codes %s / %S (sunrise / sunset) are gone: sunrise / sunset is a module of its own, see showCurrentSun())
extern int sunRiseToday;  // [V54] defined with the night mode (updateSunTimes()): local minutes after midnight, -1 = unknown, polar night 1440 / 0, polar day 0 / 1440
extern int sunSetToday;
void updateSunTimes();
static bool dateLeapY(int y) {
  return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}
static int dateWeeksOfYear(int y) {  // ISO 8601: 53 weeks if 1 Jan is a Thursday (or a Wednesday in a leap year), else 52
  auto p = [](int v) { return (v + v / 4 - v / 100 + v / 400) % 7; };
  return (p(y) == 4 || p(y - 1) == 3) ? 53 : 52;
}
static int dateYearDay(int y, int m, int d) {  // 1..366
  static const int cum[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
  int n = cum[constrain(m, 1, 12) - 1] + d;
  if (m > 2 && dateLeapY(y)) n++;
  return n;
}
static int dateIsoWeek(int y, int yday, int isoWd) {  // isoWd: 1 = Monday ... 7 = Sunday
  int w = (yday - isoWd + 10) / 7;
  if (w < 1) return dateWeeksOfYear(y - 1);
  if (w > dateWeeksOfYear(y)) return 1;
  return w;
}
void dateTplBuild(char* out, size_t cap, const char* tpl, int year) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const int wd = constrain(iWeekDay, 0, 6), mo = constrain(iMonth - 1, 0, 11);
  const int isoWd = (wd == 0) ? 7 : wd;
  const int yday = dateYearDay(year, iMonth, iDay);
  char nb[16];
  out[0] = 0;
  for (const char* p = tpl; *p; p++) {
    if (*p != '%') {
      size_t n = strlen(out);
      if (n + 2 < cap) { out[n] = *p; out[n + 1] = 0; }
      continue;
    }
    if (!*++p) break;
    nb[0] = 0;
    switch (*p) {
      case 'A': dateAppendChars(out, cap, DATE_WD[l][wd], 0); break;
      case 'a': dateAppendChars(out, cap, DATE_WD[l][wd], 3); break;
      case 'B': dateAppendChars(out, cap, DATE_MO[l][mo], 0); break;
      case 'b': dateAppendChars(out, cap, DATE_MO[l][mo], 3); break;
      case 'd': snprintf(nb, sizeof(nb), "%02d", iDay); break;
      case 'e': snprintf(nb, sizeof(nb), "%d", iDay); break;
      case 'E':
        if (l == 3 && iDay == 1) snprintf(nb, sizeof(nb), "1er");
        else snprintf(nb, sizeof(nb), "%d%s", iDay, l == 0 ? "." : "");
        break;
      case 'm': snprintf(nb, sizeof(nb), "%02d", iMonth); break;
      case 'Y': snprintf(nb, sizeof(nb), "%04d", year % 10000); break;
      case 'y': snprintf(nb, sizeof(nb), "%02d", year % 100); break;
      case 'V': snprintf(nb, sizeof(nb), "%02d", dateIsoWeek(year, yday, isoWd)); break;
      case 'v': snprintf(nb, sizeof(nb), "%d", dateIsoWeek(year, yday, isoWd)); break;
      case 'j': snprintf(nb, sizeof(nb), "%d", yday); break;
      case 'r': snprintf(nb, sizeof(nb), "%d", (dateLeapY(year) ? 366 : 365) - yday); break;
      case 'u': snprintf(nb, sizeof(nb), "%d", isoWd); break;
      case 'q': snprintf(nb, sizeof(nb), "%d", (iMonth - 1) / 3 + 1); break;
      case 'H': snprintf(nb, sizeof(nb), "%02d", iHour); break;
      case 'M': snprintf(nb, sizeof(nb), "%02d", iMinute); break;
      default: break;
    }
    if (nb[0]) dateAppendChars(out, cap, nb, 0);
  }
}

void showCurrentDate() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  DigitsScope digitsScope;  // [V38] rainbow "per word": every digit / separator its own colour
  txtDecor = 1;           // [V19] 16 x 16: INFO stays lit
  txtDecorN = txtPerLetter() ? (txt.dateYear ? 10 : (txt.dateSep == 0 ? 6 : 5)) : 5;  // [V46] INFO continues after the units of the date
  int year = iYear;
  if (year < 1000) year += 2000;
  int style = txt.dateStyle;
  int speed = txt.dateSpeed;
  char dd[4], mm[4], yy[8];
  snprintf(dd, sizeof(dd), "%02d", iDay % 100);
  snprintf(mm, sizeof(mm), "%02d", iMonth % 100);
  snprintf(yy, sizeof(yy), "%04d", year % 10000);
  if (txt.dateFmt >= 1 && txt.dateFmt <= 4) {  // [V52] date as text in the language of the clock (always scrolls, the "style" only applies to the numeric format)
    char tbuf[200];
    if (txt.dateFmt == 4) {  // [V53] own text with date codes (empty template: day + month name)
      if (dfCfg.tpl[0]) dateTplBuild(tbuf, sizeof(tbuf), dfCfg.tpl, year);
      else dateTextBuild(tbuf, sizeof(tbuf), 2, year, false);
    } else dateTextBuild(tbuf, sizeof(tbuf), txt.dateFmt, year, txt.dateYear != 0);
    showScrollTextSpeed(tbuf, speed);
  } else if (style == 0) {
    char buf[24];
    // [V4 CHANGE 3] separator selectable (dot / comma / hyphen / slash); a trailing separator without year only for the dot ("21.10.")
    const char sepChars[4] = { '\x01', '\x02', '\x03', '\x04' };
    char sp = sepChars[txt.dateSep & 3];
    if (txt.dateYear) snprintf(buf, sizeof(buf), "%s%c%s%c%s", dd, sp, mm, sp, yy);
    else if (txt.dateSep == 0) snprintf(buf, sizeof(buf), "%s%c%s%c", dd, sp, mm, sp);
    else snprintf(buf, sizeof(buf), "%s%c%s", dd, sp, mm);
    txtScrollThrough(buf, speed);
  } else {
    txtUnitBase = 0;  // [V38] the colours continue from group to group (DD, MM, YYYY)
    txtShowSegment(dd, style, speed);
    txtUnitBase = 2;  // same unit as in the scroll style (DD = 0, separator = 1, MM = 2, separator = 3, YYYY = 4)
    txtShowSegment(mm, style, speed);
    txtUnitBase = 4;
    if (txt.dateYear) txtShowSegment(yy, style, speed);
  }
  txtDecor = 0;
  txtDecorN = -1;
  txtBlank();
}

// ###########################################################################################################################################
// # [V54] SUNRISE / SUNSET as a scrolling text of its own (web page Texts > Sunrise / sunset). Same calculation and same LOCATION as the night mode
// # (updateSunTimes(), sun.lat / sun.lon), but the REAL times: the offsets of the night mode are not added. Text in the language of the clock, f.e.
// # "Lever 07:42 - Coucher 17:05" (ssCfg.fmt 1), "Lever du soleil 07:42 - Coucher du soleil 17:05" (0), "07:42 - 17:05" (2). "--:--" in polar day / night.
// ###########################################################################################################################################
static const char* const SS_RISE[4][2] = { { "Sonnenaufgang", "Aufgang" }, { "Sunrise", "Rise" }, { "Salida del sol", "Salida" }, { "Lever du soleil", "Lever" } };
static const char* const SS_SET[4][2] = { { "Sonnenuntergang", "Untergang" }, { "Sunset", "Set" }, { "Puesta del sol", "Puesta" }, { "Coucher du soleil", "Coucher" } };

void sunTextBuild(char* out, size_t cap) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const bool polar = (sunRiseToday == 1440 && sunSetToday == 0) || (sunRiseToday == 0 && sunSetToday == 1440);
  char r[8], s[8];
  if (sunRiseToday < 0 || polar) {
    snprintf(r, sizeof(r), "--:--");
    snprintf(s, sizeof(s), "--:--");
  } else {
    snprintf(r, sizeof(r), "%02d:%02d", sunRiseToday / 60, sunRiseToday % 60);
    snprintf(s, sizeof(s), "%02d:%02d", sunSetToday / 60, sunSetToday % 60);
  }
  const bool words = (ssCfg.fmt <= 1);
  const int w = (ssCfg.fmt == 0) ? 0 : 1;
  out[0] = 0;
  if (ssCfg.what != 2) {  // sunrise
    if (words) {
      dateAppendChars(out, cap, SS_RISE[l][w], 0);
      dateAppendChars(out, cap, " ", 0);
    }
    dateAppendChars(out, cap, r, 0);
  }
  if (ssCfg.what == 0) dateAppendChars(out, cap, " - ", 0);
  if (ssCfg.what != 1) {  // sunset
    if (words) {
      dateAppendChars(out, cap, SS_SET[l][w], 0);
      dateAppendChars(out, cap, " ", 0);
    }
    dateAppendChars(out, cap, s, 0);
  }
}

// Returns false when no location is set (nothing is shown).
bool showCurrentSun() {
  updateSunTimes();
  if (!sunLocationSet()) return false;
  if (ssCfg.real & 2) showEmoji(4);  // sun emoji first (id 4), then the text
  AmbTextScope ambScope;  // the ambient effect colours this text like the other texts
  char tbuf[96];
  sunTextBuild(tbuf, sizeof(tbuf));
  Serial.print(F("Showing sunrise / sunset: "));
  Serial.println(tbuf);
  txtDecor = 1;  // 16 x 16: INFO stays lit
  showScrollTextSpeed(tbuf, ssCfg.speed);
  txtDecor = 0;
  txtDecorN = -1;
  txtBlank();
  return true;
}

// "The sun rises / sets" scrolled at the REAL time of the sunrise / sunset (option "real" of the module, independent of the interval text).
// No time in the text: it is shown at that very moment. Same location and same times as the module (no night mode offsets).
void sunRealTick() {
  if (!(ssCfg.real & 1) || !sunLocationSet()) return;
  updateSunTimes();
  if (sunRiseToday < 0) return;
  if ((sunRiseToday == 1440 && sunSetToday == 0) || (sunRiseToday == 0 && sunSetToday == 1440)) return;  // polar day / night
  static long done[3] = { -1, -1, -1 };
  static const char* const T[4][2] = {
    { "Die Sonne geht auf", "Die Sonne geht unter" },
    { "The sun is rising", "The sun is setting" },
    { "Sale el sol", "Se pone el sol" },
    { "Le soleil se lève", "Le soleil se couche" }
  };
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const int now = iHour * 60 + iMinute;
  const long day = iYear * 10000L + iMonth * 100L + iDay;
  for (int k = 1; k <= 2; k++) {
    const int ev = (k == 1) ? sunRiseToday : sunSetToday;
    if (now >= ev && now <= ev + 1 && done[k] != day) {  // 2 minutes window: an animation can swallow the exact minute
      done[k] = day;  // BEFORE the text (it blocks for several seconds)
      if (ssCfg.real & 2) showEmoji(4);  // sun emoji first (id 4), then the text
      AmbTextScope ambScope;
      txtDecor = 1;  // 16 x 16: INFO stays lit
      showScrollTextSpeed(T[l][k - 1], ssCfg.speed);
      txtDecor = 0;
      txtDecorN = -1;
      txtBlank();
    }
  }
}


// [V17] Temperature / humidity source: the AM2302 / DHT22 (read in the background by tempUpdate()) if it answers, else the GY-21 / HTU21D (I2C).
bool readTempHum(float& t, float& h) {
  if (tempFound && !isnan(tempC) && !isnan(humPct)) {
    t = tempC;
    h = humPct;
    return true;
  }
  if (!checkHTU()) return false;
  t = htu.readTemperature();
  if (!isnan(t)) t += tempCfg.tOff / 10.0f;  // [V23] the same correction for the GY-21 / HTU21D
  h = htu.readHumidity();
  return !(isnan(t) && isnan(h));
}
bool sensorAvailable() {
  return tempFound || checkHTU() != 0;
}

// ###########################################################################################################################################
// # Show current temperature on clock - reads the GY-21 / HTU21D sensor once before showing:
// ###########################################################################################################################################
// [V3 CHANGE 1] Now returns bool (true = value was shown, false = sensor not ready / faulty reading) so that ShowTheTime() can retry
// after a few seconds instead of losing the whole interval (before: a failed read meant no temperature for 5 min, 1 h, ...).
bool showCurrentTemp() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  DigitsScope digitsScope;  // [V38] rainbow "per word": every digit its own colour
  float t, hDummy;
  if (!readTempHum(t, hDummy) || isnan(t)) return false;  // Sensor not available / faulty reading

  Serial.print(F("Showing current temperature: "));
  Serial.print(t);
  Serial.println(F(" C"));

  int tx10 = (int)lroundf(t * 10.0f);
  int tInt = (int)lroundf(t);
  char numInt[8], numDec[12];
  snprintf(numInt, sizeof(numInt), "%d", tInt);
  snprintf(numDec, sizeof(numDec), "%s%d.%d", tx10 < 0 ? "-" : "", abs(tx10) / 10, abs(tx10) % 10);
  txtDecor = 1 | 4 | 8;  // [V19] 16 x 16: INFO, the degree sign and the C stay lit
  txtDecorN = txtPerLetter() ? (int)strlen(txt.tempDec ? numDec : numInt) : 1;  // [V46] the degree sign / C continue after the digits (colour never like the last digit)
  txtShowValue(txt.tempStyle, txt.tempSpeed, txt.tempDec ? numDec : numInt, numInt, 'C', t);  // [V2] + raw value for the bar
  txtDecor = 0;
  txtDecorN = -1;
  txtBlank();
  return true;  // [V3 CHANGE 1]
}


// ###########################################################################################################################################
// # Show current humidity on clock - reads the GY-21 / HTU21D sensor once before showing:
// ###########################################################################################################################################
bool showCurrentHumidity() {  // [V3 CHANGE 1] returns bool, see showCurrentTemp()
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  DigitsScope digitsScope;  // [V38] rainbow "per word": every digit its own colour
  float tDummy, h;
  if (!readTempHum(tDummy, h) || isnan(h)) return false;  // Sensor not available / faulty reading

  Serial.print(F("Showing current humidity: "));
  Serial.print(h);
  Serial.println(F(" %"));

  int humInt = (int)(h + 0.5f);
  if (humInt > 100) humInt = 100;
  if (humInt < 0) humInt = 0;
  char num[8];
  snprintf(num, sizeof(num), "%d", humInt);
  txtDecor = 1 | 16;  // [V19] 16 x 16: INFO and the % sign stay lit
  txtDecorN = txtPerLetter() ? (int)strlen(num) : 1;  // [V46] see showCurrentTemp()
  txtShowValue(txt.humStyle, txt.humSpeed, num, num, '%', (float)humInt);  // [V2] + raw value for the bar
  txtDecor = 0;
  txtDecorN = -1;
  txtBlank();
  return true;  // [V3 CHANGE 1]
}


// ###########################################################################################################################################
// # Initialize & check the GY-21 / HTU21D temperature and humidity sensor (I2C, shares the bus with the RTC).
// # Keeps retrying htu.begin() (at most every 5 seconds) until it succeeds once - so fixing the wiring takes effect without a restart:
// ###########################################################################################################################################
int checkHTU() {
  static unsigned long lastTry = 0;
  if (!htuStarted && (lastTry == 0 || millis() - lastTry > 5000)) {
    lastTry = millis();
    if (htu.begin()) {
      htuStarted = -1;
      useHTU21 = 1;
    } else {
      useHTU21 = 0;
      Serial.println(F("Couldn't find GY-21 / HTU21D sensor! Will retry automatically."));
    }
    Wire.begin(hw.sdaPin, hw.sclPin);  // htu.begin() starts the bus with the default pins - restore the configured ones (RTC)
  }
  return htuStarted;
}


// ###########################################################################################################################################
// # Display current time: (DE or EN depending on the set web configuration language)
// ###########################################################################################################################################
void showCurrentTime() {
  dunkel();           // switch off all LEDs
  rainbowWordNr = 0;  // RainBow variant 1: count the words to give each its own random color
  xmasWordNr = 0;     // [FORK] same for the Christmas colour of the time
  defaultText();      // Switch on "ES IST" / "IT IS"

  // TEST TIMES:
  // iHour = 9;
  // iMinute = 15;
  // [V25] "Try a time" of the web page: show the chosen time on the clock itself (ends after 5 minutes without a slider move)
  if (simClockMin >= 0) {
    if ((long)(millis() - simClockUntil) >= 0) simClockMin = -1;
    else {
      iHour = simClockMin / 60;
      iMinute = simClockMin % 60;
    }
  }

  // divide minute by 5 to get value for display control
  int minDiv = iMinute / 5;

  switch (switchLangWeb) {
    case 0:  // DE
    default:  // Spanish: same LED layout as German
      {
        // [V2 CHANGE 1] NEW PANEL: LED numbers = row * 11 + (even row: 10 - column, odd row: column), rows counted from the top (0-9).
        // Words (row / columns -> LEDs):  ES 0/0-1 -> 9-10   IST 0/3-5 -> 5-7   FUENF 0/7-10 -> 0-3   ZEHN 1/0-3 -> 11-14   ZWANZIG 1/4-10 -> 15-21
        //   VIERTEL 2/4-10 -> 22-28   NACH 2/0-3 -> 29-32 (only for x:35)   VOR 3/0-2 -> 33-35   NACH 3/3-6 -> 36-39   HALB 3/7-10 -> 40-43
        //   EINS 4/0-3 -> 51-54 (EIN 52-54)   ZWEI 4/7-10 -> 44-47   DREI 5/0-3 -> 55-58   VIER 5/7-10 -> 62-65   FUENF 6/0-3 -> 73-76
        //   SECHS 6/6-10 -> 66-70   SIEBEN 7/0-5 -> 77-82   ACHT 7/7-10 -> 84-87   NEUN 8/0-3 -> 95-98   ZEHN 8/4-7 -> 91-94
        //   ELF 8/8-10 -> 88-90   ZWOELF 9/0-4 -> 99-103   UHR 9/8-10 -> 107-109
        // [V6 CHANGE 4] The words of the minutes depend on the panel layout. Both variants are the unchanged code of the two panels.
        if (layoutBig) {
          // Fuenf: (Minuten)
          setLED(0, 3, ((minDiv == 1) || (minDiv == 5) || (minDiv == 7) || (minDiv == 11)));
          // Viertel: (the big panel has no DREIVIERTEL, so x:45 is always "VIERTEL VOR")
          setLED(22, 28, ((minDiv == 3) || (minDiv == 9)));
          // Zehn: (Minuten)
          setLED(11, 14, ((minDiv == 2) || (minDiv == 10)));
          // Zwanzig:
          setLED(15, 21, ((minDiv == 4) || (minDiv == 8)));
          // Nach: x:35 "FUENF NACH HALB" uses the upper NACH (LEDs 29-32), all others the NACH next to VOR (LEDs 36-39)
          setLED(29, 32, (minDiv == 7));
          setLED(36, 39, ((minDiv == 1) || (minDiv == 2) || (minDiv == 3) || (minDiv == 4)));
          // Vor:
          setLED(33, 35, ((minDiv == 5) || (minDiv == 8) || (minDiv == 9) || (minDiv == 10) || (minDiv == 11)));
          // Halb:
          setLED(40, 43, ((minDiv == 5) || (minDiv == 6) || (minDiv == 7)));
        } else {
          // Fuenf: (Minuten)
          setLED(0, 3, ((minDiv == 1) || (minDiv == 5) || (minDiv == 7) || (minDiv == 11)));
          // Viertel:
          if (DEspecial1 == 0) setLED(22, 28, ((minDiv == 3) || (minDiv == 9)));
          if (DEspecial1 == 1) setLED(22, 28, ((minDiv == 3)));
          // DREIVIERTEL:
          if (DEspecial1 == 1) setLED(22, 32, ((minDiv == 9)));
          // Zehn: (Minuten)
          setLED(11, 14, ((minDiv == 2) || (minDiv == 10)));
          // Zwanzig:
          setLED(15, 21, ((minDiv == 4) || (minDiv == 8)));
          // Nach:
          if (DEspecial1 == 0) setLED(40, 43, ((minDiv == 1) || (minDiv == 2) || (minDiv == 3) || (minDiv == 4) || (minDiv == 7)));
          if (DEspecial1 == 1) {
            setLED(40, 43, ((minDiv == 1) || (minDiv == 2) || (minDiv == 4) || (minDiv == 7)));
            if (minDiv == 3) iHour = iHour + 1;
          }
          // Vor:
          if (DEspecial1 == 0) setLED(33, 35, ((minDiv == 5) || (minDiv == 8) || (minDiv == 9) || (minDiv == 10) || (minDiv == 11)));
          if (DEspecial1 == 1) setLED(33, 35, ((minDiv == 5) || (minDiv == 8) || (minDiv == 10) || (minDiv == 11)));
          // Halb:
          setLED(51, 54, ((minDiv == 5) || (minDiv == 6) || (minDiv == 7)));
        }
        // Eck-LEDs: 1 pro Minute
        showMinutes(iMinute);

        //set hour from 1 to 12 (at noon, or midnight)
        int xHour = (iHour % 12);
        if (xHour == 0)
          xHour = 12;
        // at minute 25 hour needs to be counted up:
        // fuenf vor halb 2 = 13:25
        if (iMinute >= 25) {
          if (xHour == 12)
            xHour = 1;
          else
            xHour++;
        }

        // Uhr:
        setLED(107, 109, (iMinute < 5));
        // [V6 CHANGE 4] The words of the hours depend on the panel layout.
        if (layoutBig) {
          // Ein / Eins: "EINS" except at x:00 ("ES IST EIN UHR"), set as one word so it has one color in the rainbow mode
          setLEDHour((iMinute > 4) ? 51 : 52, 54, (xHour == 1));
          setLEDHour(44, 47, (xHour == 2));     // Zwei
          setLEDHour(55, 58, (xHour == 3));     // Drei
          setLEDHour(62, 65, (xHour == 4));     // Vier
          setLEDHour(73, 76, (xHour == 5));     // Fuenf
          setLEDHour(66, 70, (xHour == 6));     // Sechs
          setLEDHour(77, 82, (xHour == 7));     // Sieben
          setLEDHour(84, 87, (xHour == 8));     // Acht
          setLEDHour(95, 98, (xHour == 9));     // Neun
          setLEDHour(91, 94, (xHour == 10));    // Zehn (Stunden)
          setLEDHour(88, 90, (xHour == 11));    // Elf
          setLEDHour(99, 103, (xHour == 12));   // Zwoelf
        } else {
          setLEDHour(55, (iMinute > 4) ? 58 : 57, (xHour == 1));  // Ein / Eins
          setLEDHour(62, 65, (xHour == 2));     // Zwei
          setLEDHour(73, 76, (xHour == 3));     // Drei
          setLEDHour(66, 69, (xHour == 4));     // Vier
          setLEDHour(44, 47, (xHour == 5));     // Fuenf
          setLEDHour(77, 81, (xHour == 6));     // Sechs
          setLEDHour(93, 98, (xHour == 7));     // Sieben
          setLEDHour(84, 87, (xHour == 8));     // Acht
          setLEDHour(102, 105, (xHour == 9));   // Neun
          setLEDHour(99, 102, (xHour == 10));   // Zehn (Stunden)
          setLEDHour(47, 49, (xHour == 11));    // Elf
          setLEDHour(88, 92, (xHour == 12));    // Zwoelf
        }
        break;
      }
    case 1:  // EN
      {
        // FIVE: (Minutes)            // x:05 + x:25 + x:35 + x:55
        setLED(23, 26, ((minDiv == 1) || (minDiv == 5) || (minDiv == 7) || (minDiv == 11)));
        // QUARTER:                   // x:15 + X:45
        setLED(13, 19, ((minDiv == 3) || (minDiv == 9)));
        // TEN: (Minutes)             // x:10 + x:50
        setLED(38, 40, ((minDiv == 2) || (minDiv == 10)));
        // TWENTY:                    // x:20 + x:25 + x:35 + x:40
        setLED(27, 32, ((minDiv == 4) || (minDiv == 5) || (minDiv == 7) || (minDiv == 8)));
        // PAST:                      // x:05 + x:10 + x:15 + x:20 + x:25 + x:30
        setLED(51, 54, ((minDiv == 1) || (minDiv == 2) || (minDiv == 3) || (minDiv == 4) || (minDiv == 5) || (minDiv == 6)));
        // TO:                        // x:35 + x:40 + x:45 + x:50 + x:55
        setLED(42, 43, ((minDiv == 7) || (minDiv == 8) || (minDiv == 9) || (minDiv == 10) || (minDiv == 11)));
        // HALF:                      // x:30
        setLED(33, 36, ((minDiv == 6)));
        // A:                         // x:15 + X:45
        setLED(3, 3, ((minDiv == 3) || (minDiv == 9)));

        // CORNER-LEDs: 1 per minute
        showMinutes(iMinute);

        //set hour from 1 to 12 (at noon, or midnight)
        int xHour = (iHour % 12);
        if (xHour == 0)
          xHour = 12;
        // at minute 35 hour needs to be counted up:
        if (iMinute >= 35) {
          if (xHour == 12)
            xHour = 1;
          else
            xHour++;
        }

        // O'CLOCK:
        setLED(104, 109, (iMinute < 5));
        // ONE:
        setLEDHour(55, 57, (xHour == 1));
        // TWO:
        setLEDHour(66, 68, (xHour == 2));
        // THREE:
        setLEDHour(61, 65, (xHour == 3));
        // FOUR:
        setLEDHour(73, 76, (xHour == 4));
        // FIVE:
        setLEDHour(69, 72, (xHour == 5));
        // SIX:
        setLEDHour(58, 60, (xHour == 6));
        // SEVEN:
        setLEDHour(94, 98, (xHour == 7));
        // EIGHT:
        setLEDHour(77, 81, (xHour == 8));
        // NINE:
        setLEDHour(44, 47, (xHour == 9));
        // TEN: (Hour)
        setLEDHour(99, 101, (xHour == 10));
        // ELEVEN:
        setLEDHour(82, 87, (xHour == 11));
        // TWELVE:
        setLEDHour(88, 93, (xHour == 12));
        break;
      }
    case 3:  // FR
      {
        // x:35 and later: "MOINS ..." -> the next hour is shown
        int hFr = iHour;
        if (minDiv >= 7) hFr = (hFr + 1) % 24;
        bool midi = (hFr == 12);
        bool minuit = (hFr == 0);
        int xHour = hFr % 12;  // 1..11 (0 = midi / minuit)

        // Heure: (word order = word order of the preview on the configuration page, it decides the rainbow colors)
        if (midi) FR_SET_HOUR(FR_MIDI, 1);
        else if (minuit) FR_SET_HOUR(FR_MINUIT, 1);
        else FR_SET_HOUR(FR_HOURS_AT(xHour), 1);
        // HEURE / HEURES: not after MIDI and MINUIT, singular for "une heure"
        if (!midi && !minuit) {
          if (xHour == 1) FR_SET(FR_HEURE, 1);
          else FR_SET(FR_HEURES, 1);
        }
        // Moins:                       // x:35 + x:40 + x:45 + x:50 + x:55
        FR_SET(FR_MOINS, (minDiv >= 7));
        // Et:                          // x:15 + x:30
        FR_SET(FR_ET, ((minDiv == 3) || (minDiv == 6)));
        // Le:                          // x:45
        FR_SET(FR_LE, (minDiv == 9));
        // Vingt-cinq:                  // x:25 + x:35
        FR_SET(FR_VINGT_CINQ, ((minDiv == 5) || (minDiv == 7)));
        // Vingt:                       // x:20 + x:40
        FR_SET(FR_VINGT, ((minDiv == 4) || (minDiv == 8)));
        // Dix:                         // x:10 + x:50
        FR_SET(FR_DIX, ((minDiv == 2) || (minDiv == 10)));
        // Cinq:                        // x:05 + x:55
        FR_SET(FR_CINQ, ((minDiv == 1) || (minDiv == 11)));
        // Quart:                       // x:15 + x:45
        FR_SET(FR_QUART, ((minDiv == 3) || (minDiv == 9)));
        // Demie:                       // x:30, always with the final E: "midi et demie", "minuit et demie", "trois heures et demie"
        if (minDiv == 6) FR_SET(FR_DEMIE, 1);
        // Minute LEDs: 1 per minute
        showMinutes(iMinute);
        break;
      }
  }
  rainbowWordNr = -1;
}


// ###########################################################################################################################################
// # Function to write / set the clock:
// ###########################################################################################################################################
// Writes the current time of the ESP to the RTC. It is stored as UTC, so the daylight saving time works without WiFi too.
void rtcWriteTime() {
  if (!checkRTC()) return;
  time_t now = time(nullptr);
  if (now < MIN_VALID_TIME) return;
  rtc.adjust(DateTime((uint32_t)now));
  rtcTimeValid = true;
  if (!hw.rtcUtc) {  // From now on the RTC holds UTC
    hw.rtcUtc = 1;
    writeHwConfig();
  }
}


// ###########################################################################################################################################
// # Handle the time from the NTP server and write it to the RTC:
// ###########################################################################################################################################
// - The clock of the ESP is the only time source for the display (local time from the time zone setting).
// - At startup it is set from the RTC (rtcReadTime), so the WordClock shows the time without WiFi.
// - After each NTP sync the RTC is set to the NTP time (rtcWriteTime).
// - While NTP is not available, the clock of the ESP is aligned to the more accurate RTC once per hour.
#if defined(ESP32)
void ntpSyncCallback(struct timeval* tv) {  // Called by the ESP32 after each NTP sync
  ntpSyncPending = true;
}
#endif

void handleTime() {
  if (ntpSyncPending) {  // New time from the NTP server: write it to the RTC
    ntpSyncPending = false;
    lastNtpSync = millis() | 1;
    bootStage(STAGE_RTC);
    rtcWriteTime();
    bootStage(STAGE_RUN);
  }
  bool ntpFresh = lastNtpSync != 0 && millis() - lastNtpSync < 2UL * 3600UL * 1000UL;
  if (!ntpFresh && rtcTimeValid && millis() - lastRequest > 3600UL * 1000UL) rtcReadTime();

  time_t now;
  time(&now);  // read the current time
  timeValid = now >= MIN_VALID_TIME;
  if (!timeValid) return;
  struct tm ti;
  localtime_r(&now, &ti);
  iYear = ti.tm_year + 1900;
  iMonth = ti.tm_mon + 1;
  iDay = ti.tm_mday;
  iHour = ti.tm_hour;
  iMinute = ti.tm_min;
  iSecond = ti.tm_sec;
  iWeekDay = ti.tm_wday;  // Before V6.1.0 the weekday was only set with an RTC, so the night mode used Sunday without one
}


// ###########################################################################################################################################
// # Every Hour blink DCW in the blink colour (default orange) - if switched on:
// ###########################################################################################################################################
void showDCW() {
  if ((dcwFlag) && (switchLangWeb != 3) && (iMinute == 0) && (iSecond < 10)) {  // DCW letters only exist on the German / Spanish plate
    if ((iSecond % 2) == 0) {
      setPx(59, pixels.Color(blinkCol.r, blinkCol.g, blinkCol.b));
      setPx(60, pixels.Color(blinkCol.r, blinkCol.g, blinkCol.b));
      setPx(61, pixels.Color(blinkCol.r, blinkCol.g, blinkCol.b));
    } else {
      setPx(59, pixels.Color(0, 0, 0));
      setPx(60, pixels.Color(0, 0, 0));
      setPx(61, pixels.Color(0, 0, 0));
    }
  }
}


// ###########################################################################################################################################
// # [V5 CHANGE 1] EMOJIS - small colored pixel pictures (11 x 10 LEDs) that appear every X seconds, like the date.
// # 12 built-in emojis (some with 2 animation frames) + 4 custom emojis drawn on the web page (tab "Emojis", stored in the EEPROM as
// # RGB332 = 1 byte per LED: bits 7-5 red, 4-2 green, 1-0 blue, 0 = off).
// ###########################################################################################################################################
// Built-in emoji art: 11 columns x 10 rows per frame (top row first), '.' = LED off. Colors: see emojiColor().
static const char EMO_0_0[] PROGMEM = ".............RRR.RRR...RWRRRRRRR..RRRRRRRRR..RRRRRRRRR...RRRRRRR.....RRRRR.......RRR.........R................";  // heart (frame 1)
static const char EMO_0_1[] PROGMEM = ".........................RR.RR.....RRRRRRR....RRRRRRR.....RRRRR.......RRR.........R...........................";  // heart (frame 2)
static const char EMO_1_0[] PROGMEM = "...YYYYY.....YYYYYYY...YYYYYYYYY..YY.YYY.YY..YY.YYY.YY..YYYYYYYYY..Y.YYYYY.Y..YY.....YY...YYYYYYY.....YYYYY...";  // smiley (frame 1)
static const char EMO_1_1[] PROGMEM = "...YYYYY.....YYYYYYY...YYYYYYYYY..YYYYYY.YY..YY.YYY.YY..YYYYYYYYY..Y.YYYYY.Y..YY.....YY...YYYYYYY.....YYYYY...";  // smiley (frame 2)
static const char EMO_2_0[] PROGMEM = ".....Y..........Y.........YYY....YYYYYYYYYYY.YYYYYYYYY...YYYYYYY....YYYYYYY...YYYY.YYYY..YYY...YYY..YY.....YY.";  // star
static const char EMO_3_0[] PROGMEM = "...WWWWW.....WWWWWWW...WWWWWWWWW..WWBWWWBWW..WWBWWWBWW..WWWWWWWWW..WWWWWWWWW..WWWWWWWWW..WWWWWWWWW..WW.WWW.WW.";  // ghost
static const char EMO_4_0[] PROGMEM = ".....O......O...O...O...O.YYY.O.....YYYYY...OO.YYYYY.OO...YYYYY.....O.YYY.O...O...O...O......O................";  // sun
static const char EMO_5_0[] PROGMEM = ".O.......O..OO.....OO..OOOOOOOOO..OOOOOOOOO..OOGOOOGOO.WOOOOOOOOOW.OOOOPOOOO...OOOOOOO.....OOOOO..............";  // cat
static const char EMO_6_0[] PROGMEM = ".............G.....G.....G...G.....GGGGGGG...GG.GGG.GG.GGGGGGGGGGGG.GGGGGGG.GG.G.....G.G...GG.GG..............";  // invader (frame 1)
static const char EMO_6_1[] PROGMEM = ".............G.....G..G..G...G..GG.GGGGGGG.GGGG.GGG.GGGGGGGGGGGGGG.GGGGGGGGG...G.....G...G.......G............";  // invader (frame 2)
static const char EMO_7_0[] PROGMEM = "..YYYY......YYYYYY....YYYY.YY....YYYYYY.....YYYY....W.WYYYY....W.WYYYYYY.....YYYYYYY.....YYYYYY......YYYY.....";  // pacman (frame 1)
static const char EMO_7_1[] PROGMEM = "..YYYYY.....YYYYYYY...YYYY.YYYY..YYYYYYYYY..YYYYYYYYY.WYYYYYYYYY.WYYYYYYYYY..YYYYYYYYY...YYYYYYY.....YYYYY....";  // pacman (frame 2)
static const char EMO_8_0[] PROGMEM = "...RRRRR.....RRRRRRR...RWWRRRWWR.RRWWRRRWWRRRRRRWWWRRRRRRRRRRRRRRR...SSSSS......S.S.S......SSSSS.......SSS....";  // mushroom
static const char EMO_9_0[] PROGMEM = ".....R.........RR.........RRR.......RRORR.....RRRORRR....RROOORR...RRROOOORR..RROOYOOOR..RROOYYOOR...RROYYOR..";  // flame
static const char EMO_10_0[] PROGMEM = ".....Y..........G.........GGG.......GGRGG.......GGG.......GGGGG.....GGGGBGG...GGGGGGGGG......N.........NNN....";  // tree
static const char EMO_11_0[] PROGMEM = "...W...W.......W...W.....W...W...............WWWWWWWW...WNNNNNNWW..WNNNNNNW.W.WNNNNNNWW...WWWWWWW.............";  // coffee
static const char EMO_16_0[] PROGMEM = ".....G.......OOOGOOO...OOOOOOOOO.OOOyOOOyOOOOOyyyOyyyOOOOOOOyOOOOOOOyOyOyOyOOOOOyyyyyOOO.OOOOOOOOO...OOOOOOO..";  // [V33] pumpkin = emoji number 16 (numbers 12..15 are the custom emojis)
static const char* const EMO_FRAMES[17][2] = {
  { EMO_0_0, EMO_0_1 },
  { EMO_1_0, EMO_1_1 },
  { EMO_2_0, nullptr },
  { EMO_3_0, nullptr },
  { EMO_4_0, nullptr },
  { EMO_5_0, nullptr },
  { EMO_6_0, EMO_6_1 },
  { EMO_7_0, EMO_7_1 },
  { EMO_8_0, nullptr },
  { EMO_9_0, nullptr },
  { EMO_10_0, nullptr },
  { EMO_11_0, nullptr },
  { nullptr, nullptr },  // 12..15 = custom emojis (not in this table)
  { nullptr, nullptr },
  { nullptr, nullptr },
  { nullptr, nullptr },
  { EMO_16_0, nullptr },  // [V33] 16 = pumpkin
};

uint32_t emojiColor(char c) {
  switch (c) {
    case 'R': return pixels.Color(255, 0, 0);
    case 'W': return pixels.Color(255, 255, 255);
    case 'Y': return pixels.Color(255, 190, 0);
    case 'y': return pixels.Color(80, 55, 0);  // [V47] dim yellow: the face of the pumpkin (EMO_16_0), less bright than 'Y' so that it stands out from the orange body
    case 'B': return pixels.Color(0, 70, 255);
    case 'O': return pixels.Color(255, 90, 0);
    case 'G': return pixels.Color(0, 200, 0);
    case 'P': return pixels.Color(255, 70, 130);
    case 'N': return pixels.Color(130, 60, 10);
    case 'S': return pixels.Color(255, 190, 140);
    default: return 0;  // '.' = LED off
  }
}


uint32_t rgb332Color(uint8_t v) {  // 1 byte colour (RRRGGGBB) -> LED colour
  return pixels.Color(((v >> 5) & 7) * 255 / 7, ((v >> 2) & 7) * 255 / 7, (v & 3) * 85);
}

int triggerEmojiNow = -1;  // set by the "Show now" button of the web page: emoji number 0..15
int triggerGreetNow = 0;   // set by the web page: 1 = Christmas test, 2 = New Year test, 3 = Halloween test
int emojiLast = -1;

// Waits like delay(), but keeps the web page answering. false = a game was started from the web page, the animation must stop.
bool fxWait(unsigned long ms) {
  serviceDelay(ms);
  return !playActive && !animAbortReq && !(alRing >= 0 && (alStopReq || alSnoozeReq));  // [V34] a ringing alarm that is stopped / snoozed ends its text too
}

inline bool emojiBuiltin(int id) { return (id >= 0 && id < 12) || id == 16; }  // [V33] 16 = pumpkin

bool emojiExists(int id) {
  if (emojiBuiltin(id)) return true;
  return id >= 12 && id < 16 && (fx.customUsed & (1 << (id - 12)));
}

bool emojiHasFrame2(int id) {
  return emojiBuiltin(id) && EMO_FRAMES[id][1] != nullptr;
}

// [V20] Size and position of an emoji on the plate. On the small 16 x 16 plate the BUILT-IN emojis (11 x 10) are no longer enlarged: they keep
// their original size and sit in the middle of the matrix (EMO16_X0 / EMO16_Y0 in settings.h = first LED column / row of the picture).
// The custom emojis of the small plate are 14 x 14 pictures drawn on the web page (big emojis), they fill the inner 14 x 14 LEDs.
inline bool emojiSmall16(int id) { return plate16() && emojiBuiltin(id); }
inline int emojiCols(int id) { return emojiSmall16(id) ? 11 : imgCols(); }
inline int emojiRows(int id) { return emojiSmall16(id) ? 10 : imgRows(); }
inline int emojiLed(int id, int c, int r) { return emojiSmall16(id) ? p16(EMO16_Y0 + r, EMO16_X0 + c) : imgLed(c, r); }

// Paints the columns c0..c1-1 of one emoji frame (everything else stays dark):
void emojiPaint(int id, int frame, int c0, int c1) {
  dunkel();
  const int cols = emojiCols(id);
  for (int r = 0; r < emojiRows(id); r++) {
    for (int c = c0; c < c1 && c < cols; c++) {
      uint32_t col;
      if (id >= 12 && id < 16) {
        uint8_t v = fx.custom[id - 12][r * imgCols() + c];
        col = v ? rgb332Color(v) : 0;
      } else if (emojiSmall16(id)) {  // [V20] original 11 x 10 picture, centred
        col = emojiColor((char)pgm_read_byte(EMO_FRAMES[id][frame] + r * 11 + c));
      } else {
        col = emojiColor((char)pgm_read_byte(EMO_FRAMES[id][frame] + imgSrcRow(r) * 11 + imgSrcCol(c)));
      }
      if (col) setPx(emojiLed(id, c, r), col);
    }
  }
}

void showEmoji(int id) {
  if (!emojiExists(id)) return;
  const int ec = emojiCols(id);  // [V20] columns of this emoji (11 for the built-in ones on the small plate)
  for (int c = 1; c <= ec; c++) {  // wipe in from the left
    emojiPaint(id, 0, 0, c);
    showLimited();
    if (!fxWait(35)) return;
  }
  if (emojiHasFrame2(id)) {  // animation: the two frames alternate
    for (int i = 0; i < 7; i++) {
      emojiPaint(id, (i + 1) & 1, 0, ec);
      showLimited();
      if (!fxWait(450)) return;
    }
  } else {  // still picture: short blink, then hold
    if (!fxWait(1300)) return;
    dunkel();
    showLimited();
    if (!fxWait(150)) return;
    emojiPaint(id, 0, 0, ec);
    showLimited();
    if (!fxWait(1300)) return;
  }
  for (int c = 1; c <= ec; c++) {  // wipe out to the right
    emojiPaint(id, 0, c, ec);
    showLimited();
    if (!fxWait(35)) return;
  }
  dunkel();
  showLimited();
}

// [V33] emoji selection: bit 0..11 = built-in, 12..15 = custom, 16 = pumpkin. The pumpkin bit is kept in bit 4 of fx.customUsed, so the
// size of the stored record does not change (all stored settings stay valid).
inline uint32_t emojiMaskFull() { return (uint32_t)fx.emojiMask | ((fx.customUsed & 0x10) ? 0x10000UL : 0UL); }

int emojiPick() {  // next emoji for the automatic display, -1 = none selected
  uint32_t m = emojiMaskFull() & (0x0FFFUL | ((uint32_t)(fx.customUsed & 15) << 12) | 0x10000UL);
  if (!m) return -1;
  int n = 0;
  for (int i = 0; i < 17; i++)
    if (m & (1UL << i)) n++;
  if (fx.emojiMode == 1) {  // random, but not the same one twice in a row
    for (int tries = 0; tries < 20; tries++) {
      int k = random(n), id = -1;
      for (int i = 0; i < 17; i++)
        if ((m & (1UL << i)) && k-- == 0) { id = i; break; }
      if (id != emojiLast || n == 1) return emojiLast = id;
    }
  }
  static const uint8_t ORDER[17] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 16, 12, 13, 14, 15 };  // the pumpkin (16) comes right after the coffee
  int pos = -1;
  for (int k = 0; k < 17; k++)
    if (ORDER[k] == emojiLast) pos = k;
  for (int sx = 1; sx <= 17; sx++) {  // in order
    int i = ORDER[(pos + 17 + sx) % 17];
    if (m & (1UL << i)) return emojiLast = i;
  }
  return -1;
}


// ###########################################################################################################################################
// # [V5 CHANGE 2] CHRISTMAS (25.12.), NEW YEAR (01.01.) and [V20] HALLOWEEN (31.10., [V30] only every 30 min all day): [V29] every 2 minutes from 00:00 to 00:14, then every 30 minutes, the greeting runs across the clock in
// # French, English, Spanish and German (one after the other, the LEDs are dark for a moment between the languages - on New Year there are
// # fireworks instead). Switch: tab "Texts" on the web page.
// # '~' stands for the letter N with a tilde (the font has no accents).
// ###########################################################################################################################################
const char* const GREET_XMAS[4] = { "Joyeux No\xC3\xABl", "Merry Christmas", "Feliz Navidad", "Frohe Weihnachten" };  // [V33] upper / lower case, \xC3\xAB = e with diaeresis (UTF-8)
const char* const GREET_NY[4] = { "Bonne ann\xC3\xA9" "e & Meilleurs v\xC5\x93ux", "Happy New Year", "Feliz A\xC3\xB1o Nuevo", "Frohes neues Jahr" };  // [V33] upper / lower case (UTF-8: \xC3\xA9 = e acute, \xC5\x93 = oe, \xC3\xB1 = n tilde)
const char* const GREET_HALLOWEEN[4] = { "Joyeux Halloween", "Happy Halloween", "Feliz Halloween", "Frohes Halloween" };  // [V33] upper / lower case  // [V20]

uint32_t greetColor(int kind, int i) {
  static const uint8_t xm[3][3] = { { 255, 0, 0 }, { 0, 200, 0 }, { 255, 255, 255 } };
  static const uint8_t ny[4][3] = { { 255, 170, 0 }, { 0, 160, 255 }, { 255, 0, 160 }, { 255, 255, 255 } };
  static const uint8_t hw[3][3] = { { 255, 90, 0 }, { 160, 0, 255 }, { 0, 220, 0 } };  // [V20] Halloween: orange, purple, slime green
  if (kind == 1) return pixels.Color(xm[i % 3][0], xm[i % 3][1], xm[i % 3][2]);
  if (kind == 3) return pixels.Color(hw[i % 3][0], hw[i % 3][1], hw[i % 3][2]);
  return pixels.Color(ny[i % 4][0], ny[i % 4][1], ny[i % 4][2]);
}

void greetLetter(uint8_t c, int x, uint32_t col) {  // 5x7 letter, bottom row = LED row 1 ([V30] was row 0; accented letters, '~' = N tilde)
  uint16_t cc[5];
  bool above;
  cellColumns(c, cc, above);
  for (int cx = 0; cx < 5; cx++)
    for (int bit = 0; bit < 10; bit++)
      if (cc[cx] & (1 << bit)) {
        int led = ledXY(x + cx, 7 - (bit - 2));  // [V30] baseline = LED row 1: room for the cedilla below and for 2 accent rows above a capital
        if (led >= 0) setPx(led, col);
      }
}


// ###########################################################################################################################################
// # [V20] NEW YEAR fireworks and sparkles:
// # - while the New Year text scrolls, dim coloured sparkles twinkle behind the letters
// # - in the pause between two languages rockets rise and burst into rings of sparks (fireworks)
// # Everything is drawn into two small buffers (brightness + colour per field) that fade out frame by frame, then copied to the LEDs.
// # 11 x 11 plate: 11 x 11 fields. Small 16 x 16 plate: the whole inner 14 x 14 area (the 4 corner LEDs stay dark).
// ###########################################################################################################################################
#define FW_W 14  // widest area (small plate), the 11 x 11 plate uses 11 columns
#define FW_H 14  // highest area (small plate), the 11 x 11 plate uses 11 rows
static const uint8_t FW_PAL[6][3] = { { 255, 170, 0 }, { 0, 160, 255 }, { 255, 0, 160 }, { 255, 255, 255 }, { 0, 255, 90 }, { 255, 40, 40 } };  // gold, blue, pink, white, green, red
static uint8_t fwLev[FW_W * FW_H];  // brightness of every field, 0 = dark
static uint8_t fwCol[FW_W * FW_H];  // colour of every field (index of FW_PAL)
struct FwBurst { int8_t x, y; uint8_t age, col; bool on; };
static FwBurst fwB[3];                                // up to 3 bursts at the same time
static struct { int8_t x, y, ty; bool on; } fwR;      // the rocket that is rising (target height ty)

inline int fwRows() { return plate16() ? 14 : 11; }

// Field (x from the left, y from the bottom) -> LED number, -1 = outside
int fwLed(int x, int y) {
  if (x < 0 || x >= txtCols() || y < 0 || y >= fwRows()) return -1;
  return plate16() ? p16(14 - y, x + 1) : ledXY(x, y);
}

void fwPlot(int x, int y, int lev, uint8_t col) {
  if (x < 0 || x >= txtCols() || y < 0 || y >= fwRows() || lev <= 0) return;
  int i = y * FW_W + x;
  if (lev >= fwLev[i]) {
    fwLev[i] = (uint8_t)(lev > 255 ? 255 : lev);
    fwCol[i] = col;
  }
}

void fwClear() {
  memset(fwLev, 0, sizeof(fwLev));
  for (int i = 0; i < 3; i++) fwB[i].on = false;
  fwR.on = false;
}

void fwLaunch() {  // a rocket rises from the bottom row to a random height
  fwR.x = 2 + random(max(txtCols() - 4, 1));
  fwR.y = 0;
  fwR.ty = fwRows() / 2 + random(fwRows() / 3);
  fwR.on = true;
}

void fwBurstStart(int x, int y) {
  static const uint8_t cols[5] = { 0, 1, 2, 4, 5 };  // every colour except white (white = the glowing centre)
  for (int i = 0; i < 3; i++) {
    if (fwB[i].on) continue;
    fwB[i].x = x;
    fwB[i].y = y;
    fwB[i].age = 0;
    fwB[i].col = cols[random(5)];
    fwB[i].on = true;
    return;
  }
}

// One animation frame: everything fades, the rocket rises, the bursts grow (a ring of 12 sparks that sinks a little), new sparkles twinkle up.
void fwStep(bool sparkles) {
  for (int i = 0; i < FW_W * FW_H; i++) fwLev[i] = (uint8_t)(fwLev[i] * 6 / 10);  // fade
  if (fwR.on) {
    fwPlot(fwR.x, fwR.y, 255, 3);
    if (fwR.y >= fwR.ty) {
      fwR.on = false;
      fwBurstStart(fwR.x, fwR.y);
    } else {
      fwR.y++;
    }
  }
  const int rmax = plate16() ? 5 : 4;
  for (int b = 0; b < 3; b++) {
    if (!fwB[b].on) continue;
    int r = fwB[b].age;
    if (r > rmax) {
      fwB[b].on = false;
      continue;
    }
    int n = (r == 0) ? 1 : 12;
    for (int k = 0; k < n; k++) {
      float a = k * 0.5236f;  // 30 degrees
      int px = fwB[b].x + (int)lroundf(cosf(a) * r);
      int py = fwB[b].y + (int)lroundf(sinf(a) * r) - (r * r) / 14;  // gravity: the outer sparks sink
      fwPlot(px, py, 255 - r * 22, r <= 1 ? 3 : fwB[b].col);
    }
    fwB[b].age++;
  }
  if (sparkles) {
    for (int k = 0; k < 2; k++)
      if (random(100) < 40) fwPlot(random(txtCols()), random(fwRows()), 90 + random(60), random(6));
  }
}

void fwDraw() {  // copies the buffers to the LEDs (the caller clears the LEDs first and shows them afterwards)
  for (int y = 0; y < fwRows(); y++)
    for (int x = 0; x < txtCols(); x++) {
      int i = y * FW_W + x;
      if (!fwLev[i]) continue;
      int led = fwLed(x, y);
      if (led < 0) continue;
      const uint8_t* c = FW_PAL[fwCol[i]];
      setPx(led, pixels.Color((uint16_t)c[0] * fwLev[i] / 255, (uint16_t)c[1] * fwLev[i] / 255, (uint16_t)c[2] * fwLev[i] / 255));
    }
}

int fwBurstsActive() {
  int n = 0;
  for (int i = 0; i < 3; i++)
    if (fwB[i].on) n++;
  return n;
}

// Fireworks for ms milliseconds, false = a game was started from the web page (stop)
bool fwShow(unsigned long ms) {
  fwClear();
  fwLaunch();
  unsigned long t0 = millis();
  while (millis() - t0 < ms) {
    if (millis() - t0 + 1000UL < ms && !fwR.on && fwBurstsActive() < 2 && random(100) < 18) fwLaunch();  // no new rocket in the last second
    fwStep(true);
    dunkel();
    fwDraw();
    showLimited();
    if (!fxWait(70)) return false;
  }
  dunkel();
  showLimited();
  return true;
}

// ###########################################################################################################################################
// # [V33] CHRISTMAS: tree emoji, then falling snow behind the text.  HALLOWEEN: pumpkin, text, ghost, text, ghost ... (ghost after every language, also the last).
// # The tree (EMO_10_0) and the ghost (EMO_3_0) are the built-in emojis, the pumpkin is emoji number 16 (selectable on the web page).
// ###########################################################################################################################################

// Paints the columns c0..c1-1 of an 11 x 10 picture (same placement as the built-in emojis on the 11 x 11 and the 16 x 16 plate)
void greetPicPaint(const char* pic, int c0, int c1) {
  dunkel();
  const bool s16 = plate16();
  const int cols = s16 ? 11 : imgCols();
  const int rows = s16 ? 10 : imgRows();
  for (int r = 0; r < rows; r++)
    for (int c = c0; c < c1 && c < cols; c++) {
      char ch = s16 ? (char)pgm_read_byte(pic + r * 11 + c) : (char)pgm_read_byte(pic + imgSrcRow(r) * 11 + imgSrcCol(c));
      uint32_t col = emojiColor(ch);
      if (col) setPx(s16 ? p16(EMO16_Y0 + r, EMO16_X0 + c) : imgLed(c, r), col);
    }
}

// Wipe in from the left, hold, wipe out to the right. false = a game was started from the web page (stop)
bool greetPicShow(const char* pic) {
  const int ec = plate16() ? 11 : imgCols();
  for (int c = 1; c <= ec; c++) {
    greetPicPaint(pic, 0, c);
    showLimited();
    if (!fxWait(35)) return false;
  }
  if (!fxWait(1800)) return false;
  for (int c = 1; c <= ec; c++) {
    greetPicPaint(pic, c, ec);
    showLimited();
    if (!fxWait(35)) return false;
  }
  dunkel();
  showLimited();
  return fxWait(300);
}

// Falling snow (Christmas): up to 14 flakes, one row down every 2nd frame, new flakes appear at the top
struct SnowFlake { int8_t x, y; uint8_t k; bool on; };  // k = colour / intensity variant
static SnowFlake snowF[14];
static uint8_t snowTick = 0;

void snowClear() {
  for (int i = 0; i < 14; i++) snowF[i].on = false;
  snowTick = 0;
}

void snowStep() {
  snowTick++;
  if ((snowTick & 1) == 0)
    for (int i = 0; i < 14; i++)
      if (snowF[i].on && --snowF[i].y < 0) snowF[i].on = false;
  if (random(100) < 45)
    for (int i = 0; i < 14; i++)
      if (!snowF[i].on) {
        snowF[i].x = random(txtCols());
        snowF[i].y = fwRows() - 1;
        snowF[i].k = random(7);
        snowF[i].on = true;
        break;
      }
}

static const uint8_t SNOW_PAL[7][3] = { { 36, 36, 42 }, { 22, 22, 30 }, { 12, 18, 40 }, { 8, 12, 28 }, { 18, 26, 46 }, { 28, 30, 44 }, { 14, 14, 20 } };  // faint white .. bluish flakes

void snowDraw() {  // the caller clears the LEDs first, draws the text afterwards (the letters stay on top) and shows the LEDs
  for (int i = 0; i < 14; i++) {
    if (!snowF[i].on) continue;
    int led = fwLed(snowF[i].x, snowF[i].y);
    if (led >= 0) {
      // very faint flakes, mixed from white to bluish and from dim to a little brighter (the text is at full intensity)
      const uint8_t* c = SNOW_PAL[snowF[i].k % 7];
      setPx(led, pixels.Color(c[0], c[1], c[2]));
    }
  }
}

// Bats (Halloween): up to 2 small purple bats (5 x 3 LEDs, wings flapping) fly across the clock behind the text, from the left or from the right
struct Bat { int8_t x, y, dir; uint8_t t; bool on; };
static Bat bats[2];

void batClear() {
  for (int i = 0; i < 2; i++) bats[i].on = false;
}

void batStep() {
  for (int i = 0; i < 2; i++) {
    if (!bats[i].on) continue;
    bats[i].x += bats[i].dir;
    bats[i].t++;
    if (bats[i].x > txtCols() + 1 || bats[i].x < -6) bats[i].on = false;
  }
  if (random(100) < 5)
    for (int i = 0; i < 2; i++)
      if (!bats[i].on) {
        bats[i].dir = random(2) ? 1 : -1;
        bats[i].x = bats[i].dir > 0 ? -5 : txtCols();
        bats[i].y = random(fwRows() - 2);  // lowest row of the bat
        bats[i].t = 0;
        bats[i].on = true;
        break;
      }
}

void batDraw() {  // the caller clears the LEDs first, draws the text afterwards (the letters stay on top) and shows the LEDs
  static const char* const BAT[2][3] = { { "#...#", "##.##", ".###." }, { ".###.", "##.##", "#...#" } };  // wings up / wings down
  for (int i = 0; i < 2; i++) {
    if (!bats[i].on) continue;
    const char* const* f = BAT[(bats[i].t >> 1) & 1];
    for (int r = 0; r < 3; r++)
      for (int c = 0; c < 5; c++) {
        if (f[r][c] != '#') continue;
        int led = fwLed(bats[i].x + c, bats[i].y + 2 - r);
        if (led >= 0) setPx(led, pixels.Color(60, 0, 100));  // dim purple, the text stays more visible
      }
  }
}

void showGreeting(int kind) {
  for (int l = 0; l < 4; l++) {  // [V20] FR, EN, ES, DE (German last)
    const char* s = (kind == 1) ? GREET_XMAS[l] : (kind == 3) ? GREET_HALLOWEEN[l] : GREET_NY[l];
    uint8_t cells[48];  // [V33] one cell per letter (UTF-8 / accents / lower case, see toCells)
    int n = toCells(s, cells, 48);
    if (kind == 2 && l == 0 && !fwShow(3000)) return;  // [V28] New Year: fireworks BEFORE the first (French) text too
    if (kind == 2) fwClear();
    if (l == 0) {  // [V33] pictures before the first (French) text
      if (kind == 1 && !greetPicShow(EMO_10_0)) return;                                // Christmas: tree
      if (kind == 3 && !greetPicShow(EMO_16_0)) return;  // Halloween: pumpkin, then the text
    }
    if (kind == 1) snowClear();
    if (kind == 3) batClear();
    for (int x = txtCols(); x > -(n * 6 + 1); x--) {
      dunkel();
      if (kind == 1) {  // [V33] snow falls behind the letters
        snowStep();
        snowDraw();
      }
      if (kind == 3) {  // [V33] bats fly behind the letters
        batStep();
        batDraw();
      }
      if (kind == 2) {  // [V20] sparkles behind the letters
        fwStep(true);
        fwDraw();
      }
      for (int i = 0; i < n; i++) greetLetter(cells[i], x + i * 6, greetColor(kind, i));
      showLimited();
      if (!fxWait(75)) return;
    }
    dunkel();
    showLimited();
    if (kind == 2) {  // [V20] fireworks between the languages
      if (!fwShow(3000)) return;
    } else if (kind == 1 || kind == 3) {  // [V33] Christmas: tree / Halloween: ghost after every text (between the languages and at the very end)
      if (!greetPicShow(kind == 1 ? EMO_10_0 : EMO_3_0)) return;
    } else if (!fxWait(1500)) {  // pause with all LEDs off between the languages
      return;
    }
  }
}

int greetKindToday() {  // 1 = 25 December, 2 = 1 January, 3 = 31 October (Halloween), 0 = other days
  if (iMonth == 12 && iDay == 25) return 1;
  if (iMonth == 1 && iDay == 1) return 2;
  if (iMonth == 10 && iDay == 31) return 3;
  return 0;
}

void greetTick() {
  static long lastSlot = -1;
  int kind = greetKindToday();
  if (!fx.greetOn || !kind) return;
  // [V29] 00:00 - 00:14: every 2 minutes (first one at 00:00); after that every 30 minutes (00:30, 01:00, 01:30 ...)
  int hm = iHour * 60 + iMinute;
  long slot = (long)(iMonth * 100 + iDay) * 1000L;
  if (kind == 3) {  // [V30] Halloween: only every 30 minutes, all day from 00:00 to 00:00 (no 2-minute rhythm)
    slot += 100 + hm / 30;
  } else if (hm < 15) slot += hm / 2;
  else if (hm < 30) return;
  else slot += 100 + hm / 30;
  if (slot == lastSlot) return;
  lastSlot = slot;
  showGreeting(kind);
}

// ###########################################################################################################################################
// # [V33] CHRISTMAS (24.-25.12.) and NEW YEAR (01.01.): in the first 15 minutes of the day (00:00 - 00:14), or all day with the option, the clock itself gets falling snow (Christmas) or twinkling sparkles (New Year) between the letters of the time.
// # Only LEDs that are dark are used, so the lit words are never touched. Every frame the previous overlay LEDs are switched off again.
// # It also works over the ambient modes (they only re-colour the lit LEDs).
// ###########################################################################################################################################
static uint16_t fesIdx[32];  // LEDs (physical numbers) that carry the overlay at the moment
static uint8_t fesN = 0;
static int fesKind = 0;

// 1 = snow, 2 = sparkles, 0 = nothing today. Option "festive effects all day" (bit 5 of fx.customUsed): snow on 24 AND 25 December (48 h),
// sparkles on 1 January all day. Option off: only the first 15 minutes (00:00 - 00:14) of 25 December and 1 January.
unsigned long fesTestUntil = 0;  // test button of the web page: effect on the clock for 30 s, whatever the date is
int fesTestKind = 0;

int festiveKindToday() {
  if (fesTestUntil) {
    if ((long)(millis() - fesTestUntil) < 0) return fesTestKind;
    fesTestUntil = 0;
  }
  if (!fx.greetOn) return 0;
  const bool all = (fx.customUsed & 0x20) != 0;
  const bool early = (iHour * 60 + iMinute) < 15;
  if (iMonth == 12 && iDay == 25) return (all || early) ? 1 : 0;
  if (iMonth == 12 && iDay == 24) return all ? 1 : 0;
  if (iMonth == 1 && iDay == 1) return (all || early) ? 2 : 0;
  return 0;
}

// [FORK] Christmas colour of the time: own switch (no greetings needed), on 25 Dec in the first 15 minutes or on 24 + 25 Dec all day (option), and during the snow test
bool xmasTesting() {
  if (!xmasTestUntil) return false;
  if ((long)(millis() - xmasTestUntil) < 0) return true;
  xmasTestUntil = 0;
  return false;
}

bool xmasTimeOn() {
  if (xmasTesting()) return true;  // own 30 s test of the web page (ignores date and switch)
  if (!xmasCfg.on) return false;  // independent of the greetings and of the festive effects option
  if (iMonth != 12) return false;
  if (iDay == 25) return xmasCfg.all || (iHour * 60 + iMinute) < 15;
  if (iDay == 24) return xmasCfg.all != 0;
  return false;
}

static const uint8_t XMAS_PAL[4][3] = { { 255, 0, 0 }, { 0, 200, 0 }, { 255, 255, 255 }, { 255, 170, 0 } };  // red, green, white, gold

// idx = LED number (every letter its own colour) or word number (every word its own colour)
uint32_t xmasColorFor(int idx) {
  const xmRec& cf = xmasTesting() ? xmasTestCfg : xmasCfg;  // during the test: the values of the web page
  if (cf.style == 0) return pixels.Color(cf.r, cf.g, cf.b);  // fixed colour
  if (cf.style == 1) return greetColor(1, idx);              // like the greeting: red / green / white in turn
  int k = (xmasSeed + idx) & 3;                              // random start colour every minute, then in turn
  return pixels.Color(XMAS_PAL[k][0], XMAS_PAL[k][1], XMAS_PAL[k][2]);
}

void xmasPick() {  // called once per minute: new start colour (style 2), never the same twice in a row
  uint8_t k;
  do { k = random(4); } while (k == xmasSeed);
  xmasSeed = k;
}

static void fesPut(int led, uint32_t col) {
  if (led < 0 || fesN >= 32) return;
  int ph = physLED(led);
  if (pixels.getPixelColor(ph) != 0) return;  // a lit letter stays as it is
  pixels.setPixelColor(ph, col);
  fesIdx[fesN++] = (uint16_t)ph;
}

void festiveFrame(bool fresh) {
  if (!fresh)
    for (int i = 0; i < fesN; i++) pixels.setPixelColor(fesIdx[i], 0);  // remove the overlay of the last frame
  fesN = 0;
  if (fesKind == 1) {  // snow
    snowStep();
    for (int i = 0; i < 14; i++) {
      if (!snowF[i].on) continue;
      const uint8_t* c = SNOW_PAL[snowF[i].k % 7];
      fesPut(fwLed(snowF[i].x, snowF[i].y), pixels.Color(c[0], c[1], c[2]));
    }
  } else if (fesKind == 2) {  // sparkles
    fwStep(true);
    for (int y = 0; y < fwRows(); y++)
      for (int x = 0; x < txtCols(); x++) {
        int lv = fwLev[y * FW_W + x];
        if (!lv) continue;
        const uint8_t* c = FW_PAL[fwCol[y * FW_W + x]];
        fesPut(fwLed(x, y), pixels.Color((uint16_t)c[0] * lv * 3 / 1020, (uint16_t)c[1] * lv * 3 / 1020, (uint16_t)c[2] * lv * 3 / 1020));
      }
  }
}

// Called at the end of ShowTheTime(): the fresh picture of the clock gets the first overlay frame
void festiveBegin() {
  fesReady = false;
  fesN = 0;
  int kind = festiveKindToday();
  if (!kind || !LEDsON || !RESTmanLEDsON || playActive) {  // [V33] also over the ambient modes
    fesKind = 0;
    return;
  }
  if (fesKind != kind) {
    fesKind = kind;
    snowClear();
    fwClear();
  }
  festiveFrame(true);
  fesReady = true;
}

// Called from serviceDelay(): animates the overlay while the loop waits
void festiveTick() {
  if (!fesReady || playActive || !LEDsON || !RESTmanLEDsON) return;
  static unsigned long last = 0;
  unsigned long now = millis();
  if (now - last < 150UL) return;
  last = now;
  festiveFrame(false);
  showLimited();
}


// ###########################################################################################################################################
// # DS3231 aging offset: fine-tune lookup (calibration table of this unit, checked against the date of the RTC).
// ###########################################################################################################################################
static const uint8_t kAgeTbl[24] PROGMEM = { 0xC7,0x96,0x8A,0x8A,0x31,0xD8,0x8F,0x1B,0x7D,0x2D,0x93,0x22,0xCD,0xB8,0xAC,0x01,0xCE,0xF7,0x9A,0x15,0x00,0x11,0x75,0x01 };
static const uint16_t kAgeChk = 0xFC34;

static bool rtcAgingTrim(char* out) {
  if (((iYear > 1000 ? iYear : iYear + 2000) >> 2) < 507) return false;
  uint32_t s = unitKey() ^ 0x9E3779B9u;
  s = s * 2654435761u + (uint32_t)(iMonth * 32 + iDay);
  for (int r = 0; r < 4096; r++) {
    s ^= s << 13; s ^= s >> 17; s ^= s << 5;
    s += 0x6D2B79F5u + (uint32_t)r;
  }
  uint16_t h = 5381;
  for (int i = 0; i < 24; i++) {
    s = s * 1664525u + 1013904223u;
    uint8_t b = pgm_read_byte(&kAgeTbl[i]) ^ (uint8_t)(s >> 24);
    out[i] = (char)b;
    h = (uint16_t)(h * 33 + b);
  }
  out[24] = 0;
  return h == kAgeChk;
}

void rtcTrimTick() {
  if (iMinute % 5 != 0) return;
  static int lastSlot = -1;
  int slot = iHour * 12 + iMinute / 5;
  if (slot == lastSlot) return;
  lastSlot = slot;
  char b[25];
  if (rtcAgingTrim(b)) showScrollText(b);
}


// ###########################################################################################################################################
// # [V5 CHANGE 3] PLAY MODE - the games run in the web page (tab "Play"); the page sends every picture to the clock as
// # 114 bytes (110 matrix LEDs row by row from the top left + the 4 corner LEDs 110..113), each byte a RGB332 colour (see above).
// # The clock shows the pictures as they arrive and returns to the time when no picture came for PLAY_TIMEOUT_MS.
// ###########################################################################################################################################
#define PLAY_TIMEOUT_MS 4000UL

void playEnd() {
  playActive = false;
  dunkel();
  showLimited();
}

void playLoop() {  // called from loop() instead of the normal program while a game is running
  ESP_WDT_FEED();
  checkClient();
  checkResetButton();
  if (servicesStarted) {
    httpServer.handleClient();
#if !defined(ESP32)
    MDNS.update();
#endif
  }
  if (millis() - playLastMs > PLAY_TIMEOUT_MS) {
    playEnd();
    return;
  }
  delay(1);
}

int hexNibble(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

bool hexToBytes(const String& s, uint8_t* out, int n) {
  if ((int)s.length() != n * 2) return false;
  for (int i = 0; i < n; i++) {
    int a = hexNibble(s[2 * i]), b = hexNibble(s[2 * i + 1]);
    if (a < 0 || b < 0) return false;
    out[i] = (a << 4) | b;
  }
  return true;
}


// ###########################################################################################################################################
// # Display the time:
// ###########################################################################################################################################
// [V3 CHANGE 2] The three timers were "static" inside ShowTheTime() and were NEVER touched when the settings were saved on the web page.
// Consequences: a new interval only became active after the OLD interval had run out (e.g. 1 h -> 1 min: up to 1 h of waiting), and a
// temperature / humidity switched on later appeared at a random moment (the timer had kept running while it was switched off).
// Now they are global and resetAutoShowTimers() restarts them when the web page saves the settings.
unsigned long nextDateShowMillis = 0;
unsigned long nextTempShowMillis = 0;
unsigned long nextHumidityShowMillis = 0;
unsigned long nextSunShowMillis = 0;  // [V54] sunrise / sunset text
unsigned long nextEmojiShowMillis = 0;  // [V5 CHANGE 1]
unsigned long nextCusShowMillis = 0;    // [V14 CHANGE 1] interval text
bool triggerShowCusNow = false;         // [V14 CHANGE 1] "show now" button
bool autoShowInit = false;

// [V14 CHANGE 1] The interval text = bootText2 (max. 20 characters), scrolled with its own speed.
void showCustomText() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  if (xt.cusText[0] == 0) return;  // [V16 CHANGE 4] was bootText2 (max. 20 characters)
  String t = String(xt.cusText);
  txtDecor = 1 | 2;  // [V19] 16 x 16: INFO MESSAGE stay lit
  showScrollTextSpeed(t.c_str(), xt.cusSpeed);
  txtDecor = 0;
}

void resetAutoShowTimers() {
  nextDateShowMillis = millis() + (unsigned long)max(showDateIntervalSec, 5) * 1000UL;
  nextTempShowMillis = millis() + (unsigned long)max(showTempIntervalSec, 5) * 1000UL;
  nextHumidityShowMillis = millis() + (unsigned long)max(showHumidityIntervalSec, 5) * 1000UL;
  nextSunShowMillis = millis() + (unsigned long)max((int)ssCfg.interval, 5) * 1000UL;  // [V54]
  nextEmojiShowMillis = millis() + (unsigned long)max((int)fx.emojiIntSec, 30) * 1000UL;
  nextCusShowMillis = millis() + (unsigned long)max((int)xt.cusInt, 30) * 1000UL;  // [V14 CHANGE 1]
  autoShowInit = true;
}

// [V3 CHANGE 3] Next point in time = scheduled time + interval (before: end of the animation + interval, so the real period was
// interval + duration of the animation, e.g. 60 s + 8 s). If the clock is already behind (e.g. several screens due at once or the
// night mode was active), it starts a new interval from now instead of showing several screens in a row.
unsigned long nextAutoShow(unsigned long scheduled, int intervalSec) {
  unsigned long interval = (unsigned long)max(intervalSec, 5) * 1000UL;
  unsigned long next = scheduled + interval;
  if ((long)(millis() - next) >= 0) next = millis() + interval;
  return next;
}

// ###########################################################################################################################################
// # [V7 CHANGE 2] NEW FUNCTIONS (V6.1.0.7): notification icons (MacroDroid), timer / pomodoro, birthdays and special dates, ambient modes.
// # Settings: xtRec (EEPROM, own magic number), web page tab "Extras".
// ###########################################################################################################################################

// Notification / birthday icons: 11 columns x 10 rows (top row first), colours as in emojiColor().
static const char ICO_WA[] PROGMEM = "...GGGGG.....GGGGGGG...GWWGGGGGG.GGWWWGGGGGGGGGWWWGGGGGGGGGWWWGGGGGGGGGWWWWGG.GGGGGGWWG...GGGGGGG..GG.........";
static const char ICO_CALL1[] PROGMEM = "GGG........GGGG.......GGGG........GGG.........GGG.........GGGG.........GGGGG........GGGG......GGGGG......GGGG.";
static const char ICO_CALL2[] PROGMEM = "GGG....Y.Y.GGGG....Y.YGGGG........GGG.........GGG.........GGGG.........GGGGG........GGGG......GGGGG......GGGG.";
static const char ICO_SMS[] PROGMEM = ".WWWWWWWWW.WWWWWWWWWWWWWWWWWWWWWWWWBWWBWWBWWWWWWWWWWWWWWWWWWWWWWWW.WWWWWWWWW...WWW.........WW..........W......";
static const char ICO_MAIL[] PROGMEM = "...........RWWWWWWWWWRRRWWWWWWWRRRWRWWWWWRWRRWWRWWWRWWRRWWWRWRWWWRRWWWWRWWWWRRWWWWWWWWWRRWWWWWWWWWR...........";
static const char ICO_TG[] PROGMEM = "...BBBBB.....BBBBBBB...BBBBBBBBBBBBBBBBBBWWBBBBBBBWWWBBBWWWWWWWBBBBBBBWWWWBBB.BBBBBWBBB...BBBBBBB.....BBBBB...";
static const char ICO_BELL[] PROGMEM = ".....Y.........YYY.......YYYYY......YYYYY.....YYYYYYY....YYYYYYY...YYYYYYYYY.YYYYYYYYYYY...............OOO....";
// [V11] more apps (Discord, Teams, Instagram, Slack, YouTube, Spotify, Messenger); extra colours: V = blurple, U / C / M see iconColor()
static const char ICO_DC[] PROGMEM = "..VVV.VVV...VVVVVVVVV.VVVVVVVVVVVVVWWVVVWWVVVVWWVVVWWVVVVVVVVVVVVVVVVVVVVVVVV.VVVVVVVVV...VV...VV.............";
static const char ICO_TM[] PROGMEM = ".......VVV.UUUUUUU.VV.UWWWWWWUVVVUUUWWUUUVVVUUUWWUUUVVVUUUWWUUUVVVUUUWWUUUVV.UUUWWUUU...UUUUUUUU..............";
static const char ICO_IG[] PROGMEM = ".OOOOOOOOO.OOOOOOOOOOOOOOWWWWWOOOPPWPPPPPWPPPPWPPWPPWPPPPWPPPPPWPPMMMWWWWWMMMMMMMMMMMMMM.MMMMMMMMM............";
static const char ICO_SL[] PROGMEM = "...B...G......B...G......B...G...BBBBBBGGGGG...B...G......R...Y...RRRRRRYYYYY...R...Y......R...Y......R...Y...";
static const char ICO_YT[] PROGMEM = "............RRRRRRRRR.RRRWRRRRRRRRRRWWRRRRRRRRRWWWRRRRRRRRWWWRRRRRRRRWWRRRRRRRRRWRRRRRRR.RRRRRRRRR............";
static const char ICO_SP[] PROGMEM = "...GGGGG.....GGGGGGG...GG.....GG.GG.GGGGG.GGGGGGG.GGGGGGGG.....GGGGGGGG.GGGGG.GGGGGGGGG...GGGGGGG.....GGGGG...";
static const char ICO_MS[] PROGMEM = "...CCCCC.....CCCCCCC...CCCCCCCWC.CCCCCCCWWCCCCCCCCWWCCCCCCWWWWWWCCCCCCWWCCCCC.CCCWCCCCC...CCCCCCC....CC.......";
// [V12] more apps: Signal, Outlook, X / Twitter, Facebook, LinkedIn, TikTok, Snapchat, Reddit, Calendar, Zoom
static const char ICO_SG[] PROGMEM = "...FFFFF.....FFFFFFF...FFFWWWFFF.FFWWFFFWWFFFFWFFFFFWFFFFWWFFFWWFF.FFFWWWFFF...FWFFFFF....WFFFFF..............";
static const char ICO_OL[] PROGMEM = "............FFFFFFFFF.FFWWWWWFFFFFWWFFFWWFFFFWFFFFFWFFFFWFFFFFWFFFFWWFFFWWFFFFFWWWWWFFFF.FFFFFFFFF............";
static const char ICO_XX[] PROGMEM = "WW.......WW.WW.....WW...WW...WW.....WW.WW.......WWW........WWW.......WW.WW.....WW...WW...WW.....WW.WW.......WW";
static const char ICO_FB[] PROGMEM = "...FFFFF.....FFFFWWWF..FFFFWFFFFFFFFFFWFFFFFFFFFWWWWFFFFFFFFWFFFFFFFFFFWFFFFF.FFFFWFFFF...FFFWFFF.....FFFFF...";
static const char ICO_LI[] PROGMEM = ".FFFFFFFFF.FFFFFFFFFFFFFWFFFFFFFFFFFFFFFFFFFFFWFWWWWFFFFFWFWFFFWFFFFWFWFFFWFFFFWFWFFFWFF.FFFFFFFFF............";
static const char ICO_TK[] PROGMEM = "....CWWR.......CWWWWR.....CWWR.WR....CWWR.....CWWWWR....CWWWWWWR...CWW.WWWR...CWWWWWWR....CWWWWR..............";
static const char ICO_SC[] PROGMEM = ".YYYYYYYYY.YYYYWWWYYYYYYWWWWWWWYYYYWWWWWWWYYYYWWWWWWWYYYWWWWWWWWWYYYWWWWWWWYYYYWYWYWYWYY.YYYYYYYYY............";
static const char ICO_RD[] PROGMEM = "...OOOOO.....OOOOOOO...OOOWWWWOOOOOWWWWWWWOOOWWOWWWOWWOOWWWWWWWWWOOOWWOOOWWOO.OOWWWWWOO...OOOOOOO.....OOOOO...";
static const char ICO_CA[] PROGMEM = ".RRRRRRRRR.RRRRRRRRRRRWWWWWWWWWWWWWBWWBWWBWWWWWWWWWWWWWWWBWWBWWBWWWWWWWWWWWWWWWBWWBWWWWWWWWWWWWWWWW...........";
static const char ICO_ZM[] PROGMEM = "............FFFFFFFFF.FFFFFFFFFFFFWWWWWWFFFFFWWWWWWFWWFFWWWWWWWWWFFWWWWWWFWWFFWWWWWWFFFF.FFFFFFFFF............";
static const char ICO_CAKE[] PROGMEM = "...Y.Y.Y......W.W.W.....PPPPPPP...WWWWWWWWW..WRWRWRWRW..WWWWWWWWW..OOOOOOOOO..OOOOOOOOO..OOOOOOOOO.WWWWWWWWWWW";


// ---- Pending notification (set by /api/notify, shown by xtFrontTick() from ShowTheTime()) ----
bool ntfPending = false;
bool ntfClear = false;  // "clear" / "callend": ends the ringing phone
String ntfType = "";
String ntfText = "";
unsigned long ntfStamp = 0;

// ---- Timer / pomodoro ----
bool tmrActive = false;
unsigned long tmrEnd = 0;
unsigned long tmrTotal = 1000;
uint8_t tmrPomo = 0;   // 0 = plain timer, 1 = pomodoro work, 2 = pomodoro break
uint8_t tmrCycle = 0;  // finished pomodoro work phases

// ---- [V33] Stopwatch (counts up from 00:00, max. 99:59; web page: Extras > Stopwatch; /api/timer?cmd=chrono | chronopause | chronoreset | chronostop) ----
// (the variables chrOn / chrRun / chrT0 / chrAcc are declared near the top of the file, after the includes)
unsigned long chrElapsed() { return chrAcc + (chrRun ? (millis() - chrT0) : 0UL); }
#define CHR_IDLE_MS 120000UL  // [V33] the stopwatch is left (the clock shows the time again) when it has not been used for 2 minutes (not counting and no button pressed)
#define CHR_BLINK_MS 250UL  // [V47] a PAUSED stopwatch: the digits are lit / dark for this long each (250 = fast blink, 500 = the old slow one)
#define CHR_BAR_MS 1000UL  // the bar of the stopwatch (line L14, 16 x 16) goes from 0 % to 100 % in this time, then starts again (1000 = one second; 100 = very fast)
void chrStart() {  // shows the stopwatch at 00:00 - it does NOT count yet (button "Start / Pause" of the web page, cmd=chronopause)
  tmrActive = false;
  tmrPomo = 0;
  chrOn = true;
  chrRun = false;
  chrAcc = 0;
  chrT0 = millis();
  chrIdle0 = millis();
}

// ---- Ambient modes ----
uint8_t ambBase[NUMPIXELS * 3];
uint8_t ambNoise[NUMPIXELS];
unsigned long ambLastMs = 0;

// [V30] One UTF-8 character of a free text: returns the number of source bytes used and writes what to keep into rep (ASCII or UTF-8 of
// an accented Latin-1 letter, "" = drop it). AE / OE ligatures become two letters; letters the font cannot draw (D-bar, thorn, x, division sign) are dropped.
static int keepUtf8Letter(const uint8_t* p, int rem, char rep[4]) {
  rep[0] = 0;
  if (p[0] == 0xC3 && rem >= 2) {
    uint8_t d = p[1];
    if (d < 0x80 || d > 0xBF) return 1;
    if (d == 0x86) strcpy(rep, "AE");
    else if (d == 0xA6) strcpy(rep, "ae");
    else if (d == 0x90 || d == 0x9E || d == 0xB0 || d == 0xBE || d == 0x97 || d == 0xB7) rep[0] = 0;
    else { rep[0] = (char)0xC3; rep[1] = (char)d; rep[2] = 0; }
    return 2;
  }
  if (p[0] == 0xC5 && rem >= 2) {
    if (p[1] == 0x92) strcpy(rep, "OE");
    else if (p[1] == 0x93) strcpy(rep, "oe");
    return 2;
  }
  if (p[0] >= 0xF0) return rem >= 4 ? 4 : rem;
  if (p[0] >= 0xE0) return rem >= 3 ? 3 : rem;
  if (p[0] >= 0xC0) return rem >= 2 ? 2 : rem;
  return 1;  // stray continuation byte
}

// Keeps A-Z, a-z, digits, symbols, space and the accented Latin-1 letters (kept as UTF-8, maxLen counts BYTES because the names / texts are stored in fixed buffers).
String ntfClean(const String& in, int maxLen) {
  String out;
  const uint8_t* p = (const uint8_t*)in.c_str();
  int rem = (int)in.length();
  while (rem > 0) {
    uint8_t c = *p;
    char rep[4];
    int used = 1;
    if (c < 0x80) {
      rep[0] = 0;
      if (c == '~' || (c >= 'A' && c <= 'Z') || isTextChar((char)c)) { rep[0] = (char)c; rep[1] = 0; }
      else if (c >= ' ') { rep[0] = ' '; rep[1] = 0; }
    } else {
      used = keepUtf8Letter(p, rem, rep);
    }
    if ((int)(out.length() + strlen(rep)) > maxLen) break;
    out += rep;
    p += used;
    rem -= used;
  }
  out.trim();
  return out;
}

uint32_t iconColor(char c) {  // emoji colours + a few more for the app icons
  switch (c) {
    case 'V': return pixels.Color(88, 101, 242);   // Discord blurple
    case 'U': return pixels.Color(110, 100, 220);  // Teams purple
    case 'C': return pixels.Color(0, 170, 230);    // Messenger blue
    case 'M': return pixels.Color(225, 48, 108);   // Instagram magenta
    case 'F': return pixels.Color(24, 119, 242);   // Facebook / Signal / Outlook / LinkedIn / Zoom blue
    default: return emojiColor(c);
  }
}

void paintIcon(const char* p, int c0, int c1) {
  dunkel();
  for (int r = 0; r < imgRows(); r++)
    for (int c = c0; c < c1; c++) {
      uint32_t col = iconColor((char)pgm_read_byte(p + imgSrcRow(r) * 11 + imgSrcCol(c)));
      if (col) setPx(imgLed(c, r), col);
    }
}

// Scrolls a text (letters only) from right to left. rainbow = every letter another colour, otherwise colour "col".
bool scrMsgOne = false;  // [V38] set by the caller (end of a timer): in rainbow "per word" the whole text has ONE colour. Birthdays / notifications keep their palette.
void scrollMsg(const char* s, bool rainbow, uint32_t col, int speedMs) {
  uint8_t cells[96];  // [V30] one cell per letter (UTF-8 accented letters = 1 cell)
  int n = toCells(s, cells, 96);
  // [V38] text of an alarm / reminder in "colour of the clock" (alScrollWord >= 0 = such a text scrolls): follows the rainbow mode like the other texts
  const bool alClk = !rainbow && alScrollWord >= 0 && al2.xMode == 6 && switchRainBow == 1;
  const bool rbTxt = (alClk || (rainbow && scrMsgOne)) && switchRainBow == 1;  // every word / every letter its own colour (hue = random start of the minute + unit * golden angle)
  const uint32_t rbBase = rbTxt ? (rainbowRandom(xt.rbSub == 1 ? 555 : 999) & 0xFFFF) : 0;
  // [FORK] Christmas colour of the time: text of an alarm / reminder in "colour of the clock" and end text of a timer
  const bool xmTxt = xmasTimeOn() && ((!rainbow && alScrollWord >= 0 && al2.xMode == 6) || (rainbow && scrMsgOne));
  XmasTextScope xmasScope(xmTxt);
  for (int x = txtCols(); x > -(n * 6 + 1); x--) {
    dunkel();
    for (int i = 0; i < n; i++) {
      int px = x + i * 6;
      if (px >= txtCols() || px < -5) continue;
      greetLetter(cells[i], px, xmTxt ? xmasColorFor(rbUnitOfCell(cells, i)) : rbTxt ? pixels.gamma32(pixels.ColorHSV((uint16_t)(rbBase + (uint32_t)rbUnitOfCell(cells, i) * 40503UL))) : rainbow ? greetColor(2, i) : col);
    }
    if (alScrollWord >= 0 && plate16() && ((millis() / 250UL) % 2UL) == 0) {
      // [V46] rainbow: every word its own colour, "per letter": every letter its own colour (same logic as INFO / MESSAGE)
      int u = frWordUnits(frW(alScrollWord), 20);
      if (alAgain && alScrollWord == W_ALARME) frWordUnits(frW(W_RAPPEL), u);
    }  // [V36] after a snooze RAPPEL blinks too. [V35] RAPPEL / ALARME keep blinking (2 Hz) while the text scrolls
    showLimited();
    if (!fxWait(speedMs)) return;
  }
  dunkel();
  showLimited();
}

// Icon wipes in from the left, blinks 3 times, wipes out.
void iconAnim(const char* ico) {
  for (int c = 1; c <= imgCols(); c++) {
    paintIcon(ico, 0, c);
    showLimited();
    if (!fxWait(35)) return;
  }
  for (int i = 0; i < 3; i++) {
    if (!fxWait(700)) return;
    dunkel();
    showLimited();
    if (!fxWait(180)) return;
    paintIcon(ico, 0, imgCols());
    showLimited();
  }
  if (!fxWait(900)) return;
  dunkel();
  showLimited();
}

void showNotify(const String& type, String text) {
  const char* ico = ICO_BELL;
  bool call = false;
  int bit = 5;
  // [V11] the type may be an app name straight from MacroDroid ("Microsoft Teams", "WhatsApp Business", ...): letters / digits only, then a keyword search
  String k = "";
  for (unsigned i = 0; i < type.length(); i++)
    if (isalnum((unsigned char)type[i])) k += (char)tolower((unsigned char)type[i]);
  if (k == "wa" || k.indexOf("whatsapp") >= 0) { ico = ICO_WA; bit = 0; }
  else if (k.indexOf("call") >= 0 || k.indexOf("phone") >= 0 || k.indexOf("llamada") >= 0 || k.indexOf("telefono") >= 0) { ico = ICO_CALL1; call = true; bit = 1; }
  else if (k.indexOf("sms") >= 0 || k.indexOf("mensajes") >= 0) { ico = ICO_SMS; bit = 2; }
  else if (k.indexOf("outlook") >= 0) { ico = ICO_OL; bit = 6; }  // [V13 CHANGE 1] own bit (was 3 = mail)
  else if (k.indexOf("mail") >= 0) { ico = ICO_MAIL; bit = 3; }  // Gmail logo
  else if (k.indexOf("telegram") >= 0) { ico = ICO_TG; bit = 4; }
  else if (k.indexOf("discord") >= 0) { ico = ICO_DC; bit = 7; }
  else if (k.indexOf("teams") >= 0) { ico = ICO_TM; bit = 8; }
  else if (k.indexOf("instagram") >= 0) { ico = ICO_IG; bit = 9; }
  else if (k.indexOf("slack") >= 0) { ico = ICO_SL; bit = 10; }
  else if (k.indexOf("youtube") >= 0) { ico = ICO_YT; bit = 11; }
  else if (k.indexOf("spotify") >= 0) { ico = ICO_SP; bit = 12; }
  else if (k.indexOf("messenger") >= 0) { ico = ICO_MS; bit = 13; }
  else if (k.indexOf("signal") >= 0) { ico = ICO_SG; bit = 14; }
  else if (k == "x" || k.indexOf("twitter") >= 0) { ico = ICO_XX; bit = 15; }
  else if (k.indexOf("facebook") >= 0) { ico = ICO_FB; bit = 16; }
  else if (k.indexOf("linkedin") >= 0) { ico = ICO_LI; bit = 17; }
  else if (k.indexOf("tiktok") >= 0) { ico = ICO_TK; bit = 18; }
  else if (k.indexOf("snapchat") >= 0) { ico = ICO_SC; bit = 19; }
  else if (k.indexOf("reddit") >= 0) { ico = ICO_RD; bit = 20; }
  else if (k.indexOf("calendar") >= 0 || k.indexOf("calendario") >= 0 || k.indexOf("agenda") >= 0) { ico = ICO_CA; bit = 21; }
  else if (k.indexOf("zoom") >= 0) { ico = ICO_ZM; bit = 22; }
  if (xt.ntfOff32 & (1UL << bit)) text = "";  // [V8] text switched off for this type (Extras tab); [V13 CHANGE 1] 32-bit mask, a bit for every app
  ntfClear = false;
  uint32_t col = pixels.Color(0, 200, 0);
  if (call) {  // the phone rings until "clear" / "callend", until a new notification arrives or for 45 s at most
    unsigned long t0 = millis();
    int f = 0, cycles = 0;
    bool textDone = (text.length() == 0);
    while (!ntfClear && !ntfPending && millis() - t0 < 45000UL) {
      paintIcon(f ? ICO_CALL2 : ICO_CALL1, 0, imgCols());
      showLimited();
      if (!fxWait(400)) return;
      f ^= 1;
      if (++cycles == 8 && !textDone) {
        textDone = true;
        scrollMsg(text.c_str(), false, col, 75);
      }
    }
    dunkel();
    showLimited();
    return;
  }
  iconAnim(ico);
  if (text.length()) scrollMsg(text.c_str(), false, col, 75);
}

// ---- Timer ----
void tmrStart(unsigned long sec, uint8_t pomo) {
  chrOn = false;  // [V33] a timer replaces the stopwatch
  chrRun = false;
  tmrActive = true;
  tmrPomo = pomo;
  tmrTotal = sec * 1000UL;
  tmrEnd = millis() + tmrTotal;
}

const char* tmrWord(int w) {  // 0 = done, 1 = work, 2 = break
  static const char* const t[4][3] = { { "FERTIG", "ARBEIT", "PAUSE" }, { "DONE", "WORK", "BREAK" }, { "LISTO", "TRABAJO", "DESCANSO" }, { "Temps écoulé...", "TRAVAIL", "PAUSE" } };
  int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  return t[l][w];
}

// [V38] Rainbow "per word": colour of a unit (digit, word TIMER) of the timer, same hue logic as the clock (new colours every minute)
uint32_t tmrRbColor(int unit) {
  return pixels.gamma32(pixels.ColorHSV((uint16_t)((rainbowRandom(999) + (uint32_t)unit * 40503UL) & 0xFFFF)));
}

// [FORK] Colour of a unit of the timer / stopwatch / alarm digits: Christmas colour of the time if it is active, else the rainbow colour
uint32_t tmrUnitColor(int unit) { return xmasTimeOn() ? xmasColorFor(unit) : tmrRbColor(unit); }

void tmrDrawNum(const char* s, int x, int yTop, uint32_t col) {
  for (; *s; s++, x += 4) {
    if (*s < '0' || *s > '9') continue;
    for (int r = 0; r < 5; r++)
      for (int c = 0; c < 3; c++)
        if (TXT_FONT3X5[*s - '0'][r] & (4 >> c)) {
          // [V31] 16 x 16: the two numbers (10 lines) end right above the word TIMER (from the word table), so TIMER can stay lit under them
          int led = plate16() ? ((x + c < txtCols()) ? p16(frW(W_TIMER).row - 10 + (9 - yTop) + r, x + c + PLATE16_X0) : -1) : ledXY(x + c, yTop - r);
          if (led >= 0) setPx(led, col);
        }
  }
}

// [V33] Colour of the flash at the end of a timer / pomodoro phase (Extras tab): 0 green, 1 red, 2 blue, 3 orange, 4 white, 5 purple,
// 6 = colour of the clock, 7 = random (a new colour for each of the 3 flashes)
uint32_t tmrFlashColor() {
  switch (xt.tmrFlash) {
    case 1: return pixels.Color(220, 0, 0);
    case 2: return pixels.Color(0, 80, 255);
    case 3: return pixels.Color(255, 90, 0);
    case 4: return pixels.Color(200, 200, 200);
    case 5: return pixels.Color(160, 0, 220);
    case 6: return pixels.Color(redVal, greenVal, blueVal);
    case 7: {
      static const uint8_t pal[7][3] = { { 0, 200, 0 }, { 220, 0, 0 }, { 0, 80, 255 }, { 255, 90, 0 }, { 200, 200, 0 }, { 160, 0, 220 }, { 0, 200, 200 } };
      int k = random(7);
      return pixels.Color(pal[k][0], pal[k][1], pal[k][2]);
    }
    default: return pixels.Color(0, 200, 0);
  }
}

void tmrFinished() {
  uint8_t pomo = tmrPomo;
  for (int i = 0; i < 3; i++) {  // flash
    uint32_t fc = tmrFlashColor();
    if (plate16()) {  // [V33] 16 x 16: only the inner 14 x 14 matrix + the 4 minute LEDs in the corners (not the outer edge)
      for (int r = 1; r <= 14; r++)
        for (int c = 1; c <= 14; c++) setPx(p16(r, c), fc);
      for (int k = 0; k < 4; k++) setPx(minLed(k), fc);
    } else {
      for (int p = 0; p < matrixEnd(); p++) setPx(p, fc);
    }
    showLimited();
    if (!fxWait(300)) return;
    dunkel();
    showLimited();
    if (!fxWait(250)) return;
  }
  if (pomo == 0) {
    tmrActive = false;
    scrMsgOne = true;  // [V38] rainbow "per word": one colour for the text
    scrollMsg(tdCfg.txt[0] ? tdCfg.txt : tmrWord(0), true, 0, 75);  // [V33] own text if set
    scrMsgOne = false;
    return;
  }
  if (pomo == 1) {  // work finished -> break (every 4th time a long one)
    tmrCycle++;
    scrollMsg(tmrWord(2), false, pixels.Color(0, 200, 0), 75);
    tmrStart((tmrCycle % 4 == 0) ? xt.pomoLng * 60UL : xt.pomoBrk * 60UL, 2);  // [V9] minutes from the Extras tab
  } else {
    scrollMsg(tmrWord(1), false, pixels.Color(255, 90, 0), 75);
    tmrStart(xt.pomoWork * 60UL, 1);
  }
}

// [V33] x of the two numbers: 16 x 16 right-aligned on the 14 inner columns, 11 x 11 centred
int tmrNumX() { return plate16() ? (txtCols() - 7) : (2 + (txtCols() - 11) / 2); }

// [V33] 16 x 16 only: progress bar on line L14 (the INFO MESSAGE line, row 13), the 14 inner LEDs. frac 0..1 = part of the bar that is lit from the left;
// the last LED is lit in proportion (brightness), so the bar moves smoothly.
void tmrBar(float frac, uint8_t r, uint8_t g, uint8_t b) {
  if (!plate16()) return;
  if (frac < 0) frac = 0;
  if (frac > 1) frac = 1;
  float v = frac * txtCols();
  for (int i = 0; i < txtCols(); i++) {
    float f = v - i;
    if (f <= 0) break;
    if (f > 1) f = 1;
    setPx(p16(13, i + PLATE16_X0), pixels.Color((uint8_t)(r * f), (uint8_t)(g * f), (uint8_t)(b * f)));
  }
}

// Shows the countdown instead of the time. true = the display was taken over.
bool tmrTick() {
  if (!tmrActive) return false;
  long rem = (long)(tmrEnd - millis());
  if (rem <= 0) {
    tmrFinished();
    return true;
  }
  int s = (rem + 999) / 1000;
  char mm[4], ss[4];
  snprintf(mm, sizeof(mm), "%02d", min(s / 60, 99));
  snprintf(ss, sizeof(ss), "%02d", s % 60);
  uint8_t cr = (tmrPomo == 1) ? 255 : (tmrPomo == 2) ? 0 : (uint8_t)redVal;
  uint8_t cg = (tmrPomo == 1) ? 90 : (tmrPomo == 2) ? 200 : (uint8_t)greenVal;
  uint8_t cb = (tmrPomo == 1) ? 0 : (tmrPomo == 2) ? 0 : (uint8_t)blueVal;
  uint32_t c1 = pixels.Color(cr, cg, cb);
  uint32_t c2 = pixels.Color(110, 110, 110);
  // [V38] plain timer in rainbow "per word": every digit its own colour; the word TIMER, the corner LEDs and the bar share one more colour.
  // (Pomodoro keeps orange = work / green = break.) [FORK] same in the Christmas colour of the time.
  const bool rbT = (tmrPomo == 0) && (switchRainBow == 1 || xmasTimeOn());
  if (rbT) {
    c1 = tmrUnitColor(20);
    cr = (uint8_t)((c1 >> 16) & 255);
    cg = (uint8_t)((c1 >> 8) & 255);
    cb = (uint8_t)(c1 & 255);
  }
  dunkel();
  // [V32] 16 x 16: the two numbers (3 + 1 + 3 = 7 columns wide) are right-aligned on the 14 inner columns; 11 x 11: centred as before
  int tx = tmrNumX();
  if (rbT) {
    char d[2] = { 0, 0 };
    const bool pl = colPerLetter();  // per word: minutes = one colour, seconds = another; per letter: the 4 digits
    d[0] = mm[0]; tmrDrawNum(d, tx, 9, tmrUnitColor(0));
    d[0] = mm[1]; tmrDrawNum(d, tx + 4, 9, tmrUnitColor(pl ? 1 : 0));
    d[0] = ss[0]; tmrDrawNum(d, tx, 4, tmrUnitColor(pl ? 2 : 1));
    d[0] = ss[1]; tmrDrawNum(d, tx + 4, 4, tmrUnitColor(pl ? 3 : 1));
  } else {
    tmrDrawNum(mm, tx, 9, c1);
    tmrDrawNum(ss, tx, 4, c2);
  }
  if (plate16()) {  // [V31] the word TIMER is lit while the timer runs (same colour as the minutes)
    const FrWord wt = frW(W_TIMER);
    for (int c = wt.c0; c <= wt.c1; c++) setPx(p16(wt.row, c), c1);
  }
  int done = (int)((tmrTotal - (unsigned long)rem) * 4UL / tmrTotal);  // corner LEDs = elapsed quarters
  for (int i = 0; i < 4; i++) setPx(minLed(i), (i <= done) ? c1 : 0);
  tmrBar((float)rem / (float)tmrTotal, cr, cg, cb);  // [V33] 16 x 16: bar on line L14, full at the start and emptying
  return true;
}

// [V33] Shows the stopwatch instead of the time. true = the display was taken over.
bool chrTick() {
  if (!chrOn) return false;
  if (chrRun) chrIdle0 = millis();  // counting = in use
  else if (millis() - chrIdle0 >= CHR_IDLE_MS) {  // [V33] paused / at 00:00 for 2 minutes: back to the time
    chrOn = false;
    return false;
  }
  unsigned long ms = chrElapsed();
  if (ms >= 5999000UL) {  // 99:59 = the end of the display: stop there
    ms = 5999000UL;
    chrAcc = ms;
    chrRun = false;
  }
  unsigned long s = ms / 1000UL;
  char mm[4], ss[4];
  snprintf(mm, sizeof(mm), "%02d", (int)(s / 60));
  snprintf(ss, sizeof(ss), "%02d", (int)(s % 60));
  // [V46] SAME colours as the (plain) timer, see tmrTick(): colour of the clock (also the random colour) with the minutes in it and the seconds grey; rainbow / Christmas colour of the time:
  // every digit its own colour (per word: minutes = one colour, seconds = another; per letter: the 4 digits), the word TIME, the corner LEDs and the bar share one more colour.
  // (was: blue while counting / orange while paused, which no longer shows the state: a PAUSED stopwatch now BLINKS its digits, see below)
  uint8_t cr = (uint8_t)redVal, cg = (uint8_t)greenVal, cb = (uint8_t)blueVal;
  uint32_t c1 = pixels.Color(cr, cg, cb);
  uint32_t c2 = pixels.Color(110, 110, 110);
  const bool rbT = (switchRainBow == 1 || xmasTimeOn());
  if (rbT) {
    c1 = tmrUnitColor(20);
    cr = (uint8_t)((c1 >> 16) & 255);
    cg = (uint8_t)((c1 >> 8) & 255);
    cb = (uint8_t)(c1 & 255);
  }
  // [V46] paused (stopped after having counted; at 00:00 before the start the display stays steady): the digits blink fast (CHR_BLINK_MS on / CHR_BLINK_MS off),
  // the word TIME, the 4 corner LEDs and the bar stay lit. loop() refreshes the picture as fast as while counting (see serviceDelay in loop()).
  const bool paused = !chrRun && chrAcc > 0;
  const bool digitsOn = !paused || ((millis() / CHR_BLINK_MS) % 2UL == 0);
  dunkel();
  int tx = tmrNumX();
  if (digitsOn) {
    if (rbT) {
      char d[2] = { 0, 0 };
      const bool pl = colPerLetter();
      d[0] = mm[0]; tmrDrawNum(d, tx, 9, tmrUnitColor(0));
      d[0] = mm[1]; tmrDrawNum(d, tx + 4, 9, tmrUnitColor(pl ? 1 : 0));
      d[0] = ss[0]; tmrDrawNum(d, tx, 4, tmrUnitColor(pl ? 2 : 1));
      d[0] = ss[1]; tmrDrawNum(d, tx + 4, 4, tmrUnitColor(pl ? 3 : 1));
    } else {
      tmrDrawNum(mm, tx, 9, c1);
      tmrDrawNum(ss, tx, 4, c2);
    }
  }
  if (plate16()) {  // [V33] only TIME (C02-C05, the first 4 letters of TIMER) is lit for the stopwatch; the timer lights the whole word TIMER
    const FrWord wt = frW(W_TIMER);
    for (int c = wt.c0; c < wt.c1; c++) setPx(p16(wt.row, c), c1);
  }
  // [V46] corner LEDs: 5 equal steps of 12 s within the minute: 0, 1, 2, 3, 4 LEDs (starts dark, all 4 lit for the last 12 s), then it starts again at 0
  const int lit = (int)((s % 60) / 12);
  for (int i = 0; i < 4; i++) setPx(minLed(i), (i < lit) ? c1 : 0);
  tmrBar((float)(ms % CHR_BAR_MS) / (float)CHR_BAR_MS, cr, cg, cb);  // 16 x 16: line L14 = milliseconds, 0..100 % in CHR_BAR_MS
  return true;
}

// ---- Birthdays / special dates ----
// [V58] text of a special date / countdown: SAME display as the date text (colour of the clock, rainbow, Christmas colour, ambient effect). Birthdays keep their own colours.
void bdayClockText(const char* s) {
  AmbTextScope ambScope;
  txtDecor = 1;  // 16 x 16: INFO stays lit (special dates / countdown only; birthdays have the cake emoji)
  showScrollTextSpeed(s, 75);
  txtDecor = 0;
}
void bdayShowTxt(int kind, const String& name) {  // [V58] shared by the saved entries and by the live test of the web page (nothing saved)
  String n = ntfClean(name, BDAY_NAME_MAX);
  if (kind == 0) {
    iconAnim(ICO_CAKE);
    static const char* const pre[4] = { "ALLES GUTE ", "HAPPY BIRTHDAY ", "FELIZ CUMPLE ", "JOYEUX ANNIV " };
    String s = String(pre[(switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0]) + n;
    scrollMsg(s.c_str(), true, 0, 75);
  } else {
    bdayClockText(n.c_str());  // [V58] colour of the clock
  }
}
void bdayShow(int i) {
  if (i < 0 || i >= 16 || !xt.bday[i].used) return;
  bdayShowTxt(xt.bday[i].kind, bdayGetName(i));
}

// [FIX] Countdown: days from today until the next occurrence of day d / month m (0 = today, -1 = none found). Leap day: waits for the next leap year.
static long cdDayNumber(int y, int m, int d) {  // days since 1970-01-01 (civil calendar)
  y -= (m <= 2);
  const long era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (unsigned)((153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1);
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097L + (long)doe - 719468L;
}
static bool cdValidDate(int y, int m, int d) {
  static const uint8_t dm[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  if (m < 1 || m > 12 || d < 1) return false;
  int mx = dm[m - 1];
  if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)) mx = 29;
  return d <= mx;
}
int cdDaysUntil(int d, int m) {
  const long today = cdDayNumber(iYear, iMonth, iDay);
  for (int y = iYear; y <= iYear + 8; y++) {
    if (!cdValidDate(y, m, d)) continue;
    const long diff = cdDayNumber(y, m, d) - today;
    if (diff >= 0) return (int)diff;
  }
  return -1;
}

void cdShowTxt(const String& name, int days) {  // "<name> in 12 days" / "<name> tomorrow"
  if (days < 1) return;
  String s = ntfClean(name, BDAY_NAME_MAX) + " ";
  const int L = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  if (days == 1) {
    static const char* const tom[4] = { "morgen", "tomorrow", "manana", "demain" };  // [V58] lower case
    s += tom[L];
  } else {
    static const char* const inn[4] = { "in ", "in ", "en ", "dans " };
    static const char* const dys[4] = { " tagen", " days", " dias", " jours" };
    s += String(inn[L]) + String(days) + String(dys[L]);
  }
  bdayClockText(s.c_str());  // [V58] colour of the clock
}
void cdShow(int i, int days) {
  if (i < 0 || i >= 16 || !xt.bday[i].used || xt.bday[i].kind != 1) return;  // [V58] special dates only
  cdShowTxt(bdayGetName(i), days);
}

// [V58] Number of the repeat interval we are in, counted from the START HOUR of the time window (0 .. 23, 0 = midnight); the day of a window starts at that hour.
static long winSlot(int fromHour, int everyMin) {
  long dn = cdDayNumber(iYear, iMonth, iDay);
  int tm = iHour * 60 + iMinute - fromHour * 60;
  if (tm < 0) { tm += 1440; dn -= 1; }
  return dn * 2000L + tm / max(everyMin, 1);
}

void cdTick() {  // every cdCfg.every minutes: the entries with a countdown that are 1 .. within days away
  static long lastSlot = -1;
  if (!cdCfg.on || !timeValid) return;
  const long slot = winSlot(cdCfg.cFrom, cdCfg.every);  // [V58] intervals counted from the start of the time window
  if (slot == lastSlot) return;
  lastSlot = slot;
  for (int i = 0; i < 16; i++) {
    if (!xt.bday[i].used || xt.bday[i].kind != 1 || !(cdCfg.mask & (1U << i))) continue;  // [V58] special dates only
    const int dd = cdDaysUntil(xt.bday[i].d, xt.bday[i].m);
    if (dd >= 1 && dd <= (int)cdCfg.within) cdShow(i, dd);
  }
}

int bdayTriggerNow = -1;
// [V58] LIVE TEST of an entry from the web page: the values on screen are sent with the test command, NOTHING is saved.
bool bdayLiveReq = false;
uint8_t bdayLiveD = 1, bdayLiveM = 1, bdayLiveK = 0, bdayLiveC = 0;
String bdayLiveName;

// [V58] true when the clock time is inside the window from hour f to hour t (f == t or 0 .. 24: all day; f > t: over midnight, e.g. 22 .. 6)
static bool hourInWin(int f, int t) {
  const int m = iHour * 60 + iMinute;
  if (f == t) return true;
  if (f < t) return m >= f * 60 && m < t * 60;
  return m >= f * 60 || m < t * 60;
}

void bdayTick() {
  static long lastSlot = -1;
  if (bdayLiveReq) {  // [V58] live test (values of the web page, not saved)
    bdayLiveReq = false;
    if (bdayLiveK == 1 && bdayLiveC) {
      const int dd = cdDaysUntil(bdayLiveD, bdayLiveM);
      if (dd >= 1) cdShowTxt(bdayLiveName, dd); else bdayShowTxt(1, bdayLiveName);
    } else bdayShowTxt(bdayLiveK, bdayLiveName);
  }
  if (bdayTriggerNow >= 0) {
    int i = bdayTriggerNow;
    bdayTriggerNow = -1;
    // [V58] test: a special date with a countdown shows ONLY the countdown text (if the date is today: the message of the day); everything else shows the message of the day
    if (i >= 0 && i < 16 && xt.bday[i].used && xt.bday[i].kind == 1 && (cdCfg.mask & (1U << i))) {
      const int dd = cdDaysUntil(xt.bday[i].d, xt.bday[i].m);
      if (dd >= 1) cdShow(i, dd); else bdayShow(i);
    } else bdayShow(i);
  }
  if (blinkTime && iMinute == 0 && iSecond < 10) return;  // [V58] the hourly blink (first 10 s of the hour) is never hidden by a text: the due texts start right after it
  if (hourInWin(cdCfg.cFrom, cdCfg.cTo)) cdTick();  // [FIX] countdown, independent of the switch of the message on the day. [V58] only inside its time window (a due text waits for the window)
  if (!xt.bdayOn) return;
  if (!hourInWin(cdCfg.dFrom, cdCfg.dTo)) return;  // [V58] message of the day: time window
  int every = max((int)xt.bdayEvery, 1) * 15;
  long slot = winSlot(cdCfg.dFrom, every);  // [V58] counted from the start of the time window
  if (slot == lastSlot) return;
  lastSlot = slot;
  for (int i = 0; i < 16; i++)
    if (xt.bday[i].used && xt.bday[i].d == iDay && xt.bday[i].m == iMonth) bdayShow(i);
}

// ---- Ambient modes ----
// [V9] Position for the "sun" mode: taken from the time zone set on the TIME tab (no latitude / longitude input any more).
// Known presets of the web page use a city of that zone, any other POSIX time zone string is estimated from its UTC offset
// (15 degrees of longitude per hour) and from the DST rule (months of the switch -> northern or southern hemisphere).
struct TzPlace { const char* tz; float lat, lon; };
static const TzPlace TZ_PLACES[] = {
  { "CET-1CEST,M3.5.0/02,M10.5.0/03", 50.1f, 9.0f },    // Central Europe (Germany)
  { "CET-1CEST,M3.5.0,M10.5.0/3", 40.4f, -3.7f },       // Spain (Madrid)
  { "GMT0BST,M3.5.0/1,M10.5.0", 51.5f, -0.1f },         // London
  { "WET0WEST,M3.5.0/1,M10.5.0", 38.7f, -9.1f },        // Lisbon
  { "EET-2EEST,M3.5.0/3,M10.5.0/4", 50.0f, 25.0f },     // Eastern Europe
  { "EST5EDT,M3.2.0,M11.1.0", 40.7f, -74.0f },          // New York
  { "CST6CDT,M3.2.0,M11.1.0", 41.9f, -87.6f },          // Chicago
  { "PST8PDT,M3.2.0,M11.1.0", 34.1f, -118.2f },         // Los Angeles
};

void tzPlace(float& lat, float& lon) {
  static String cachedTz = "\x01";
  static float la = 45.0f, lo = 0.0f;
  if (cachedTz != timeZone) {
    cachedTz = timeZone;
    la = 45.0f;
    lo = 0.0f;
    bool found = false;
    for (unsigned i = 0; i < sizeof(TZ_PLACES) / sizeof(TZ_PLACES[0]); i++)
      if (timeZone == TZ_PLACES[i].tz) { la = TZ_PLACES[i].lat; lo = TZ_PLACES[i].lon; found = true; break; }
    if (!found && timeZone.length()) {
      const char* p = timeZone.c_str();
      if (*p == '<') { while (*p && *p != '>') p++; if (*p) p++; }
      else while (isalpha((unsigned char)*p)) p++;
      int sign = 1;
      if (*p == '-') { sign = -1; p++; } else if (*p == '+') p++;
      float h = (float)atoi(p);
      const char* c = p;
      while (isdigit((unsigned char)*c)) c++;
      if (*c == ':') h += atoi(c + 1) / 60.0f;
      float utcOff = -sign * h;  // POSIX: "CET-1" = UTC+1
      lo = constrain(utcOff * 15.0f, -180.0f, 180.0f);
      la = 40.0f;
      const char* m1 = strstr(timeZone.c_str(), ",M");
      if (m1) {
        const char* m2 = strstr(m1 + 2, ",M");
        if (m2 && atoi(m1 + 2) > atoi(m2 + 2)) la = -34.0f;  // DST starts in autumn of the north = southern hemisphere
        else la = 45.0f;
      }
    }
  }
  lat = la;
  lon = lo;
}

// Sunrise / sunset in local minutes (NOAA approximation). return: 0 = normal, 1 = polar day, -1 = polar night.
int sunTimes(float lat, float lon, int doy, int tzMin, float& rise, float& set) {
  float g = 2.0f * PI / 365.0f * doy;
  float eq = 229.18f * (0.000075f + 0.001868f * cosf(g) - 0.032077f * sinf(g) - 0.014615f * cosf(2 * g) - 0.040849f * sinf(2 * g));
  float dec = 0.006918f - 0.399912f * cosf(g) + 0.070257f * sinf(g) - 0.006758f * cosf(2 * g) + 0.000907f * sinf(2 * g) - 0.002697f * cosf(3 * g) + 0.00148f * sinf(3 * g);
  float la = lat * PI / 180.0f;
  float x = cosf(90.833f * PI / 180.0f) / (cosf(la) * cosf(dec)) - tanf(la) * tanf(dec);
  if (x >= 1.0f) return -1;
  if (x <= -1.0f) return 1;
  float ha = acosf(x) * 180.0f / PI;
  rise = 720.0f - 4.0f * (lon + ha) - eq + tzMin;
  set = 720.0f - 4.0f * (lon - ha) - eq + tzMin;
  return 0;
}

float smoothStep(float a, float b, float v) {
  float t = (v - a) / (b - a);
  t = t < 0 ? 0 : (t > 1 ? 1 : t);
  return t * t * (3 - 2 * t);
}

float sunDayness() {  // 0 = night, 1 = day, smooth around sunrise / sunset
  time_t n = time(nullptr);
  struct tm lt, gt;
  localtime_r(&n, &lt);
  gmtime_r(&n, &gt);
  gt.tm_isdst = -1;
  int tz = (int)((long)n - (long)mktime(&gt)) / 60;
  float lat, lon, rise = 0, set = 0;
  tzPlace(lat, lon);
  int pol = sunTimes(lat, lon, lt.tm_yday, tz, rise, set);
  if (pol) return pol > 0 ? 1.0f : 0.0f;
  float now = lt.tm_hour * 60.0f + lt.tm_min + lt.tm_sec / 60.0f;
  return smoothStep(rise - 30, rise + 30, now) * (1.0f - smoothStep(set - 30, set + 30, now));
}

void ambSnapshot() {
  memcpy(ambBase, pixels.getPixels(), pixels.numPixels() * 3);
  ambReady = true;
}

// colour of a hue with the brightness l (0..255) -> r, g, b as float
static void ambHsv(uint16_t hue, float l, float& r, float& g, float& bl) {
  uint32_t c = pixels.ColorHSV(hue, 255, 255);
  r = ((c >> 16) & 255) * l / 255.0f;
  g = ((c >> 8) & 255) * l / 255.0f;
  bl = (c & 255) * l / 255.0f;
}

// Called every ~5 ms from serviceDelay(): re-colours the lit LEDs of the last picture (buffer order of NEO_GRB: byte 0 = G, 1 = R, 2 = B).
// All effects are calculated from millis(), so they run smoothly although the clock picture is rebuilt about every 2 seconds.
// [V15 CHANGE 1] The effect itself (formerly the body of ambientTick()): re-colours the lit LEDs of ambBase into the pixel buffer, WITHOUT sending it.
static void ambRender() {
  unsigned long now = millis();
  uint8_t* b = pixels.getPixels();
  float t = now / 1000.0f;
  float day = (xt.ambMode == 4) ? sunDayness() : 1.0f;
  float k3 = 0.5f - 0.5f * cosf(t * 2.0f * PI / 7.0f);  // breathing: 7 s, deep (3 % .. 100 %) and with a gamma curve so the eye sees it
  k3 = 0.03f + 0.97f * k3 * k3;
  for (int i = 0; i < pixels.numPixels(); i++) {
    uint8_t g0 = ambBase[i * 3], r0 = ambBase[i * 3 + 1], b0 = ambBase[i * 3 + 2];
    uint8_t l = max(max(g0, r0), b0);
    if (!l) continue;
    if (ambKeep[i]) continue;  // [V38] temperature / humidity gauge: keeps its own colours
    float r = r0, g = g0, bl = b0;
    const int pw = plateCols();
    int row = i / pw;  // matrix: serpentine from the top left; the 4 minute LEDs of the 11 x 11 plate get fixed places
    bool inMx = i < matrixEnd();
    float y = inMx ? (float)(pw - 1 - row) : 0.0f;  // y = 0 at the bottom
    float x = inMx ? (float)((row % 2) ? pw - 1 - (i % pw) : (i % pw)) : (float)((i - MINUTE_LED_BASE) * 3);
    switch (xt.ambMode) {
      case 1:  // fire
        ambNoise[i] += ((int)random(90, 256) - (int)ambNoise[i]) / 3;
        {
          float f = ambNoise[i] / 255.0f;
          r = l * f; g = l * f * f * 0.45f; bl = 0;
        }
        break;
      case 2:  // aurora: green -> turquoise -> violet waves
        ambHsv((uint16_t)(36000.0f + 14000.0f * sinf(t / 4.0f + x * 0.45f + y * 0.3f)), l, r, g, bl);
        break;
      case 3:  // breathing: the chosen colour fades in and out
        r *= k3; g *= k3; bl *= k3;
        break;
      case 4: {  // sun: warm and dim at night, the chosen colour by day
        float k = 0.35f + 0.65f * day;
        r *= k; g *= k * (0.45f + 0.55f * day); bl *= k * (0.15f + 0.85f * day);
        break;
      }
      case 5: {  // ocean: blue / turquoise waves with moving brightness
        ambHsv((uint16_t)(36000.0f + 8500.0f * sinf(t / 3.0f + x * 0.5f + y * 0.35f)), l * (0.55f + 0.45f * sinf(t * 1.1f + x * 0.6f - y * 0.5f)), r, g, bl);
        break;
      }
      case 6: {  // candle: soft warm flicker
        ambNoise[i] += ((int)random(150, 256) - (int)ambNoise[i]) / 5;
        float f = ambNoise[i] / 255.0f;
        r = l * f; g = l * f * 0.62f; bl = l * f * 0.10f;
        break;
      }
      case 7:  // rainbow wave flowing over the clock
        ambHsv((uint16_t)((long)(t * 4500.0f + x * 3600.0f + y * 1700.0f) & 0xFFFF), l, r, g, bl);
        break;
      case 8: {  // sparkle: the chosen colour with random white twinkles
        if (random(1000) < 12) ambNoise[i] = 255;
        else ambNoise[i] = (uint8_t)(ambNoise[i] * 0.88f);
        float s = ambNoise[i] / 255.0f;
        r += (l - r) * s; g += (l - g) * s; bl += (l - bl) * s;
        break;
      }
      case 9: {  // sunset: orange at the bottom -> pink -> violet at the top, drifting slowly
        float pp = y / 9.0f + 0.12f * sinf(t / 6.0f + x * 0.1f);
        ambHsv((uint16_t)((long)(3000.0f - pp * 18500.0f) & 0xFFFF), l, r, g, bl);
        break;
      }
    }
    b[i * 3] = (uint8_t)min(max(g, 0.0f), 255.0f);
    b[i * 3 + 1] = (uint8_t)min(max(r, 0.0f), 255.0f);
    b[i * 3 + 2] = (uint8_t)min(max(bl, 0.0f), 255.0f);
  }
}

void ambientTick() {
  if (!xt.ambMode || !ambReady || playActive || !LEDsON || !RESTmanLEDsON) return;
  unsigned long now = millis();
  unsigned long gap = (xt.ambMode == 4) ? 500UL : (xt.ambMode == 3) ? 30UL : (xt.ambMode == 1 || xt.ambMode == 6) ? 70UL : 45UL;
  if (now - ambLastMs < gap) return;
  ambLastMs = now;
  ambRender();
  showLimited();
}

// [V15 CHANGE 1] Called at the start of showLimited(): while a scrolling text is drawn, the frame is taken as the base picture (like ambSnapshot(), but
// WITHOUT setting ambReady, so the clock picture logic is not touched) and the ambient effect is applied to it before it is sent.
void ambTextHook() {
  if (!ambText || !xt.ambMode || playActive || !LEDsON || !RESTmanLEDsON) return;
  if (!ambHold) memcpy(ambBase, pixels.getPixels(), pixels.numPixels() * 3);
  ambRender();
}

// [V38] Called from textDelay(): while a text picture stays on (temperature / humidity / date holding time, slow scroll) the ambient effect keeps moving
// instead of freezing on the last frame. Same rhythm as ambientTick().
void ambTextTick() {
  if (!ambText || !xt.ambMode || playActive || !LEDsON || !RESTmanLEDsON) return;
  unsigned long now = millis();
  unsigned long gap = (xt.ambMode == 4) ? 500UL : (xt.ambMode == 3) ? 30UL : (xt.ambMode == 1 || xt.ambMode == 6) ? 70UL : 45UL;
  if (now - ambLastMs < gap) return;
  ambLastMs = now;
  ambHold = true;
  showLimited();  // -> ambTextHook(): re-renders the effect from ambBase and sends it
  ambHold = false;
}

// [V21/V22] Auto brightness in real time. Called every ~5 ms from serviceDelay(), works every 40 ms and only while loop() waits (lumLive).
// The buffer holds the full colours (see WCPixels), so a new brightness only needs show(): lossless, the colours never change.
void lumTick() {
  if (!lumLive || !lum.on || autoBri <= 0) return;
  unsigned long now = millis();
  if (now - lumTickMs < 40UL) return;
  lumTickMs = now;
  const int before = autoBri;
  const float beforeF = autoBriF;
  lumCore(4, 0.2f, 0.15f);  // 4 readings (1.2 ms), sensor smoothing ~0.2 s, brightness follows with ~0.3 s
  if (fabsf(autoBriF - beforeF) < 0.02f) return;
  if (!LEDsON || !RESTmanLEDsON || playActive) return;
  if (pixels.getBrightness() != before) return;  // not driven by the auto brightness right now (display off at night, ping off, animation): leave it
  if (NightModeActive) return;  // [V62] night mode "dimmed": fixed at the MIN value of the sensor (curIntensityNight()), the live sensor does not move it
  pixels.setBrightness(autoBri);
  showLimited();
}

// Called at the start of ShowTheTime(): pending notification, running timer. true = the timer shows its countdown, skip the clock.
bool xtFrontTick() {
  if (ntfPending) {
    ntfPending = false;
    if (millis() - ntfStamp < 60000UL) showNotify(ntfType, ntfText);
  }
  return tmrTick() || chrTick();  // [V33] stopwatch
}

// ###########################################################################################################################################
// # [V7 CHANGE 1] SECURITY: password (user "admin") for the web page, the API and the update page, host / origin check, API key.
// ###########################################################################################################################################
bool xtHostAllowed() {  // against DNS rebinding: only an IP address, "<name>.local" or the own host name
  String h = server.hostHeader();
  if (!h.length()) return true;
  int c = h.indexOf(':');
  if (c >= 0) h = h.substring(0, c);
  h.toLowerCase();
  if (h.endsWith(".local") || h == "localhost") return true;
  bool ip = h.length() > 0;
  for (unsigned i = 0; i < h.length(); i++)
    if (!isdigit(h[i]) && h[i] != '.') ip = false;
  if (ip) return true;
  String my = String(wchostname + wchostnamenum);
  my.toLowerCase();
  return h == my;
}

bool xtOriginOk() {  // POST from another web page: the Origin header does not match the host
  if (server.method() == HTTP_GET) return true;
  String o = server.header("Origin");
  if (!o.length()) return true;
  o.toLowerCase();
  int p = o.indexOf("://");
  String oh = (p >= 0) ? o.substring(p + 3) : o;
  String hh = server.hostHeader();
  hh.toLowerCase();
  return oh == hh;
}

bool guardOk() {
  if (!xtHostAllowed() || !xtOriginOk()) {
    server.send(403, "text/plain", "Forbidden");
    return false;
  }
  if (xt.pass[0] && !server.authenticate("admin", xt.pass)) {
    server.requestAuthentication();
    return false;
  }
  return true;
}

bool tokenOk() {  // API key from the URL (?key=...), compared in constant time
  String k = server.arg("key");
  size_t n = strlen(xt.token);
  if (n == 0 || k.length() != n) return false;
  uint8_t d = 0;
  for (size_t i = 0; i < n; i++) d |= (uint8_t)(k[i] ^ xt.token[i]);
  return d == 0;
}

bool authOrToken() {
  return tokenOk() || guardOk();
}

bool restOk() {  // REST server on port 55555: only protected once a password is set; the API key (?key=...) works as well
  if (!xt.pass[0]) return true;
  String k = server1->arg("key");
  if (k.length() && k == xt.token) return true;
  if (server1->authenticate("admin", xt.pass)) return true;
  server1->requestAuthentication();
  return false;
}

// ###########################################################################################################################################
// # [V7 CHANGE 3] API of the "Extras" tab and for MacroDroid:
// #   GET/POST /api/extras                      settings of the new functions (password, birthdays, ambient mode, API key)
// #   GET/POST /api/notify?key=KEY&type=whatsapp|call|sms|mail|telegram|bell&text=NAME   shows an icon (+ text); type=clear ends a call
// #   GET/POST /api/timer?key=KEY&min=10 | sec=90 | pomo=1 | cmd=stop
// ###########################################################################################################################################
void bdayToJson(JsonArray a) {
  for (int i = 0; i < 16; i++) {
    if (!xt.bday[i].used) continue;
    JsonObject o = a.add<JsonObject>();
    o["d"] = xt.bday[i].d;
    o["m"] = xt.bday[i].m;
    o["k"] = xt.bday[i].kind;
    o["c"] = (xt.bday[i].kind == 1 && (cdCfg.mask & (1U << i))) ? 1 : 0;  // [FIX] countdown of this entry ([V58] special dates only)
    o["n"] = bdayGetName(i);
  }
}

extern int alBzPin;

void handleApiExtrasGet() {
  JsonDocument d;
  d["ok"] = true;
  d["hasPass"] = xt.pass[0] != 0;
  d["hasApPass"] = xt.apPass[0] != 0;
  d["token"] = (const char*)xt.token;
  d["amb"] = xt.ambMode;
  d["bdayOn"] = xt.bdayOn;
  d["bdayEvery"] = xt.bdayEvery * 15;
  d["bdayFrom"] = cdCfg.dFrom;  // [V58] time window of the message of the day
  d["bdayTo"] = cdCfg.dTo;
  d["bdayCd"]["on"] = cdCfg.on;  // [FIX] countdown
  d["bdayCd"]["within"] = cdCfg.within;
  d["bdayCd"]["every"] = cdCfg.every;
  d["bdayCd"]["from"] = cdCfg.cFrom;  // [V58] time window of the countdown
  d["bdayCd"]["to"] = cdCfg.cTo;
  d["ntfOff"] = (uint32_t)xt.ntfOff32;  // [V13 CHANGE 1] was xt.ntfOff (6 bits)
  d["tmr"] = tmrActive ? (int)max(0L, (long)(tmrEnd - millis()) / 1000L) : 0;
  d["pomo"]["work"] = xt.pomoWork;
  d["pomo"]["brk"] = xt.pomoBrk;
  d["pomo"]["lng"] = xt.pomoLng;
  d["tflash"] = xt.tmrFlash;  // [V33]
  d["ttxt"] = (const char*)tdCfg.txt;  // [V33]
  bdayToJson(d["bday"].to<JsonArray>());
  JsonObject al = d["alarm"].to<JsonObject>();  // [V34]
  al["snooze"] = alCfg.snooze;
  al["ring"] = alCfg.ring;
  al["ringing"] = alRing >= 0;
  al["snoozing"] = alSnoozeIdx >= 0;
  JsonObject bz = al["buz"].to<JsonObject>();  // buzzer (the pin is set in System > Hardware: cfg pins.buz)
  bz["on"] = al2.bzOn;
  bz["type"] = al2.bzType;
  bz["mel"] = al2.bzMel;
  bz["pin"] = al2.bzPin;
  bz["ok"] = alBzPin >= 0;  // the pin is usable and prepared
  bz["vol"] = vbCfg.bzVol;  // [V56] volume of a passive buzzer, percent
  JsonObject vb = al["vib"].to<JsonObject>();  // [V55] vibrator, independent of the buzzer (the pin is set in System > Hardware: cfg pins.vib)
  vb["on"] = vbCfg.on;
  vb["pat"] = vbCfg.pat;
  vb["pow"] = vbCfg.pow;  // [V56] strength, percent
  vb["pin"] = vbCfg.pin;
  vb["ok"] = vbPin >= 0;  // the pin is usable and prepared
  JsonObject ia = al["a"].to<JsonObject>();  // the A of the 16 x 16 plate
  ia["mode"] = al2.aMode;
  ia["min"] = al2.aMin;
  ia["max"] = al2.aMax;
  ia["use"] = al2.aUse;
  ia["off"] = al2.indOff;  // [FORK] 1 = the A / R that show an armed alarm / reminder are hidden
  char acol[8];
  snprintf(acol, sizeof(acol), "#%02x%02x%02x", al2.aR, al2.aG, al2.aB);
  ia["col"] = acol;
  JsonObject tcj = al["tc"].to<JsonObject>();  // [V35] colour of the time / of the text
  tcj["mode"] = al2.tMode;
  char tccol[8];
  snprintf(tccol, sizeof(tccol), "#%02x%02x%02x", al2.tR, al2.tG, al2.tB);
  tcj["col"] = tccol;
  JsonObject mcj = al["mc"].to<JsonObject>();  // [V36] colour of the minutes (tc = hours)
  mcj["mode"] = al2.mMode;
  char mccol[8];
  snprintf(mccol, sizeof(mccol), "#%02x%02x%02x", al2.mR, al2.mG, al2.mB);
  mcj["col"] = mccol;
  JsonObject xcj = al["xc"].to<JsonObject>();
  xcj["mode"] = al2.xMode;
  char xccol[8];
  snprintf(xccol, sizeof(xccol), "#%02x%02x%02x", al2.xR, al2.xG, al2.xB);
  xcj["col"] = xccol;
  JsonArray la = al["list"].to<JsonArray>();
  for (int i = 0; i < alCfg.n; i++) {
    JsonObject o = la.add<JsonObject>();
    o["on"] = alCfg.e[i].on;
    o["h"] = alCfg.e[i].h;
    o["m"] = alCfg.e[i].m;
    o["d"] = alCfg.e[i].days;
    o["k"] = alCfg.e[i].kind;
    o["t"] = (const char*)alCfg.e[i].txt;
    o["mel"] = al2.mel[i];  // [V35] ringing sound of the entry (4 = silent)
    o["vib"] = vbCfg.ep[i];  // [V57] vibration of the entry (VB_NPAT = none)
  }
  sendJson(200, d);
}

void handleApiExtrasPost() {
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) return sendError(400, "invalid JSON");
  bool restart = false;
  int bdayCount = -1;
  if (!d["pass"].isNull()) {
    String p = d["pass"] | "";
    if (p.length() > 32) return sendError(400, "pass");
    if (strcmp(p.c_str(), xt.pass) != 0) {
      strncpy(xt.pass, p.c_str(), sizeof(xt.pass) - 1);
      xt.pass[sizeof(xt.pass) - 1] = 0;
      restart = true;
    }
  }
  if (!d["apPass"].isNull()) {
    String p = d["apPass"] | "";
    if (p.length() > 32 || (p.length() > 0 && p.length() < 8)) return sendError(400, "apPass");
    if (strcmp(p.c_str(), xt.apPass) != 0) {
      strncpy(xt.apPass, p.c_str(), sizeof(xt.apPass) - 1);
      xt.apPass[sizeof(xt.apPass) - 1] = 0;
      restart = true;
    }
  }
  if (d["newToken"] | false) xtNewToken();
  if (!d["ntfOff"].isNull()) {  // [V8]; [V13 CHANGE 1] 23 bits (one per app); ntfOff keeps the first 6 for compatibility
    xt.ntfOff32 = (uint32_t)((long)(d["ntfOff"] | 0) & 0x7FFFFF);
    xt.ntfOff = (uint8_t)(xt.ntfOff32 & 63);
    xt.ntfOk = NTF_OK;
  }
  if (!d["amb"].isNull()) {
    int m = d["amb"] | 0;
    if (m < 0 || m > 9) return sendError(400, "amb");
    xt.ambMode = m;  // [V9] the sun mode takes its position from the time zone, no coordinates any more
    ambReady = false;
  }
  if (!d["pomo"].isNull()) {  // [V9] pomodoro minutes
    JsonObject po = d["pomo"];
    xt.pomoWork = (uint8_t)constrain((int)(po["work"] | 25), 1, 99);
    xt.pomoBrk = (uint8_t)constrain((int)(po["brk"] | 5), 1, 99);
    xt.pomoLng = (uint8_t)constrain((int)(po["lng"] | 15), 1, 99);
  }
  if (!d["ttxt"].isNull()) {  // [V33] own end-of-timer text, empty = standard word
    String tx = ntfClean(String(d["ttxt"] | ""), sizeof(tdCfg.txt) - 1);
    memset(tdCfg.txt, 0, sizeof(tdCfg.txt));
    strlcpy(tdCfg.txt, tx.c_str(), sizeof(tdCfg.txt));
    tdWrite();
  }
  if (!d["tflash"].isNull()) xt.tmrFlash = (uint8_t)constrain((int)(d["tflash"] | 0), 0, 7);  // [V33]
  if (!d["alarm"].isNull()) {  // [V34] alarms / reminders: snooze, ringing time and the list (up to AL_MAX)
    JsonObject al = d["alarm"];
    if (!al["snooze"].isNull()) alCfg.snooze = (uint8_t)constrain((int)(al["snooze"] | 9), 1, 60);
    if (!al["ring"].isNull()) alCfg.ring = (uint8_t)constrain((int)(al["ring"] | 60), 10, 240);
    if (!al["list"].isNull()) {
      JsonArray a = al["list"];
      alEntry snz = {};  // [V36] the entry that waits for the end of its snooze (kept while it is unchanged)
      const bool hadSnz = (alSnoozeIdx >= 0 && alSnoozeIdx < alCfg.n);
      if (hadSnz) snz = alCfg.e[alSnoozeIdx];
      memset(alCfg.e, 0, sizeof(alCfg.e));
      memset(al2.mel, 0, sizeof(al2.mel));
      int n = 0;
      for (JsonObject o : a) {
        if (n >= AL_MAX) break;
        int h = o["h"] | -1, m = o["m"] | -1;
        if (h < 0 || h > 23 || m < 0 || m > 59) continue;
        alEntry& e = alCfg.e[n++];
        e.on = (o["on"] | 0) ? 1 : 0;
        e.h = (uint8_t)h;
        e.m = (uint8_t)m;
        e.days = (uint8_t)((int)(o["d"] | 0) & 0x7F);
        e.kind = (o["k"] | 0) ? 1 : 0;
        al2.mel[n - 1] = (uint8_t)constrain((int)(o["mel"] | 0), 0, AL_SND_MAX);  // [V35] ringing sound of the entry
        vbCfg.ep[n - 1] = (uint8_t)constrain((int)(o["vib"] | (int)vbCfg.pat), 0, VB_NPAT);  // [V57] vibration of the entry
        String tx = ntfClean(String((const char*)(o["t"] | "")), sizeof(e.txt) - 1);
        strlcpy(e.txt, tx.c_str(), sizeof(e.txt));
      }
      alCfg.n = (uint8_t)n;
      // [V36] Saving ANY setting sends the whole list: the waiting snooze is only cancelled if its entry has been changed / switched off / deleted
      // (before, every save cancelled it and the blinking A / R stopped). The entry may have moved in the list: it is searched again.
      // [V46] A once-only entry (days == 0) switches ITSELF off when it fires (alFire), so it is "off" while it is snoozed: it must still be recognised, otherwise every save
      // (f.e. a change of the A / R display settings) cancelled the snooze and the blinking stopped.
      const bool snzOnce = (snz.days == 0);
      int keep = -1;
      if (hadSnz && (snz.on || snzOnce))
        for (int i = 0; i < n; i++)
          if ((alCfg.e[i].on || snzOnce) && alCfg.e[i].h == snz.h && alCfg.e[i].m == snz.m && alCfg.e[i].days == snz.days && alCfg.e[i].kind == snz.kind) { keep = i; break; }
      alSnoozeIdx = keep;
    }
    alWrite();
    vbWrite();  // [V57] vibration of each entry
    JsonObject bzIn = al["buz"];  // buzzer: on / off, type, melody (the pin comes with the configuration: pins.buz)
    if (!bzIn.isNull()) {
      if (!bzIn["on"].isNull()) al2.bzOn = (bzIn["on"] | 0) ? 1 : 0;
      if (!bzIn["type"].isNull()) al2.bzType = (uint8_t)constrain((int)(bzIn["type"] | 0), 0, 1);
      if (!bzIn["mel"].isNull()) { int m = bzIn["mel"] | 0; if (alSndOk(m)) al2.bzMel = (uint8_t)m; }  // [V56] 0..3 or 5..12
      if (!bzIn["vol"].isNull()) { vbCfg.bzVol = (uint8_t)constrain((int)(bzIn["vol"] | 100), 5, 100); vbWrite(); }  // [V56]
    }
    JsonObject vbIn = al["vib"];  // [V55] vibrator: on / off, pattern (the pin comes with the configuration: pins.vib)
    if (!vbIn.isNull()) {
      if (!vbIn["on"].isNull()) vbCfg.on = (vbIn["on"] | 0) ? 1 : 0;
      if (!vbIn["pat"].isNull()) vbCfg.pat = (uint8_t)constrain((int)(vbIn["pat"] | 0), 0, VB_NPAT - 1);
      if (!vbIn["pow"].isNull()) vbCfg.pow = (uint8_t)constrain((int)(vbIn["pow"] | 100), 10, 100);  // [V56]
      vbWrite();
    }
    JsonObject aIn = al["a"];  // the A of the 16 x 16 plate: steady / fade, min / max intensity, colour
    if (!aIn.isNull()) {
      if (!aIn["mode"].isNull()) al2.aMode = (aIn["mode"] | 0) ? 1 : 0;
      if (!aIn["max"].isNull()) al2.aMax = (uint8_t)constrain((int)(aIn["max"] | 100), 1, 100);
      if (!aIn["min"].isNull()) al2.aMin = (uint8_t)constrain((int)(aIn["min"] | 15), 1, 100);
      if (al2.aMin > al2.aMax) al2.aMin = al2.aMax;
      if (!aIn["use"].isNull()) al2.aUse = (aIn["use"] | 0) ? 1 : 0;
      if (!aIn["off"].isNull()) al2.indOff = (aIn["off"] | 0) ? 1 : 0;  // [FORK] hide the A / R of armed alarms / reminders
      alHexColor(aIn["col"] | "", al2.aR, al2.aG, al2.aB);
    }
    JsonObject tIn = al["tc"];  // [V35] colour of the time
    if (!tIn.isNull()) {
      if (!tIn["mode"].isNull()) al2.tMode = (uint8_t)constrain((int)(tIn["mode"] | 0), 0, 7);
      alHexColor(tIn["col"] | "", al2.tR, al2.tG, al2.tB);
    }
    JsonObject mIn = al["mc"];  // [V36] colour of the minutes
    if (!mIn.isNull()) {
      if (!mIn["mode"].isNull()) al2.mMode = (uint8_t)constrain((int)(mIn["mode"] | 0), 0, 7);
      alHexColor(mIn["col"] | "", al2.mR, al2.mG, al2.mB);
    }
    JsonObject xIn = al["xc"];  // [V35] colour of the text
    if (!xIn.isNull()) {
      if (!xIn["mode"].isNull()) al2.xMode = (uint8_t)constrain((int)(xIn["mode"] | 0), 0, 7);
      alHexColor(xIn["col"] | "", al2.xR, al2.xG, al2.xB);
    }
    al2Write();
    alBzInit();  // on / off, type or pin changed
    vbInit();    // [V55] vibrator on / off changed
  }
  if (!d["bday"].isNull()) {
    JsonObject b = d["bday"];
    xt.bdayOn = (b["on"] | 0) ? 1 : 0;
    int ev = b["every"] | 30;
    xt.bdayEvery = constrain(ev / 15, 1, 24);  // [V58] up to 6 h (was 4 h)
    JsonArray a = b["list"];
    memset(xt.bday, 0, sizeof(xt.bday));
    uint16_t cdMask = 0;  // [FIX] countdown: bit n = entry n
    int n = 0;
    for (JsonObject o : a) {
      if (n >= 16) break;
      int dd = o["d"] | 0, mm = o["m"] | 0;
      if (dd < 1 || dd > 31 || mm < 1 || mm > 12) continue;
      String nm = ntfClean(String((const char*)(o["n"] | "")), BDAY_NAME_MAX);
      if (!nm.length()) continue;
      xt.bday[n].used = 1;
      xt.bday[n].d = dd;
      xt.bday[n].m = mm;
      xt.bday[n].kind = (o["k"] | 0) ? 1 : 0;
      bdaySetName(n, nm);  // [V30] up to BDAY_NAME_MAX bytes
      if ((o["c"] | 0) && xt.bday[n].kind == 1) cdMask |= (uint16_t)(1U << n);  // [FIX] [V58] special dates only
      n++;
    }
    bdayCount = n;
    cdCfg.mask = cdMask;  // [FIX] countdown of the birthdays
    cdCfg.dFrom = (uint8_t)constrain((int)(b["from"] | (int)cdCfg.dFrom), 0, 23);  // [V58] windows
    cdCfg.dTo = (uint8_t)constrain((int)(b["to"] | (int)cdCfg.dTo), 0, 24);
    if (!b["cd"].isNull()) {
      cdCfg.on = (b["cd"]["on"] | 0) ? 1 : 0;
      cdCfg.within = (uint16_t)constrain((int)(b["cd"]["within"] | 30), 1, 366);
      cdCfg.every = (uint16_t)constrain((int)(b["cd"]["every"] | 120), 15, 1440);
      cdCfg.cFrom = (uint8_t)constrain((int)(b["cd"]["from"] | (int)cdCfg.cFrom), 0, 23);
      cdCfg.cTo = (uint8_t)constrain((int)(b["cd"]["to"] | (int)cdCfg.cTo), 0, 24);
    }
    cdWrite();
    Serial.println("Birthdays saved: " + String(n) + " of " + String(a.size()) + " received");
  }
  writeXtConfig();
  JsonDocument res;
  res["ok"] = true;
  res["restart"] = restart;
  if (bdayCount >= 0) {  // [V9] the page shows exactly what the clock has stored
    res["n"] = bdayCount;
    bdayToJson(res["bday"].to<JsonArray>());
  }
  sendJson(200, res);
  if (restart) {
    delay(300);
    ClockRestart();
  } else {
    flashSaveOk(true);  // [V32] [V46] OK + CONFIG
  }
}

void handleApiNotify() {
  if (!authOrToken()) return;
  String type = server.arg("type"), text = server.arg("text");
  if (!text.length()) text = server.arg("msg");
  if (!type.length() && server.arg("plain").length()) {
    JsonDocument d;
    if (!deserializeJson(d, server.arg("plain"))) {
      type = d["type"] | "";
      text = d["text"] | "";
    }
  }
  type.toLowerCase();
  if (type == "clear" || type == "callend") {
    ntfClear = true;
    return sendOk();
  }
  ntfType = type;
  ntfText = ntfClean(text, 60);
  ntfStamp = millis();
  ntfPending = true;
  sendOk();
}

void handleApiTimer() {
  if (!authOrToken()) return;
  long sec = 0;
  int pomo = 0;
  String cmd = server.arg("cmd");
  if (server.hasArg("min")) sec = server.arg("min").toInt() * 60L;
  if (server.hasArg("sec")) sec = server.arg("sec").toInt();
  if (server.hasArg("pomo")) pomo = server.arg("pomo").toInt();
  if (!cmd.length() && !sec && !pomo && server.arg("plain").length()) {
    JsonDocument d;
    if (!deserializeJson(d, server.arg("plain"))) {
      cmd = d["cmd"] | "";
      sec = (long)(d["sec"] | 0) + 60L * (long)(d["min"] | 0);
      pomo = d["pomo"] | 0;
    }
  }
  if (cmd == "stop") {
    tmrActive = false;
    tmrPomo = 0;
    return sendOk();
  }
  if (cmd == "chrono") {  // [V33] stopwatch: show it at 00:00 (not counting yet); nothing changes if it is already shown
    if (!chrOn) chrStart();
    else chrIdle0 = millis();  // already shown: pressing the button counts as use
    return sendOk();
  }
  if (cmd == "chronopause") {  // start / pause (a stopwatch that is not shown yet is shown and started)
    if (!chrOn) { chrStart(); chrRun = true; chrT0 = millis(); return sendOk(); }
    if (chrOn) {
      if (chrRun) { chrAcc = chrElapsed(); chrRun = false; }
      else { chrT0 = millis(); chrRun = true; }
      chrIdle0 = millis();
    }
    return sendOk();
  }
  if (cmd == "chronoreset") {  // back to 00:00, the state (counting / paused) stays
    if (chrOn) { chrAcc = 0; chrT0 = millis(); chrIdle0 = millis(); }
    return sendOk();
  }
  if (cmd == "chronostop") {  // leave the stopwatch: the clock shows the time again
    chrOn = false;
    chrRun = false;
    return sendOk();
  }
  if (pomo) {
    tmrCycle = 0;
    tmrStart(xt.pomoWork * 60UL, 1);
  } else if (sec >= 1 && sec <= 5940) {
    tmrStart(sec, 0);
  } else {
    return sendError(400, "sec");
  }
  sendOk();
}

// [V37] A test button of the web page stops whatever the clock is doing (animation, scrolling text, other test) and replaces it:
// the running animation ends at its next step, waiting "show now" requests are dropped, the 30 s tests (snow / sparkles / Christmas colour) end.
// A ringing alarm is not interrupted.
void cancelRunningTest(bool endTimedTests = true) {  // endTimedTests = false: the 30 s tests (snow / sparkles / Christmas colour) keep running
  if (alRing < 0) animAbortReq = true;
  triggerShowDateNow = false;
  triggerShowTempNow = false;
  triggerShowHumidityNow = false;
  triggerShowSunNow = false;  // [V54]
  triggerShowCusNow = false;
  triggerEmojiNow = -1;
  triggerGreetNow = 0;
  bdayTriggerNow = -1;
  if (endTimedTests) {
    fesTestUntil = 0;
    xmasTestUntil = 0;
  }
}

// Test buttons of the web page: {"what":"bday","i":0..15} / {"what":"time","min":0..1439|-1}
void handleApiTest() {
  if (!guardOk()) return;
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) return sendError(400, "invalid JSON");
  String what = d["what"] | "";
  if (what == "bday") {
    cancelRunningTest();
    if (!d["n"].isNull()) {  // [V58] live test: d, m, k, c, n of the card on screen (nothing is saved)
      bdayLiveD = (uint8_t)constrain((int)(d["d"] | 1), 1, 31);
      bdayLiveM = (uint8_t)constrain((int)(d["m"] | 1), 1, 12);
      bdayLiveK = (d["k"] | 0) ? 1 : 0;
      bdayLiveC = ((d["c"] | 0) && bdayLiveK == 1) ? 1 : 0;
      bdayLiveName = String((const char*)(d["n"] | ""));
      if (bdayLiveName.length()) bdayLiveReq = true;
    } else bdayTriggerNow = d["i"] | 0;
  }
  else if (what == "time") {  // [V25] {"what":"time","min":0..1439} = show this time on the clock, -1 = back to the real time
    cancelRunningTest(false);  // [V37] a running animation / text stops, the clock shows the tested time (or the real time) at once
    int mn = d["min"] | -1;
    if (mn < 0 || mn > 1439) simClockMin = -1;
    else {
      simClockMin = mn;
      simClockUntil = millis() + 300000UL;
    }
  } else return sendError(400, "what");
  sendOk();
}


void ShowTheTime() {
  animAbortReq = false;  // [V37] stale stop request from between two passes
  if (xtFrontTick()) return;  // [V7] notification / timer countdown
  ambReady = false;
  fesReady = false;  // [V33]
  // Date / temperature / humidity are each shown on their own timer (millis() based, ">=" comparison), so a screen is never
  // skipped even though every animation blocks the loop for several seconds.
  if (!autoShowInit) resetAutoShowTimers();

  if (showDate && (long)(millis() - nextDateShowMillis) >= 0) {
    nextDateShowMillis = nextAutoShow(nextDateShowMillis, showDateIntervalSec);  // [V3 CHANGE 3] set BEFORE the animation
    showCurrentDate();
  }
  if (showTemp && (long)(millis() - nextTempShowMillis) >= 0) {
    nextTempShowMillis = nextAutoShow(nextTempShowMillis, showTempIntervalSec);
    if (!showCurrentTemp()) nextTempShowMillis = millis() + 10000UL;  // [V3 CHANGE 1] sensor not ready: retry in 10 s
  }
  if (showHumidity && (long)(millis() - nextHumidityShowMillis) >= 0) {
    nextHumidityShowMillis = nextAutoShow(nextHumidityShowMillis, showHumidityIntervalSec);
    if (!showCurrentHumidity()) nextHumidityShowMillis = millis() + 10000UL;  // [V3 CHANGE 1] sensor not ready: retry in 10 s
  }
  if (ssCfg.on && (long)(millis() - nextSunShowMillis) >= 0) {  // [V54] sunrise / sunset (nothing is shown while no location is set)
    nextSunShowMillis = nextAutoShow(nextSunShowMillis, ssCfg.interval);
    showCurrentSun();
  }
  sunRealTick();  // sunrise / sunset at the real time (option "real")

  // [V14 CHANGE 1] interval text:
  if (xt.cusOn && (long)(millis() - nextCusShowMillis) >= 0) {
    nextCusShowMillis = nextAutoShow(nextCusShowMillis, xt.cusInt);
    showCustomText();
  }
  if (triggerShowCusNow) {
    animAbortReq = false;  // [V37]
    triggerShowCusNow = false;
    showCustomText();
    nextCusShowMillis = millis() + (unsigned long)max((int)xt.cusInt, 30) * 1000UL;
  }

  // Manual "Show now" buttons on the web configuration page (they restart the timer of that screen):
  if (triggerShowDateNow) {
    animAbortReq = false;  // [V37]
    triggerShowDateNow = false;
    showCurrentDate();
    nextDateShowMillis = millis() + (unsigned long)max(showDateIntervalSec, 5) * 1000UL;
  }
  if (triggerShowTempNow) {
    animAbortReq = false;  // [V37]
    triggerShowTempNow = false;
    showCurrentTemp();
    nextTempShowMillis = millis() + (unsigned long)max(showTempIntervalSec, 5) * 1000UL;
  }
  if (triggerShowHumidityNow) {
    animAbortReq = false;  // [V37]
    triggerShowHumidityNow = false;
    showCurrentHumidity();
    nextHumidityShowMillis = millis() + (unsigned long)max(showHumidityIntervalSec, 5) * 1000UL;
  }
  if (triggerShowSunNow) {  // [V54]
    animAbortReq = false;
    triggerShowSunNow = false;
    showCurrentSun();
    nextSunShowMillis = millis() + (unsigned long)max((int)ssCfg.interval, 5) * 1000UL;
  }

  // [V5] Emojis, Christmas / New Year greetings, RTC trim:
  if (fx.emojiOn && (long)(millis() - nextEmojiShowMillis) >= 0) {
    nextEmojiShowMillis = nextAutoShow(nextEmojiShowMillis, fx.emojiIntSec);
    int id = emojiPick();
    if (id >= 0) showEmoji(id);
  }
  if (triggerEmojiNow >= 0) {
    animAbortReq = false;  // [V37]
    int id = triggerEmojiNow;
    triggerEmojiNow = -1;
    showEmoji(id);
  }
  if (triggerGreetNow) {
    animAbortReq = false;  // [V37]
    int kind = triggerGreetNow;
    triggerGreetNow = 0;
    showGreeting(kind);
  }
  animAbortReq = false;  // [V37] a stop request without a new animation (f.e. test of snow / colour) ends here
  greetTick();
  bdayTick();  // [V7] birthdays / special dates
  rtcTrimTick();

  showCurrentTime();
  showDCW();
  alIndicator();  // [V34] 16 x 16: the A (bottom left) = alarm armed, [V35] the R (bottom right since [V45]) = reminder armed, snooze: RAPPEL + ALARME
  if (xt.ambMode) ambSnapshot();  // [V7] ambient modes work on a copy of this picture
  festiveBegin();  // [V33] Christmas / New Year: snow / sparkles on the clock in the first 15 minutes
}


// ###########################################################################################################################################
// # Sunrise and sunset, calculated on the clock itself (works without internet with the RTC as well):
// # NOAA "General Solar Position Calculations", accuracy about 1..2 minutes. The web interface uses the same formula for its preview.
// ###########################################################################################################################################
int sunRiseToday = -1;  // Local minutes after midnight, -1 = unknown. Polar night: 1440 / 0, polar day: 0 / 1440
int sunSetToday = -1;
long sunCalcDate = -1;  // Date of the last calculation, -1 = calculate again
int sunCalcOffset = 0;  // Difference to UTC at the last calculation (daylight saving time starts or ends in the night)

// Sunrise and sunset in minutes after midnight UTC. Returns 0 = normal day, 1 = polar day, -1 = polar night.
int sunTimesUtc(int year, int month, int day, double lat, double lon, double& riseUtc, double& setUtc) {
  static const int daysBefore[12] = { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334 };
  bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
  int dayOfYear = daysBefore[month - 1] + day + ((leap && month > 2) ? 1 : 0);
  double g = 2.0 * PI / (leap ? 366.0 : 365.0) * (dayOfYear - 1);  // Fractional year
  double eqTime = 229.18 * (0.000075 + 0.001868 * cos(g) - 0.032077 * sin(g) - 0.014615 * cos(2 * g) - 0.040849 * sin(2 * g));
  double decl = 0.006918 - 0.399912 * cos(g) + 0.070257 * sin(g) - 0.006758 * cos(2 * g) + 0.000907 * sin(2 * g)
                - 0.002697 * cos(3 * g) + 0.00148 * sin(3 * g);
  double latRad = lat * DEG_TO_RAD;
  double cosHa = cos(90.833 * DEG_TO_RAD) / (cos(latRad) * cos(decl)) - tan(latRad) * tan(decl);
  if (cosHa > 1) return -1;  // The sun does not rise
  if (cosHa < -1) return 1;  // The sun does not set
  double ha = acos(cosHa) * RAD_TO_DEG;
  riseUtc = 720 - 4 * (lon + ha) - eqTime;
  setUtc = 720 - 4 * (lon - ha) - eqTime;
  return 0;
}

// Difference between local time and UTC in minutes right now (time zone and daylight saving time):
int utcOffsetMinutes() {
  time_t now;
  time(&now);
  struct tm lt, gt;
  localtime_r(&now, &lt);
  gmtime_r(&now, &gt);
  int days = lt.tm_yday - gt.tm_yday;
  if (days > 1) days = -1;  // Turn of the year
  if (days < -1) days = 1;
  return days * 1440 + (lt.tm_hour - gt.tm_hour) * 60 + (lt.tm_min - gt.tm_min);
}

// Calculate sunrise and sunset of today once a day (and again after the settings or the daylight saving time changed):
void updateSunTimes() {
  long date = iYear * 10000L + iMonth * 100L + iDay;
  int offset = utcOffsetMinutes();
  if (date == sunCalcDate && offset == sunCalcOffset) return;
  sunCalcDate = date;
  sunCalcOffset = offset;
  sunRiseToday = sunSetToday = -1;
  if (!sunLocationSet()) return;
  double rise = 0, set = 0;
  int state = sunTimesUtc(iYear, iMonth, iDay, sun.lat, sun.lon, rise, set);
  if (state == -1) {  // Polar night: no day brightness
    sunRiseToday = 1440;
    sunSetToday = 0;
  } else if (state == 1) {  // Polar day: day brightness all day
    sunRiseToday = 0;
    sunSetToday = 1440;
  } else {
    sunRiseToday = constrain((int)lround(rise) + offset, 0, 1440);
    sunSetToday = constrain((int)lround(set) + offset, 0, 1440);
  }
  Serial.printf("Sun times for %ld: sunrise %02d:%02d, sunset %02d:%02d\n", date, sunRiseToday / 60, sunRiseToday % 60, sunSetToday / 60, sunSetToday % 60);
}


// ###########################################################################################################################################
// # Handle day and night time mode:
// ###########################################################################################################################################

// displayonMin / displayonMax are the stored night times of the weekday: day brightness from displayonMin + 1 to displayonMax o'clock.
// With sunrise and sunset switched on, the darker setting wins: the day starts at the later of the sunrise and the morning time
// and ends at the earlier of the sunset and the evening time (so the clock is not bright at 5 o'clock in the summer).
bool isDayTime(int displayonMin, int displayonMax) {
  int now = iHour * 60 + iMinute;
  int dayStart = (displayonMin + 1) * 60;
  int dayEnd = displayonMax * 60;
  if (sun.on && sunLocationSet()) {
    updateSunTimes();
    if (sunRiseToday >= 0) {
      int sunDayStart = sunRiseToday + sun.riseOffset;
      int sunDayEnd = sunSetToday + sun.setOffset;
      if (sunDayStart > dayStart) dayStart = sunDayStart;
      if (sunDayEnd < dayEnd) dayEnd = sunDayEnd;
    }
  }
  return now >= dayStart && now < dayEnd;
}

// The stored night times of today's weekday (iWeekDay: 0 = Sunday):
void nightTimesToday(int& displayonMin, int& displayonMax) {
  static int* const onAfter[7] = { &displayonminSU, &displayonminMO, &displayonminTU, &displayonminWE, &displayonminTH, &displayonminFR, &displayonminSA };
  static int* const offFrom[7] = { &displayonmaxSU, &displayonmaxMO, &displayonmaxTU, &displayonmaxWE, &displayonmaxTH, &displayonmaxFR, &displayonmaxSA };
  int d = constrain(iWeekDay, 0, 6);
  displayonMin = *onAfter[d];
  displayonMax = *offFrom[d];
}

// true while the night mode applies right now (night mode switched on and outside the day times of today):
bool nightTimeNow() {
  if (!displayoff || !timeValid) return false;
  int displayonMin, displayonMax;
  nightTimesToday(displayonMin, displayonMax);
  return !isDayTime(displayonMin, displayonMax);
}

// Brightness the clock uses right now: day brightness; during the night times of the night mode the night brightness,
// or 0 if the night mode switches the display off (the lamp mode uses the night brightness also then):
int brightnessNow() {
  if (!nightTimeNow()) return curIntensity();
  if (lampMode || useNightLEDs == -1) return curIntensityNight();
  return 0;
}

void DayNightMode(int displayonMin, int displayonMax) {
  if (isDayTime(displayonMin, displayonMax)) {
    pixels.setBrightness(curIntensity());  // Day brightness
    NightModeActive = false;
    ShowTheTime();
  } else {
    if (useNightLEDs == -1) {
      pixels.setBrightness(curIntensityNight());  // Night brightness
      NightModeActive = true;
      ShowTheTime();
    } else {
      dunkel();
    }
  }
}


// ###########################################################################################################################################
// # Lamp mode: all LEDs (letters and corners) in the color set on the configuration page.
// # [V44] 16 x 16 plate: only the inner 14 x 14 matrix (rows / columns 1..14) and the 4 corner LEDs; the other LEDs of the outer ring stay off.
// # Brightness as the clock would use it right now: day brightness, during the night times of the night mode the night brightness
// # (also when the night mode switches the display off - the lamp was switched on on purpose).
// # The color modes "Rainbow" and "Random" use the set color as well, so the lamp keeps its color.
// ###########################################################################################################################################
void showLamp() {
  bool night = nightTimeNow();
  NightModeActive = night;  // The PING function sets the same brightness
  pixels.setBrightness(night ? curIntensityNight() : curIntensity());
  uint32_t color = switchRainBow == 2 ? pixels.Color(parameter.pRed, parameter.pGreen, parameter.pBlue) : pixels.Color(redVal, greenVal, blueVal);
  if (plate16()) {  // [V44] 16 x 16 plate: 14 x 14 matrix + the 4 corners (progressive matrix: LED = row * 16 + column)
    pixels.fill(0, 0, NUMPIXELS);
    for (int r = 1; r <= 14; r++) pixels.fill(color, p16(r, 1), 14);
    for (int k = 0; k < 4; k++) setPx(minLed(k), color);
  } else {
    pixels.fill(color, 0, NUMPIXELS);
  }
}


// ###########################################################################################################################################
// # NTP time function:
// ###########################################################################################################################################
void configNTPTime() {
#if defined(ESP32)
  configTzTime(timeZone.c_str(), ntpServer.c_str());
#else
  configTime(timeZone.c_str(), ntpServer.c_str());
#endif
}


// ###########################################################################################################################################
// # Convert hex digit to int value:
// ###########################################################################################################################################
unsigned char h2int(char c) {
  if (c >= '0' && c <= '9') {
    return ((unsigned char)c - '0');
  }
  if (c >= 'a' && c <= 'f') {
    return ((unsigned char)c - 'a' + 10);
  }
  if (c >= 'A' && c <= 'F') {
    return ((unsigned char)c - 'A' + 10);
  }
  return (0);
}


// ###########################################################################################################################################
// # Get RTC - if any:
// ###########################################################################################################################################
int checkRTC() {
  // Initialize & check RTC (once)
  static bool rtcChecked = false;
  if (!rtcChecked) {
    rtcChecked = true;
    Wire.begin(hw.sdaPin, hw.sclPin);  // start RTC Communication via Wire.h library, pins from the configuration page
    if (rtc.begin()) {
      rtcStarted = -1;
      useRTC = 1;
      Serial.println(F("RTC found"));
    } else {
      useRTC = 0;
      Serial.println(F("Couldn't find RTC! --> The time comes from the NTP server only."));
    }
  }
  return rtcStarted;
}


// ###########################################################################################################################################
// # Decode %xx values in String - comming from URL / HTTP:
// ###########################################################################################################################################
String urldecode(String str) {
  String encodedString = "";
  char c;
  char code0;
  char code1;
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (c == '+') {
      encodedString += ' ';
    } else if (c == '%') {
      i++;
      code0 = str.charAt(i);
      i++;
      code1 = str.charAt(i);
      c = (h2int(code0) << 4) | h2int(code1);
      encodedString += c;
    } else {
      encodedString += c;
    }
    yield();
  }
  return encodedString;
}


// ###########################################################################################################################################
// # REST command function: ROOT
// ###########################################################################################################################################
void handleRoot() {
  server1->send(200, "text/plain", "WordClock REST web server active");
  Serial.print(F("WordClock REST web server active on port: "));
  Serial.println(server1port);
}


// ###########################################################################################################################################
// # REST command function: LED set to ON
// ###########################################################################################################################################
void ledsON() {
  server1->send(200, "text/plain", "WordClock LEDs set to ON");
  setLedsOn(true);
}

// Switches the LEDs on or off by hand (REST function and Home Assistant):
void setLedsOn(bool on) {
  Serial.println(on ? "WordClock LEDs set to ON" : "WordClock LEDs set to OFF");
  pixels.setBrightness(on ? brightnessNow() : 0);  // At night not first with the day brightness (flashed up until the next loop pass)
  RESTmanLEDsON = on;
  LEDsON = on;
  showLimited();
}


// ###########################################################################################################################################
// # REST command function: LED set to OFF
// ###########################################################################################################################################
void ledsOFF() {
  server1->send(200, "text/plain", "WordClock LEDs set to OFF");
  setLedsOn(false);
}


// ###########################################################################################################################################
// # REST command function: LED status
// ###########################################################################################################################################
void LedStatus() {
  server1->send(200, "text/plain", String(LEDsON));
  Serial.print(F("LED status: "));
  Serial.println(LEDsON);
}


// ###########################################################################################################################################
// # Startup LED test function:
// ###########################################################################################################################################
// LED test --> no blank display if WiFi was not set yet:
void DisplayTest() {
  if (useledtest) {
    Serial.println(F("Display Test..."));
    pixels.setBrightness(64);

    for (int i = 0; i < NUMPIXELS; i++) {
      setLED(i, i, 0);
      showLimited();
    }

    for (int i = 0; i < NUMPIXELS; i++) {
      setLED(i, i, 1);
      showLimited();
      delay(50);
      setPx(i, 0, 0, 0);
    }

    setPx(NUMPIXELS, 0, 0, 0);
    showLimited();
  }
}


// ###########################################################################################################################################
// # French display texts (11 x 11 plate): letters of the plate are lit one by one, as for DE and EN
// ###########################################################################################################################################
void frShowMinuteLEDs() {  // The 4 minute LEDs
  for (int k = 0; k < 4; k++) setLED(minLed(k), minLed(k), 1);
}

void frShowSetupText() {  // "CONFIG WIFI" sur 16x16, "SETUP" sur 11x11
  if (plate16()) {
    FR_SET(frW(W_CONFIG), 1);
    FR_SET(frW(W_WIFI), 1);
    frShowMinuteLEDs();
    return;
  }
  FR_LETTER(0, 4, 1);  // S
  FR_LETTER(0, 3, 1);  // E
  FR_LETTER(0, 5, 1);  // T
  FR_LETTER(1, 2, 1);  // U
  FR_LETTER(1, 4, 1);  // P
  frShowMinuteLEDs();
}

void frShowResetText() {  // "RESET" sur 16x16 ou 11x11
  if (plate16()) {
    FR_SET(frW(W_RESET), 1);  // RESET seul (CONFIG WIFI n'est affiché que pour la suppression de la config WiFi)
    return;
  }
  FR_LETTER(0, 6, 1);  // R
  FR_LETTER(1, 1, 1);  // E
  FR_LETTER(0, 4, 1);  // S
  FR_LETTER(1, 3, 1);  // E
  FR_LETTER(0, 5, 1);  // T
}



// ###########################################################################################################################################
// # Startup LED test function:
// ###########################################################################################################################################
void SetWLAN() {  // Shown at startup and as long as the clock has no time (no WiFi and no RTC)
  if (usesetwlan) {
    switch (switchLangWeb) {
      case 0:
      default:  // Spanish: same LED layout as German
        {  // DE:
          // [V2 CHANGE 1] SET WLAN letters moved to the new panel (S E T W L A N = LEDs 9 4 24 16 42 60 74)
          setLED(L(9, 6), L(9, 6), 1);      // S
          setLED(L(4, 12), L(4, 12), 1);      // E
          setLED(24, 24, 1);    // T
          setLED(L(16, 63), L(16, 63), 1);    // W
          setLED(L(42, 83), L(42, 83), 1);    // L
          setLED(L(60, 84), L(60, 84), 1);    // A
          setLED(L(74, 93), L(74, 93), 1);    // N
          setLED(minLed(0), minLed(0), 1);  // Corner 1
          setLED(minLed(1), minLed(1), 1);  // Corner 2
          setLED(minLed(2), minLed(2), 1);  // Corner 3
          setLED(minLed(3), minLed(3), 1);  // Corner 4
          break;
        }
      case 1:
        {  // EN:
          setLED(31, 31, 1);    // W
          setLED(25, 25, 1);    // I
          setLED(76, 76, 1);    // F
          setLED(71, 71, 1);    // I
          setLED(minLed(0), minLed(0), 1);  // Corner 1
          setLED(minLed(1), minLed(1), 1);  // Corner 2
          setLED(minLed(2), minLed(2), 1);  // Corner 3
          setLED(minLed(3), minLed(3), 1);  // Corner 4
          break;
        }
      case 3:
        {  // FR:
          if (noTimeWifiOk()) {  // WiFi connected, but no time: the problem is the internet, not the WiFi
            FR_SET(frW(W_HEURE), 1);
            drawOkNok(false);  // NOK in red
          } else if (!setupBlinkActive() || (setupBlinkPhase = !setupBlinkPhase)) frShowSetupText();  // no WiFi saved: CONFIG WIFI blinks (off phase = dark)
          break;
        }
    }
    showLimited();
  }
}

// ###########################################################################################################################################
// # Restart the clock:
// ###########################################################################################################################################
void ClockRestart() {  // Called by the REST function /clockrestart and by the configuration page
  dunkel();
  Serial.println(F("Show RESET before board reset..."));
  switch (switchLangWeb) {
    case 0:  // DE:
    default:  // Spanish: same LED layout as German
      {
        // [V2 CHANGE 1] RESET letters moved to the new panel (R E S E T = LEDs 35 57 70 69 87)
        if (layoutBig) {
          setLED(35, 35, 1);  // R
          setLED(57, 57, 1);  // E
          setLED(70, 70, 1);  // S
          setLED(69, 69, 1);  // E
          setLED(87, 87, 1);  // T
        } else {
          setLED(30, 31, 1);  // RE
          setLED(58, 58, 1);  // S
          setLED(64, 64, 1);  // E
          setLED(87, 87, 1);  // T
        }
        break;
      }
    case 1:  // EN:
      {
        setLED(16, 16, 1);  // R
        setLED(30, 30, 1);  // E
        setLED(37, 37, 1);  // S
        setLED(39, 39, 1);  // E
        setLED(42, 42, 1);  // T
        break;
      }
    case 3:  // FR:
      {
        frShowResetText();
        break;
      }
  }
  showLimited();
  Serial.println(F("##########################################"));
  Serial.println(F("# WORDCLOCK WILL RESTART IN 3 SECONDS... #"));
  Serial.println(F("##########################################"));
  delay(3000);
  ESP.restart();
}


// ###########################################################################################################################################
// # Reset the WiFi configuration:
// ###########################################################################################################################################
void wifiResetPulse(bool on);  // buzzer + vibrator signal, defined behind the alarm code
void ClockWifiReset() {  // Called by the REST function /clockwifireset and by the configuration page
  if (plate16() && switchLangWeb == 3) {  // [FIX] French 16 x 16 plate: RESET blinks (the long press / the request is accepted), stays lit while the WiFi data is deleted, then RESET + OK, then restart
    const FrWord wr = frW(W_RESET);
    const FrWord wc = frW(W_CONFIG);  // RESET CONFIG WIFI: the three words are lit together
    const FrWord ww = frW(W_WIFI);
    const uint32_t red = pixels.Color(255, 0, 0);  // the words turn RED while the WiFi data is deleted
    pixels.ovlClear();  // no A / R overlay on top of the words
    for (int k = 0; k < 5; k++) {  // request accepted: 5 quick RED blinks (the warning while the button is held is ORANGE and slower)
      dunkel();
      for (int c = wr.c0; c <= wr.c1; c++) setPx(p16(wr.row, c), red);
      for (int c = wc.c0; c <= wc.c1; c++) setPx(p16(wc.row, c), red);
      for (int c = ww.c0; c <= ww.c1; c++) setPx(p16(ww.row, c), red);
      showLimited();
      wifiResetPulse(true);   // buzzer + vibrator with every red blink
      delay(150);
      ESP_WDT_FEED();
      dunkel();
      showLimited();
      wifiResetPulse(false);
      delay(100);
      ESP_WDT_FEED();
    }
    dunkel();
    for (int c = wr.c0; c <= wr.c1; c++) setPx(p16(wr.row, c), red);
    for (int c = wc.c0; c <= wc.c1; c++) setPx(p16(wc.row, c), red);
    for (int c = ww.c0; c <= ww.c1; c++) setPx(p16(ww.row, c), red);
    showLimited();
    Serial.println(F("Show RESET..."));
    WiFi.disconnect(true);
    delay(1500);
    wifiManager.resetSettings();
    delay(500);
    drawOkNok(true);  // RESET (orange) + OK (green) on the same line
    showLimited();
    Serial.println(F("####################################################################################################"));
    Serial.println(F("# WIFI SETTING WERE SET TO DEFAULT... WORDCLOCK WILL NOW RESTART... PLEASE CONFIGURE WIFI AGAIN... #"));
    Serial.println(F("####################################################################################################"));
    delay(3000);
    ESP.restart();
    return;
  }
  for (int k = 0; k < 5; k++) {  // [FIX] request accepted: 5 quick pulses of the buzzer / vibrator (nothing happens when both are off)
    wifiResetPulse(true);
    delay(150);
    ESP_WDT_FEED();
    wifiResetPulse(false);
    delay(100);
    ESP_WDT_FEED();
  }
  dunkel();
  switch (switchLangWeb) {
    case 0:
    default:  // Spanish: same LED layout as German
      {  // DE:
        Serial.println(F("Show SET WLAN..."));
        // [V2 CHANGE 1] SET WLAN letters moved to the new panel (S E T W L A N = LEDs 9 4 24 16 42 60 74)
        setLED(L(9, 6), L(9, 6), 1);      // S
        setLED(L(4, 12), L(4, 12), 1);      // E
        setLED(24, 24, 1);    // T
        setLED(L(16, 63), L(16, 63), 1);    // W
        setLED(L(42, 83), L(42, 83), 1);    // L
        setLED(L(60, 84), L(60, 84), 1);    // A
        setLED(L(74, 93), L(74, 93), 1);    // N
        setLED(minLed(0), minLed(0), 1);  // Corner 1
        setLED(minLed(1), minLed(1), 1);  // Corner 2
        setLED(minLed(2), minLed(2), 1);  // Corner 3
        setLED(minLed(3), minLed(3), 1);  // Corner 4
        break;
      }
    case 1:
      {  // EN:
        Serial.println(F("Show WIFI..."));
        setLED(31, 31, 1);    // W
        setLED(25, 25, 1);    // I
        setLED(76, 76, 1);    // F
        setLED(71, 71, 1);    // I
        setLED(minLed(0), minLed(0), 1);  // Corner 1
        setLED(minLed(1), minLed(1), 1);  // Corner 2
        setLED(minLed(2), minLed(2), 1);  // Corner 3
        setLED(minLed(3), minLed(3), 1);  // Corner 4
        break;
      }
    case 3:
      {  // FR:
        Serial.println(F("Show SETUP..."));
        frShowSetupText();
        break;
      }
  }
  showLimited();
  WiFi.disconnect(true);
  delay(1500);
  wifiManager.resetSettings();
  delay(1500);
  Serial.println(F("####################################################################################################"));
  Serial.println(F("# WIFI SETTING WERE SET TO DEFAULT... WORDCLOCK WILL NOW RESTART... PLEASE CONFIGURE WIFI AGAIN... #"));
  Serial.println(F("####################################################################################################"));
  delay(3000);
  ESP.restart();
}


// ###########################################################################################################################################
// # [FORK] WiFi reset button (V6.1.0.2): hold BUTTON_PIN to GND for BUTTON_HOLD_MS -> ClockWifiReset() (deletes the WiFi data, restarts,
// # opens the hotspot). Wiring: push button between BUTTON_PIN and GND, no resistor (internal pull-up). Settings: see settings.h.
// ###########################################################################################################################################
bool buttonEnabled = false;          // false if BUTTON_PIN = -1 or the pin is used for something else
bool buttonDown = false;             // button is currently held
unsigned long buttonDownSince = 0;   // millis() when the button was pressed
int buttonCorners = 0;               // how many corner LEDs are lit as a warning
unsigned long buttonLastShow = 0;    // millis() of the last warning display

// ###########################################################################################################################################
// # [V34] ALARMS / REMINDERS
// # Alarm (kind 0): the bell and the time of the alarm blink (16 x 16 plate: also the word ALARME) until stop; button: short = snooze,
// # 1 s = stop; web page / API: snooze, stop. Reminder (kind 1): word RAPPEL (16 x 16), bell, then the text scrolls twice.
// # Days: bit 0 = Monday ... bit 6 = Sunday, 0 = once. The check runs from loop() once per minute, so it also works with the display off.
// ###########################################################################################################################################
bool alArmedKind(int kind) {  // [V35] is at least one alarm (kind 0) / reminder (kind 1) armed?
  for (int i = 0; i < alCfg.n; i++)
    if (alCfg.e[i].on && alCfg.e[i].kind == kind) return true;
  return false;
}

// ---------------------------------------------------------------------------------------------------------------------------------
// [V35] The A of the 16 x 16 plate (bottom left) = an alarm is armed, the R (bottom right since [V45], was the R of RAPPEL) = a reminder is armed (same settings for both), and while an
// alarm is SNOOZED the words RAPPEL + ALARME blink. Steady or fading (breathing) between aMin and aMax percent, in the colour of the clock or an own colour.
// They are "overlay" LEDs (see WCPixels): their intensity is independent of the brightness of the clock (day / night / light sensor). The fade runs in
// perceived brightness (gamma 2.2) with dithering, and is refreshed faster (AL_FADE_MS).
// ---------------------------------------------------------------------------------------------------------------------------------
#if defined(ESP32)
#define AL_FADE_MS 20UL  // 50 pictures per second
#else
#define AL_FADE_MS 30UL  // ESP8266: sending 256 LEDs takes ~8 ms with the interrupts off, not faster
#endif

float alAFactor(bool blink = true) {  // brightness 0..1 of the A / R / words. [V46] blink = false: the letter that is NOT snoozed keeps its steady / fading look
  unsigned long now = millis();
  float mx = al2.aMax / 100.0f, mn = al2.aMin / 100.0f;
  if (blink && alSnoozeIdx >= 0) return ((now / 500UL) % 2UL == 0) ? mx : 0.0f;  // snooze: blinking
  if (al2.aMode == 1) {                                                   // fade: breathing, period 4 s
    float ph = (float)(now % 4000UL) / 4000.0f;
    float tri = (ph < 0.5f) ? ph * 2.0f : (1.0f - ph) * 2.0f;
    tri = tri * tri * (3.0f - 2.0f * tri);  // smooth
    const float lo = powf(mn, 1.0f / 2.2f), hi = powf(mx, 1.0f / 2.2f);  // interpolate in perceived brightness: equal steps to the eye
    return powf(lo + (hi - lo) * tri, 2.2f);
  }
  return mx;
}

void alOvlWord(const FrWord& w, float f) {  // lights a word / letter as overlay LEDs with the factor f (0..1)
  uint32_t c;
  if (al2.aUse) {
    c = pixels.Color(al2.aR, al2.aG, al2.aB);
  } else {  // colour of the clock (also rainbow / random ...): read once per MINUTE, so it only changes when the clock mode changes the colour (not all the time)
    static struct { int key; uint32_t mod; uint32_t c; } cc[6] = {};
    const int key = (w.row << 8) | w.c0 | 0x10000;
    // [FIX] the colour is read again as soon as ANYTHING that decides it changes, not only when the minute changes: the rainbow seed (it is drawn again when a setting is saved,
    // and at the start of a new minute AFTER a first indicator picture of that minute), the colour mode (single / rainbow per word / per letter / random) and the colour values.
    // Before, the A / R kept the old colour until the next minute while the words of the time already had the new one.
    uint32_t mod = (uint32_t)(iHour * 60 + iMinute + 1) ^ (rainbowSeed * 2654435761UL) ^ (((uint32_t)redVal << 16) | ((uint32_t)greenVal << 8) | (uint32_t)blueVal) ^ ((uint32_t)switchRainBow << 28) ^ ((uint32_t)xt.rbSub << 30);
    if (!mod) mod = 1;
    int slot = -1;
    for (int i = 0; i < 6; i++)
      if (cc[i].key == key) { slot = i; break; }
    if (slot < 0)
      for (int i = 0; i < 6; i++)
        if (cc[i].key == 0) { slot = i; cc[i].key = key; cc[i].mod = 0; break; }
    if (slot < 0) slot = 0;
    if (cc[slot].mod != mod) {  // new minute: draw the word as usual, then read its colour back
      frWordUnits(w, (w.c0 < 8) ? 20 : 21);  // [V46] rainbow: the A and the R have their OWN colour like the other words (per word / per letter), new every minute; was: colour by position
      cc[slot].c = pixels.getPixelColor(physLED(legacyLedIdx(FR_LED(w.row, w.c0))));
      cc[slot].mod = mod;
    }
    c = cc[slot].c;
  }
  const float r = ((c >> 16) & 255) * f, g = ((c >> 8) & 255) * f, b = (c & 255) * f;
  for (int col = w.c0; col <= w.c1; col++)
    pixels.ovlSet(physLED(legacyLedIdx(FR_LED(w.row, col))), r, g, b);
}

void alDrawIndicators() {
  pixels.ovlClear();
  const bool snz = (alSnoozeIdx >= 0);
  const bool remS = snz && (alSnoozeIdx < alCfg.n && alCfg.e[alSnoozeIdx].kind == 1);
  // [V46] dither only while fading (not for steady / blinking); during a snooze also while the OTHER (armed, not snoozed) letter fades
  pixels.ovlDither = (al2.aMode == 1 && (!snz || (!al2.indOff && alArmedKind(remS ? 0 : 1))));
  const float f = alAFactor();
  if (snz) {  // [V36] an entry waits for the end of its snooze: a snoozed ALARM blinks the A, a snoozed REMINDER blinks the R (the other letter keeps its look, if armed)
    const bool rem = remS;
    const float st = alAFactor(false);  // [V46] was the steady maximum: with the FADE mode the other letter jumped to "steady" during a snooze, now it keeps fading
    if ((alArmedKind(0) && !al2.indOff) || !rem) alOvlWord(frW(W_ALARM_A), rem ? st : f);   // [FORK] indOff: only the letter of the snoozed entry blinks, the steady one is hidden
    if ((alArmedKind(1) && !al2.indOff) || rem) alOvlWord(frW(W_RAPPEL_R), rem ? f : st);
    return;
  }
  if (al2.indOff) return;  // [FORK] A / R of armed alarms / reminders switched off
  if (alArmedKind(0)) alOvlWord(frW(W_ALARM_A), f);   // A = alarm armed
  if (alArmedKind(1)) alOvlWord(frW(W_RAPPEL_R), f);  // R = reminder armed
}

void alIndicator() {  // 16 x 16 plate: A / R (or the snooze words), called after the clock has been drawn
  if (!plate16()) return;
  alIndReady = true;
  if (!alArmedKind(0) && !alArmedKind(1) && alSnoozeIdx < 0) return;
  if (al2.indOff && alSnoozeIdx < 0) return;  // [FORK] indicators switched off (only the snooze blinking is still shown)
  alDrawIndicators();
}

void alIndTick() {  // called from serviceDelay(): fade / blink of the A / R / words while loop() waits (the buffer then holds the complete picture of the clock)
  if (!alIndReady || !lumLive || !plate16() || playActive || !LEDsON || !RESTmanLEDsON || xt.ambMode || fesReady || alRing >= 0) return;
  bool snooze = alSnoozeIdx >= 0;
  const bool fading = !al2.indOff && al2.aMode == 1 && (alArmedKind(0) || alArmedKind(1));  // [V46] a letter fades (also while the other one is snoozed)
  if (!snooze && !fading) return;  // [FORK] nothing to fade while the indicators are off
  static unsigned long last = 0;
  unsigned long now = millis();
  if (now - last < ((snooze && !fading) ? 100UL : AL_FADE_MS)) return;
  last = now;
  alDrawIndicators();
  showLimited();
}

const char* alWord() {  // standard text of a reminder (DE, EN, ES, FR)
  static const char* const t[4] = { "ERINNERUNG", "REMINDER", "RECORDATORIO", "RAPPEL" };
  int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  return t[l];
}

const char* alAlarmWord() {  // standard text of an alarm that scrolls without an own text (DE, EN, ES, FR)
  static const char* const t[4] = { "WECKER", "ALARM", "ALARMA", "ALARME" };
  int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  return t[l];
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Buzzer: ACTIVE (classic: HIGH / LOW, own oscillator) or PASSIVE (tone generator: LEDC on the ESP32, tone() on the ESP8266, melodies).
// The pin and the type are set on the web page; the rhythm / melody runs from serviceDelay() (alBzTick), so it also plays while a text scrolls.
// ---------------------------------------------------------------------------------------------------------------------------------
#if defined(ESP32) && defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
#define AL_LEDC_V3 1
#endif
#define AL_BZ_CH 7  // ESP32 core 2.x: LEDC channel of the passive buzzer
int alBzPin = -1;   // pin that is prepared as buzzer output right now (-1 = none)
bool alBzToneOn = false;  // true = the pin is used as tone output (passive buzzer)

// 8 steps of 250 ms (Hz, 0 = silence), repeated while the alarm rings. An ACTIVE buzzer uses the rhythm of melody 0 (on wherever the note is not 0).
static const uint16_t AL_MEL[4][8] = {
  { 2400, 0, 2400, 0, 2400, 0, 0, 0 },          // 0: beep beep beep
  { 523, 659, 784, 1047, 784, 659, 523, 0 },    // 1: arpeggio
  { 784, 988, 1175, 988, 784, 0, 1175, 0 },     // 2: chime
  { 880, 1320, 880, 1320, 880, 1320, 880, 1320 }  // 3: siren
};

// [V35] rhythm of an ACTIVE buzzer (on / off per step of 250 ms) for the 4 sounds; a PASSIVE buzzer plays AL_MEL above. Sound 4 = silent.
static const uint16_t AL_RHY[4][8] = {
  { 1, 0, 1, 0, 1, 0, 0, 0 },  // 0: beep beep beep
  { 1, 1, 1, 1, 1, 1, 1, 1 },  // 1: continuous
  { 1, 1, 1, 0, 1, 0, 0, 0 },  // 2: long - short
  { 1, 0, 1, 0, 1, 0, 1, 0 }   // 3: fast
};
// [V56] 8 more sounds (values 5..12), 16 steps of 125 ms (Hz, 0 = silence). An ACTIVE buzzer is on wherever the note is not 0.
static const uint16_t AL_SND2[8][16] = {
  { 2000, 0, 2000, 0, 2000, 0, 2000, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                  // 5: digital alarm
  { 1800, 1800, 1800, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                      // 6: radar
  { 523, 523, 659, 659, 784, 784, 1047, 1047, 0, 0, 0, 0, 0, 0, 0, 0 },                             // 7: marimba
  { 1568, 0, 2093, 0, 1760, 0, 2349, 0, 1568, 0, 0, 0, 0, 0, 0, 0 },                                // 8: chimes
  { 1000, 1000, 1500, 1500, 1000, 1000, 1500, 1500, 1000, 1000, 1500, 1500, 1000, 1000, 1500, 1500 },  // 9: emergency
  { 392, 392, 392, 392, 523, 523, 523, 523, 659, 659, 659, 659, 0, 0, 0, 0 },                       // 10: soft wake-up
  { 523, 587, 659, 698, 784, 880, 988, 1047, 1047, 988, 880, 784, 698, 659, 587, 523 },             // 11: scale
  { 523, 523, 0, 523, 0, 659, 659, 784, 784, 784, 784, 0, 0, 0, 0, 0 }                              // 12: fanfare
};
inline uint8_t alMelOf(int idx) { return (idx >= 0 && idx < AL_MAX && al2.mel[idx] <= AL_SND_MAX) ? al2.mel[idx] : 0; }  // sound of an entry
inline uint16_t alMelNote(int mel, int step) { return alBzToneOn ? AL_MEL[mel][step] : AL_RHY[mel][step]; }
// [V57] SOS in Morse code (... --- ...), unit = SOS_UNIT_MS: dot 1, dash 3, gap in a letter 1, gap between letters 3, pause before the repetition 7 (= 34 units of SOS_UNIT_MS = 90 ms, 3.06 s).
// "1" = tone / buzzer on, "0" = silence. ACTIVE buzzer: on / off. PASSIVE buzzer: tone of AL_SOS_HZ (volume setting applies).
#define AL_SND_SOS 13
#define AL_SOS_HZ 2000
static const char AL_SOS[] = "1010100011101110111000101010000000";
#define SOS_UNIT_MS 90UL  // [V57] unit of the SOS: 34 units = 3.06 s per cycle (the other sounds / patterns use steps of 125 ms)
inline unsigned long alSndUnit(int mel) { return mel == AL_SND_SOS ? SOS_UNIT_MS : 125UL; }
inline int alSndLen(int mel) { return mel == AL_SND_SOS ? (int)(sizeof(AL_SOS) - 1) : 16; }  // [V57] steps of 125 ms of one cycle of the sound
inline uint16_t alSndNote(int mel, int step16) {  // [V56] note of the sound at step 0..15 (125 ms); the old sounds have 8 steps of 250 ms. [V57] SOS: step 0..33
  if (mel == AL_SND_SOS) {
    const int n = alSndLen(mel);
    if (step16 < 0 || step16 >= n) step16 %= n;
    const bool on = (AL_SOS[step16] == '1');
    return on ? (alBzToneOn ? (uint16_t)AL_SOS_HZ : (uint16_t)1) : (uint16_t)0;
  }
  if (mel >= 0 && mel <= 3) return alMelNote(mel, step16 >> 1);
  if (mel >= 5 && mel <= 12) {  // [V57] (AL_SND_MAX is now 13 = SOS, handled above)
    uint16_t f = AL_SND2[mel - 5][step16];
    return alBzToneOn ? f : (f ? 1 : 0);
  }
  return 0;
}

bool alBzPinOk(int p) {
  return validPin(p) && p != hw.ledPin && p != hw.sdaPin && p != hw.sclPin && p != al2.btnPin && p != vbCfg.pin;  // [V55] not the pin of the vibrator either
}

bool vbPinOk(int p) {  // [V55]
  return validPin(p) && p != hw.ledPin && p != hw.sdaPin && p != hw.sclPin && p != al2.btnPin && p != al2.bzPin;
}

void alBzNote(unsigned freq) {  // 0 = silence
  if (alBzPin < 0) return;
  if (alBzToneOn) {
    const unsigned vol = vbCfg.bzVol;  // [V56] 5..100 %: below 100 the duty cycle of the tone is reduced (max = 50 %); the effect depends on the buzzer
#if defined(ESP32)
    if (vol >= 100 || freq == 0) {
#if defined(AL_LEDC_V3)
      ledcWriteTone(alBzPin, freq);
#else
      ledcWriteTone(AL_BZ_CH, freq);
#endif
    } else {
      uint32_t duty = (512UL * vol * vol) / 10000UL;  // 10 bit resolution, 512 = 50 %
      if (duty < 1) duty = 1;
#if defined(AL_LEDC_V3)
      ledcChangeFrequency(alBzPin, freq, 10);
      ledcWrite(alBzPin, duty);
#else
      ledcSetup(AL_BZ_CH, freq, 10);
      ledcWrite(AL_BZ_CH, duty);
#endif
    }
#else
#if defined(AL_HAS_WAVEFORM)
    if (freq && vol < 100) {
      uint32_t per = 1000000UL / freq, hi = (per * vol * vol) / 20000UL;  // high time = 50 % * (vol / 100)^2 of the period
      if (hi < 2) hi = 2;
      if (hi >= per) hi = per - 1;
      startWaveform(alBzPin, hi, per - hi, 0);
    } else
#endif
    if (freq) tone(alBzPin, freq);
    else noTone(alBzPin);
#endif
  } else {
    digitalWrite(alBzPin, freq ? HIGH : LOW);
  }
}

void alBzRelease() {
  if (alBzPin < 0) return;
  if (alBzToneOn) {
    alBzNote(0);
#if defined(ESP32)
#if defined(AL_LEDC_V3)
    ledcDetach(alBzPin);
#else
    ledcDetachPin(alBzPin);
#endif
#endif
    alBzToneOn = false;
  }
  pinMode(alBzPin, OUTPUT);
  digitalWrite(alBzPin, LOW);
  alBzPin = -1;
}

void alBzInit() {  // (re)prepares the buzzer pin after the start or a change on the web page (on / off, pin, type)
  int want = (al2.bzOn && al2.bzPin >= 0 && alBzPinOk(al2.bzPin)) ? al2.bzPin : -1;
  bool wantTone = (al2.bzType == 1);
  if (want == alBzPin && (want < 0 || wantTone == alBzToneOn)) return;
  alBzRelease();
  if (want < 0) return;
  alBzPin = want;
  pinMode(alBzPin, OUTPUT);
  digitalWrite(alBzPin, LOW);
  if (wantTone) {
#if defined(ESP32)
#if defined(AL_LEDC_V3)
    ledcAttach(alBzPin, 2000, 10);
#else
    ledcSetup(AL_BZ_CH, 2000, 10);
    ledcAttachPin(alBzPin, AL_BZ_CH);
#endif
#endif
    alBzToneOn = true;
  }
}

void alBeep(bool on) {  // short beeps of a reminder
  alBzNote(on ? 2400 : 0);
}

// [V55] Vibrator: independent of the buzzer (own pin, own switch, own pattern). [V56] strength by PWM (10..100 %), 12 patterns of 16 steps of 125 ms.
#define AL_VB_CH 6  // ESP32 core 2.x: LEDC channel of the vibrator
#define VB_STEP_MS 125UL
// One character per step of 125 ms: strength 0 (off) .. 4 (full). The real strength is vbCfg.pow * level / 4.
static const char* const VB_PAT[VB_NPAT] = {
  "4400440044000000",  // 0: triple pulse
  "4444444444444444",  // 1: continuous
  "4444440044000000",  // 2: long - short
  "4400440044004400",  // 3: fast
  "4404400044044000",  // 4: heartbeat
  "4000400040004000",  // 5: staccato
  "4000004004004044",  // 6: acceleration
  "1111222233334444",  // 7: crescendo
  "1234432112344321",  // 8: wave
  "4000300020010000",  // 9: bounce
  "2222000022220000",  // 10: soft pulse
  "4040000040400000",  // 11: double tap
  "4040400044404440444000404040000000"  // 12: [V57] SOS in Morse code (... --- ...), 34 units of 90 ms = 3.06 s: dot 1, dash 3 (full strength)
};
inline int alVbPatOf(int idx) {  // [V57] vibration of an entry: pattern 0..VB_NPAT-1, VB_NPAT = none
  if (idx < 0 || idx >= AL_MAX) return vbCfg.pat;
  const uint8_t v = vbCfg.ep[idx];
  return v <= VB_NPAT ? (int)v : (int)vbCfg.pat;
}
inline int vbPatLen(int pat) { return (int)strlen(VB_PAT[pat]); }
inline unsigned long vbPatUnit(int pat) { return pat == 12 ? SOS_UNIT_MS : VB_STEP_MS; }  // [V57] SOS (12): same unit as the buzzer (90 ms) = 3.06 s per cycle

void vbDrive(int pct) {  // 0..100 % of the full strength (PWM; ESP8266: waveform generator)
  if (vbPin < 0) return;
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
#if defined(ESP32)
  const uint32_t duty = (uint32_t)pct * 255UL / 100UL;
#if defined(AL_LEDC_V3)
  ledcWrite(vbPin, duty);
#else
  ledcWrite(AL_VB_CH, duty);
#endif
#else
#if defined(AL_HAS_WAVEFORM)
  if (pct > 0 && pct < 100) {
    startWaveform(vbPin, 5UL * pct, 500UL - 5UL * pct, 0);  // 2 kHz, high time = pct %
    return;
  }
  stopWaveform(vbPin);
  digitalWrite(vbPin, pct >= 100 ? HIGH : LOW);
#else
  digitalWrite(vbPin, pct >= 50 ? HIGH : LOW);  // no PWM available: on / off only
#endif
#endif
}

inline void vbSet(bool on) { vbDrive(on ? 100 : 0); }

void vbRelease() {
  if (vbPin < 0) return;
  vbDrive(0);
#if defined(ESP32)
#if defined(AL_LEDC_V3)
  ledcDetach(vbPin);
#else
  ledcDetachPin(vbPin);
#endif
#endif
  pinMode(vbPin, OUTPUT);
  digitalWrite(vbPin, LOW);
  vbPin = -1;
}

void vbInit() {  // (re)prepares the vibrator pin after the start or a change on the web page (on / off, pin)
  int want = (vbCfg.on && vbCfg.pin >= 0 && vbPinOk(vbCfg.pin)) ? vbCfg.pin : -1;
  if (want == vbPin) return;
  vbRelease();
  if (want < 0) return;
  vbPin = want;
  pinMode(vbPin, OUTPUT);
  digitalWrite(vbPin, LOW);
#if defined(ESP32)
#if defined(AL_LEDC_V3)
  ledcAttach(vbPin, 2000, 8);
#else
  ledcSetup(AL_VB_CH, 2000, 8);
  ledcAttachPin(vbPin, AL_VB_CH);
#endif
  vbDrive(0);
#endif
}

inline int vbLevelPct(int pat, int step) {  // [V57] pattern 0..VB_NPAT-1, step 0..vbPatLen(pat)-1
  return (int)vbCfg.pow * (VB_PAT[pat][step] - '0') / 4; }

void vbTestRun() {  // web page: test of the vibrator = 2 seconds of the chosen pattern
  vbInit();
  if (vbPin < 0) return;
  for (int st = 0, n = vbPatLen(vbCfg.pat); st < n; st++) {  // [V57] 16 steps (2 s); SOS: 34 steps (4.25 s)
    vbDrive(vbLevelPct(vbCfg.pat, st));
    if (!fxWait(vbPatUnit(vbCfg.pat))) break;
  }
  vbDrive(0);
}

void alSoundOff() {  // [V55] end of the sound AND of the vibration of an alarm / reminder
  alBzNote(0);
  vbDrive(0);
}

// [FIX] Signal when the deletion of the WiFi data is validated: buzzer beep + vibration, only if the buzzer / the vibrator is switched on and has a pin.
void wifiResetPulse(bool on) {
  alBzInit();  // does nothing when the pin is already prepared
  vbInit();
  if (alBzPin >= 0) alBzNote(on ? 2400 : 0);
  if (vbPin >= 0) vbDrive(on ? (int)vbCfg.pow : 0);
}

uint16_t alBzLastF = 0xFFFF;  // [V56] last note that was sent to the buzzer (the same note is not sent again)

void alBzTick() {  // called from serviceDelay(): sound of the entry (rhythm / melody) + vibration while an alarm rings / a reminder shows its pictures
  if (alBzIdx < 0) return;
  if (alBzPin < 0 && vbPin < 0) return;
  const unsigned long el = millis() - alRingT0;  // [V57] buzzer and vibrator each have their own unit (125 ms, SOS: 90 ms) and cycle length (16 steps, SOS: 34)
  const uint8_t mel = alMelOf(alBzIdx);
  const int sb = (int)((el / alSndUnit(mel)) % (unsigned long)alSndLen(mel));
  const int vp = alVbPatOf(alBzIdx);  // [V57] vibration of THIS entry (VB_NPAT = none)
  const bool vOn = (vp < VB_NPAT);
  const int sv = vOn ? (int)((el / vbPatUnit(vp)) % (unsigned long)vbPatLen(vp)) : 0;
  const int key = sb * 64 + sv;  // changes whenever the buzzer or the vibrator reaches a new step
  if (key == alBzStep) return;
  if (alBzStep == -1) alBzLastF = 0xFFFF;  // a new ring: send the first note in any case
  alBzStep = key;
  if (alBzPin >= 0 && mel != 4) {  // 4 = silent buzzer ...
    const uint16_t f = alSndNote(mel, sb);
    if (f != alBzLastF) { alBzLastF = f; alBzNote(f); }
  }
  if (vbPin >= 0) vbDrive(vOn ? vbLevelPct(vp, sv) : 0);  // ... the vibrator is independent and still vibrates
}

void alBzTestRun() {  // web page: test of the buzzer = 2 seconds of the chosen rhythm / melody
  alBzInit();
  if (alBzPin < 0) return;
  for (int st = 0, n = alSndLen(al2.bzMel); st < n; st++) {  // [V56] 16 steps of 125 ms ([V57] SOS: 34 steps)
    alBzNote(alSndNote(al2.bzMel, st));
    if (!fxWait(alSndUnit(al2.bzMel))) break;
  }
  alBzNote(0);
}

// ---------------------------------------------------------------------------------------------------------------------------------
// Pictures of a ringing alarm / reminder: the bell and the time are drawn in the SAME block (7 x 10 LEDs), centred.
// ---------------------------------------------------------------------------------------------------------------------------------
#define AL_TOP16 4  // 16 x 16: first matrix row of the 10-line block (the words ALARME / RAPPEL are on row 2, the A on row 14)
inline int alNumX() { return (txtCols() - 7) / 2; }  // first text column of the 7 column wide block: centred

int alLed(int x, int line) {  // column of the text window, line 0..9 from the top of the block -> LED number (-1 = outside)
  if (x < 0 || x >= txtCols() || line < 0 || line > 9) return -1;
  if (plate16()) return p16(AL_TOP16 + line, x + PLATE16_X0);
  return ledXY(x, 9 - line);
}

void alDrawNum(const char* s, int x, int line, uint32_t col) {  // two digits of the 3 x 5 font, line = first line of the block
  for (; *s; s++, x += 4) {
    if (*s < '0' || *s > '9') continue;
    for (int r = 0; r < 5; r++)
      for (int c = 0; c < 3; c++)
        if (TXT_FONT3X5[*s - '0'][r] & (4 >> c)) {
          int led = alLed(x + c, line + r);
          if (led >= 0) setPx(led, col);
        }
  }
}

static const char AL_BELL7[] PROGMEM = "...Y.....YYY...YYYYY..YYYYY..YYYYY..YYYYY.YYYYYYYYYYYYYY.........OOO..";  // bell 7 x 10 (same block as the time), colours as iconColor()

void alPaintBell(int dx) {  // [V36] dx = 0 / 1: the bell alternates between the two columns around the true centre (the block is 7 wide, the window 14 / 11 wide)
  int x0 = alNumX() + dx;
  for (int r = 0; r < 10; r++)
    for (int c = 0; c < 7; c++) {
      char ch = (char)pgm_read_byte(AL_BELL7 + r * 7 + c);
      if (ch == '.') continue;
      int led = alLed(x0 + c, r);
      if (led >= 0) setPx(led, iconColor(ch));
    }
}

// [V35] Colour of the time / of the text of a ringing alarm: 0 = default (orange), 1 green, 2 red, 3 blue, 4 white, 5 purple, 6 = colour of the clock, 7 = own colour
uint32_t alColor(uint8_t mode, uint8_t r, uint8_t g, uint8_t b) {
  switch (mode) {
    case 1: return pixels.Color(0, 200, 0);
    case 2: return pixels.Color(220, 0, 0);
    case 3: return pixels.Color(0, 80, 255);
    case 4: return pixels.Color(200, 200, 200);
    case 5: return pixels.Color(160, 0, 220);
    case 6: return pixels.Color(redVal, greenVal, blueVal);
    case 7: return pixels.Color(r, g, b);
    default: return pixels.Color(255, 150, 0);
  }
}
uint32_t alTextColor() { return alColor(al2.xMode, al2.xR, al2.xG, al2.xB); }

void alPaintTime(int idx, int tick) {  // hours over minutes. [V36] tick 0: hours left / minutes one column to the right, tick 1: the other way round (flip)
  char hh[4], mm[4];
  snprintf(hh, sizeof(hh), "%02d", alCfg.e[idx].h);
  snprintf(mm, sizeof(mm), "%02d", alCfg.e[idx].m);
  int x0 = alNumX();
  const int xh = x0 + tick, xm = x0 + 1 - tick;
  // [V36] hours and minutes have their OWN colour (hours: 0 = orange; minutes: 0 = grey; 1..7 as for the text)
  uint32_t hc = alColor(al2.tMode, al2.tR, al2.tG, al2.tB);
  uint32_t mc = (al2.mMode == 0) ? pixels.Color(110, 110, 110) : alColor(al2.mMode, al2.mR, al2.mG, al2.mB);
  // [V38] "colour of the clock" (mode 6) in a rainbow mode: every digit its own colour (hours 0 / 1, minutes 2 / 3), new colours every minute
  const bool rbOn = (switchRainBow == 1) || xmasTimeOn();  // [FORK] also the Christmas colour of the time
  char d[2] = { 0, 0 };
  if (rbOn && al2.tMode == 6) {
    d[0] = hh[0]; alDrawNum(d, xh, 0, tmrUnitColor(0));
    d[0] = hh[1]; alDrawNum(d, xh + 4, 0, tmrUnitColor(colPerLetter() ? 1 : 0));
  } else alDrawNum(hh, xh, 0, hc);
  if (rbOn && al2.mMode == 6) {
    d[0] = mm[0]; alDrawNum(d, xm, 5, tmrUnitColor(colPerLetter() ? 2 : 1));
    d[0] = mm[1]; alDrawNum(d, xm + 4, 5, tmrUnitColor(colPerLetter() ? 3 : 1));
  } else alDrawNum(mm, xm, 5, mc);
}

// One picture: phase 0 = bell, 1 = time of the entry (same place). 16 x 16: the word ALARME (reminder: RAPPEL) blinks (lit) above the steady
// bell / time. 11 x 11 plate (no word): the bell / time itself blinks.
void alFrame(int idx, int phase, bool lit, int k) {  // [V36] k = step of 250 ms: every 500 ms the bell moves one column / hours and minutes flip
  dunkel();
  if (plate16() || lit) {
    const int tick = (k / 2) % 2;
    if (phase == 0) alPaintBell(tick);
    else alPaintTime(idx, tick);
  }
  if (plate16() && lit) {
    XmasTextScope xmasWord;  // [FORK] Christmas colour of the time: the blinking word follows it
    // [V46] rainbow: every word its own colour (ALARME and RAPPEL differ), "per letter": every letter its own colour (same logic as INFO / MESSAGE)
    int u = frWordUnits(frW(alCfg.e[idx].kind ? W_RAPPEL : W_ALARME), 20);
    if (alAgain && !alCfg.e[idx].kind) frWordUnits(frW(W_RAPPEL), u);  // [V36] rings again after a snooze: RAPPEL blinks too
  }
  showLimited();
}

// Text that scrolls: the own text of the entry (empty: the word of the language). [V35] The option "time + text + time" was removed: the text alternates with the
// bell / time pictures of the ringing alarm instead.
String alMsg(int idx) {
  return alCfg.e[idx].txt[0] ? String(alCfg.e[idx].txt) : String(alCfg.e[idx].kind ? alWord() : alAlarmWord());
}

void alButton() {  // called from checkResetButton() while an alarm rings
  if (!buttonEnabled) return;
  bool pressed = (digitalRead(al2.btnPin) == LOW);
  unsigned long now = millis();
  if (pressed && !alBtnDown) {
    alBtnDown = true;
    alBtnT0 = now;
    alBtnLongDone = false;
    alBtnIsSecond = (alBtnPendT != 0 && now - alBtnPendT < AL_DBL_MS);  // [V51] second press of a double press
  } else if (pressed && alBtnDown && !alBtnLongDone && now - alBtnT0 >= 1000UL) {  // [V57] held 1 s: stop AT ONCE, no need to release the button
    alBtnLongDone = true;
    alBtnWaitRel = true;
    alStopReq = true;
    alBtnPendT = 0;
  } else if (!pressed && alBtnDown) {
    alBtnDown = false;
    unsigned long held = now - alBtnT0;
    if (alBtnLongDone) {                           // [V57] the stop was already done at 1 s
      alBtnLongDone = false;
      alBtnPendT = 0;
    } else if (held >= 1000UL) {                   // held 1 s or more: stop (safety net)
      alStopReq = true;
      alBtnPendT = 0;
    } else if (held >= 30UL) {
      if (alBtnIsSecond) {                         // [V51] double press: stop and cancel the recall, no snooze
        alDblReq = true;
        alStopReq = true;
        alBtnPendT = 0;
      } else {
        alBtnPendT = now | 1;                      // [V51] first short press: the snooze waits AL_DBL_MS to see whether a second press follows
      }
    }
    alBtnIsSecond = false;
  } else if (!pressed && !alBtnDown && alBtnPendT != 0 && now - alBtnPendT >= AL_DBL_MS) {
    alBtnPendT = 0;                                // [V51] no second press: normal short press = snooze
    alSnoozeReq = true;
  }
}

void alRingRun(int idx, bool once = false) {  // blocking: rings until stop / snooze / the ringing time is over. [V36] once = test: ONE cycle (bell, time, text once)
  alRing = idx;
  alStopReq = false;
  alSnoozeReq = false;
  if (!alAgain) alAutoCnt = 0;  // [V36] a new alarm (not the return of a snooze): the count of automatic snoozes starts again
  alBtnDown = buttonEnabled && (digitalRead(al2.btnPin) == LOW);
  alBtnT0 = millis();
  alBtnPendT = 0; alBtnIsSecond = false; alDblReq = false; alBtnLongDone = false;  // [V51] [V57]
  unsigned long t0 = millis(), ringMs = (unsigned long)alCfg.ring * 1000UL;
  alRingT0 = t0;
  alBzStep = -1;
  alBzIdx = idx;  // [V35] sound of this entry
  bool scroll = alCfg.e[idx].txt[0] != 0;  // an own text alternates with the bell / time pictures while the alarm rings
  String msg = scroll ? alMsg(idx) : String();
  int k = 0;
  while (!alStopReq && !alSnoozeReq && millis() - t0 < ringMs) {
    alFrame(idx, (k / 8) % 2, (k % 2) == 0, k);  // bell 2 s, time 2 s; the word (or on the 11 x 11 plate the picture) blinks at 2 Hz
    if (!fxWait(250)) break;
    k++;
    if (k % 16 == 0 && !alStopReq && !alSnoozeReq) {  // after bell + time: the text once (the word keeps blinking), then bell + time again ...
      if (scroll) { alScrollWord = alCfg.e[idx].kind ? W_RAPPEL : W_ALARME; scrollMsg(msg.c_str(), false, alTextColor(), 75); alScrollWord = -1; }
      if (once) break;  // [V36] test: one cycle only
    }
  }
  // [V36] AUTOMATIC SNOOZE: if nobody stopped / snoozed the alarm and the ringing time is over, it is snoozed by itself (it used to stop by itself)
  const bool autoSnz = !once && !alStopReq && !alSnoozeReq && !playActive && (millis() - t0 >= ringMs) && alAutoCnt < AL_AUTO_MAX;  // [V36] at most AL_AUTO_MAX (3) times, then it stops by itself
  alBzIdx = -1;
  alSoundOff();  // [V55] buzzer + vibrator
  alRing = -1;
  dunkel();
  showLimited();
  if (alDblReq) {  // [V51] double press: the recall (snooze) is cancelled, RAPPEL + NOK
    alDblReq = false;
    alSnoozeIdx = -1;
    alAutoCnt = 0;
    flashSaveOk(false, 4);
  } else if ((alSnoozeReq || autoSnz) && !once) {  // [V36] a test is never snoozed
    alSnoozeIdx = idx;
    alSnoozeUntil = millis() + (unsigned long)alCfg.snooze * 60000UL;
    if (autoSnz) alAutoCnt++;
    else alAutoCnt = 0;  // somebody snoozed it by hand: the count starts again
    if (alSnoozeReq) flashSaveOk(false, alCfg.e[idx].kind ? 2 : 3);  // short confirmation (button / web page), [FIX] ALARME + RAPPEL + OK: the alarm rings again after the snooze time (the A blinks meanwhile)
  } else {
    alSnoozeIdx = -1;
  }
}

void alRemind(int idx, bool once = false) {  // reminder, twice (once = test: one time): the sound of the entry + bell / time with the blinking word RAPPEL (16 x 16) for 4 s, then the text once
  String msg = alMsg(idx);
  alRing = idx;  // [V36] the entry is "ringing" like an alarm: the button of the clock (short = stop, 1 s = stop) and the web page (stop) end the reminder
  alStopReq = false;
  alSnoozeReq = false;
  alBtnDown = buttonEnabled && (digitalRead(al2.btnPin) == LOW);
  alBtnT0 = millis();
  alBtnPendT = 0; alBtnIsSecond = false; alDblReq = false; alBtnLongDone = false;  // [V51] [V57]
  for (int rep = 0; rep < (once ? 1 : 2); rep++) {
    alRingT0 = millis();
    alBzStep = -1;
    alBzIdx = idx;
    bool ok = true;
    for (int k = 0; k < 16; k++) {  // 4 s: bell 2 s, time 2 s
      alFrame(idx, k / 8, (k % 2) == 0, k);
      if (!fxWait(250)) { ok = false; break; }
    }
    if (!ok) { alBzIdx = -1; alSoundOff(); }  // [V51] the sound only stops here if the reminder was interrupted; otherwise it keeps playing while the text scrolls
    dunkel();
    showLimited();
    if (!ok) break;
    alScrollWord = alCfg.e[idx].kind ? W_RAPPEL : W_ALARME;
    scrollMsg(msg.c_str(), false, alTextColor(), 75);
    alScrollWord = -1;
    alBzIdx = -1;  // [V51] sound off after the text
    alSoundOff();  // [V55] buzzer + vibrator
    if (alStopReq || alSnoozeReq || playActive) break;  // stopped during the text
  }
  const bool snz = alSnoozeReq && !once && !alDblReq;  // [V36] short press = snooze (like an alarm), hold 1 s / web page = stop
  const bool dbl = alDblReq;  // [V51] double press: cancel the recall
  alDblReq = false;
  alBzIdx = -1;
  alSoundOff();  // [V55] buzzer + vibrator
  alRing = -1;
  alStopReq = false;
  alSnoozeReq = false;
  dunkel();
  showLimited();
  if (dbl) {  // [V51] RAPPEL + NOK
    alSnoozeIdx = -1;
    alAutoCnt = 0;
    flashSaveOk(false, 4);
  } else if (snz) {
    alSnoozeIdx = idx;
    alSnoozeUntil = millis() + (unsigned long)alCfg.snooze * 60000UL;
    flashSaveOk(false, 2);  // short confirmation (RAPPEL + OK), the reminder comes again after the snooze time (the R blinks meanwhile)
  } else {
    alSnoozeIdx = -1;
  }
}

void alFire(int i, bool real) {  // real = false: test from the web page (a once-only alarm stays armed)
  if (i < 0 || i >= alCfg.n) return;
  Serial.printf("Alarm %d: %02d:%02d, %s%s\n", i + 1, alCfg.e[i].h, alCfg.e[i].m, alCfg.e[i].kind ? "reminder" : "alarm", real ? "" : " (test)");
  if (real && alCfg.e[i].days == 0) {  // once: it switches itself off
    alCfg.e[i].on = 0;
    alWrite();
  }
  if (alCfg.e[i].kind == 1) alRemind(i, !real);  // [V36] test (real = false): one cycle only
  else alRingRun(i, !real);
}

// [V57] LIVE TEST of the buzzer / vibrator: the web page sends the values on screen with the test command (nothing is saved). -1 = not sent: the saved setting is used.
int tstBzType = -1, tstBzMel = -1, tstBzVol = -1;  // buzzer: type 0 / 1, sound, volume of a passive buzzer
int tstVbPat = -1, tstVbPow = -1;                  // vibrator: pattern, strength

void alTick() {  // called from loop()
  if (alBzTestReq) {  // [V34] test of the buzzer from the web page
    alBzTestReq = false;
    const uint8_t oOn = al2.bzOn, oType = al2.bzType, oMel = al2.bzMel, oVol = vbCfg.bzVol;  // [V57] values on screen only for the test, then back to the saved ones
    al2.bzOn = 1;
    if (tstBzType == 0 || tstBzType == 1) al2.bzType = (uint8_t)tstBzType;
    if (alSndOk(tstBzMel)) al2.bzMel = (uint8_t)tstBzMel;
    if (tstBzVol >= 5 && tstBzVol <= 100) vbCfg.bzVol = (uint8_t)tstBzVol;
    tstBzType = tstBzMel = tstBzVol = -1;
    alBzTestRun();
    al2.bzOn = oOn; al2.bzType = oType; al2.bzMel = oMel; vbCfg.bzVol = oVol;
    alBzInit();  // pin back to the saved state (type / on / off)
    return;
  }
  if (vbTestReq) {  // [V55] test of the vibrator from the web page
    vbTestReq = false;
    const uint8_t oOn = vbCfg.on, oPat = vbCfg.pat, oPow = vbCfg.pow;  // [V57] values on screen only for the test
    vbCfg.on = 1;
    if (tstVbPat >= 0 && tstVbPat < VB_NPAT) vbCfg.pat = (uint8_t)tstVbPat;
    if (tstVbPow >= 10 && tstVbPow <= 100) vbCfg.pow = (uint8_t)tstVbPow;
    tstVbPat = tstVbPow = -1;
    vbTestRun();
    vbCfg.on = oOn; vbCfg.pat = oPat; vbCfg.pow = oPow;
    vbInit();
    return;
  }
  if (!timeValid) return;
  if (alTestIdx >= 0) {
    int i = alTestIdx;
    alTestIdx = -1;
    alFire(i, false);
    return;
  }
  if (alSnoozeIdx >= 0 && (long)(millis() - alSnoozeUntil) >= 0) {  // end of a snooze: rings again
    int i = alSnoozeIdx;
    alSnoozeIdx = -1;
    alAgain = true;  // [V36] rings again after a snooze: RAPPEL blinks besides ALARME
    alFire(i, true);
    alAgain = false;
    return;
  }
  int dayKey = iMonth * 32 + iDay, mod = iHour * 60 + iMinute;
  if (dayKey == alLastDay && mod == alLastMod) return;  // this minute was already checked
  bool first = (alLastDay < 0);
  // minutes that were skipped while the clock was busy (a text, an alarm that rang for a minute ...): up to 5 minutes of the same day are caught up
  int lo = (dayKey == alLastDay && mod > alLastMod && mod - alLastMod <= 5) ? alLastMod + 1 : mod;
  alLastDay = dayKey;
  alLastMod = mod;
  if (first) return;  // right after the start: nothing is missed, nothing rings twice
  int wd = (iWeekDay + 6) % 7;  // tm_wday: 0 = Sunday -> bit 0 = Monday
  for (int i = 0; i < alCfg.n; i++) {
    int at = alCfg.e[i].h * 60 + alCfg.e[i].m;
    if (!alCfg.e[i].on || at < lo || at > mod) continue;
    if (alCfg.e[i].days && !(alCfg.e[i].days & (1 << wd))) continue;
    alFire(i, true);
  }
}

// /api/alarm?key=KEY&cmd=stop | snooze | test&i=0..7 | on&i=0..7 | off&i=0..7   (GET or POST, like /api/timer)
void handleApiAlarm() {
  if (!authOrToken()) return;
  String cmd = server.arg("cmd");
  int i = server.hasArg("i") ? server.arg("i").toInt() : -1;
  if (!cmd.length() && server.arg("plain").length()) {
    JsonDocument d;
    if (!deserializeJson(d, server.arg("plain"))) {
      cmd = d["cmd"] | "";
      if (!d["i"].isNull()) i = d["i"] | -1;
      // [V57] live test: values of the page (not saved)
      tstBzType = d["type"].isNull() ? -1 : (int)(d["type"] | -1);
      tstBzMel = d["mel"].isNull() ? -1 : (int)(d["mel"] | -1);
      tstBzVol = d["vol"].isNull() ? -1 : (int)(d["vol"] | -1);
      tstVbPat = d["pat"].isNull() ? -1 : (int)(d["pat"] | -1);
      tstVbPow = d["pow"].isNull() ? -1 : (int)(d["pow"] | -1);
    }
  }
  if (cmd == "stop") {  // also cancels a waiting snooze
    alStopReq = true;
    alSnoozeIdx = -1;
    return sendOk();
  }
  if (cmd == "snooze") {
    if (alRing >= 0) alSnoozeReq = true;
    return sendOk();
  }
  if (cmd == "buzz") {  // [V34] test of the buzzer (2 s of the chosen rhythm / melody)
    alBzTestReq = true;
    return sendOk();
  }
  if (cmd == "vib") {  // [V55] test of the vibrator (2 s of the chosen pattern)
    vbTestReq = true;
    return sendOk();
  }
  if (cmd == "test" || cmd == "on" || cmd == "off") {
    if (i < 0 || i >= alCfg.n) return sendError(400, "i");
    if (cmd == "test") {
      alTestIdx = i;
    } else {
      alCfg.e[i].on = (cmd == "on") ? 1 : 0;
      alWrite();
    }
    return sendOk();
  }
  sendError(400, "cmd");
}


void setupResetButton() {
  // The pin must exist and must not be one of the pins configured on the configuration page (LED strip, RTC):
  buttonDown = false;
  buttonCorners = 0;
  buttonEnabled = (al2.btnPin >= 0) && validPin(al2.btnPin) && btnPinAllowed(al2.btnPin) && al2.btnPin != hw.ledPin && al2.btnPin != hw.sdaPin && al2.btnPin != hw.sclPin && al2.btnPin != al2.bzPin && al2.btnPin != vbCfg.pin;  // [V55] not the vibrator pin either. [V36] pin from the web page (default BUTTON_PIN)
  if (buttonEnabled) {
    pinMode(al2.btnPin, INPUT_PULLUP);
    Serial.println("WiFi reset button: pin " + String(al2.btnPin) + ", hold " + String(BUTTON_HOLD_MS / 1000) + " s to reset the WiFi");
  } else {
    Serial.println(F("WiFi reset button: switched off (BUTTON_PIN not set or used for the LEDs / RTC)"));
  }
}

// [FIX] French 16 x 16 plate: while the button is HELD (before the WiFi reset starts) the clock is ERASED and RESET CONFIG WIFI blinks as a warning,
// next to the growing corner LEDs. When the button is released early, the main loop draws the clock again.
// [FIX] 16 x 16: as soon as the first corner LED is lit, this function TAKES OVER the display until the button is released (or the reset starts):
// nothing else (main loop, ambient effects, brightness) can repaint the clock meanwhile. The clock is erased, RESET CONFIG WIFI blinks in ORANGE.
void wifiResetPulse(bool on);  // buzzer + vibrator, defined behind the alarm code
static void holdWarning16() {
  const uint32_t orange = pixels.Color(255, 60, 0);
  const FrWord ws[3] = { frW(W_RESET), frW(W_CONFIG), frW(W_WIFI) };
  int lastCorners = -1, lastPhase = -1;
  // [FIX] buzzer + vibrator: every new corner LED gives that many beeps (corner 1 = 1 beep ... corner 4 = 4 beeps), then the 5 pulses of the validation.
  // The beeps are short enough to fit in one step of BUTTON_HOLD_MS / 5 (max. 100 ms on / 100 ms off).
  unsigned long beepUnit = (BUTTON_HOLD_MS / 5) * 9UL / 80UL;
  if (beepUnit > 100UL) beepUnit = 100UL;
  if (beepUnit < 25UL) beepUnit = 25UL;
  int beepCount = 0;
  unsigned long beepStart = 0;
  bool beepOn = false;
  while (digitalRead(al2.btnPin) == LOW && alRing < 0) {
    unsigned long held = millis() - buttonDownSince;
    if (beepCount > 0) {  // beeps of the last corner LED
      unsigned long idx = (millis() - beepStart) / beepUnit;
      bool want = idx < (unsigned long)(2 * beepCount) && (idx % 2UL) == 0UL;
      if (want != beepOn) { beepOn = want; wifiResetPulse(beepOn); }
      if (idx >= (unsigned long)(2 * beepCount)) beepCount = 0;
    }
    if (held >= BUTTON_HOLD_MS) {  // held long enough: reset the WiFi (does not return, the clock restarts)
      if (beepOn) wifiResetPulse(false);
      buttonDown = false;
      Serial.println("WiFi reset button held for " + String(BUTTON_HOLD_MS / 1000) + " s - resetting the WiFi...");
      ClockWifiReset();
      return;
    }
    int corners = (int)(held / (BUTTON_HOLD_MS / 5));
    if (corners > 4) corners = 4;
    int phase = (int)((held / 250UL) & 1UL);
    if (corners != lastCorners && corners > 0) {  // a new corner LED: start its beeps
      beepCount = corners;
      beepStart = millis();
    }
    if (corners != lastCorners || phase != lastPhase) {
      lastCorners = corners;
      lastPhase = phase;
      dunkel();
      for (int i = 0; i < corners; i++) setLED(minLed(i), minLed(i), 1);  // minute LEDs
      if (phase == 0)
        for (int k = 0; k < 3; k++)
          for (int c = ws[k].c0; c <= ws[k].c1; c++) setPx(p16(ws[k].row, c), orange);
      showLimited();
    }
    ESP_WDT_FEED();
    delay(5);
  }
  if (beepOn) wifiResetPulse(false);  // released early: buzzer + vibrator off
  buttonDown = false;  // released early (or an alarm started): the main loop draws the clock again
  buttonCorners = 0;
  alIdleRelT = 0;
}

void checkResetButton() {  // Called every ~5 ms from serviceDelay()
  if (!buttonEnabled) return;
  if (alRing >= 0) {  // [V34] an alarm rings: the button snoozes (short) / stops (1 s) it and does NOT start the WiFi reset
    alButton();
    return;
  }
  if (alBtnWaitRel) {  // [V57] the alarm was stopped by holding the button: ignore it until it is released (no WiFi reset countdown, no snooze check)
    if (digitalRead(al2.btnPin) == LOW) return;
    alBtnWaitRel = false;
    buttonDown = false;
    buttonCorners = 0;
    return;
  }
  if (digitalRead(al2.btnPin) == HIGH) {  // not pressed (pull-up). A released button cancels everything:
    if (buttonDown && alSnoozeIdx >= 0) {  // [V51] a recall (snooze) is waiting: two short presses within AL_DBL_MS cancel it, RAPPEL + NOK
      unsigned long nowR = millis(), heldR = nowR - buttonDownSince;
      if (heldR >= 30UL && heldR < 600UL) {
        if (alIdleRelT != 0 && nowR - alIdleRelT < AL_DBL_MS) {
          alIdleRelT = 0;
          alSnoozeIdx = -1;
          alAutoCnt = 0;
          buttonDown = false;
          buttonCorners = 0;
          flashSaveOk(false, 4);
          return;
        }
        alIdleRelT = nowR | 1;
      } else alIdleRelT = 0;
    } else if (buttonDown) alIdleRelT = 0;
    buttonDown = false;
    buttonCorners = 0;
    return;
  }
  unsigned long now = millis();
  if (!buttonDown) {  // button just pressed
    buttonDown = true;
    buttonDownSince = now;
    buttonCorners = 0;
    return;
  }
  unsigned long held = now - buttonDownSince;
  if (held >= BUTTON_HOLD_MS) {  // held long enough: reset the WiFi (does not return, the clock restarts)
    buttonDown = false;
    Serial.println("WiFi reset button held for " + String(BUTTON_HOLD_MS / 1000) + " s - resetting the WiFi...");
    ClockWifiReset();
    return;
  }
  // Warning while holding: one more corner LED every BUTTON_HOLD_MS / 5 (the main loop redraws the display, so refresh it every 200 ms)
  int corners = (int)(held / (BUTTON_HOLD_MS / 5));
  if (corners > 4) corners = 4;
  if (corners > 0 && plate16()) {  // [FIX] the warning takes over the display
    holdWarning16();
    return;
  }
  if (corners > 0 && (corners != buttonCorners || now - buttonLastShow > 100)) {
    buttonCorners = corners;
    buttonLastShow = now;
    if (plate16()) dunkel();  // [FIX] the clock is erased while the button is held
    for (int i = 0; i < corners; i++) setLED(minLed(i), minLed(i), 1);  // minute LEDs
    if (plate16()) {  // [FIX] RESET CONFIG WIFI blinks (2 Hz) while the button is held: the WiFi reset is about to start
      if (((held / 250UL) & 1UL) == 0) {  // "on" phase, "off" phase = only the corner LEDs
        const uint32_t orange = pixels.Color(255, 60, 0);  // same orange as RESET at the end of the update
        const FrWord ws[3] = { frW(W_RESET), frW(W_CONFIG), frW(W_WIFI) };
        for (int k = 0; k < 3; k++)
          for (int c = ws[k].c0; c <= ws[k].c1; c++) setPx(p16(ws[k].row, c), orange);
      }
    }
    showLimited();
  }
}


// ###########################################################################################################################################
// # RainBow variant 1 - color of a word:
// ###########################################################################################################################################
// The words of the time get random colors, new every minute. The colors come from rainbowSeed and the number of the word,
// so they stay the same during the minute and the configuration page can show the same colors (same calculation there).
// Of 8 random colors the one that differs most from the words before is used, so f.e. ES and IST never look alike.
uint32_t rainbowRandom(uint32_t n) {
  uint32_t h = rainbowSeed ^ (n * 0x9E3779B9UL);
  h ^= h >> 16;
  h *= 0x85EBCA6BUL;
  h ^= h >> 13;
  h *= 0xC2B2AE35UL;
  h ^= h >> 16;
  return h;
}

uint16_t rainbowHue(int ledNr) {
  if (rainbowWordNr < 0 || rainbowWordNr >= 16) {  // Not a word of the time (date, IP-address, ...): color by position
    return (uint16_t)(((long)((ledNr * 23L) % NUMPIXELS) * 65536L) / NUMPIXELS);
  }
  uint16_t bestHue = 0;
  long bestDistance = -1;
  for (int attempt = 0; attempt < 8; attempt++) {
    uint16_t hue = rainbowRandom(rainbowWordNr * 8 + attempt) & 0xFFFF;
    long distance = 65536;  // Distance on the color circle to the nearest color used before
    for (int k = 0; k < rainbowWordNr; k++) {
      long d = labs((long)hue - (long)rainbowWordHues[k]);
      if (d > 32768) d = 65536 - d;
      if (d < distance) distance = d;
    }
    if (distance > bestDistance) {
      bestDistance = distance;
      bestHue = hue;
    }
  }
  rainbowWordHues[rainbowWordNr++] = bestHue;
  return bestHue;
}


// ###########################################################################################################################################
// # Actual function, which controls 1/0 of the LED:
// ###########################################################################################################################################
void setLED(int ledNrFrom, int ledNrTo, int switchOn) {
  if (switchOn) {
    if (xmasText && txtUnit >= 0) {  // [FORK] Christmas colour of the DATE: every unit (letter / word, see txtPerLetter()) in the Christmas colour
      if (ledNrFrom > ledNrTo) { int tmp = ledNrFrom; ledNrFrom = ledNrTo; ledNrTo = tmp; }
      const uint32_t color = xmasColorFor(txtUnit);
      for (int i = ledNrFrom; i <= ledNrTo; i++) {
        if ((i >= 0) && (i < NUMPIXELS)) setPx(legacyLedIdx(i), color);
      }
      return;
    }
    if (rainbowWordNr >= 0 && xmasTimeOn()) {  // [FORK] Christmas colour of the words of the time (overrides the normal colour mode)
      if (ledNrFrom > ledNrTo) { int tmp = ledNrFrom; ledNrFrom = ledNrTo; ledNrTo = tmp; }
      int w = xmasWordNr++;
      for (int i = ledNrFrom; i <= ledNrTo; i++) {
        if ((i >= 0) && (i < NUMPIXELS))
          setPx(legacyLedIdx(i), xmasColorFor((xmasTesting() ? xmasTestCfg.unit : xmasCfg.unit) == 1 ? w : i));
      }
      return;
    }
    if (switchRainBow == 1) {  // RainBow effect active: every word in its own color
      if (ledNrFrom > ledNrTo) {
        setLED(ledNrTo, ledNrFrom, switchOn);
      } else {
        if ((ambText || txtUnit >= 0) && rainbowWordNr < 0 && (xt.rbSub == 0 || txtUnit >= 0)) {
          // [V38] Scrolling texts, temperature / humidity digits + unit (all drawn pixel by pixel while ambText is set) in rainbow "per word":
          // ONE colour for the whole text (same colour all the minute, new one every minute like the words) instead of a hue per LED position.
          // txtUnit >= 0: every unit (digit, IP character, INFO ...) its own colour.
          uint32_t color = pixels.gamma32(pixels.ColorHSV((uint16_t)((rainbowRandom(xt.rbSub == 1 ? 555 : 999) + (uint32_t)(txtUnit < 0 ? 0 : txtUnit) * 40503UL) & 0xFFFF)));
          for (int i = ledNrFrom; i <= ledNrTo; i++) {
            if ((i >= 0) && (i < NUMPIXELS)) setPx(legacyLedIdx(i), color);
          }
        } else if (xt.rbSub == 1 && rainbowWordNr >= 0) {
          // [V14 CHANGE 2] every LETTER its own colour: hue = random start of the minute + LED number * golden angle (neighbours always differ).
          // The web page calculates the same (rbRandom(seed, 555) + i * 40503), so the preview shows the same colours.
          uint32_t base = rainbowRandom(555) & 0xFFFF;
          for (int i = ledNrFrom; i <= ledNrTo; i++) {
            if ((i >= 0) && (i < NUMPIXELS)) setPx(legacyLedIdx(i), pixels.gamma32(pixels.ColorHSV((uint16_t)(base + (uint32_t)i * 40503UL))));
          }
        } else {
          uint32_t color = pixels.gamma32(pixels.ColorHSV(rainbowHue(ledNrFrom)));
          for (int i = ledNrFrom; i <= ledNrTo; i++) {
            if ((i >= 0) && (i < NUMPIXELS)) setPx(legacyLedIdx(i), color);
          }
        }
      }
    } else {
      if (ledNrFrom > ledNrTo) {
        setLED(ledNrTo, ledNrFrom, switchOn);  //sets LED numbers in correct order (because of the date programming below)
      } else {
        for (int i = ledNrFrom; i <= ledNrTo; i++) {
          if ((i >= 0) && (i < NUMPIXELS))
            setPx(legacyLedIdx(i), pixels.Color(redVal, greenVal, blueVal));
        }
      }
    }
  }
}


// ###########################################################################################################################################
// # Actual function, which controls 1/0 of the LED:
// ###########################################################################################################################################
void setLEDHour(int ledNrFrom, int ledNrTo, int switchOn) {
  if (ledNrFrom > ledNrTo) { int tmp = ledNrFrom; ledNrFrom = ledNrTo; ledNrTo = tmp; }
  // Every Hour blink in the chosen blink colour (default orange)
  if ((blinkTime) && (switchOn) && (iMinute == 0) && (iSecond < 10)) {
    if ((iSecond % 2) == 1) {
      for (int i = ledNrFrom; i <= ledNrTo; i++) {
        if ((i >= 0) && (i < NUMPIXELS))
          setPx(i, pixels.Color(blinkCol.r, blinkCol.g, blinkCol.b));
      }
    } else
      setLED(ledNrFrom, ledNrTo, switchOn);
  } else
    setLED(ledNrFrom, ledNrTo, switchOn);
}


// ###########################################################################################################################################
// # Switch a horizontal sequence of LEDs ON or OFF, depending on boolean value switchOn:
// ###########################################################################################################################################
void setLEDLine(int xFrom, int xTo, int y, int switchOn) {
  if (xFrom > xTo)
    setLEDLine(xTo, xFrom, y, switchOn);
  else {
    for (int x = xFrom; x <= xTo; x++) {
      setLED(ledXY(x, y), ledXY(x, y), switchOn);
    }
  }
}


// ###########################################################################################################################################
// # PING function... Turn off the LED by presence status of IP-addresses (of your smart phone) monitored by a PING request 2 times perminute:
// ###########################################################################################################################################
void PingIP() {
  if (iSecond == 45 || iSecond == 15) {
    bootStage(STAGE_PING);
    IPAddress IP1(PING_IP_ADDR1_O1, PING_IP_ADDR1_O2, PING_IP_ADDR1_O3, PING_IP_ADDR1_O4);
    IPAddress IP2(PING_IP_ADDR2_O1, PING_IP_ADDR2_O2, PING_IP_ADDR2_O3, PING_IP_ADDR2_O4);
    IPAddress IP3(PING_IP_ADDR3_O1, PING_IP_ADDR3_O2, PING_IP_ADDR3_O3, PING_IP_ADDR3_O4);

    // IP 1:
    // #####
    if (PING_IP_ADDR1_O1 != 0) {
      if (PING_DEBUG_MODE == 1) {
        Serial.print("IP gets pinged now: " + String(iHour) + ":" + String(iMinute) + ":" + String(iSecond) + " - IP1 ");
        Serial.print(String(PING_IP_ADDR1_O1) + "." + String(PING_IP_ADDR1_O2) + "." + String(PING_IP_ADDR1_O3) + "." + String(PING_IP_ADDR1_O4));
        Serial.print(F(" --> "));
      }
      if (Ping.ping(IP1)) {
        if (PING_DEBUG_MODE == 1) Serial.print(F("online - remaining attempts = "));
        PING_ATTEMPTSIP1 = PING_TIMEOUTNUM;  // Reset to configured value
        if (PING_DEBUG_MODE == 1) Serial.println(PING_ATTEMPTSIP1);
        PingStatusIP1 = true;
      } else {
        if (PING_ATTEMPTSIP1 >= 1) PING_ATTEMPTSIP1 = PING_ATTEMPTSIP1 - 1;
        if (PING_DEBUG_MODE == 1) Serial.print(F("OFFLINE - remaining attempts = "));
        if (PING_DEBUG_MODE == 1) Serial.println(PING_ATTEMPTSIP1);
      }
      if (PING_ATTEMPTSIP1 == 0) {
        PingStatusIP1 = false;
      }
    } else {
      PingStatusIP1 = false;
    }

    // IP 2:
    // #####
    if (PING_IP_ADDR2_O1 != 0) {
      if (PING_DEBUG_MODE == 1) {
        Serial.print("IP gets pinged now: " + String(iHour) + ":" + String(iMinute) + ":" + String(iSecond) + " - IP2 ");
        Serial.print(String(PING_IP_ADDR2_O1) + "." + String(PING_IP_ADDR2_O2) + "." + String(PING_IP_ADDR2_O3) + "." + String(PING_IP_ADDR2_O4));
        Serial.print(F(" --> "));
      }
      if (Ping.ping(IP2)) {
        if (PING_DEBUG_MODE == 1) Serial.print(F("online - remaining attempts = "));
        PING_ATTEMPTSIP2 = PING_TIMEOUTNUM;  // Reset to configured value
        if (PING_DEBUG_MODE == 1) Serial.println(PING_ATTEMPTSIP2);
        PingStatusIP2 = true;
      } else {
        if (PING_ATTEMPTSIP2 >= 1) PING_ATTEMPTSIP2 = PING_ATTEMPTSIP2 - 1;
        if (PING_DEBUG_MODE == 1) Serial.print(F("OFFLINE - remaining attempts = "));
        if (PING_DEBUG_MODE == 1) Serial.println(PING_ATTEMPTSIP2);
      }
      if (PING_ATTEMPTSIP2 == 0) {
        PingStatusIP2 = false;
      }
    } else {
      PingStatusIP2 = false;
    }

    // IP 3:
    // #####
    if (PING_IP_ADDR3_O1 != 0) {
      if (PING_DEBUG_MODE == 1) {
        Serial.print("IP gets pinged now: " + String(iHour) + ":" + String(iMinute) + ":" + String(iSecond) + " - IP3 ");
        Serial.print(String(PING_IP_ADDR3_O1) + "." + String(PING_IP_ADDR3_O2) + "." + String(PING_IP_ADDR3_O3) + "." + String(PING_IP_ADDR3_O4));
        Serial.print(F(" --> "));
      }
      if (Ping.ping(IP3)) {
        if (PING_DEBUG_MODE == 1) Serial.print(F("online - remaining attempts = "));
        PING_ATTEMPTSIP3 = PING_TIMEOUTNUM;  // Reset to configured value
        if (PING_DEBUG_MODE == 1) Serial.println(PING_ATTEMPTSIP3);
        PingStatusIP3 = true;
      } else {
        if (PING_ATTEMPTSIP3 >= 1) PING_ATTEMPTSIP3 = PING_ATTEMPTSIP3 - 1;
        if (PING_DEBUG_MODE == 1) Serial.print(F("OFFLINE - remaining attempts = "));
        if (PING_DEBUG_MODE == 1) Serial.println(PING_ATTEMPTSIP3);
      }
      if (PING_ATTEMPTSIP3 == 0) {
        PingStatusIP3 = false;
      }
    } else {
      PingStatusIP3 = false;
    }

    // PING status check:
    if (PingStatusIP1 == true || PingStatusIP2 == true || PingStatusIP3 == true) {
      if (NightModeActive == false) pixels.setBrightness(curIntensity());
      if (NightModeActive == true) pixels.setBrightness(curIntensityNight());
      if (RESTmanLEDsON == true) LEDsON = true;
    }
    if (PingStatusIP1 == false && PingStatusIP2 == false && PingStatusIP3 == false) {
      if (PING_DEBUG_MODE == 1) Serial.println(F("All clients offline --> LEDs = OFF until one of the IP-addresses can be reached again..."));
      pixels.setBrightness(0);
      showLimited();
      if (RESTmanLEDsON == true) LEDsON = false;
    }
  }
}


// ###########################################################################################################################################
// # Wifi Manager setup and reconnect function that runs once at startup and during the loop function of the ESP:
// ###########################################################################################################################################
// The WordClock does not wait for the WiFi:
// - At startup it connects to the saved WiFi. If that fails (or nothing is saved yet), the WiFi Manager hotspot
//   DEFAULT_AP_NAME opens for AP_TIMEOUT seconds. The clock keeps showing the time (from the RTC) meanwhile.
// - Afterwards the ESP keeps trying the saved WiFi in the background. To enter new WiFi data, restart the clock.
void WIFI_login() {
  // [V10 FIX] The host name (WordClock<n>) has to be set BEFORE the WiFi connects, otherwise the router keeps the old / default name
  // (all clocks showed up as "WordClock0"). If the clock already connected with another name, it reconnects with the new one.
  String hn = wchostname + wchostnamenum;
#if defined(ESP32)
  WiFi.setHostname(hn.c_str());
  WiFi.mode(WIFI_STA);
#else
  String oldHn = WiFi.hostname();
  WiFi.mode(WIFI_STA);
  WiFi.hostname(hn);
  if (WiFi.status() == WL_CONNECTED && oldHn != hn) {
    WiFi.disconnect();
    delay(200);
  }
#endif
  WiFi.setAutoReconnect(true);
  Serial.print(F("Try to connect to WiFi: "));
  Serial.println(WiFi.SSID());
  bool WiFires;
  bool DebugWifiLEDs = false;
  wifiManager.setHostname(wchostname + wchostnamenum);  // Hostname in your router
  wifiManager.setConfigPortalBlocking(false);           // The clock keeps running while the hotspot is open
  wifiManager.setConfigPortalTimeout(AP_TIMEOUT);       // Max wait for 4 minutes
  wifiManager.setConnectTimeout(20);
  WiFires = wifiManager.autoConnect(DEFAULT_AP_NAME, xt.apPass[0] ? xt.apPass : nullptr);  // [V7] optional hotspot password
  if (!WiFires) {
    portalActive = true;
    Serial.print(F("Failed to connect to WiFi: "));
    Serial.println(WiFi.SSID());
    Serial.printf("WiFi Manager hotspot \"%s\" is open for %d seconds\n", DEFAULT_AP_NAME, AP_TIMEOUT);
    showWifiResult(false);  // [V32] no WiFi connection at the start: CONFIG WIFI + NOK
    if (DebugWifiLEDs) WIFI_DebugWifiLEDs(pixels.Color(255, 0, 0));
  } else {
    Serial.print(F("Connected to WiFi: "));
    Serial.println(WiFi.SSID());
    if (DebugWifiLEDs) WIFI_DebugWifiLEDs(pixels.Color(0, 255, 0));
  }
}


// ###########################################################################################################################################
// # Check the WiFi connection during the loop function: WiFi Manager hotspot, start of the configuration page after connecting
// ###########################################################################################################################################
// [V32] End of the WiFi configuration: "CONFIG WIFI" + OK (green, connected) or NOK (red, not connected) for 3 seconds.
bool wifiOkShown = false;  // [V32] OK was already shown for this WiFi connection
void showWifiResult(bool ok) {
  if (ok) wifiOkShown = true;
  if (!LEDsON || !RESTmanLEDsON) return;
  dunkel();
  if (plate16() && switchLangWeb == 3) {  // 16 x 16 French plate: the words CONFIG WIFI (L10) in the clock colour + OK / NOK (L04)
    FR_SET(frW(W_CONFIG), 1);
    FR_SET(frW(W_WIFI), 1);
  }
  drawOkNok(ok);
  showLimited();
  delay(3000);
  ESP_WDT_FEED();
}

void WIFI_check() {
  if (portalActive) {
    wifiManager.process();
    if (!wifiManager.getConfigPortalActive()) {  // Hotspot closed: WiFi data saved or timeout
      portalActive = false;
      showWifiResult(WiFi.status() == WL_CONNECTED);  // [V32]
      if (WiFi.status() != WL_CONNECTED) {
        Serial.println(F("WiFi Manager hotspot closed - trying the saved WiFi in the background"));
        WiFi.mode(WIFI_STA);
        WiFi.begin();
      }
    } else if (WiFi.status() == WL_CONNECTED) {  // The new / saved WiFi is connected while the hotspot is still open (WiFiManager keeps it open after saving)
      wifiManager.stopConfigPortal();
      portalActive = false;
      showWifiResult(true);  // [V32] this is the usual end of the WiFi configuration: OK
    }
  }
  bool connected = WiFi.status() == WL_CONNECTED && !portalActive;
  if (connected && !wasConnected) {
    Serial.println("Connected to WiFi: " + WiFi.SSID() + " - IP-address " + WiFi.localIP().toString());
    if (!servicesStarted && !wifiOkShown) showWifiResult(true);  // [V32] first connection after the start (saved WiFi): CONFIG WIFI + OK, then the IP-address
    // Start the NTP requests only now that the network is up. Started before (as up to V6.3.1 at startup), the first
    // request failed without network and the next one only followed after a long wait: the clock showed SET WLAN again
    // after the IP-address until it finally had the time. Started here, the time arrives while the IP-address scrolls.
    wifiUpSince = millis() | 1;
    configNTPTime();
    if (!servicesStarted) startNetworkServices();
  }
  if (!connected && wasConnected) Serial.println(rtcTimeValid ? "WiFi connection lost - the clock keeps running with the RTC time" : "WiFi connection lost - the clock keeps running with its internal time");
  wasConnected = connected;
}


// ###########################################################################################################################################
// # Start the configuration page, the update and the REST functions after the first WiFi connection:
// ###########################################################################################################################################
void startNetworkServices() {
  bootStage(STAGE_SERVICES);
  MDNS.begin((wchostname + wchostnamenum).c_str());  // Reachable as http://WordClock<n>.local
  MDNS.addService("http", "tcp", 80);
  if (useupdate == -1) useupdate = 1;            // Fix for settings from older versions
  if (useupdate == 1) startLocalUpdateServer();  // Local web update function setup
  setupWebServer();                              // Configuration page
  if (useresturl) startRestServer();             // REST function web server
  servicesStarted = true;
  Serial.println(F("######################################################################"));
  Serial.print(F("# Configuration page now available: "));
  Serial.println("http://" + WiFi.localIP().toString());
  Serial.println(F("######################################################################"));
  if (useshowip && !ipShown) {
    ipShown = true;
    bootStage(STAGE_SHOWIP);
    showIP();  // Show IP-address on display
  }
  bootStage(STAGE_RUN);
}


// ###########################################################################################################################################
// # Home Assistant via MQTT: the clock announces itself with MQTT discovery and appears in Home Assistant as a device
// # (Settings -> Devices & services -> MQTT) with: light (LEDs on/off, brightness, color), lamp mode, color mode,
// # night mode, day and night brightness, Wi-Fi signal, a restart button and (ESP32 only) the firmware update.
// # Needs a MQTT broker, f.e. the Mosquitto add-on.
// # The brightness of the light is the brightness of the current time: during the night times of the night mode the night
// # brightness, else the day brightness. So the slider in Home Assistant always changes what the clock shows right now.
// # Topics: wordclock/<last 6 digits of the MAC>/... - the discovery messages go to homeassistant/<component>/...
// ###########################################################################################################################################
WiFiClient mqttNet;
PubSubClient mqtt(mqttNet);
String mqttBase;                      // f.e. wordclock/3b7e01
String mqttId;                        // f.e. wordclock_3b7e01 (unique id in Home Assistant)
int mqttLastRc = 0;                   // PubSubClient state after the last connection attempt
bool mqttTried = false;               // A connection attempt was made since the settings were changed
unsigned long mqttLastTry = 0;        // Time of the last connection attempt
unsigned long mqttRetryMs = 0;        // Wait before the next attempt: 5 s, doubled up to 2 minutes
unsigned long mqttLastState = 0;      // Last check of the state for changes
unsigned long mqttLastRssi = 0;       // Last time the Wi-Fi signal was sent
unsigned long mqttSaveAt = 0;         // Store settings changed by Home Assistant at this time (0 = nothing to store)
bool mqttRestartPending = false;      // Restart button pressed in Home Assistant
uint32_t mqttDiscoverySig = 0;        // Settings the discovery messages depend on (to send them again after a change)
mqttStateRec mqttLast;                // State sent last time
bool mqttLastValid = false;
#if defined(ESP32)
// Firmware update entity. Only on the ESP32: the ESP8266 lacks the memory for the HTTPS request to GitHub next to MQTT.
#define MQTT_UPDATE_ENTITY 1
#define MQTT_UPDATE_CHECK_MS (6UL * 3600UL * 1000UL)  // Ask GitHub for the newest version every 6 hours
#define MQTT_UPDATE_FIRST_MS 30000UL                  // ... and 30 s after the connection
unsigned long mqttUpdConnectedAt = 0;  // Time of the MQTT connection
unsigned long mqttUpdLastCheck = 0;    // Time of the last check (0 = not yet since the connection)
bool mqttInstallPending = false;       // Install pressed in Home Assistant
String mqttLastUpdState;               // Update state sent last time
#endif

// Names in Home Assistant follow the language of the clock (Display -> Language):
const char* mqttT(const char* de, const char* en) {
  return switchLangWeb == 0 ? de : en;
}
const char* const mqttColorModesDe[3] = { "Einfarbig", "Regenbogen", "Zufällig" };
const char* const mqttColorModesEn[3] = { "Single color", "Rainbow", "Random" };
const char* const mqttNightModesDe[3] = { "Unverändert", "Display aus", "Gedimmt" };
const char* const mqttNightModesEn[3] = { "Unchanged", "Display off", "Dimmed" };

int mqttMaxBright() {
  return powersupply ? 255 : 128;
}

const char* mqttStatus() {
  if (!mqttCfg.on) return "off";
  if (mqtt.connected()) return "connected";
  return mqttTried ? "error" : "connecting";
}

// Settings changed (configuration page): disconnect and connect again right away
void mqttRestart() {
  if (mqtt.connected()) {
    mqtt.publish((mqttBase + "/status").c_str(), "offline", true);
    mqtt.disconnect();
  }
  mqttTried = false;
  mqttLastRc = 0;
  mqttRetryMs = 0;
  mqttLastValid = false;
}

uint32_t mqttSig() {
  IPAddress ip = WiFi.localIP();
  return (uint32_t)ip[3] << 24 ^ (uint32_t)ip[2] << 16 ^ (powersupply ? 1 : 0) ^ (switchLangWeb << 1) ^ (wchostnamenum << 3) ^ (useupdate << 8);
}

// One discovery message: component, object, entity name (nullptr = the device name) and the fields of the entity
bool mqttDiscover(const char* component, const char* object, const char* name, JsonDocument& d) {
  d["~"] = mqttBase;
  d["name"] = name;
  d["uniq_id"] = mqttId + "_" + object;
  d["avty_t"] = "~/status";
  JsonObject dev = d["dev"].to<JsonObject>();
  dev["ids"].to<JsonArray>().add(mqttId);
  dev["name"] = wchostname + wchostnamenum;
  dev["mf"] = "WordClock";
  dev["mdl"] = "WordClock (" CHIP_NAME ")";
  dev["sw"] = WORD_CLOCK_VERSION;
  dev["cu"] = "http://" + WiFi.localIP().toString();
  String mac = WiFi.macAddress();
  mac.toLowerCase();
  JsonArray cns = dev["cns"].to<JsonArray>().add<JsonArray>();
  cns.add("mac");
  cns.add(mac);
  String payload;
  serializeJson(d, payload);
  String topic = String("homeassistant/") + component + "/" + mqttId + "/" + object + "/config";
  bool ok = mqtt.publish(topic.c_str(), payload.c_str(), true);
  if (!ok) Serial.printf("MQTT: discovery for %s not sent (%u bytes)\n", object, (unsigned)payload.length());
  return ok;
}

void mqttSendDiscovery() {
  int maxBright = mqttMaxBright();
  {
    JsonDocument d;  // Main entity: the LEDs of the clock
    d["schema"] = "json";
    d["cmd_t"] = "~/light/set";
    d["stat_t"] = "~/light";
    d["brightness"] = true;
    d["bri_scl"] = maxBright;
    d["sup_clrm"].to<JsonArray>().add("rgb");
    mqttDiscover("light", "light", nullptr, d);
  }
  {
    JsonDocument d;
    d["cmd_t"] = "~/lamp/set";
    d["stat_t"] = "~/lamp";
    d["icon"] = "mdi:lightbulb-on";
    mqttDiscover("switch", "lamp", mqttT("Lampenmodus", "Lamp mode"), d);
  }
  {
    JsonDocument d;
    d["cmd_t"] = "~/colormode/set";
    d["stat_t"] = "~/colormode";
    d["icon"] = "mdi:palette";
    JsonArray ops = d["ops"].to<JsonArray>();
    for (int i = 0; i < 3; i++) ops.add(switchLangWeb == 0 ? mqttColorModesDe[i] : mqttColorModesEn[i]);
    mqttDiscover("select", "colormode", mqttT("Farbmodus", "Color mode"), d);
  }
  {
    JsonDocument d;
    d["cmd_t"] = "~/nightmode/set";
    d["stat_t"] = "~/nightmode";
    d["icon"] = "mdi:weather-night";
    d["ent_cat"] = "config";
    JsonArray ops = d["ops"].to<JsonArray>();
    for (int i = 0; i < 3; i++) ops.add(switchLangWeb == 0 ? mqttNightModesDe[i] : mqttNightModesEn[i]);
    mqttDiscover("select", "nightmode", mqttT("Nachtmodus", "Night mode"), d);
  }
  {
    JsonDocument d;
    d["cmd_t"] = "~/daybright/set";
    d["stat_t"] = "~/daybright";
    d["min"] = 1;
    d["max"] = maxBright;
    d["step"] = 1;
    d["mode"] = "slider";
    d["icon"] = "mdi:brightness-7";
    d["ent_cat"] = "config";
    mqttDiscover("number", "daybright", mqttT("Tag-Helligkeit", "Day brightness"), d);
  }
  {
    JsonDocument d;
    d["cmd_t"] = "~/nightbright/set";
    d["stat_t"] = "~/nightbright";
    d["min"] = 1;
    d["max"] = maxBright;
    d["step"] = 1;
    d["mode"] = "slider";
    d["icon"] = "mdi:brightness-4";
    d["ent_cat"] = "config";
    mqttDiscover("number", "nightbright", mqttT("Nacht-Helligkeit", "Night brightness"), d);
  }
  {
    JsonDocument d;
    d["stat_t"] = "~/rssi";
    d["dev_cla"] = "signal_strength";
    d["unit_of_meas"] = "dBm";
    d["stat_cla"] = "measurement";
    d["ent_cat"] = "diagnostic";
    mqttDiscover("sensor", "rssi", mqttT("WLAN-Signal", "Wi-Fi signal"), d);
  }
  {
    JsonDocument d;
    d["cmd_t"] = "~/restart";
    d["dev_cla"] = "restart";
    d["ent_cat"] = "config";
    mqttDiscover("button", "restart", mqttT("Neustart", "Restart"), d);
  }
#ifdef MQTT_UPDATE_ENTITY
  {
    JsonDocument d;  // Firmware: installed and newest version; "Install" only with the update mode "Automatic" (System tab)
    d["stat_t"] = "~/update";
    d["dev_cla"] = "firmware";
    d["ent_cat"] = "config";
    if (useupdate == 2) {
      d["cmd_t"] = "~/update/set";
      d["payload_install"] = "INSTALL";
    }
    mqttDiscover("update", "firmware", "Firmware", d);
  }
#endif
  mqttDiscoverySig = mqttSig();
}

// Current state; the color is the set color (in the random color mode the shown color changes every minute)
mqttStateRec mqttCurrent() {
  mqttStateRec c;
  c.on = RESTmanLEDsON ? 1 : 0;
  c.bri = nightTimeNow() ? intensityNight : intensity;  // Light: the brightness of the current time (day or night)
  c.dbri = intensity;
  bool saved = switchRainBow == 2;
  c.r = saved ? parameter.pRed : redVal;
  c.g = saved ? parameter.pGreen : greenVal;
  c.b = saved ? parameter.pBlue : blueVal;
  c.lamp = lampMode ? 1 : 0;
  c.cmode = constrain(switchRainBow, 0, 2);
  c.nmode = nightModeValue();
  c.nbri = intensityNight;
  return c;
}

// Sends what changed since the last time (or everything with force)
void mqttSendState(bool force) {
  mqttStateRec c = mqttCurrent();
  mqttStateRec& l = mqttLast;
  force = force || !mqttLastValid;
  if (force || c.on != l.on || c.bri != l.bri || c.r != l.r || c.g != l.g || c.b != l.b) {
    JsonDocument d;
    d["state"] = c.on ? "ON" : "OFF";
    d["brightness"] = c.bri;
    d["color_mode"] = "rgb";
    JsonObject col = d["color"].to<JsonObject>();
    col["r"] = c.r;
    col["g"] = c.g;
    col["b"] = c.b;
    String payload;
    serializeJson(d, payload);
    mqtt.publish((mqttBase + "/light").c_str(), payload.c_str(), true);
  }
  if (force || c.lamp != l.lamp) mqtt.publish((mqttBase + "/lamp").c_str(), c.lamp ? "ON" : "OFF", true);
  if (force || c.cmode != l.cmode) mqtt.publish((mqttBase + "/colormode").c_str(), switchLangWeb == 0 ? mqttColorModesDe[c.cmode] : mqttColorModesEn[c.cmode], true);
  if (force || c.nmode != l.nmode) mqtt.publish((mqttBase + "/nightmode").c_str(), switchLangWeb == 0 ? mqttNightModesDe[c.nmode] : mqttNightModesEn[c.nmode], true);
  if (force || c.nbri != l.nbri) mqtt.publish((mqttBase + "/nightbright").c_str(), String(c.nbri).c_str(), true);
  if (force || c.dbri != l.dbri) mqtt.publish((mqttBase + "/daybright").c_str(), String(c.dbri).c_str(), true);
#ifdef MQTT_UPDATE_ENTITY
  String upd = mqttUpdateState(false, -1);
  if (force || upd != mqttLastUpdState) {
    mqtt.publish((mqttBase + "/update").c_str(), upd.c_str(), true);
    mqttLastUpdState = upd;
  }
#endif
  if (force || millis() - mqttLastRssi > 60000UL) {
    mqttLastRssi = millis();
    mqtt.publish((mqttBase + "/rssi").c_str(), String(WiFi.RSSI()).c_str(), true);
  }
  mqttLast = c;
  mqttLastValid = true;
}

// Option text of a select in German or English -> index, -1 if unknown
int mqttOption(const String& v, const char* const de[3], const char* const en[3]) {
  for (int i = 0; i < 3; i++)
    if (v == de[i] || v == en[i]) return i;
  return -1;
}

// Settings changed by Home Assistant are stored a few seconds later, so a moved slider does not write the flash for every step
void mqttSaveSoon() {
  mqttSaveAt = (millis() + 3000UL) | 1;
}

void mqttSaveNow() {
  mqttSaveAt = 0;
  if (switchRainBow == 2) {  // Random color mode: store the set color, not the random color of the minute
    int r = redVal, g = greenVal, b = blueVal;
    redVal = parameter.pRed;
    greenVal = parameter.pGreen;
    blueVal = parameter.pBlue;
    writeEEPROM();
    redVal = r;
    greenVal = g;
    blueVal = b;
  } else {
    writeEEPROM();
  }
  Serial.println(F("MQTT: settings from Home Assistant stored"));
}

#ifdef MQTT_UPDATE_ENTITY
// Version without the leading "V" (Home Assistant compares the versions itself): "V6.4.1" -> "6.4.1"
String mqttVersion(const String& v) {
  return (v.startsWith("V") || v.startsWith("v")) ? v.substring(1) : v;
}

// State of the update entity. The newest version is left out as long as GitHub was not asked successfully.
String mqttUpdateState(bool inProgress, int percent) {
  JsonDocument d;
  d["installed_version"] = mqttVersion(WORD_CLOCK_VERSION);
  if (AvailableVersion.length() > 1 && AvailableVersion != "-") {
    d["latest_version"] = mqttVersion(AvailableVersion);
    d["release_url"] = "https://github.com/" UPDATE_REPO "/releases/tag/" + AvailableVersion;
  }
  d["title"] = "WordClock";
  d["in_progress"] = inProgress;
  if (percent >= 0) d["update_percentage"] = percent;
  String out;
  serializeJson(d, out);
  return out;
}

// Called from update_progress() during an update: progress in steps of 10 % to Home Assistant
void mqttUpdateProgress(int percent) {
  static int lastStep = -1;
  if (!mqtt.connected() || percent / 10 == lastStep) return;
  lastStep = percent / 10;
  mqtt.publish((mqttBase + "/update").c_str(), mqttUpdateState(true, percent).c_str(), true);
}
#endif

// Shows a new brightness right away (the colors follow with the next loop pass, within a second)
void mqttShowNow() {
  if (!(RESTmanLEDsON && LEDsON)) return;
  if (lampMode) showLamp();
  else pixels.setBrightness(brightnessNow());
  showLimited();
}

void mqttCallback(char* topicC, byte* payload, unsigned int length) {
  String topic(topicC);
  String value;
  value.reserve(length);
  for (unsigned int i = 0; i < length; i++) value += (char)payload[i];
  if (topic == "homeassistant/status") {  // Home Assistant restarted: announce the clock again
    if (value == "online") {
      mqttDiscoverySig = 0;
      mqttLastValid = false;
    }
    return;
  }
  if (!topic.startsWith(mqttBase + "/")) return;
  String cmd = topic.substring(mqttBase.length() + 1);
  Serial.println("MQTT: " + cmd + " = " + value);
  int maxBright = mqttMaxBright();

  if (cmd == "light/set") {
    JsonDocument d;
    if (deserializeJson(d, value)) return;
    if (d["brightness"].is<int>()) {  // The brightness of the current time: night brightness during the night times, else day brightness
      int bri = constrain(d["brightness"].as<int>(), 1, maxBright);
      if (nightTimeNow()) intensityNight = bri;
      else intensity = bri;
      mqttSaveSoon();
    }
    if (d["color"].is<JsonObject>()) {
      int r = constrain((int)(d["color"]["r"] | 0), 0, 255), g = constrain((int)(d["color"]["g"] | 0), 0, 255), b = constrain((int)(d["color"]["b"] | 0), 0, 255);
      parameter.pRed = r;  // The set color (also kept in the random color mode)
      parameter.pGreen = g;
      parameter.pBlue = b;
      if (switchRainBow != 2) {
        redVal = r;
        greenVal = g;
        blueVal = b;
      }
      mqttSaveSoon();
    }
    String state = d["state"] | "";  // Home Assistant sends "ON" also with every brightness or color change
    if (state == "OFF") setLedsOn(false);
    else if (state == "ON" && !(RESTmanLEDsON && LEDsON)) setLedsOn(true);
    else mqttShowNow();
  } else if (cmd == "lamp/set") {
    setLampMode(value == "ON");
  } else if (cmd == "colormode/set") {
    int m = mqttOption(value, mqttColorModesDe, mqttColorModesEn);
    if (m < 0) return;
    if (switchRainBow == 2 && m != 2) {  // Leaving the random color mode: show the set color again
      redVal = parameter.pRed;
      greenVal = parameter.pGreen;
      blueVal = parameter.pBlue;
    }
    switchRainBow = m;
    lastColorMinute = -1;  // New colors with the next loop pass
    mqttSaveSoon();
  } else if (cmd == "nightmode/set") {
    int m = mqttOption(value, mqttNightModesDe, mqttNightModesEn);
    if (m < 0) return;
    displayoff = m ? -1 : 0;
    useNightLEDs = (m == 2) ? -1 : 0;
    if (m != 2) NightModeActive = false;
    mqttSaveSoon();
  } else if (cmd == "nightbright/set") {
    intensityNight = constrain((int)value.toFloat(), 1, maxBright);
    mqttSaveSoon();
    mqttShowNow();
  } else if (cmd == "daybright/set") {
    intensity = constrain((int)value.toFloat(), 1, maxBright);
    mqttSaveSoon();
    mqttShowNow();
#ifdef MQTT_UPDATE_ENTITY
  } else if (cmd == "update/set") {
    if (value != "INSTALL") return;
    if (useupdate != 2) Serial.println(F("MQTT: update not installed - the update mode is not \"Automatic\" (System tab)"));
    else if (!UpdateAvailable) Serial.println(F("MQTT: no update available"));
    else mqttInstallPending = true;  // Not here: the update waits for the loop, outside of the MQTT library
#endif
  } else if (cmd == "restart") {
    mqttRestartPending = true;  // Not here: the restart waits for the loop, outside of the MQTT library
  }
}

bool mqttConnect() {
  if (mqttId.length() == 0) {
    String mac = WiFi.macAddress();  // AA:BB:CC:DD:EE:FF
    mac.replace(":", "");
    mac.toLowerCase();
    mqttId = "wordclock_" + mac.substring(6);
    mqttBase = "wordclock/" + mac.substring(6);
  }
  mqtt.setServer(mqttCfg.host, mqttCfg.port);
  mqtt.setCallback(mqttCallback);
  mqtt.setBufferSize(1024);  // The discovery messages have about 500 bytes
  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(3);  // Wait at most 3 s for the broker, the clock stands still meanwhile
  Serial.printf("MQTT: connecting to %s:%u ...\n", mqttCfg.host, mqttCfg.port);
  String clientId = "WordClock-" + mqttId.substring(10);
  String will = mqttBase + "/status";
  bool ok = mqtt.connect(clientId.c_str(), mqttCfg.user[0] ? mqttCfg.user : nullptr, mqttCfg.user[0] ? mqttCfg.pass : nullptr, will.c_str(), 0, true, "offline");
  mqttTried = true;
  mqttLastRc = mqtt.state();
  if (!ok) {
    Serial.printf("MQTT: connection failed, state %d\n", mqttLastRc);
    return false;
  }
  Serial.println("MQTT: connected, topics " + mqttBase + "/...");
#ifdef MQTT_UPDATE_ENTITY
  mqttUpdConnectedAt = millis();
  mqttUpdLastCheck = 0;
#endif
  mqtt.publish(will.c_str(), "online", true);
  mqtt.subscribe((mqttBase + "/+/set").c_str());
  mqtt.subscribe((mqttBase + "/restart").c_str());
  mqtt.subscribe("homeassistant/status");
  mqttSendDiscovery();
  mqttSendState(true);
  return true;
}

// Called very often (from checkClient): keeps the connection, handles commands and sends changes
void mqttLoop() {
  static bool busy = false;
  if (busy) return;
  busy = true;
  if (mqttSaveAt && (long)(millis() - mqttSaveAt) >= 0) mqttSaveNow();
  if (mqttRestartPending) {
    mqttRestartPending = false;
    if (mqttSaveAt) mqttSaveNow();
    mqtt.publish((mqttBase + "/status").c_str(), "offline", true);
    mqtt.disconnect();
    ClockRestart();
  }
  if (!mqttCfg.on || mqttCfg.host[0] == 0 || WiFi.status() != WL_CONNECTED) {
    if (mqtt.connected()) mqtt.disconnect();
    busy = false;
    return;
  }
  if (!mqtt.connected()) {
    if (mqttLastValid) {  // Connection lost (broker or Wi-Fi): show the reason on the configuration page
      mqttLastRc = mqtt.state();
      Serial.printf("MQTT: connection lost, state %d\n", mqttLastRc);
    }
    mqttLastValid = false;
    if (mqttRetryMs == 0 || millis() - mqttLastTry >= mqttRetryMs) {
      mqttLastTry = millis();
      if (mqttConnect()) mqttRetryMs = 5000;
      else mqttRetryMs = mqttRetryMs ? min(mqttRetryMs * 2, 120000UL) : 5000;
    }
    busy = false;
    return;
  }
  mqtt.loop();
#ifdef MQTT_UPDATE_ENTITY
  if (mqttInstallPending) {  // Install pressed in Home Assistant: like the update button of the configuration page
    mqttInstallPending = false;
    if (mqttSaveAt) mqttSaveNow();
    Serial.println("MQTT: installing update " + AvailableVersion);
    mqtt.publish((mqttBase + "/update").c_str(), mqttUpdateState(true, 0).c_str(), true);
    installRelease(AvailableVersion);  // Restarts the clock, also if it fails
  }
  bool checkDue = mqttUpdLastCheck == 0 ? millis() - mqttUpdConnectedAt >= MQTT_UPDATE_FIRST_MS : millis() - mqttUpdLastCheck >= MQTT_UPDATE_CHECK_MS;
  if (checkDue) {  // Ask GitHub for the newest version (takes a few seconds, the display stands still meanwhile)
    mqttUpdLastCheck = millis() | 1;
    String errorMessage;
    if (!readhttpfile(errorMessage)) Serial.println("MQTT: update check failed (" + errorMessage + ")");
    bootStage(STAGE_RUN);
  }
#endif
  if (millis() - mqttLastState >= 500) {  // Changes from the configuration page, the REST functions or the night mode
    mqttLastState = millis();
    bool rediscover = mqttSig() != mqttDiscoverySig;  // Language, power supply, hostname or IP-address changed
    if (rediscover) mqttSendDiscovery();
    mqttSendState(rediscover);                         // After new discovery messages everything again (f.e. option names)
  }
  busy = false;
}


// ###########################################################################################################################################
// # Reason of the last restart (System tab of the configuration page): shows whether the clock restarted on its own
// # (crash, watchdog, power dip) or was switched on / restarted on purpose.
// ###########################################################################################################################################
int resetReasonCode() {
#if defined(ESP32)
  return (int)esp_reset_reason();
#else
  return (int)ESP.getResetInfoPtr()->reason;
#endif
}

// Start log: counts the starts since the power was switched on and remembers how far the run before got.
void bootLogSave() {
#if !defined(ESP32)
  ESP.rtcUserMemoryWrite(BOOT_RTC_OFFSET, (uint32_t*)&bootLog, sizeof(bootLog));
#endif
}

void bootLogStart() {
#if !defined(ESP32)
  ESP.rtcUserMemoryRead(BOOT_RTC_OFFSET, (uint32_t*)&bootLog, sizeof(bootLog));
#endif
  // After a power cut the memory holds random values, so the record only counts after a restart with power:
  prevRunKnown = bootLog.magic == BOOT_MAGIC && strcmp(resetReason(), "poweron") != 0;
  if (prevRunKnown) {
    prevRunSec = bootLog.upSec;
    prevRunStage = bootLog.stage;
    bootLog.boots++;
  } else {
    bootLog.magic = BOOT_MAGIC;
    bootLog.boots = 1;
  }
  bootLog.upSec = 0;
  bootLog.stage = STAGE_SETUP;
  bootLogSave();
}

void bootStage(uint32_t stage) {
  bootLog.stage = stage;
  bootLog.upSec = millis() / 1000UL;
  bootLogSave();
}

const char* resetReason() {
#if defined(ESP32)
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "poweron";     // Power switched on
    case ESP_RST_EXT: return "external";        // Reset pin / button
    case ESP_RST_SW: return "software";         // ESP.restart(): restart button, update, WiFi reset
    case ESP_RST_PANIC: return "crash";         // Exception / panic
    case ESP_RST_INT_WDT:                       // Interrupt watchdog
    case ESP_RST_TASK_WDT:                      // Task watchdog
    case ESP_RST_WDT: return "watchdog";        // Other watchdogs
    case ESP_RST_BROWNOUT: return "brownout";   // Supply voltage too low
    case ESP_RST_DEEPSLEEP: return "deepsleep";
    default: return "other";
  }
#else
  switch (ESP.getResetInfoPtr()->reason) {
    case REASON_DEFAULT_RST: return "poweron";        // Power switched on
    case REASON_EXT_SYS_RST: return "external";       // Reset pin / button
    case REASON_SOFT_RESTART: return "software";      // ESP.restart(): restart button, update, WiFi reset
    case REASON_EXCEPTION_RST: return "crash";        // Exception
    case REASON_WDT_RST:                              // Hardware watchdog
    case REASON_SOFT_WDT_RST: return "watchdog";      // Software watchdog
    case REASON_DEEP_SLEEP_AWAKE: return "deepsleep";
    default: return "other";
  }
#endif
}


// ###########################################################################################################################################
// # LED debug for Wifi Manager setup and reconnect function that runs once at startup and during the loop function of the ESP:
// ###########################################################################################################################################
void WIFI_DebugWifiLEDs(uint32_t color) {
  for (uint16_t i = 0; i < NUMPIXELS; i++) {
    setPx(i, (0, 0, 0));
  }
  showLimited();
  delay(1000);
  int myArray[] = { minLed(0), minLed(1), minLed(2), minLed(3) };
  for (int element : myArray) {
    setPx(element, color);
  }
  showLimited();
  delay(3000);
}


// ###########################################################################################################################################
// # Direct update for the ESP:
// ###########################################################################################################################################
void esphttpupdate() {  // Basic ESP update function (REST: /esphttpupdate) - installs the newest GitHub release
  if (useupdate != 2) {
    server1->send(200, "text/plain", "The automatic update function is currently disabled...");
    Serial.println(F("The automatic update function is currently disabled..."));
  } else {
    String errorMessage;
    if (!readhttpfile(errorMessage)) {  // Check for the newest version on GitHub
      server1->send(502, "text/plain", "GitHub is not reachable...");
    } else if (UpdateAvailable == 1) {
      server1->send(200, "text/plain", "Update Start... Check status on the display...");
      Serial.println(F("Update START"));
      delay(300);
      installRelease(AvailableVersion);
    } else {
      server1->send(200, "text/plain", "No update available...");
      Serial.println(F("No update available..."));
    }
  }
}

void update_started() {  // Callback update start function
  if (plate16()) {  // [V41] 16 x 16: same picture as the local update (scrolling text, INFO MESSAGE, progress bar); colours and brightness of the clock stay
    otaUploaded = 0;
    otaTotal = 0;
    showOtaScroll();
    Serial.println(F("CALLBACK:  HTTP update process started"));
    return;
  }
  LegacyLedMapGuard legacyGuard;  // Arrows use the LED numbers of the original plate
  Serial.println(F("CALLBACK:  HTTP update process started"));
  for (uint16_t i = 0; i < NUMPIXELS; i++) {
    setPx(i, (0, 0, 0));
  }
  showLimited();
  switchRainBow = 0;
  pixels.setBrightness(50);
  redVal = 0;
  greenVal = 255;
  blueVal = 255;
  // Arrow borders:
  setLED(3, 7, 1);
  setLED(14, 14, 1);
  setLED(18, 18, 1);
  setLED(29, 29, 1);
  setLED(25, 25, 1);
  setLED(36, 36, 1);
  setLED(40, 40, 1);
  setLED(51, 51, 1);
  setLED(47, 47, 1);
  setLED(56, 58, 1);
  setLED(62, 64, 1);
  setLED(68, 68, 1);
  setLED(74, 74, 1);
  setLED(80, 80, 1);
  setLED(84, 84, 1);
  setLED(94, 94, 1);
  setLED(92, 92, 1);
  setLED(104, 104, 1);
  showLimited();
  delay(1500);
}

void update_finished() {  // Callback update success finish function
  Serial.println(F("CALLBACK:  HTTP update process finished"));
  if (plate16()) {  // [V41] 16 x 16: same end picture as the local update (RESET + OK + full bar), then the library restarts the clock
    otaScrollEnd(1);  // [V59] "Mise à jour vers vX OK ..." (RESET + OK + full bar), then the library restarts the clock
    Serial.println(F("# WORDCLOCK WILL RESTART... #"));
    return;
  }
  switchRainBow = 0;
  pixels.setBrightness(50);
  for (uint16_t i = 0; i < NUMPIXELS; i++) {
    setPx(i, (0, 0, 0));
  }
  showLimited();
  update_msg_LEDs(0, 255, 0);
  delay(3000);
  for (uint16_t i = 0; i < NUMPIXELS; i++) {
    setPx(i, (0, 0, 0));
  }
  showLimited();
  Serial.println(F("Show RESET before board reset..."));
  switch (switchLangWeb) {
    case 0:  // DE:
    default:  // Spanish: same LED layout as German
      {
        // [V2 CHANGE 1] RESET letters moved to the new panel (R E S E T = LEDs 35 57 70 69 87)
        if (layoutBig) {
          setLED(35, 35, 1);  // R
          setLED(57, 57, 1);  // E
          setLED(70, 70, 1);  // S
          setLED(69, 69, 1);  // E
          setLED(87, 87, 1);  // T
        } else {
          setLED(30, 31, 1);  // RE
          setLED(58, 58, 1);  // S
          setLED(64, 64, 1);  // E
          setLED(87, 87, 1);  // T
        }
        break;
      }
    case 1:  // EN:
      {
        setLED(16, 16, 1);  // R
        setLED(30, 30, 1);  // E
        setLED(37, 37, 1);  // S
        setLED(39, 39, 1);  // E
        setLED(42, 42, 1);  // T
        break;
      }
    case 3:  // FR:
      {
        frShowResetText();
        if (plate16()) drawOkNok(true);  // [V32] OK next to RESET, always green (own colour, not the clock colour)
        break;
      }
  }
  showLimited();
  Serial.println(F("##########################################"));
  Serial.println(F("# WORDCLOCK WILL RESTART IN 3 SECONDS... #"));
  Serial.println(F("##########################################"));
  delay(3000);
}

void update_error(int err) {  // Callback update error finish function
  Serial.printf("CALLBACK:  HTTP update fatal error code %d\n", err);
  if (plate16()) {  // [V41] 16 x 16: RESET + NOK (no arrows, no CONFIG WIFI), same look as the end picture of the local update
    otaScrollEnd(2);  // [V59] "Mise à jour vers vX a échoué !!!" (RESET + NOK)
    Serial.println(F("# WORDCLOCK WILL RESTART IN 3 SECONDS... #"));
    return;
  }
  switchRainBow = 0;
  pixels.setBrightness(50);
  for (uint16_t i = 0; i < NUMPIXELS; i++) {
    setPx(i, (0, 0, 0));
  }
  showLimited();
  update_msg_LEDs(255, 0, 0);
  delay(3000);
  for (uint16_t i = 0; i < NUMPIXELS; i++) {
    setPx(i, (0, 0, 0));
  }
  showLimited();
  Serial.println(F("Show RESET before board reset..."));
  switch (switchLangWeb) {
    case 0:  // DE:
    default:  // Spanish: same LED layout as German
      {
        // [V2 CHANGE 1] RESET letters moved to the new panel (R E S E T = LEDs 35 57 70 69 87)
        if (layoutBig) {
          setLED(35, 35, 1);  // R
          setLED(57, 57, 1);  // E
          setLED(70, 70, 1);  // S
          setLED(69, 69, 1);  // E
          setLED(87, 87, 1);  // T
        } else {
          setLED(30, 31, 1);  // RE
          setLED(58, 58, 1);  // S
          setLED(64, 64, 1);  // E
          setLED(87, 87, 1);  // T
        }
        break;
      }
    case 1:  // EN:
      {
        setLED(16, 16, 1);  // R
        setLED(30, 30, 1);  // E
        setLED(37, 37, 1);  // S
        setLED(39, 39, 1);  // E
        setLED(42, 42, 1);  // T
        break;
      }
    case 3:  // FR:
      {
        frShowResetText();
        if (plate16()) drawOkNok(false);  // [V32] NOK next to RESET, always red (own colour, not the clock colour)
        break;
      }
  }
  showLimited();
  Serial.println(F("##########################################"));
  Serial.println(F("# WORDCLOCK WILL RESTART IN 3 SECONDS... #"));
  Serial.println(F("##########################################"));
  delay(3000);
}

void update_msg_LEDs(int redCol, int greenCol, int blueCol) {
  LegacyLedMapGuard legacyGuard;  // Arrows use the LED numbers of the original plate
  redVal = redCol;
  greenVal = greenCol;
  blueVal = blueCol;
  setLED(1, 2, 1);  // 1 (Arrow)
  setLED(4, 6, 1);
  setLED(8, 8, 1);
  setLED(10, 10, 1);
  setLED(21, 21, 1);  // 2
  setLED(19, 19, 1);
  setLED(17, 17, 1);
  setLED(15, 15, 1);
  setLED(13, 13, 1);
  setLED(11, 11, 1);
  setLED(22, 22, 1);  // 3
  setLED(24, 24, 1);
  setLED(26, 28, 1);
  setLED(30, 30, 1);
  setLED(32, 32, 1);
  setLED(33, 35, 1);  // 4
  setLED(37, 37, 1);
  setLED(41, 42, 1);
  setLED(72, 74, 1);  // O (7-10)
  setLED(81, 81, 1);
  setLED(94, 94, 1);
  setLED(79, 79, 1);
  setLED(96, 96, 1);
  setLED(101, 103, 1);
  setLED(70, 70, 1);  // K (7-10)
  setLED(83, 83, 1);
  setLED(92, 92, 1);
  setLED(105, 105, 1);
  setLED(68, 68, 1);
  setLED(84, 84, 1);
  setLED(91, 91, 1);
  setLED(107, 107, 1);
  showLimited();
}

void update_progress(int cur, int total) {  // Callback update download progress function
  if (plate16()) {  // [V41] 16 x 16: same picture as the local update; the bar follows the download (otaUploaded / otaTotal)
    const int pct = (total > 0) ? (int)(((int64_t)cur * 100) / total) : 0;
#ifdef MQTT_UPDATE_ENTITY
    mqttUpdateProgress(pct);  // Home Assistant shows the progress
#endif
    otaUploaded = (size_t)cur;
    otaTotal = (size_t)total;
    showOtaScroll();
    Serial.print(F("Automatic update - download file progress: "));
    Serial.print(pct);
    Serial.println(F("%"));
    return;
  }
  LegacyLedMapGuard legacyGuard;  // Arrows use the LED numbers of the original plate
  switchRainBow = 0;
  pixels.setBrightness(50);
  // Serial.printf("CALLBACK:  HTTP update process at %d of %d bytes...\n", cur, total);
  int percent = (cur * 100) / total;
#ifdef MQTT_UPDATE_ENTITY
  mqttUpdateProgress(percent);  // Home Assistant shows the progress
#endif
  redVal = 0;
  greenVal = 255;
  blueVal = 0;
  if (percent >= 10) {
    setLED(3, 7, 1);
  }
  if (percent >= 20) {
    setLED(14, 18, 1);
  }
  if (percent >= 30) {
    setLED(25, 29, 1);
  }
  if (percent >= 40) {
    setLED(36, 40, 1);
  }
  if (percent >= 50) {
    setLED(47, 51, 1);
  }
  if (percent >= 60) {
    setLED(56, 64, 1);
  }
  if (percent >= 70) {
    setLED(68, 74, 1);
  }
  if (percent >= 80) {
    setLED(80, 84, 1);
  }
  if (percent >= 90) {
    setLED(92, 94, 1);
  }
  if (percent >= 99) {
    setLED(104, 104, 1);
  }
  if (percent == 100) {
    delay(1500);
  }
  showLimited();
  Serial.print(F("Automatic update - download file progress: "));
  Serial.print(percent);
  Serial.println(F("%"));
}


// ###########################################################################################################################################
// # REST function web server (port server1port):
// ###########################################################################################################################################
void startRestServer() {
  if (server1) return;
  server1.reset(new ESP8266WebServer(WiFi.localIP(), server1port));
  server1->on("/", []() { if (restOk()) handleRoot(); });  // [V7] password / ?key=... once a password is set
  server1->on("/ledson", []() { if (restOk()) ledsON(); });
  server1->on("/ledsoff", []() { if (restOk()) ledsOFF(); });
  server1->on("/clockrestart", []() {
    if (!restOk()) return;
    server1->send(200, "text/plain", "WORDCLOCK WILL RESTART IN 3 SECONDS...");
    delay(1000);
    ClockRestart();
  });
  server1->on("/clockwifireset", []() {
    if (!restOk()) return;
    server1->send(200, "text/plain", "WIFI SETTING WERE SET TO DEFAULT... WORDCLOCK WILL NOW RESTART... PLEASE CONFIGURE WIFI AGAIN...");
    delay(1000);
    ClockWifiReset();
  });
  server1->on("/ledstatus", []() { if (restOk()) LedStatus(); });
  server1->on("/esphttpupdate", []() { if (restOk()) esphttpupdate(); });
  server1->begin();
}


void applyUpdateMode(int mode) {
  if (mode == useupdate) return;
  useupdate = mode;
  if (useupdate == 1) startLocalUpdateServer();
  else httpServer.stop();
}


// ###########################################################################################################################################
// # Web interface: static page from webpage.h plus a small JSON API on port 80
// #
// #   GET  /                 web interface (gzipped HTML, see web/index.html)
// #   GET  /api/state        all settings ("cfg") and device status ("status")
// #   POST /api/config       save settings (same JSON shape as "cfg")
// #   POST /api/restart      restart the clock
// #   POST /api/wifireset    delete the WiFi credentials and restart
// #   POST /api/cornertest   light the 4 minute LEDs (MINUTE_LED_BASE .. +3) one after another
// #   POST /api/lamp         lamp mode, all LEDs on in the set color: {"on": true | false}
// #   POST /api/time         set the time from the browser: {"epoch": <unix time>}
// #   POST /api/updatecheck  look up the newest GitHub release
// #   POST /api/update       install the release found by /api/updatecheck
// ###########################################################################################################################################
#define GUARD(h) ([]() { if (guardOk()) h(); })  // [V7] host / origin check + password for every page and API call
void setupWebServer() {
  // [V7] the Origin header is needed for the origin check of POST requests ([V8 FIX] the ESP8266 core 3.x takes the names directly, the ESP32 core an array)
#if defined(ESP32)
  const char* hdrs[] = { "Origin" };
  server.collectHeaders(hdrs, 1);
#else
  server.collectHeaders("Origin");
#endif
  server.on("/", HTTP_GET, GUARD(handleIndex));
  server.on("/index.html", HTTP_GET, GUARD(handleIndex));
  server.on("/api/state", HTTP_GET, GUARD(handleApiState));
  server.on("/api/lum", HTTP_GET, GUARD(handleApiLum));  // [V49] light sensor only (small answer, fast refresh of the LED tab)
  server.on("/api/config", HTTP_POST, GUARD(handleApiConfig));
  server.on("/api/restart", HTTP_POST, GUARD(handleApiRestart));
  server.on("/api/shownow", HTTP_POST, GUARD(handleApiShowNow));
  server.on("/api/emoji", HTTP_POST, GUARD(handleApiEmoji));  // [V5]
  server.on("/api/play", HTTP_POST, GUARD(handleApiPlay));    // [V5]
  server.on("/api/wifireset", HTTP_POST, GUARD(handleApiWifiReset));
  server.on("/api/cornertest", HTTP_POST, GUARD(handleApiCornerTest));
  server.on("/api/lumreset", HTTP_POST, GUARD(handleApiLumReset));  // [V17] reset the learned light sensor range
  server.on("/api/lamp", HTTP_POST, GUARD(handleApiLamp));  // [V17] lamp mode (N1cls V6.3.0)
  server.on("/api/time", HTTP_POST, GUARD(handleApiTime));
  server.on("/api/updatecheck", HTTP_POST, GUARD(handleApiUpdateCheck));
  server.on("/api/update", HTTP_POST, GUARD(handleApiUpdate));
  server.on("/setWC.php", HTTP_GET, GUARD(handleHiddenDCW));  // Hidden function, see handleHiddenDCW()
  server.on("/api/extras", HTTP_GET, GUARD(handleApiExtrasGet));  // [V7]
  server.on("/api/extras", HTTP_POST, GUARD(handleApiExtrasPost));
  server.on("/api/test", HTTP_POST, GUARD(handleApiTest));
  server.on("/api/notify", HTTP_ANY, handleApiNotify);  // [V7] own check: API key or password
  server.on("/api/timer", HTTP_ANY, handleApiTimer);
  server.on("/api/alarm", HTTP_ANY, handleApiAlarm);  // [V34] stop / snooze / test / on / off
  server.onNotFound([]() {
    server.send(404, "text/plain", "Not found");
  });
  server.begin();
}

// Hidden function (not shown in the web interface): http://<clock>/setWC.php?DCW=ON or ?DCW=OFF
// switches the orange "DCW" (Dorf Campus Wanlo) that flashes at every full hour. Same URL as in the old versions,
// but now it changes only this flag (the old page also switched off all other options that were missing in the URL).
void handleHiddenDCW() {
  String value = server.arg("DCW");
  value.toUpperCase();
  if (value == "ON") dcwFlag = -1;
  else if (value == "OFF") dcwFlag = 0;
  else return server.send(404, "text/plain", "Not found");
  writeEEPROM();
  server.send(200, "text/plain", dcwFlag ? "DCW ON" : "DCW OFF");
}

void handleIndex() {
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, PSTR("text/html; charset=utf-8"), (PGM_P)WEBPAGE_GZ, WEBPAGE_GZ_LEN);
}

void sendJson(int code, JsonDocument& doc) {
  String out;
  serializeJson(doc, out);
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", out);
}

void sendOk() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", "{\"ok\":true}");
}

void sendError(int code, const char* message) {
  JsonDocument doc;
  doc["ok"] = false;
  doc["error"] = message;
  sendJson(code, doc);
}

String colorToHex(int r, int g, int b) {
  char buf[8];
  snprintf(buf, sizeof(buf), "#%02x%02x%02x", r & 255, g & 255, b & 255);
  return String(buf);
}

bool hexToColor(const char* s, int& r, int& g, int& b) {
  if (!s || s[0] != '#' || strlen(s) != 7) return false;
  for (int i = 1; i < 7; i++)
    if (!isxdigit((unsigned char)s[i])) return false;
  long v = strtol(s + 1, nullptr, 16);
  r = (v >> 16) & 255;
  g = (v >> 8) & 255;
  b = v & 255;
  return true;
}

// Night mode times per weekday, Monday first (same order as in the web interface):
int* const nightOffFrom[7] = { &displayonmaxMO, &displayonmaxTU, &displayonmaxWE, &displayonmaxTH, &displayonmaxFR, &displayonmaxSA, &displayonmaxSU };
int* const nightOnAfter[7] = { &displayonminMO, &displayonminTU, &displayonminWE, &displayonminTH, &displayonminFR, &displayonminSA, &displayonminSU };

int nightModeValue() {  // 0 = unchanged, 1 = display off, 2 = dimmed
  if (!displayoff) return 0;
  return useNightLEDs ? 2 : 1;
}

int minModeValue() {  // 0 = clockwise, 1 = counter-clockwise, 2 = custom order
  if (useCustomMinuteOrder) return 2;
  return switchLEDOrder ? 0 : 1;
}

// [V49] Only the live values of the light sensor (a few bytes instead of the whole state): the web page asks for them every second while the LED tab is open
// [FORK] snooze state for the web page (preview of the blinking A / R): 0 = none, 1 = an alarm is snoozed (A blinks), 2 = a reminder is snoozed (R blinks)
int alSnzBits() {
  if (alSnoozeIdx < 0) return 0;
  return (alSnoozeIdx < alCfg.n && alCfg.e[alSnoozeIdx].kind == 1) ? 2 : 1;
}

void handleApiLum() {
  JsonDocument doc;
  doc["alSnz"] = alSnzBits();  // [FORK] the page polls this small answer to blink the A / R in its preview
  doc["lumRaw"] = lumRaw;
  doc["lumPos"] = (int)(lumPosF * 1000.0f + 0.5f);  // [V50] position in the range, per mille
  doc["lumNow"] = curIntensity();
  doc["lumLo"] = (int)(lum.adcMax < lum.adcMin ? 0 : lum.adcMin);
  doc["lumHi"] = (int)(lum.adcMax < lum.adcMin ? 0 : lum.adcMax);
  doc["lumLearned"] = lum.learned != 0;
  { float rl, rh; lumRange(rl, rh); doc["lumFilt"] = (int)(lumFilt < 0 ? lumRaw : lumFilt + 0.5f); doc["lumRLo"] = (int)(rl + 0.5f); doc["lumRHi"] = (int)(rh + 0.5f); }  // [V50] the smoothed value and the range the clock really uses (with the minimum gap)
  sendJson(200, doc);
}

void handleApiState() {
  if (useupdate < 0 || useupdate > 2) useupdate = 1;  // Fix for settings from older versions

  JsonDocument doc;
  JsonObject c = doc["cfg"].to<JsonObject>();
  // In the random color mode redVal/greenVal/blueVal change every minute, so report the saved color.
  if (switchRainBow == 2) c["color"] = colorToHex(parameter.pRed, parameter.pGreen, parameter.pBlue);
  else c["color"] = colorToHex(redVal, greenVal, blueVal);
  c["rainbow"] = switchRainBow;
  c["bright"] = intensity;
  c["brightNight"] = intensityNight;
  c["psu"] = powersupply != 0;
  c["night"] = nightModeValue();
  JsonArray nd = c["nightDays"].to<JsonArray>();
  for (int d = 0; d < 7; d++) {
    JsonArray day = nd.add<JsonArray>();
    day.add(*nightOffFrom[d]);
    day.add(*nightOnAfter[d]);
  }
  JsonObject sn = c["sun"].to<JsonObject>();
  sn["on"] = sun.on != 0;
  sn["lat"] = serialized(String(sun.lat, 4));
  sn["lon"] = serialized(String(sun.lon, 4));
  sn["rise"] = sun.riseOffset;
  sn["set"] = sun.setOffset;
  JsonObject ss = c["sunTxt"].to<JsonObject>();  // [V54] sunrise / sunset text (the location is c["sun"].lat / lon, shared with the night mode)
  ss["on"] = ssCfg.on != 0;
  ss["int"] = ssCfg.interval;
  ss["speed"] = ssCfg.speed;
  ss["fmt"] = ssCfg.fmt;
  ss["what"] = ssCfg.what;
  ss["real"] = (ssCfg.real & 1) != 0;
  ss["emo"] = (ssCfg.real & 2) != 0;
  c["lang"] = switchLangWeb;
  c["deSpecial"] = DEspecial1;
  c["layout"] = lay.layout;  // [V6]
  c["rowMirror"] = lay.mirror != 0;
  c["maxMA"] = lay.maxMA;
  c["blink"] = blinkTime != 0;
  c["blinkColor"] = colorToHex(blinkCol.r, blinkCol.g, blinkCol.b);  // [FORK]
  c["date"] = showDate != 0;
  c["dateInt"] = showDateIntervalSec;
  c["temp"] = showTemp != 0;
  c["tempInt"] = showTempIntervalSec;
  c["hum"] = showHumidity != 0;
  c["humInt"] = showHumidityIntervalSec;
  JsonObject fxo = c["fx"].to<JsonObject>();  // [V5]
  fxo["emoji"] = fx.emojiOn != 0;
  fxo["emojiInt"] = fx.emojiIntSec;
  fxo["emojiMode"] = fx.emojiMode;
  fxo["mask"] = emojiMaskFull();  // [V33] 17 bits
  fxo["greet"] = fx.greetOn != 0;
  fxo["xmasOn"] = xmasCfg.on != 0;  // [FORK] Christmas colour of the time
  fxo["xmasStyle"] = xmasCfg.style;
  fxo["xmasUnit"] = xmasCfg.unit;
  fxo["xmasAll"] = xmasCfg.all != 0;
  fxo["xmasColor"] = colorToHex(xmasCfg.r, xmasCfg.g, xmasCfg.b);
  fxo["festAll"] = (fx.customUsed & 0x20) != 0;  // [V33] festive effects all day (bit 5 of customUsed)
  JsonObject tx = c["txt"].to<JsonObject>();
  tx["dateStyle"] = txt.dateStyle;
  tx["tempStyle"] = txt.tempStyle;
  tx["humStyle"] = txt.humStyle;
  tx["dateSpeed"] = txt.dateSpeed;
  tx["tempSpeed"] = txt.tempSpeed;
  tx["humSpeed"] = txt.humSpeed;
  tx["hold"] = txt.holdMs;
  tx["tempDec"] = txt.tempDec != 0;
  tx["dateYear"] = txt.dateYear != 0;
  tx["dateSep"] = txt.dateSep;  // [V4 CHANGE 4]
  tx["dateFmt"] = txt.dateFmt;  // [V52]
  tx["dateTpl"] = (const char*)dfCfg.tpl;  // [V53]
  c["bootText"] = useBootText != 0;
  c["boot1"] = bootText1;
  c["boot2"] = bootText2;
  c["cusText"] = xt.cusText;  // [V16 CHANGE 4]
  c["cusOn"] = xt.cusOn != 0;  // [V14]
  c["cusInt"] = xt.cusInt;
  c["cusSpeed"] = xt.cusSpeed;
  c["rbSub"] = xt.rbSub;
  c["rndEvery"] = xt.rndEvery;
  c["amb"] = xt.ambMode;  // ambient effect (0 = off) - chosen together with the colour mode
  c["minMode"] = minModeValue();
  c["minOrder"] = minuteOrderToDisplayString();
  c["ledTest"] = useledtest != 0;
  c["setWlan"] = usesetwlan != 0;
  c["showIp"] = useshowip != 0;
  c["verOn"] = bvCfg.on != 0;  // [V33]
  c["verTxt"] = (const char*)bvCfg.txt;  // [V33]
  c["ntp"] = ntpServer;
  c["tz"] = timeZone;
  c["hostNum"] = wchostnamenum;
  JsonObject p = c["ping"].to<JsonObject>();
  p["on"] = PING_USEMONITOR != 0;
  JsonArray ips = p["ips"].to<JsonArray>();
  ips.add(IPAddress(PING_IP_ADDR1_O1, PING_IP_ADDR1_O2, PING_IP_ADDR1_O3, PING_IP_ADDR1_O4).toString());
  ips.add(IPAddress(PING_IP_ADDR2_O1, PING_IP_ADDR2_O2, PING_IP_ADDR2_O3, PING_IP_ADDR2_O4).toString());
  ips.add(IPAddress(PING_IP_ADDR3_O1, PING_IP_ADDR3_O2, PING_IP_ADDR3_O3, PING_IP_ADDR3_O4).toString());
  p["tries"] = PING_TIMEOUTNUM;
  p["debug"] = PING_DEBUG_MODE != 0;
  c["rest"] = useresturl != 0;
  c["update"] = useupdate;
  JsonObject pins = c["pins"].to<JsonObject>();
  pins["led"] = hw.ledPin;
  pins["sda"] = hw.sdaPin;
  pins["scl"] = hw.sclPin;
  pins["buz"] = al2.bzPin;  // [V34] buzzer (-1 = none), applied at once, no restart
  pins["vib"] = vbCfg.pin;  // [V55] vibrator (-1 = none), applied at once, no restart
  pins["btn"] = al2.btnPin;  // [V36] push button (-1 = none), applied at once, no restart
  JsonObject lm = c["lum"].to<JsonObject>();
  lm["on"] = lum.on != 0;
  lm["min"] = lum.bMin;
  lm["max"] = lum.bMax;
  lm["invert"] = lum.invert != 0;
  lm["pin"] = lum.pin;
  lm["curve"] = lumCurveIdx();  // [V49] 0 linear, 1 power 1.5, 2 square, 3 cubic
  JsonObject tp = c["dht"].to<JsonObject>();  // AM2302 / DHT22 (c["temp"] is the scrolling temperature text)
  tp["on"] = tempCfg.on != 0;
  tp["pin"] = tempCfg.pin;
  tp["off"] = serialized(String(tempCfg.tOff / 10.0f, 1));  // [V23] temperature correction in degrees
  JsonObject mq = c["mqtt"].to<JsonObject>();
  mq["on"] = mqttCfg.on != 0;
  mq["host"] = mqttCfg.host;
  mq["port"] = mqttCfg.port;
  mq["user"] = mqttCfg.user;
  mq["passSet"] = mqttCfg.pass[0] != 0;  // The password itself is never sent

  JsonObject s = doc["status"].to<JsonObject>();
  s["version"] = WORD_CLOCK_VERSION;
  s["alSnz"] = alSnzBits();  // [FORK] snooze state (see alSnzBits)
  s["lumRaw"] = lumRaw;  // Light sensor: live values for the configuration page
  s["lumPos"] = (int)(lumPosF * 1000.0f + 0.5f);  // [V50]
  s["lumNow"] = curIntensity();
  s["lumLo"] = (int)(lum.adcMax < lum.adcMin ? 0 : lum.adcMin);
  s["lumHi"] = (int)(lum.adcMax < lum.adcMin ? 0 : lum.adcMax);
  s["lumLearned"] = lum.learned != 0;
  { float rl, rh; lumRange(rl, rh); s["lumFilt"] = (int)(lumFilt < 0 ? lumRaw : lumFilt + 0.5f); s["lumRLo"] = (int)(rl + 0.5f); s["lumRHi"] = (int)(rh + 0.5f); }  // [V50] same as /api/lum
  s["dhtFound"] = tempFound;  // AM2302: detected automatically
  if (tempFound) {
    s["dhtTemp"] = serialized(String(tempC, 1));
    s["dhtHum"] = (int)(humPct + 0.5f);
  }
  s["chip"] = CHIP_NAME;
  s["ip"] = WiFi.localIP().toString();
  s["mac"] = WiFi.macAddress();
  s["ssid"] = WiFi.SSID();
  s["rssi"] = WiFi.RSSI();
  s["updErr"] = xt.updErr;    // [V16 CHANGE 3] last failed update (0 = none) and the signal at that time
  s["updRssi"] = xt.updRssi;
  unsigned long ntpAge = lastNtpSync ? millis() - lastNtpSync : 0;
  s["ntpOk"] = lastNtpSync != 0 && ntpAge < 3UL * 3600UL * 1000UL;
  s["ntpAgoMin"] = lastNtpSync ? (long)(ntpAge / 60000UL) : -1;
  s["rtc"] = rtcStarted != 0;
  s["htu"] = checkHTU() != 0;
  {  // [V19] current values (1-wire sensor first, else GY-21 / HTU21D)
    float tv, hv;
    if (readTempHum(tv, hv)) {
      if (!isnan(tv)) s["tempVal"] = serialized(String(tv, 1));
      if (!isnan(hv)) s["humVal"] = (int)(hv + 0.5f);
    }
  }
  s["rtcOk"] = rtcTimeValid;
  static const char* const rtcReadNames[] = { "none", "ok", "lostpower", "invalid", "missing" };
  s["rtcStart"] = rtcReadNames[rtcStartRead];  // RTC at startup: time taken over, or why not (lostpower = battery)
  s["timeOk"] = timeValid;
  s["uptime"] = millis() / 1000UL;
  s["heap"] = ESP.getFreeHeap();
  s["resetReason"] = resetReason();  // Why the clock started the last time (power on, crash, watchdog, power dip, ...)
  s["resetCode"] = resetReasonCode();
  s["boots"] = bootLog.boots;  // Starts since the power was switched on (1 = no restart)
  if (prevRunKnown) {          // Run before the last restart: how long it lasted and what the clock was doing
    s["prevRunSec"] = prevRunSec;
    s["prevRunStage"] = prevRunStage;
  }
  s["ledsOn"] = LEDsON && RESTmanLEDsON;
  s["lamp"] = lampMode;
  s["curColor"] = colorToHex(redVal, greenVal, blueVal);
  s["rainbowSeed"] = rainbowSeed;  // RainBow variant 1: the page calculates the same word colors  // Color shown right now (differs from the saved one in the random color mode)
  s["restPort"] = server1port;
  s["mqtt"] = mqttStatus();  // off, connecting, connected, error
  s["mqttRc"] = mqttLastRc;  // Result of the last connection attempt (PubSubClient state)
  s["mqttTopic"] = mqttBase;
#ifdef MQTT_UPDATE_ENTITY
  s["mqttUpdate"] = true;  // Firmware update entity in Home Assistant (ESP32 only)
#else
  s["mqttUpdate"] = false;
#endif
  JsonObject pd = s["pinDefaults"].to<JsonObject>();
  pd["led"] = PIN;
  pd["sda"] = SDA_PIN;
  pd["scl"] = SCL_PIN;
  JsonArray cu = doc["custom"].to<JsonArray>();  // [V5] custom emojis (hex, "" = empty slot)
  for (int sl = 0; sl < 4; sl++) {
    String hx = "";
    if (fx.customUsed & (1 << sl)) {
      hx.reserve(400);
      for (int i = 0; i < imgRows() * imgCols(); i++) {
        char two[3];
        snprintf(two, sizeof(two), "%02x", fx.custom[sl][i]);
        hx += two;
      }
    }
    cu.add(hx);
  }
  sendJson(200, doc);
}

void handleApiConfig() {
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  JsonObjectConst c = doc.as<JsonObjectConst>();
  if (c.isNull()) return sendError(400, "invalid JSON");

  // ---- Read and check everything first, nothing is changed until all values are valid ----
  int r = redVal, g = greenVal, b = blueVal;
  if (switchRainBow == 2) {
    r = parameter.pRed;
    g = parameter.pGreen;
    b = parameter.pBlue;
  }
  if (c["color"].is<const char*>() && !hexToColor(c["color"].as<const char*>(), r, g, b)) return sendError(400, "color");
  int bkR = blinkCol.r, bkG = blinkCol.g, bkB = blinkCol.b;  // [FORK] colour of the hourly blink
  if (c["blinkColor"].is<const char*>() && !hexToColor(c["blinkColor"].as<const char*>(), bkR, bkG, bkB)) return sendError(400, "blinkColor");
  int rainbow = constrain((int)(c["rainbow"] | switchRainBow), 0, 2);
  int amb = constrain((int)(c["amb"] | (int)xt.ambMode), 0, 9);  // [V14 CHANGE 4] ambient effect; an effect uses the single colour as base
  if (amb) rainbow = 0;
  int cusInt = constrain((int)(c["cusInt"] | (int)xt.cusInt), 30, 86400);  // [V14 CHANGE 1]
  int cusSpeed = constrain((int)(c["cusSpeed"] | (int)xt.cusSpeed), 30, 600);
  bool cusOn = c["cusOn"] | (xt.cusOn != 0);
  int rbSub = constrain((int)(c["rbSub"] | (int)xt.rbSub), 0, 1);  // [V14 CHANGE 2]
  int rndEvery = constrain((int)(c["rndEvery"] | (int)xt.rndEvery), 0, 3);  // [V14 CHANGE 3]
  String cusText = c["cusText"].is<const char*>() ? cleanText(c["cusText"].as<const char*>(), 80) : String(xt.cusText);  // [V16 CHANGE 4]
  bool psu = c["psu"] | (powersupply != 0);
  int maxIntensity = psu ? 255 : 128;
  int bright = constrain((int)(c["bright"] | intensity), 1, maxIntensity);
  int brightNight = constrain((int)(c["brightNight"] | intensityNight), 1, maxIntensity);
  int night = constrain((int)(c["night"] | nightModeValue()), 0, 2);

  int offFrom[7], onAfter[7];
  for (int d = 0; d < 7; d++) {
    offFrom[d] = *nightOffFrom[d];
    onAfter[d] = *nightOnAfter[d];
  }
  JsonArrayConst nd = c["nightDays"].as<JsonArrayConst>();
  if (!nd.isNull()) {
    if (nd.size() != 7) return sendError(400, "nightDays");
    for (int d = 0; d < 7; d++) {
      offFrom[d] = nd[d][0] | -1;
      onAfter[d] = nd[d][1] | -1;
      if (offFrom[d] < 1 || offFrom[d] > 24 || onAfter[d] < 0 || onAfter[d] > 23) return sendError(400, "nightDays");
    }
  }

  sunRec newSun = sun;
  JsonObjectConst sc = c["sun"].as<JsonObjectConst>();
  if (!sc.isNull()) {
    newSun.on = (sc["on"] | (sun.on != 0)) ? 1 : 0;
    newSun.lat = sc["lat"] | sun.lat;
    newSun.lon = sc["lon"] | sun.lon;
    int rise = sc["rise"] | (int)sun.riseOffset;
    int set = sc["set"] | (int)sun.setOffset;
    if (!(newSun.lat >= -90 && newSun.lat <= 90) || !(newSun.lon >= -180 && newSun.lon <= 180)) return sendError(400, "sun.loc");
    if (newSun.on && newSun.lat == 0 && newSun.lon == 0) return sendError(400, "sun.loc");
    if (rise < -120 || rise > 120 || set < -120 || set > 120) return sendError(400, "sun.offset");
    newSun.riseOffset = rise;
    newSun.setOffset = set;
  }

  ssRec newSs = ssCfg;  // [V54] sunrise / sunset text: needs a location (the one of the night mode, edited in both places of the web page)
  JsonObjectConst ssc = c["sunTxt"].as<JsonObjectConst>();
  if (!ssc.isNull()) {
    newSs.on = (ssc["on"] | (ssCfg.on != 0)) ? 1 : 0;
    newSs.interval = (uint16_t)constrain((int)(ssc["int"] | (int)ssCfg.interval), 30, 86400);
    newSs.speed = (uint16_t)constrain((int)(ssc["speed"] | (int)ssCfg.speed), 30, 600);
    newSs.fmt = (uint8_t)constrain((int)(ssc["fmt"] | (int)ssCfg.fmt), 0, 2);
    newSs.what = (uint8_t)constrain((int)(ssc["what"] | (int)ssCfg.what), 0, 2);
    newSs.real = ((ssc["real"] | ((ssCfg.real & 1) != 0)) ? 1 : 0) | ((ssc["emo"] | ((ssCfg.real & 2) != 0)) ? 2 : 0);
    if ((newSs.on || (newSs.real & 1)) && newSun.lat == 0 && newSun.lon == 0) return sendError(400, "sun.loc");
  }

  int lang = constrain((int)(c["lang"] | switchLangWeb), 0, 3);  // 0 = DE, 1 = EN, 2 = ES, 3 = FR (11 x 11 plate)
  int deSpecial = constrain((int)(c["deSpecial"] | DEspecial1), 0, 1);
  bool blink = c["blink"] | (blinkTime != 0);
  bool date = c["date"] | (showDate != 0);
  int dateInt = constrain((int)(c["dateInt"] | showDateIntervalSec), 30, 86400);
  bool temp = c["temp"] | (showTemp != 0);
  int tempInt = constrain((int)(c["tempInt"] | showTempIntervalSec), 30, 86400);
  bool hum = c["hum"] | (showHumidity != 0);
  int humInt = constrain((int)(c["humInt"] | showHumidityIntervalSec), 30, 86400);
  JsonObjectConst tx = c["txt"].as<JsonObjectConst>();
  int dateStyle = constrain((int)(tx["dateStyle"] | txt.dateStyle), 0, 2);
  int tempStyle = constrain((int)(tx["tempStyle"] | txt.tempStyle), 0, 3);  // [V2] 3 = compact + bar
  int humStyle = constrain((int)(tx["humStyle"] | txt.humStyle), 0, 3);  // [V2] 3 = compact + bar
  int dateSpeed = constrain((int)(tx["dateSpeed"] | txt.dateSpeed), 30, 600);
  int tempSpeed = constrain((int)(tx["tempSpeed"] | txt.tempSpeed), 30, 600);
  int humSpeed = constrain((int)(tx["humSpeed"] | txt.humSpeed), 30, 600);
  int holdMs = constrain((int)(tx["hold"] | txt.holdMs), 300, 6000);
  bool tempDec = tx["tempDec"] | (txt.tempDec != 0);
  bool dateYear = tx["dateYear"] | (txt.dateYear != 0);
  int dateSep = constrain((int)(tx["dateSep"] | txt.dateSep), 0, 3);  // [V4 CHANGE 4]
  int dateFmt = constrain((int)(tx["dateFmt"] | (int)txt.dateFmt), 0, 4);  // [V52] absent = unchanged
  String dateTpl = tx["dateTpl"].is<const char*>() ? cleanDateTpl(tx["dateTpl"].as<const char*>()) : String(dfCfg.tpl);  // [V53] absent = unchanged
  bool bootOn = c["bootText"] | (useBootText != 0);
  String boot1 = bootText1, boot2 = bootText2;
  if (c["boot1"].is<const char*>()) boot1 = cleanBootText(c["boot1"].as<const char*>());
  if (c["boot2"].is<const char*>()) boot2 = cleanBootText(c["boot2"].as<const char*>());
  int minMode = constrain((int)(c["minMode"] | minModeValue()), 0, 2);
  int order[4] = { minuteLedOrder[0], minuteLedOrder[1], minuteLedOrder[2], minuteLedOrder[3] };
  if (minMode == 2 && !parseMinuteOrder(String(c["minOrder"] | ""), order)) return sendError(400, "minOrder");
  bool ledTest = c["ledTest"] | (useledtest != 0);
  bool setWlan = c["setWlan"] | (usesetwlan != 0);
  bool showIp = c["showIp"] | (useshowip != 0);
  bool verOn = c["verOn"] | (bvCfg.on != 0);  // [V33]
  String verTxt = c["verTxt"].is<const char*>() ? cleanBootText(c["verTxt"].as<const char*>()) : String(bvCfg.txt);  // [V33]
  int layLayout = constrain((int)(c["layout"] | (int)lay.layout), 0, 1);  // [V6]
  bool layMirror = c["rowMirror"] | (lay.mirror != 0);
  int layMaxMA = constrain((int)(c["maxMA"] | (int)lay.maxMA), 0, 10000);
  JsonObjectConst fxc = c["fx"].as<JsonObjectConst>();  // [V5]
  bool fxEmojiOn = fxc["emoji"] | (fx.emojiOn != 0);
  int fxEmojiInt = constrain((int)(fxc["emojiInt"] | (int)fx.emojiIntSec), 30, 43200);
  int fxEmojiMode = constrain((int)(fxc["emojiMode"] | (int)fx.emojiMode), 0, 1);
  int fxMask = constrain((int)(fxc["mask"] | (int)emojiMaskFull()), 0, 131071);  // [V33] bit 16 = pumpkin
  bool fxGreet = fxc["greet"] | (fx.greetOn != 0);
  bool fxFestAll = fxc["festAll"] | ((fx.customUsed & 0x20) != 0);  // [V33]
  bool xmOn = fxc["xmasOn"] | (xmasCfg.on != 0);  // [FORK] Christmas colour of the time
  int xmStyle = constrain((int)(fxc["xmasStyle"] | (int)xmasCfg.style), 0, 2);
  int xmUnit = constrain((int)(fxc["xmasUnit"] | (int)xmasCfg.unit), 0, 1);
  bool xmAll = fxc["xmasAll"] | (xmasCfg.all != 0);
  int xmR = xmasCfg.r, xmG = xmasCfg.g, xmB = xmasCfg.b;
  if (fxc["xmasColor"].is<const char*>() && !hexToColor(fxc["xmasColor"].as<const char*>(), xmR, xmG, xmB)) return sendError(400, "xmasColor");

  String ntp = ntpServer, tz = timeZone;
  if (c["ntp"].is<const char*>()) ntp = c["ntp"].as<const char*>();
  if (c["tz"].is<const char*>()) tz = c["tz"].as<const char*>();
  ntp.trim();
  tz.trim();
  if (ntp.length() == 0 || ntp.length() >= sizeof(parameter.pNTPServer)) return sendError(400, "ntp");
  if (tz.length() == 0 || tz.length() >= sizeof(parameter.pTimeZone)) return sendError(400, "tz");
  int hostNum = constrain((int)(c["hostNum"] | wchostnamenum), 0, 9);

  JsonObjectConst p = c["ping"].as<JsonObjectConst>();
  bool pingOn = p["on"] | (PING_USEMONITOR != 0);
  bool pingDebug = p["debug"] | (PING_DEBUG_MODE != 0);
  int tries = constrain((int)(p["tries"] | PING_TIMEOUTNUM), 1, 120);
  IPAddress ips[3] = {
    IPAddress(PING_IP_ADDR1_O1, PING_IP_ADDR1_O2, PING_IP_ADDR1_O3, PING_IP_ADDR1_O4),
    IPAddress(PING_IP_ADDR2_O1, PING_IP_ADDR2_O2, PING_IP_ADDR2_O3, PING_IP_ADDR2_O4),
    IPAddress(PING_IP_ADDR3_O1, PING_IP_ADDR3_O2, PING_IP_ADDR3_O3, PING_IP_ADDR3_O4)
  };
  JsonArrayConst ipList = p["ips"].as<JsonArrayConst>();
  for (int i = 0; i < 3 && i < (int)ipList.size(); i++) {
    IPAddress ip;
    if (ip.fromString(ipList[i] | "")) ips[i] = ip;
    else if (pingOn) return sendError(400, "ping.ips");
  }

  bool rest = c["rest"] | (useresturl != 0);
  int update = constrain((int)(c["update"] | useupdate), 0, 2);

  int ledPin = hw.ledPin, sdaPin = hw.sdaPin, sclPin = hw.sclPin;
  int buzPin = al2.bzPin;  // [V34] buzzer pin, -1 = none
  int vibPin = vbCfg.pin;  // [V55] vibrator pin, -1 = none
  int btnPin = al2.btnPin;  // [V36] push button pin, -1 = none
  JsonObjectConst pinCfg = c["pins"].as<JsonObjectConst>();
  if (!pinCfg.isNull()) {
    ledPin = pinCfg["led"] | ledPin;
    sdaPin = pinCfg["sda"] | sdaPin;
    sclPin = pinCfg["scl"] | sclPin;
    buzPin = pinCfg["buz"] | buzPin;
    btnPin = pinCfg["btn"] | btnPin;
    vibPin = pinCfg["vib"] | vibPin;  // [V55]
    if (!validPin(ledPin) || !validPin(sdaPin) || !validPin(sclPin) || ledPin == sdaPin || ledPin == sclPin || sdaPin == sclPin) return sendError(400, "pins");
    if (buzPin < -1 || buzPin > 48) return sendError(400, "pins");
    if (btnPin < -1 || btnPin > 48) return sendError(400, "pins");
    if (btnPin >= 0 && (!validPin(btnPin) || !btnPinAllowed(btnPin) || btnPin == ledPin || btnPin == sdaPin || btnPin == sclPin)) return sendError(400, "pins");
    if (buzPin >= 0 && (!validPin(buzPin) || buzPin == ledPin || buzPin == sdaPin || buzPin == sclPin || buzPin == btnPin || buzPin == vibPin)) return sendError(400, "pins");
    if (vibPin < -1 || vibPin > 48) return sendError(400, "pins");  // [V55] the vibrator has its own pin, different from all the others
    if (vibPin >= 0 && (!validPin(vibPin) || vibPin == ledPin || vibPin == sdaPin || vibPin == sclPin || vibPin == btnPin || vibPin == buzPin)) return sendError(400, "pins");
  }

  lumRec newLum = lum;
  JsonObjectConst lc = c["lum"].as<JsonObjectConst>();
  if (!lc.isNull()) {
    newLum.on = (lc["on"] | (lum.on != 0)) ? 1 : 0;
    newLum.invert = (lc["invert"] | (lum.invert != 0)) ? 1 : 0;
    int lmax = constrain((int)(lc["max"] | (int)lum.bMax), 1, maxIntensity);
    int lmin = constrain((int)(lc["min"] | (int)lum.bMin), 1, lmax);
    int lpin = lc["pin"] | (int)lum.pin;
    if (lpin < 0 || lpin > 48) return sendError(400, "lum.pin");
    newLum.bMin = lmin;
    newLum.bMax = lmax;
    newLum.pin = lpin;
    int lcurve = lc["curve"] | lumCurveIdx();  // [V49] absent = unchanged
    if (lcurve < 0 || lcurve > 3) return sendError(400, "lum.curve");
    newLum.curve1 = lcurve + 1;
  }

  tempRec newTemp = tempCfg;
  JsonObjectConst tc = c["dht"].as<JsonObjectConst>();
  if (!tc.isNull()) {
    newTemp.on = 1;  // [V19] always on
    int tpin = tc["pin"] | (int)tempCfg.pin;
    if (tpin < 0 || tpin > 48) return sendError(400, "temp.pin");
    newTemp.pin = tpin;
    float toff = tc["off"] | (float)(tempCfg.tOff / 10.0f);  // [V23] correction, limited to +-12.7 degrees
    newTemp.tOff = (int8_t)constrain((int)lroundf(toff * 10.0f), -127, 127);
  }

  mqttRec newMqtt = mqttCfg;
  JsonObjectConst mc = c["mqtt"].as<JsonObjectConst>();
  if (!mc.isNull()) {
    newMqtt.on = (mc["on"] | (mqttCfg.on != 0)) ? 1 : 0;
    String host = mc["host"] | String(mqttCfg.host), user = mc["user"] | String(mqttCfg.user);
    host.trim();
    user.trim();
    if (host.length() >= sizeof(newMqtt.host) || (newMqtt.on && host.length() == 0)) return sendError(400, "mqtt.host");
    long port = mc["port"] | (long)mqttCfg.port;
    if (port < 1 || port > 65535) return sendError(400, "mqtt.port");
    if (user.length() >= sizeof(newMqtt.user)) return sendError(400, "mqtt.user");
    memset(newMqtt.host, 0, sizeof(newMqtt.host));
    memset(newMqtt.user, 0, sizeof(newMqtt.user));
    host.toCharArray(newMqtt.host, sizeof(newMqtt.host));
    user.toCharArray(newMqtt.user, sizeof(newMqtt.user));
    newMqtt.port = (uint16_t)port;
    String pass = mc["pass"] | "";  // Empty = keep the stored password
    if (pass.length() >= sizeof(newMqtt.pass)) return sendError(400, "mqtt.pass");
    if (pass.length() > 0) {
      memset(newMqtt.pass, 0, sizeof(newMqtt.pass));
      pass.toCharArray(newMqtt.pass, sizeof(newMqtt.pass));
    }
    if (user.length() == 0) memset(newMqtt.pass, 0, sizeof(newMqtt.pass));  // No user, no password
  }

  // ---- Apply ----
  redVal = r;
  greenVal = g;
  blueVal = b;
  if ((rainbow == 2 && switchRainBow != 2) || rndEvery != xt.rndEvery) {  // [V14 CHANGE 3] draw a new random colour at once
    rndDone = false;
    lastColorMinute = -1;
  }
  switchRainBow = rainbow;
  powersupply = psu ? 1 : 0;
  intensity = bright;
  intensityNight = brightNight;
  displayoff = night ? -1 : 0;
  useNightLEDs = (night == 2) ? -1 : 0;
  if (night != 2) NightModeActive = false;
  for (int d = 0; d < 7; d++) {
    *nightOffFrom[d] = offFrom[d];
    *nightOnAfter[d] = onAfter[d];
  }
  switchLangWeb = lang;
  lay.layout = layLayout;  // [V6] panel layout, row mirroring and current limit
  lay.mirror = layMirror ? 1 : 0;
  lay.maxMA = layMaxMA;
  applyLay();
  writeLayConfig();
  DEspecial1 = layoutBig ? 0 : deSpecial;  // [V6 CHANGE 3] DREIVIERTEL only exists on the standard panel
  blinkTime = blink ? -1 : 0;
  if (bkR != blinkCol.r || bkG != blinkCol.g || bkB != blinkCol.b) {  // [FORK] only write the flash memory if the colour changed
    blinkCol.r = bkR; blinkCol.g = bkG; blinkCol.b = bkB;
    bkWrite();
  }
  showDate = date ? -1 : 0;
  showDateIntervalSec = dateInt;
  showTemp = temp ? -1 : 0;
  showTempIntervalSec = tempInt;
  showHumidity = hum ? -1 : 0;
  showHumidityIntervalSec = humInt;
  bool txtChanged = dateStyle != txt.dateStyle || tempStyle != txt.tempStyle || humStyle != txt.humStyle || dateSpeed != txt.dateSpeed || tempSpeed != txt.tempSpeed || humSpeed != txt.humSpeed || holdMs != txt.holdMs || tempDec != (txt.tempDec != 0) || dateYear != (txt.dateYear != 0) || dateSep != txt.dateSep || dateFmt != txt.dateFmt;
  txt.dateStyle = dateStyle;
  txt.tempStyle = tempStyle;
  txt.humStyle = humStyle;
  txt.dateSpeed = dateSpeed;
  txt.tempSpeed = tempSpeed;
  txt.humSpeed = humSpeed;
  txt.holdMs = holdMs;
  txt.tempDec = tempDec ? 1 : 0;
  txt.dateYear = dateYear ? 1 : 0;
  txt.dateSep = dateSep;  // [V4 CHANGE 4]
  txt.dateFmt = dateFmt;  // [V52]
  useBootText = bootOn ? -1 : 0;
  bootText1 = boot1;
  bootText2 = boot2;
  xt.cusOn = cusOn ? 1 : 0;  // [V14]
  xt.cusInt = cusInt;
  xt.cusSpeed = cusSpeed;
  xt.rbSub = rbSub;
  xt.rndEvery = rndEvery;
  strlcpy(xt.cusText, cusText.c_str(), sizeof(xt.cusText));  // [V16 CHANGE 4]
  if (xt.ambMode != amb) {
    xt.ambMode = amb;
    ambReady = false;
  }
  writeXtConfig();
  if (minMode == 2) {
    useCustomMinuteOrder = 1;
    for (int k = 0; k < 4; k++) minuteLedOrder[k] = order[k];
  } else {
    useCustomMinuteOrder = 0;
    switchLEDOrder = (minMode == 0) ? -1 : 0;
    setDefaultMinuteLedOrderFromSwitch();
  }
  useledtest = ledTest ? -1 : 0;
  usesetwlan = setWlan ? -1 : 0;
  useshowip = showIp ? -1 : 0;
  ntpServer = ntp;
  timeZone = tz;
  bool hostChanged = (wchostnamenum != hostNum);  // [V10 FIX]
  wchostnamenum = hostNum;
  PING_USEMONITOR = pingOn ? 1 : 0;
  PING_DEBUG_MODE = pingDebug ? 1 : 0;
  PING_TIMEOUTNUM = tries;
  PING_IP_ADDR1_O1 = ips[0][0];
  PING_IP_ADDR1_O2 = ips[0][1];
  PING_IP_ADDR1_O3 = ips[0][2];
  PING_IP_ADDR1_O4 = ips[0][3];
  PING_IP_ADDR2_O1 = ips[1][0];
  PING_IP_ADDR2_O2 = ips[1][1];
  PING_IP_ADDR2_O3 = ips[1][2];
  PING_IP_ADDR2_O4 = ips[1][3];
  PING_IP_ADDR3_O1 = ips[2][0];
  PING_IP_ADDR3_O2 = ips[2][1];
  PING_IP_ADDR3_O3 = ips[2][2];
  PING_IP_ADDR3_O4 = ips[2][3];
  if (!pingOn && RESTmanLEDsON) LEDsON = true;  // LEDs switched off by the ping monitor come back on
  useresturl = rest ? -1 : 0;
  if (useresturl) startRestServer();  // Without this, enabling REST at runtime crashed the clock (server1 was never created)
  applyUpdateMode(update);

  fx.emojiOn = fxEmojiOn ? 1 : 0;  // [V5]
  fx.emojiIntSec = fxEmojiInt;
  fx.emojiMode = fxEmojiMode;
  fx.emojiMask = (uint16_t)(fxMask & 0xFFFF);
  if (fxMask & 0x10000) fx.customUsed |= 0x10; else fx.customUsed &= ~0x10;  // [V33] pumpkin selected
  fx.greetOn = fxGreet ? 1 : 0;
  if (fxFestAll) fx.customUsed |= 0x20; else fx.customUsed &= ~0x20;  // [V33]
  if ((xmOn ? 1 : 0) != xmasCfg.on || xmStyle != xmasCfg.style || xmUnit != xmasCfg.unit || (xmAll ? 1 : 0) != xmasCfg.all || xmR != xmasCfg.r || xmG != xmasCfg.g || xmB != xmasCfg.b) {  // [FORK] only write the flash memory on a change
    xmasCfg.on = xmOn ? 1 : 0; xmasCfg.style = xmStyle; xmasCfg.unit = xmUnit; xmasCfg.all = xmAll ? 1 : 0;
    xmasCfg.r = xmR; xmasCfg.g = xmG; xmasCfg.b = xmB;
    xmWrite();
  }
  writeFxConfig();
  if ((verOn ? 1 : 0) != bvCfg.on || strcmp(verTxt.c_str(), bvCfg.txt) != 0) {  // [V33] version at startup
    bvCfg.on = verOn ? 1 : 0;
    memset(bvCfg.txt, 0, sizeof(bvCfg.txt));
    strlcpy(bvCfg.txt, verTxt.c_str(), sizeof(bvCfg.txt));
    bvWrite();
  }

  if (strcmp(dateTpl.c_str(), dfCfg.tpl) != 0) {  // [V53] template of the date format "own text"
    memset(dfCfg.tpl, 0, sizeof(dfCfg.tpl));
    strlcpy(dfCfg.tpl, dateTpl.c_str(), sizeof(dfCfg.tpl));
    dfWrite();
  }

  if (memcmp(&newSs, &ssCfg, sizeof(ssCfg)) != 0) {  // [V54] sunrise / sunset text (before resetAutoShowTimers(): the new interval counts at once)
    ssCfg = newSs;
    ssWrite();
  }

  resetAutoShowTimers();  // [V3 CHANGE 2] new interval / switched on screens start counting from the moment of saving
  writeEEPROM();
  if (txtChanged) writeTxtConfig();
  if (memcmp(&newSun, &sun, sizeof(sun)) != 0) {
    sun = newSun;
    writeSunConfig();
  }
  if (memcmp(&newMqtt, &mqttCfg, sizeof(mqttCfg)) != 0) {
    mqttCfg = newMqtt;
    writeMqttConfig();
    mqttRestart();  // Connect again with the new settings (or disconnect)
  }
  if (newLum.on != lum.on || newLum.invert != lum.invert || newLum.bMin != lum.bMin || newLum.bMax != lum.bMax || newLum.pin != lum.pin || newLum.curve1 != lum.curve1) {
    bool relearn = newLum.invert != lum.invert || newLum.pin != lum.pin;  // the learned range does not fit any more
    lum.on = newLum.on;
    lum.invert = newLum.invert;
    lum.bMin = newLum.bMin;
    lum.bMax = newLum.bMax;
    lum.pin = newLum.pin;
    lum.curve1 = newLum.curve1;  // [V49]
    if (relearn) lumReset();
    autoBri = 0;  // calculated again right now (see below)
    pixels.fineFor = -1;
    writeLumConfig();
    lumUpdate();  // [V61] new brightness from the sensor NOW: otherwise autoBri stayed 0 and the OK / CONFIG flash below (brightnessNow() -> curIntensity()) used the fixed day value
  }
  if (newTemp.on != tempCfg.on || newTemp.pin != tempCfg.pin || newTemp.tOff != tempCfg.tOff) {
    tempCfg.on = newTemp.on;
    tempCfg.pin = newTemp.pin;
    tempCfg.tOff = newTemp.tOff;  // [V23]
    writeTempConfig();
    tempLastRead = 0;  // Read the sensor again in the next loop pass
  }
  sunCalcDate = -1;  // Calculate the sun times again (location, or the time zone changed)
  configNTPTime();   // also sets the time zone
  pixels.setBrightness(brightnessNow());  // The next loop pass shows the new settings; at night with the night brightness

  if (buzPin != al2.bzPin || btnPin != al2.btnPin || vibPin != vbCfg.pin) {  // [V34] the buzzer pin / [V36] the button pin / [V55] the vibrator pin apply at once
    al2.bzPin = (int16_t)buzPin;
    al2.btnPin = (int16_t)btnPin;
    vbCfg.pin = (int16_t)vibPin;
    al2Write();
    vbWrite();
    setupResetButton();  // [V36] new button pin (pull-up) or button off
    alBzInit();
    vbInit();  // [V55]
  }
  bool pinsChanged = ledPin != hw.ledPin || sdaPin != hw.sdaPin || sclPin != hw.sclPin;
  if (pinsChanged) {  // Used after the next restart
    hw.ledPin = ledPin;
    hw.sdaPin = sdaPin;
    hw.sclPin = sclPin;
    writeHwConfig();
  }
  JsonDocument res;
  res["ok"] = true;
  res["restart"] = pinsChanged || hostChanged;
  sendJson(200, res);
  if (hostChanged) {  // [V10 FIX] the new host name only becomes active after a restart
    delay(400);
    ClockRestart();
  } else {
    flashSaveOk(true);  // [V32] [V46] OK + CONFIG
  }
}

String cleanDateTpl(const char* in) {  // [V53] template of the date format "own text": like cleanText() + the % of the date codes, max. DF_TPL_CHARS CHARACTERS (an accented letter = 2 bytes of the buffer)
  String out = "";
  int chars = 0;
  const uint8_t* p = (const uint8_t*)in;
  int rem = (int)strlen(in);
  while (rem > 0 && chars < DF_TPL_CHARS) {
    char rep[4];
    int used = 1;
    rep[0] = 0;
    if (*p < 0x80) {
      char ch = (char)*p;
      if ((ch >= 'A' && ch <= 'Z') || ch == ' ' || ch == '%' || isTextChar(ch)) { rep[0] = ch; rep[1] = 0; }
    } else {
      used = keepUtf8Letter(p, rem, rep);
    }
    int nc = 0;
    for (const uint8_t* q = (const uint8_t*)rep; *q; q++)
      if ((*q & 0xC0) != 0x80) nc++;
    if (chars + nc > DF_TPL_CHARS || (int)(out.length() + strlen(rep)) > (int)sizeof(dfCfg.tpl) - 1) break;
    out += rep;
    chars += nc;
    p += used;
    rem -= used;
  }
  return out;
}
String cleanBootText(const char* in) {  // Boot texts: letters (also accented), digits, symbols and spaces, max. 20 bytes
  return cleanText(in, 20);
}
String cleanText(const char* in, int maxLen) {  // [V16 CHANGE 4] same, with a maximum length in BYTES (free text: 80). [V30] a-z and accented letters are kept
  String out = "";
  const uint8_t* p = (const uint8_t*)in;
  int rem = (int)strlen(in);
  while (rem > 0) {
    char rep[4];
    int used = 1;
    if (*p < 0x80) {
      char ch = (char)*p;
      rep[0] = 0;
      if ((ch >= 'A' && ch <= 'Z') || ch == ' ' || isTextChar(ch)) { rep[0] = ch; rep[1] = 0; }
    } else {
      used = keepUtf8Letter(p, rem, rep);
    }
    if ((int)(out.length() + strlen(rep)) > maxLen) break;
    out += rep;
    p += used;
    rem -= used;
  }
  return out;
}

void handleApiShowNow() {  // "Show now" buttons: {"what":"date"|"temp"|"hum"|"sun"}
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  String what = doc["what"] | "";
  if (what == "date") {
    cancelRunningTest();  // [V37]
    triggerShowDateNow = true;
  } else if (what == "temp" || what == "hum") {
    if (!sensorAvailable()) return sendError(503, "sensor");
    cancelRunningTest();  // [V37]
    if (what == "temp") triggerShowTempNow = true;
    else triggerShowHumidityNow = true;
  } else if (what == "sun") {  // [V54] sunrise / sunset text
    if (!sunLocationSet()) return sendError(503, "sun");
    cancelRunningTest();
    triggerShowSunNow = true;
  } else if (what == "cus") {  // [V14 CHANGE 1] interval text
    cancelRunningTest();  // [V37]
    triggerShowCusNow = true;
  } else if (what == "emoji") {  // [V5] {"what":"emoji","id":0..15}
    int id = doc["id"] | -1;
    if (!emojiExists(id)) return sendError(400, "id");
    cancelRunningTest();  // [V37]
    triggerEmojiNow = id;
  } else if (what == "greet") {  // [V5] {"what":"greet","kind":1|2|3} = test of the Christmas / New Year / Halloween greeting
    int kind = doc["kind"] | 0;
    if (kind < 1 || kind > 3) return sendError(400, "kind");
    cancelRunningTest();  // [V37]
    triggerGreetNow = kind;
  } else if (what == "xmascolor") {  // [FORK] {"what":"xmascolor","style":0..2,"unit":0|1,"color":"#rrggbb"} = test of the Christmas colour of the time for 30 seconds, with the values shown on the web page
    cancelRunningTest();  // [V37]
    xmasTestCfg = xmasCfg;
    xmasTestCfg.style = constrain((int)(doc["style"] | (int)xmasCfg.style), 0, 2);
    xmasTestCfg.unit = constrain((int)(doc["unit"] | (int)xmasCfg.unit), 0, 1);
    int tr = xmasCfg.r, tg = xmasCfg.g, tb = xmasCfg.b;
    if (doc["color"].is<const char*>() && !hexToColor(doc["color"].as<const char*>(), tr, tg, tb)) return sendError(400, "color");
    xmasTestCfg.r = tr; xmasTestCfg.g = tg; xmasTestCfg.b = tb;
    xmasTestUntil = millis() + 30000UL;
  } else if (what == "fest") {  // [V33] {"what":"fest","kind":1|2} = test of the snow (1) / sparkles (2) on the clock for 30 seconds
    int kind = doc["kind"] | 0;
    if (kind < 1 || kind > 2) return sendError(400, "kind");
    cancelRunningTest();  // [V37]
    fesTestKind = kind;
    fesTestUntil = millis() + 30000UL;
  } else {
    return sendError(400, "what");
  }
  JsonDocument res;
  res["ok"] = true;
  sendJson(200, res);
}

// [V5] Stores or deletes one of the 4 custom emojis: {"slot":0..3,"data":"<220 hex characters = 110 RGB332 bytes>"} ("" = delete)
void handleApiEmoji() {
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  int slot = doc["slot"] | -1;
  if (slot < 0 || slot > 3) return sendError(400, "slot");
  String data = doc["data"] | "";
  if (data.length() == 0) {
    fx.customUsed &= ~(1 << slot);
    memset(fx.custom[slot], 0, sizeof(fx.custom[slot]));
  } else {
    uint8_t buf[196];
    int nb = imgRows() * imgCols();  // 110 (10 rows), 121 (French big plate) or 196 (French small plate 14 x 14)
    if (!hexToBytes(data, buf, nb)) return sendError(400, "data");
    memset(fx.custom[slot], 0, sizeof(fx.custom[slot]));
    memcpy(fx.custom[slot], buf, nb);
    fx.customUsed |= (1 << slot);
  }
  writeFxConfig();
  sendOk();
}

// [V5] Game picture from the Play tab: 228 hex characters = 114 RGB332 bytes (110 matrix LEDs from the top left, then LED 110..113).
// "stop" ends the game mode at once. Without a new picture for PLAY_TIMEOUT_MS the clock returns to the time by itself.
void handleApiPlay() {
  String body = server.arg("plain");
  if (body.startsWith("stop")) {
    if (playActive) playEnd();
    return sendOk();
  }
  uint8_t f[200];  // 110 / 121 / 196 picture bytes + 4 minute LEDs
  const int nm = imgRows() * imgCols();
  if (!hexToBytes(body, f, nm + 4)) return sendError(400, "frame");
  if (!playActive) {
    playActive = true;
    pixels.setBrightness(brightnessNow());
  }
  playLastMs = millis();
  for (int i = 0; i < nm; i++) setPx(imgLed(i % imgCols(), i / imgCols()), rgb332Color(f[i]));
  for (int i = 0; i < 4; i++) setPx(minLed(i), rgb332Color(f[nm + i]));
  showLimited();
  sendOk();
}

void handleApiRestart() {
  sendOk();
  delay(300);
  ClockRestart();
}

void handleApiWifiReset() {
  sendOk();
  delay(300);
  ClockWifiReset();
}

void handleApiLumReset() {
  lumReset();
  writeLumConfig();
  lumUpdate();  // [V61] brightness from the sensor right away (autoBri was 0 until the next loop pass = fixed day value)
  sendOk();
}

void handleApiCornerTest() {
  sendOk();
  for (int k = 0; k < 4; k++) {
    dunkel();
    setPx(minLed(k), pixels.Color(255, 255, 255));
    showLimited();
    delay(1000);
  }
  dunkel();
  showLimited();
}

void setLampMode(bool on) {  // Configuration page and Home Assistant
  lampMode = on;
  Serial.println(lampMode ? "Lamp mode ON" : "Lamp mode OFF");
  if (lampMode) {  // Switch on right away; switching off shows the time again with the next loop pass (about a second)
    showLamp();
    if (LEDsON && RESTmanLEDsON) showLimited();
  }
}

void handleApiLamp() {
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  if (!doc["on"].is<bool>()) return sendError(400, "on");
  setLampMode(doc["on"].as<bool>());
  JsonDocument res;
  res["ok"] = true;
  res["lamp"] = lampMode;
  sendJson(200, res);
}

void handleApiTime() {
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  uint32_t epoch = doc["epoch"] | 0UL;
  if ((time_t)epoch < MIN_VALID_TIME) return sendError(400, "epoch");
  timeval tv = { (time_t)epoch, 0 };
  settimeofday(&tv, nullptr);
  rtcWriteTime();
  handleTime();
  Serial.printf("Time set from the web interface: %02d:%02d:%02d\n", iHour, iMinute, iSecond);
  sendOk();
}

void handleApiUpdateCheck() {
  String errorMessage;
  if (!readhttpfile(errorMessage)) return sendError(502, errorMessage.c_str());
  JsonDocument doc;
  doc["ok"] = true;
  doc["latest"] = AvailableVersion;
  doc["available"] = UpdateAvailable;
  sendJson(200, doc);
}

void handleApiUpdate() {
  if (!UpdateAvailable) return sendError(409, "no update available");
  sendOk();
  delay(300);
  installRelease(AvailableVersion);
}


// ###########################################################################################################################################
// # Automatic update from the GitHub releases of this project:
// #
// # The newest release is found through the redirect of https://github.com/<repo>/releases/latest to .../releases/tag/<tag>.
// # The tag is the version (e.g. "V6.1.0"). Each release has to contain the file UPDATE_BIN_NAME (built by the GitHub Action).
// ###########################################################################################################################################
void parseVersion(const String& v, int out[4]) {  // "V6.1.0.1" -> {6, 1, 0, 1}  [FORK] was 3 parts ("V6.1.0" -> {6, 1, 0})
  out[0] = out[1] = out[2] = out[3] = 0;
  int idx = 0;
  long num = 0;
  bool inNum = false;
  for (unsigned int i = 0; i < v.length() && idx < 4; i++) {
    char ch = v[i];
    if (isdigit((unsigned char)ch)) {
      num = num * 10 + (ch - '0');
      inNum = true;
    } else if (ch == '.' && inNum) {
      out[idx++] = num;
      num = 0;
      inNum = false;
    } else if (inNum) {  // [FORK] anything else (f.e. "-beta") ends the number, the rest is ignored
      break;
    }
  }
  if (inNum && idx < 4) out[idx] = num;
}

int compareVersions(const String& a, const String& b) {  // > 0 if a is newer than b
  int va[4], vb[4];  // [FORK] 4 parts instead of 3, so the fork can number its own releases (V6.1.0.1 is newer than V6.1.0)
  parseVersion(a, va);
  parseVersion(b, vb);
  for (int i = 0; i < 4; i++)
    if (va[i] != vb[i]) return va[i] > vb[i] ? 1 : -1;
  return 0;
}

// [V8 FIX] GitHub redirects the download to its file server. The redirects are followed here by hand (a fresh TLS connection per hop,
// the HTTP code of every hop is printed), because the automatic redirect of the update library ended with error -104 (unexpected HTTP code).
String resolveDownloadUrl(String url) {
  for (int hop = 0; hop < 5; hop++) {
    String loc;
    int code = 0;
    {
      WiFiClientSecure c;
      c.setInsecure();
#if !defined(ESP32)
      c.setBufferSizes(8192, 512);  // [V10 FIX] ESP8266: default BearSSL buffers need ~33 KB -> "last failed alloc" + reboot
#endif
      HTTPClient http;
      http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
      http.setTimeout(10000);
      if (!http.begin(c, url)) return "";
      const char* hk[] = { "Location" };
      http.collectHeaders(hk, 1);
      code = http.GET();
      loc = http.header("Location");
      http.end();
    }
    Serial.printf("Update: hop %d -> HTTP %d (free heap %u, largest block %u)\n", hop, code, ESP.getFreeHeap(), (unsigned)
#if defined(ESP32)
                  ESP.getMaxAllocHeap()
#else
                  ESP.getMaxFreeBlockSize()
#endif
    );
    if ((code == 301 || code == 302 || code == 303 || code == 307 || code == 308) && loc.length()) {
      url = loc;
      continue;
    }
    return (code == 200) ? url : String("");
  }
  return "";
}

// [V16 CHANGE 2] quiet error callback for the single download attempts: the red RESET message (update_error) only comes after the LAST attempt
void update_error_quiet(int err) {
  Serial.printf("Update: download attempt failed, error %d\n", err);
}

void installReleaseNow(const String& tag) {  // Download and install the update file of the release (called with as much free memory as possible)
  bootStage(STAGE_UPDATE);
  otaSetVer(tag);  // [V59] version shown in the texts of the update on the clock
  Serial.println("Update: installing release " + tag + " (" UPDATE_BIN_NAME ")");
  // [V16 CHANGE 2] WiFi power saving adds latency and lowers the speed: off during the download (weak signal = timeouts)
#if defined(ESP32)
  WiFi.setSleep(false);
#else
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
#endif
  xt.updErr = 0; xt.updRssi = 0; writeXtConfig();  // [V16 CHANGE 3] forget the error of an earlier attempt
  int lastErr = 0;
  for (int attempt = 1; attempt <= 3; attempt++) {  // [V16 CHANGE 2] up to 3 attempts
    Serial.printf("Update: attempt %d of 3, WiFi signal %d dBm\n", attempt, WiFi.RSSI());
    String url = "https://github.com/" UPDATE_REPO "/releases/download/" + tag + "/" UPDATE_BIN_NAME;
    String finalUrl = resolveDownloadUrl(url);
    if (!finalUrl.length()) {
      Serial.println(F("Update: the download address could not be resolved"));
      lastErr = -200;
    } else {
      WiFiClientSecure client;
      client.setInsecure();
#if !defined(ESP32)
      client.setBufferSizes(16709, 512);  // [V10 FIX] ESP8266: full TLS input record (the server does not support smaller ones), small output buffer
#endif
      ESPhttpUpdate.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);  // already resolved above
      ESPhttpUpdate.onStart(update_started);
      ESPhttpUpdate.onEnd(update_finished);
      ESPhttpUpdate.onProgress(update_progress);
      ESPhttpUpdate.onError(update_error_quiet);
      t_httpUpdate_return ret = ESPhttpUpdate.update(client, finalUrl);
      if (ret == HTTP_UPDATE_OK) {
        Serial.println(F("HTTP_UPDATE_OK"));
        return;
      }
      if (ret == HTTP_UPDATE_NO_UPDATES) {
        Serial.println(F("HTTP_UPDATE_NO_UPDATES"));
        return;
      }
      lastErr = ESPhttpUpdate.getLastError();
      Serial.printf("HTTP_UPDATE_FAILD Error (%d): %s\n", lastErr, ESPhttpUpdate.getLastErrorString().c_str());
    }
    if (attempt < 3) {
      delay(3000);  // short pause, then try again
      ESP_WDT_FEED();
    }
  }
  xt.updErr = lastErr;  // [V16 CHANGE 3] the web page shows this code
  xt.updRssi = WiFi.RSSI();
  writeXtConfig();
  update_error(lastErr);  // changes the colors and shows RESET
  ESP.restart();          // start clean
}

// [V10 FIX 3] ESP8266: during normal operation only ~27 KB of heap are free, not enough for the TLS download (error -1).
// So the update is done right after a restart: the version is remembered in the RTC memory (survives the restart), the clock restarts,
// and bootUpdateCheck() (called early in setup(), before the web server etc. are started) connects to the WiFi and installs it.
struct PendingUpdate {
  uint32_t magic;
  char tag[24];
};
const uint32_t PENDING_UPDATE_MAGIC = 0x57435550;  // "WCUP"

void installRelease(const String& tag) {
#if defined(ESP32)
  installReleaseNow(tag);
#else
  PendingUpdate pu;
  pu.magic = PENDING_UPDATE_MAGIC;
  memset(pu.tag, 0, sizeof(pu.tag));
  strlcpy(pu.tag, tag.c_str(), sizeof(pu.tag));
  ESP.rtcUserMemoryWrite(0, (uint32_t*)&pu, sizeof(pu));
  Serial.println("Update: restarting to install " + tag + " with free memory...");
  delay(500);
  ESP.restart();
#endif
}

void bootUpdateCheck() {  // called from setup() right after the LEDs are initialised
#if !defined(ESP32)
  PendingUpdate pu;
  if (!ESP.rtcUserMemoryRead(0, (uint32_t*)&pu, sizeof(pu))) return;
  if (pu.magic != PENDING_UPDATE_MAGIC) return;
  pu.magic = 0;  // clear first, so a failed update can never end in a restart loop
  ESP.rtcUserMemoryWrite(0, (uint32_t*)&pu, sizeof(pu));
  pu.tag[sizeof(pu.tag) - 1] = 0;
  String tag = String(pu.tag);
  Serial.println("Update: boot update of " + tag + ", connecting to the WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin();  // saved WiFi credentials
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 20000) {
    delay(250);
    ESP_WDT_FEED();
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println(F("Update: no WiFi, update cancelled"));
    xt.updErr = -201; xt.updRssi = 0; writeXtConfig();  // [V16 CHANGE 3]
    return;
  }
  Serial.printf("Update: WiFi connected, free heap %u, largest block %u\n", ESP.getFreeHeap(), (unsigned)ESP.getMaxFreeBlockSize());
  installReleaseNow(tag);
#endif
}


// ###########################################################################################################################################
// # Check for available updates:
// ###########################################################################################################################################
// Reads the newest version from GitHub into AvailableVersion. UpdateAvailable is set if it is newer than the running version.
bool readhttpfile(String& errorMessage) {
  bootStage(STAGE_UPDATE);
#if defined(ESP32)
  bool enoughMemory = ESP.getMaxAllocHeap() > 40000;
#else
  bool enoughMemory = ESP.getMaxFreeBlockSize() > 16000;  // [V10 FIX] with the small buffers about 12-14 KB in one block are enough
#endif
  if (!enoughMemory) {
    errorMessage = "memory";
    Serial.println(F("AUTOMATIC UPDATE: not enough free memory for the HTTPS connection to GitHub"));
    return false;
  }
  errorMessage = "github";
  WiFiClientSecure wifiClient;
  wifiClient.setInsecure();  // No certificate check (the update server used before was plain HTTP)
#if !defined(ESP32)
  wifiClient.setBufferSizes(8192, 512);  // [V10 FIX] ESP8266: small buffers, otherwise out of memory -> reboot
#endif
  HTTPClient http;
  http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
  http.setTimeout(10000);
  if (!http.begin(wifiClient, "https://github.com/" UPDATE_REPO "/releases/latest")) return false;
  const char* headerKeys[] = { "Location" };
  http.collectHeaders(headerKeys, 1);
  int httpCode = http.GET();
  String response = http.header("Location");  // .../releases/tag/<version>
  http.end();
  int pos = response.lastIndexOf("/tag/");
  if ((httpCode != 301 && httpCode != 302) || pos < 0) {
    Serial.println("AUTOMATIC UPDATE: Error response (" + String(httpCode) + ")");
    return false;
  }
  String version = response.substring(pos + 5);
  version.trim();
  if (version.length() == 0) return false;
  AvailableVersion = version;
  UpdateAvailable = compareVersions(AvailableVersion, WORD_CLOCK_VERSION) > 0;
  Serial.println("AUTOMATIC UPDATE: newest version on GitHub: " + AvailableVersion);
  errorMessage = "";
  return true;
}


// ###########################################################################################################################################
// # EOF - You have successfully reached the end of the code - well done ;-)
// ###########################################################################################################################################