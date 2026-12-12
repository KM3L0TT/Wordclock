// ###########################################################################################################################################
// #
// # WordClock code for the thingiverse WordClock project: https://www.thingiverse.com/thing:4693081
// #
// # Code by https://github.com/N1cls and https://github.com/AWSW-de
// # Fork: merge of the fork of https://github.com/jffbbb2011 (V6.2.0.8) and N1cls V6.4.1, with the French 11 x 11 and 16 x 16 plates
// # and further improvements (DHT22 temperature sensor, buzzer, light sensor ...): https://github.com/KM3L0TT/Wordclock
// #
// # Released under license: GNU General Public License v3.0 https://github.com/N1cls/Wordclock/blob/master/LICENSE.md
// #
// ###########################################################################################################################################
// ###########################################################################################################################################
// # [FORK] V6.4.1.56 (the last number follows the internal change marker, V6.4.1.56 = [V56]; before: V6.4.1.49 = [V49])
// # [FORK] [V188] A / R BRIGHTNESS: by default the A / R now follow the clock brightness (day / night / light sensor); the min / max percentages are used only with the new switch "manual intensity" (JSON alarm.a.man = al2.rsv[1]). EEPROM layout unchanged. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V224] V6.4.1.224: HISTORY SAVED BEFORE EVERY RESTART. The 48 h history of the dashboard graph (/hist.bin, V209) was saved only every 30 min, so a restart (update, restart button, MQTT / web restart, WiFi reset) lost up to 30 min of it. histSaveNow() now writes it just before the restart: local update (/update), update from GitHub (before the download, and before the restart if it fails), ClockRestart() (restart button, web page, MQTT, saved settings that need a restart), the two WiFi resets. It does nothing while the saved history has not been read yet (it would overwrite the good file with an empty one) or when there is nothing to save. The web page of the same version also changes (phone in landscape: narrower left column, gauge values under their title, shorter light sensor legend; PC: right column 20 % wider). Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V223] V6.4.1.223: PUSH BUTTON WHILE A RECALL (SNOOZE) WAITS. A single short press now shows the information (lit display: date / temperature / humidity ...) or the time (night mode "display off") also while an alarm / reminder is snoozed; it started nothing before because the button only watched for the double press. The information starts AL_DBL_MS (450 ms) after the release, when no second press followed; a double press still cancels the recall (RAPPEL + NOK) and shows nothing. Files changed: WordClockWithWeb.ino, index.html (note only).
// # [FORK] [V221] V6.4.1.221: NEW BUILD ESP32 WITH PSRAM (ESP32-WROVER, GPIO16 / 17 used by the PSRAM, LED on GPIO18 and DHT22 on GPIO25 by default). build.yml compiles it with PSRAM=enabled and publishes WordClockWithWeb.ino.ESP32PSRAM.bin (+ .factory.bin); settings.h: CHIP_FILE_ID = "ESP32PSRAM" when BOARD_HAS_PSRAM, so the update of a WROVER clock downloads the PSRAM file. A WROVER clock installed before must be flashed once with ESP32PSRAM.factory.bin. ESP32-S3: the GPIO 33..37 (octal PSRAM) are now always refused too, like 26..32 (pinReserved), whether the board has a PSRAM or not. Files changed: WordClockWithWeb.ino, settings.h, build.yml.
// # [FORK] [V220] V6.4.1.220: NIGHT A: back to brightness 1; steady, or blinking 0 / 1 while the alarm is snoozed; no fade at night. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V219] V6.4.1.219: NIGHT MODE "display off": (1) REMINDERS do not ring and do not light the display, no R (also when the button shows the time). (2) The night A uses the night brightness (light sensor: MIN); snoozed alarm = blinking, fade only between 0 and that value. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V218] V6.4.1.218: NIGHT A / R: the R of the reminders is shown too at night; blinking while snoozed, breathing with the mode "fade". The alarm wake-up of V217 uses exactly the night brightness (light sensor: MIN). Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V217] V6.4.1.217: FIX ALARMS / REMINDERS IN THE NIGHT MODE "display off": they rang but the display could stay dark (brightness 0 after a restart or a save during the night; also an alarm at the very minute the night ends). The display now lights up while they ring (night brightness at night) and goes dark again. Files changed: WordClockWithWeb.ino.
// # [FORK] [V216] V6.4.1.216: TEST OF THE CORNERS: it now follows the choice of the minute LEDs on screen (clockwise / counter-clockwise / custom order), even before saving. It always ran clockwise. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V215] V6.4.1.215: END OF THE TIMER: the end text scrolls ONCE and the sound / vibration are cut at the end of the text (30 s at most). The "ringing time" option is removed. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V214] V6.4.1.214: END OF THE TIMER: the sound / vibration are CUT at the chosen time, even in the middle of a long melody ("once" = 30 s at most). Default 30 s. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V213] V6.4.1.213: SOUND + VIBRATION AT THE END OF THE TIMER / of every pomodoro phase (web page Extras > Timer options): sound, vibration, volume, strength, ringing time (once / 10 / 30 / 60 s). The end text scrolls again while the signal plays; the push button or "Stop" of the timer ends it. New record tsRec behind all others (no saved setting moves). Default: silent. /api/extras: "tsig". Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V211] V6.4.1.211: VIBRATOR IN THE GAMES. /api/tone?vib=<ms>&n=<pulses>&vpow=<10..100> gives short pulses on the vibrator when it is switched on (Extras > Alarms) and has a pin; independent of the buzzer and of the Tetris music, nothing while an alarm / reminder / notification runs. The answers of /api/tone hold "vib":true|false. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V210] V6.4.1.210: RESET OF THE GAME SCORES. POST /api/scores {"g":"snake","reset":1} clears the top 5 of one game, {"g":"all","reset":1} clears all the games; the file /scores.bin is rewritten at once. Buttons RESET / RESET ALL under the HIGH SCORES table of the web page (with a confirmation). Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V209] V6.4.1.209: (1) FIX compile error 'ScSlot does not name a type': struct ScSlot moved to the top of the file (the Arduino prototype generator needs the type before scFind()). (2) GAME SCORES (top 5 of each game) are saved in LittleFS (/scores.bin, written only when a score enters the top 5) and survive a restart. (3) HISTORY OF THE DASHBOARD GRAPH (temperature / humidity / barometer, 48 h) is saved in LittleFS (/hist.bin, 2889 bytes) every 30 min (HIST_SAVE_EVERY samples) and when the altitude changes; at the start it is read back and the hole of the restart is filled with "no value" slots (the slots stay 5 minutes apart). If the clock does not know the time within 90 s, or the hole is 48 h or more, the history starts again empty. At most 30 min of history are lost at a restart. Both files need the file system partition (ESP32: scheme with a SPIFFS partition, e.g. "Minimal SPIFFS"); without it everything stays in RAM like before. A LittleFS image flashed later would erase them. Files changed: WordClockWithWeb.ino only (the page is unchanged: no need to rebuild webpage.h).
// # [FORK] [V208] V6.4.1.208: GAME MUSIC ONCE. /api/tone?mel=73&once=1 plays the sound one time only (Tetris: the tune at the start of the game, no loop); the answer holds "dur" (ms). Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V207] V6.4.1.207: SOUNDS OF ALL THE GAMES. /api/tone?mel=<sound>&vol=<%> plays a sound of the alarms in a loop as game music (Tetris uses the Tetris tune, sound 73); /api/tone?f=0 stops it. The music stops by itself when the game picture is no longer sent, when an alarm rings or when the buzzer is switched off. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V206] V6.4.1.206: GAME SIMON, VOLUME. /api/tone accepts vol=5..100 (percent): the volume of the game notes (a passive buzzer; an active buzzer has no volume), independent of the volume of the alarms. Without vol the volume of the alarms is used. File changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V205] V6.4.1.205: GAME SIMON, sounds. New endpoint /api/tone?f=<Hz>&ms=<ms>: plays one short note on the buzzer of the alarms when it is switched on (passive buzzer: the note; active buzzer: a beep). The answer says whether a buzzer is switched on, so the page can stay silent without one. Nothing is played while an alarm, a reminder or a notification uses the buzzer. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V201] V6.4.1.201: SHARED HANGMAN. New endpoint /api/hang (GET = state, POST cmd new / let / clear): the word, the letters used and the mistakes are kept in the RAM of the clock (about 50 bytes, lost at a restart), so the host and the guest each use their own phone and both see the same game. The word is never sent while the game runs (mask with _ for the missing letters), only when it is won or lost. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V187] NIGHT A: new switch "A at night" (web page Alarms > A / R indicator, JSON alarm.a.night = al2.rsv[0]): in the night mode "display off" the A of the 16 x 16 plate stays lit very dim while an alarm is armed or snoozed. Default off. EEPROM layout unchanged. Files changed: WordClockWithWeb.ino, index.html. WC_VERSION_STR in settings.h / header not changed.
// # [FORK] [V186] V6.4.1.186: PUSH BUTTON IN THE NIGHT MODE "display off": a short press (30 ms .. 1.5 s) now shows the TIME for the PAUSE time of the scrolling texts (web page: Texts > Pause, txt.holdMs) at the NIGHT brightness (with the light sensor = its minimum), then the display goes dark again; a new press while it shows restarts the time. Until now the press did nothing there (the request was dropped, ShowTheTime() is not called while the display is off). Only the time is drawn (no texts / date / temperature). Day mode and dimmed night mode: unchanged (next information). Files changed: WordClockWithWeb.ino, index.html (help text of the night mode).
// # [FORK] [V185] V6.4.1.185: TIME OF THE RTC ITSELF IN THE STATUS. /api/state "status" gets rtcNow (local time "YYYY-MM-DDTHH:MM:SS", read from the RTC chip: DS3231 first, PCF8563 if there is none or if its time is not usable; absent when there is no RTC or it lost its time). The web page (Time tab) shows the NTP time and the RTC time on their own rows, with the gap between them, because they are not always the same (now only shows the time of the ESP clock). Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V184] V6.4.1.184: NEW YEAR, REPETITIONS OF THE DAY, FRENCH CLOCK: ONE text "Bonne année 2027 & Meilleurs vœux" (was two texts one after the other). The first 15 minutes (00:00 - 00:14) keep the two separate French texts. Other languages unchanged (one text with the year).
// # [FORK] [V183] V6.4.1.183: NEW YEAR, REPETITIONS OF THE DAY (after 00:14): the OPENING animation (year digit by digit + fireworks) is back; the texts of the language of the clock follow each other at once (French: "Bonne année 2027" then "Meilleurs vœux", no fireworks / pause between them), then the year + final bouquet at the end. Test entries "daytime repetition" renamed "(journée)" / "(daytime)" ... on the web page.
// # [FORK] [V182] V6.4.1.182: NEW YEAR, REPETITIONS OF THE DAY + TEST. (1) 00:00 - 00:14: unchanged (opening with the year, fireworks between the texts, final year + bouquet). (2) After 00:14: NO opening animation and no fireworks between the two French texts (a pause instead): the texts of the language of the clock, then the year + final bouquet at the END. (3) New test buttons "daytime repetition" (Christmas / New Year / Halloween): {"what":"greet","kind":1|2|3,"day":1} (triggerGreetNow + 0x10). Files changed: WordClockWithWeb.ino, index.html (3 entries in the test list, 4 languages).
// # [FORK] [V181] V6.4.1.181: GREETING REPETITIONS IN ONE LANGUAGE. Christmas, New Year and Halloween: the first 15 minutes (00:00 - 00:14) run as before (all languages); the repetitions after 00:14 (every 30 min) show only the text of the language of the clock (switchLangWeb: DE / EN / ES / FR). New Year, French clock: both French texts "Bonne année 2027" + "Meilleurs vœux". The pictures (tree, pumpkin, ghosts) and the year animations (opening / final bouquet) belong to the first / last text really shown. The tests of the web page still run all languages. Files changed: WordClockWithWeb.ino, index.html (text of greetSub, 4 languages).
// # [FORK] [V180] V6.4.1.180: NEW YEAR GREETING. (1) "Meilleurs vœux" without the year again (the other texts keep it). (2) At the END, after the last text (German), the year comes back by explosions (nyYearShow(true)): one digit per firework as at the start, then the year stays 2.8 s while a final BOUQUET of bursts (a new one every 2 frames, up to 3 at once, random place / colour, plus sparkles) explodes around it, then it fades out. Files changed: WordClockWithWeb.ino, index.html (version note).
// # [FORK] [V179] V6.4.1.179: NEW YEAR COUNTDOWN. (1) The digits are WHITE and fill with RED from the bottom, line by line (10 lines, one every ~5 s): 59 = all white, 10 = all red, 9..1 red (nyCdCol(); no longer the colour of the clock). (2) The fade in of every new digit now starts at 10 (was 5), starts at 25 % and is linear over 300 ms (was 0 % -> 100 % quadratic over 700 ms, which looked like a dark gap): the new digit lights up quickly. No fade out: the old digit is replaced at once. Files changed: WordClockWithWeb.ino, index.html (page: only the version note).
// # [FORK] [V178] V6.4.1.178: NEW YEAR GREETING WITH THE YEAR. (1) New opening animation (nyYearShow()): a rocket rises to the place of each digit of the year (2 x 2 digits of the 3 x 5 font, "20" over "27"), every burst has the colour of its digit and the digit FADES IN with the explosion (320 ms), quickly one after the other; the year stays 1.1 s, fades out, then the usual fireworks (2.5 s, was 3 s) and the texts. (2) The year is added to the texts: "Bonne année 2027", "Meilleurs vœux 2027", "Happy New Year 2027" ... (nyYearNow(): on 1 January the real year, a test in December shows the coming year). Same events as the other firework animations (fwLaunchAt / fwBurstStart), so the sound 84 stays in step. Test of the Halloween colour: label without "(30 s)" (page only). Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V177] V6.4.1.177: BRIGHTNESS SHOWN BY THE WEB PAGE IN THE NIGHT MODE. "lumNow" of /api/lum and /api/state was curIntensity() (= the light sensor value whenever the sensor is on), so the page showed the sensor brightness although the night mode had the display off or locked the brightness. It now sends brightnessNow(), the value really used for the LEDs: day = curIntensity(), night dimmed = curIntensityNight() (Min of the sensor / Night value), night display off = 0, lamp mode = night value. The page V177 shows the same values (0 / Min) and hides the fade arrow while the night mode locks the brightness. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V176] V6.4.1.176: HALLOWEEN BATS ON THE CLOCK (Display > Festive effects). On 31 October the 2 purple bats of the Halloween greeting (bats[] / batStep()) now also fly across the clock between the letters of the time, as the snow (Christmas) and the sparkles (New Year): festive effect kind 3 in festiveKindToday(), same rules (greetings on, 31 Oct all day with the option "festive effects all day", else 00:00 - 00:14), only on dark LEDs (batFesDraw() through fesPut()), test {"what":"fest","kind":3}. Rebuild webpage.h with the page V176.
// # [FORK] [V175] V6.4.1.175: HALLOWEEN COLOUR OF THE TIME, (1) OWN UNIT per letter / per word (fx.halUnit, bit 1 of xmasCfg.hal, bit 0 = switch; independent of the Christmas unit: xmasPerLetter() asks halWordUnit() while halTimeOn()), (2) TEST BUTTON: {"what":"halcolor","unit":0|1} = the Halloween colour of the time for 30 s whatever the date is (halTestUntil / halTestUnit, ended by the STOP button and by the other tests like the Christmas colour test). Rebuild webpage.h with the page V175.
// # [FORK] [V174] V6.4.1.174: HALLOWEEN COLOUR OF THE TIME (web page: Display > "Halloween color for the time", key fx.halOn). On 31 October, all day, the time is shown in the colours of the Halloween greeting text (greetColor(3): orange, purple, slime green in turn), every letter or every word its own colour like the Christmas setting (xmasCfg.unit). Own switch stored in the former reserved byte of xmRec (xmasCfg.hal, no record moves, old records = off), independent of the greetings and of the Christmas switch: halTimeOn() makes xmasTimeOn() true, xmasColorFor() returns greetColor(3, idx). Rebuild webpage.h with the page V174. The page V173 (phone: a new tab starts at the top of the tab content; events of the mini dashboard "Dans x j : ...") is page only.
// # [FORK] [V167] V6.4.1.167: TREND of a manual test value, page = clock. (1) The web page now SENDS the reference reading it used for its preview (rt / rh / rp with the test request) and the clock uses it instead of reading the sensor again (the sensor moves a little between the two readings, which changed the level at a limit). (2) The difference is rounded to 0.001 on both sides (float on the clock, double on the page: 21.3 - 21.0 gave 0.2999992 on the clock and 0.3000000000000007 on the page). Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V166] V6.4.1.166: TREND ARROWS / SYMBOLS of the web preview now match the clock. Cause: /api/state sent the humidity rounded to an integer (humVal) and the page computed the forced trend (manual test value - current real reading) with it, while the clock uses the unrounded reading: at a limit (humidity 65 - 57.4 = 7.6 -> moderate, fade; page 65 - 57 = 8 -> rapid, blink) the two differ. /api/state gets tempRaw (2 decimals) and humRaw (1 decimal); pvSensor() of the page uses them. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V165] V6.4.1.165: RAINBOW "per word": the PARENTHESES of the comfort word (temperature / humidity) and of the forecast word (barometer) now have their OWN colour, the same for "(" and ")", different from the word inside: "(Confortable)" = one colour for the two brackets + one colour for the word. rbUnitOfCell(): in a word that starts with "(" the brackets get unit + 1, the letters keep the unit of the word (the count of units stays right: the closing bracket is the highest unit). Also: the comfort / forecast word had colour unit base 0 = the SAME colour unit as the digits; its base now follows the stops (digits, unit, arrow) so the value, the word and the brackets all differ. Per letter: unchanged (every character has its own colour anyway). Files changed: WordClockWithWeb.ino, index.html (preview -> rebuild webpage.h).
// # [FORK] [V164] V6.4.1.164: DATE: new option "Year on 2 digits" (2026 = 26; web key txt.dateYear2, stored in txt.dateYear: 0 = no year, 1 = 4 digits, 2 = 2 digits, old records unchanged). Numeric date (all styles) and date as text (formats 1..3); the 2 digits fit the panel, so no double pause. Files changed: WordClockWithWeb.ino, index.html (switch + texts + preview -> rebuild webpage.h).
// # [FORK] [V163] V6.4.1.163: DATE, style "scroll with stops": (1) the year YYYY of the numeric date stops twice like the barometer ("20" then "26"). (2) The date as TEXT (formats 1..3, "Mercredi 9 décembre 2026") stops on the DAY and on the YEAR ("20" then "26"): weekday / month in the scrolling font, day / year in the digit font, one chained strip (dateShowTextStops()). French 1st ("1er"): only the year stops. Own text (format 4) unchanged. Files changed: WordClockWithWeb.ino, index.html (preview).
// # [FORK] [V162] V6.4.1.162: (1) the COMFORT word (temperature / humidity) and the FORECAST word (barometer) of the scroll styles are between parentheses: "(Confortable)", "(Beau temps)" (they follow the value at once, now it is clear that they are a comment on it). (2) Manual test value of the web page: the trend arrow / symbol (if the option "Show the trend" is on) is FORCED = manual value - current real reading (temperature / humidity: 0.3 / 1.5 degC and 2 / 8 % per hour limits, barometer: 1.0 / 3.0 hPa limits), so the arrows can be previewed; without a real reading the normal trend is used. Files changed: WordClockWithWeb.ino, index.html (preview).
// # [FORK] [V161] BAROMETER, scroll with stops: (1) a number of 100 or more (1013, 760, humidity 100) is ONE block that scrolls and stops twice: on its first 2 digits, then on the rest (txtSeg.cut, txtCutPos()), no blank column between the pages. txtSeg moved to the top of the file (compile error 'txtSeg does not name a type'). (2) The trend arrow is now its own STOP after the unit, drawn like the arrow of the temperature / humidity (before: scrolling-font glyph inside the weather text, no stop). Files changed: WordClockWithWeb.ino, index.html (preview). WC_VERSION_STR raised to V6.4.1.161. BaroTrend / txtSeg moved to settings.h.
// # [FORK] [V160] V6.4.1.160: SCROLL WITH STOPS, CHAINED: version number raised (the V159 code was in the file but the version still said V158, so it was impossible to tell which build is flashed). The unit (hPa / mmHg / inHg), the weather word of the barometer and the comfort word of the temperature / humidity are parts of the SAME strip as the stops (TXT_SEG_TEXT in txtShowStops()), never separate scrolling texts. The empty space after a scrolling-font part is now TXT_STOP_GAP like everywhere else (was 6 more columns = a visible hole before the next word). Files changed: WordClockWithWeb.ino only.
// # [FORK] [V158] V6.4.1.158: TEMPERATURE, scroll styles (scroll / scroll with stops): decimal 0 = no decimal shown, like the compact styles. Before, only the compact styles hid the decimal when it was 0 (test cdec); the scroll styles always used the text numDec, so 21.0 was shown "21.0" (or "21,0" depending on the separator). Now, when the decimal is 0, showCurrentTemp() uses the integer numInt: the text scrolls "21" + degree sign + C instead of "21.0" + degree sign + C. In the style "scroll with stops" the stop on the decimal part is gone too (no separator in the text = nothing to cut, txtShowValue() makes no decimal stop). Also covers the fallback of a compact style that does not fit (scroll with stops). Files changed: WordClockWithWeb.ino only (showCurrentTemp).
// # [FORK] [V157] V6.4.1.157: HISTORY OF THE DASHBOARD GRAPH: no curve after a night. histTick() was called from ShowTheTime(), which loop() does NOT call while the display is off at night (night mode with the LEDs off), so nothing was recorded all night. It is now called from loop() (every pass, only one sample every 5 minutes), also with the display off. The history lives in RAM: it starts again empty after every restart / flash. File changed: WordClockWithWeb.ino only (the page is unchanged).
// # [FORK] [V156] V6.4.1.156: BAROMETER, style "scroll with stops": the UNIT was never drawn on the clock (the digit font has no letters). The number stops as "10" stop "13" stop, then the unit ("hPa", "mmHg", "inHg") scrolls through with the lowercase letters of the scrolling texts (17 columns: it cannot stop on the panel). The stops use DigitsScope like the temperature; showScrollTextSpeed() adds txtUnitBase to the colour units (0 elsewhere). Files changed: WordClockWithWeb.ino, index.html (preview: same + no more crash).
// # [FORK] [V155] V6.4.1.155: BAROMETER, style "scroll with stops": the unit was missing / the number did not stop. The number is now cut in stops like the temperature: 1013 hPa = "10" stop "13" stop "hPa" stop (then arrow / weather word); inHg 29.92 = "29" stop ".92" stop "inHg"; mmHg (3 digits) in one stop when it fits. The unit is the last stop (option "Show the unit" OFF = no unit stop); INFO / MESSAGE and the rainbow colour units continue behind all the stops. Files changed: WordClockWithWeb.ino, index.html (preview + order of the options of the barometer -> rebuild webpage.h).
// # [FORK] [V153] V6.4.1.153: (0) TEMPERATURE bar scale 5 -> 40 C (was 10 -> 35: TXT_BAR_TEMP_MIN / MAX, same as the Dashboard gauge and the preview of the web page; the legend dots keep their lines, their colours follow the new scale). (1) TEMPERATURE compact + bar (16 x 16): the 5 legend dots are now evenly spaced, one every 2 lines (L11, L09, L07, L05, L03; before: the exact middle of each level on the 10 -> 35 C scale = two pairs stuck together and a gap); colours unchanged. (2) DECIMAL SEPARATOR of the temperature in the SCROLL styles (web key txt.tempDecSep, stored in wdCfg.pad = the former pad byte: 0 = point "21.5" (default, old records), 1 = comma "21,5", 2 = spaced comma "21 , 5", 3 = spaced point "21 . 5"; the comma is a real drawing (placeholder \x05, same shape as the date comma: dot + tail down-left; drawText() had no glyph for ',' = nothing was shown), the spaced point is \x06 (isolated dot, 1 empty column more on each side); the compact styles are unchanged. (3) Scroll styles: the DEGREE SIGN is now drawn before the C (placeholder \x07, ring of 4 dots), and the style "scroll with stops" has one stop per part: integer part, decimal part (separator + digit), "degree + C", arrow. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V150] V6.4.1.150: TEMPERATURE colours of compact + bar: 5 levels with the colours of the barometer REVERSED (< 16 dark blue = cold, 16..19 cyan = cool, 19..25 green = comfortable, 25..29 orange = warm, >= 29 red = hot; same limits as the comfort words of the dashboard), gradient of +/- 1 degree around each limit (txtTempHue()). The gauge is now a GRADIENT (each cell has the colour of its own temperature; the other plates: the dim track too) and the 16 x 16 legend has 5 dots (one per level, at the line of the middle of the level) instead of 3. Humidity and barometer unchanged. Page: V150 (preview, dashboard gauge, hint).
// # [FORK] [V149] V6.4.1.149: TREND and WORD are two separate options for the three sensors. Temperature / humidity: "Show the trend" (V146) + NEW "Show the comfort word" (txt.tempCmf / txt.humCmf, wdCfg.trend bits 3 / 4, default off): in the scroll styles the word scrolls after the value (temperature: Froid < 16 < Frais < 19 < Confortable < 25 < Chaud < 29 < Tres chaud; humidity: Sec < 35 <= Confortable <= 65 < Humide; same limits and words as the dashboard of the web page, DE / EN / ES / FR), compact styles: no word. Barometer: NEW "Show the trend" (press.trend, wdCfg.trend bit 2, default off) = arrow in the scroll styles + symbol + / - / = in compact (16 x 16), one dot / three dots at the bottom of the thermometer; "Show the weather" (press.wx) = the forecast word only (scroll styles), it no longer switches the arrow / symbol (V148 undone). Files changed: WordClockWithWeb.ino, index.html (switches, texts, preview -> rebuild webpage.h).
// # [FORK] [V148] V6.4.1.148: BAROMETER, the option "Show the weather" (press.wx) now also switches the TREND SYMBOL of the compact styles (16 x 16), like "Show the trend" of the temperature / humidity: ON = symbol + / - / = when a trend exists (bottom of the thermometer = one white dot), word MESSAGE not available in compact; OFF = no symbol, three white dots at the bottom, MESSAGE as chosen. Scroll styles unchanged (ON = arrow + forecast word). Before, the symbol was always shown. Files changed: WordClockWithWeb.ino, index.html (texts + preview -> rebuild webpage.h).
// # [FORK] [V147] V6.4.1.147: BOTTOM OF THE THERMOMETER on the 16 x 16 (compact + bar) depends on the trend symbol: temperature / humidity with the option "Show the trend" ON = ONE white dot (F of L15 C03, room for the symbol, as in [V145]); OFF = the ball / square of before ([V38], M / Q stay white until the level reaches them). Barometer: trend available (symbol shown) = ONE white dot; no trend (first hour after a start) = THREE white dots centred at the bottom (L15 C02-C04). New flag txtBarSym (set by the callers). Files changed: WordClockWithWeb.ino, index.html (preview -> rebuild webpage.h).
// # [FORK] [V146] V6.4.1.146: OPTION "SHOW THE TREND" for the temperature and the humidity (web keys txt.tempTrend / txt.humTrend, default OFF; stored in wdCfg.trend = the former pad byte of the words record: bit 0 temperature, bit 1 humidity, old records = 0 = off). ON = trend over 1 h ([V145], thTrendLvl()) in EVERY style: scroll = arrow after the value ("21.5C ->", cells 0x11..0x15 now drawn by printSymbolAt(), a blank ' ' = 2 columns), scroll with stops = an own stop for the arrow after the unit, compact / compact + bar on the 16 x 16 = the lit symbol + / - / = of [V145] (other plates: no symbol in the compact styles). OFF = no trend at all, MESSAGE as chosen. Files changed: WordClockWithWeb.ino, index.html (switches + preview -> rebuild webpage.h).
// # [FORK] [V145] V6.4.1.145: TREND SYMBOL FOR THE TEMPERATURE AND THE HUMIDITY (French 16 x 16 plate, compact and compact + bar), like the barometer ([V114]): + / - / = lit with the letters of the plate (+ = r of QUART, SSA of MESSAGE, N of VINGT; - = SSA; = = SSA + ING), steady = fixed, moderate = breathing fade, rapid = fast blink. Trend over 1 h = same rule as the dashboard of the web page ([V140]): value - mean of up to 3 slots of the 5 minute history around 60 min ago (thTrendLvl()), limits 0.3 / 1.5 degC per hour and 2 / 8 % per hour, nothing before 1 h of history. MESSAGE is never lit while the symbol is shown (it is under SSA). The THERMOMETER of the 16 x 16 now ends at the bottom with ONE white dot (the F of L15 C03), exactly like the barometer: the 3 x 3 ball / square no longer touches the symbol; M / Q are normal gauge cells. Files changed: WordClockWithWeb.ino, index.html (preview -> rebuild webpage.h).
// # [FORK] [V144] V6.4.1.144: VERSION NUMBER ONLY, no change of the firmware logic. It carries the web page of V144 (page only): Wi-Fi signal in % also in the Network tab, light / dark switch in the header, 5 quality words (excellent, good, fair, medium, bad) in the Wi-Fi pill of the mini dashboard, the tooltip and the Network tab. Rebuild webpage.h from index.html. Files changed: WordClockWithWeb.ino (version number V6.4.1.140 -> V6.4.1.144, this header), index.html.
// # [FORK] [V140] V6.4.1.140: VERSION NUMBER ONLY, no change of the firmware logic. It carries the web page of V140 (page only): Dashboard trend over 1 h of the temperature and humidity (arrow + difference, from the 5 minute history), comfort words under the temperature / humidity labels, and the Wi-Fi / NTP / RTC pills back in the left mini dashboard. Rebuild webpage.h from index.html. Files changed: WordClockWithWeb.ino (version number V6.4.1.139 -> V6.4.1.140, this header), index.html.
// # [FORK] [V139] V6.4.1.139: VERSION NUMBER ONLY, no change of the firmware logic. It carries the web page of V139 (page only): the brightness and light sensor bars (left list, Dashboard, LED tab) now use the gradient look of the temperature / humidity / barometer gauges (dark - amber - pale yellow, range outlined, outside dimmed, round marker), and the round marker with the number on the light graph is filled with the brightness colour. Rebuild webpage.h from index.html. Files changed: WordClockWithWeb.ino (version number V6.4.1.123 -> V6.4.1.139, this header), index.html.
// # [FORK] [V123] V6.4.1.123: BAROMETER TREND + FORECAST NOW USE THE 5 MINUTE HISTORY (hiP, last 3 h = 36 slots) instead of their own 10 minute history: baroHist / baroTick() / baroReset() removed (-72 bytes of RAM, one sensor read less), baroTrend() moved below histTick(). Each end of the window = mean of up to 3 valid points (less noise), the difference is still scaled to 3 h (same limits 1.0 / 3.0 hPa), no trend before 60 min between the first and the last valid point. A missing slot (HIST_NA_P) is skipped; changing the altitude clears hiP, so the trend restarts (as before). status.baro: new "step" (5 = minutes per slot, n slots = (n - 1) x step min), "h" (3 h array) removed (the page no longer uses it since V122). Page V127 reads step.
// # [FORK] [V122] V6.4.1.122: HISTORY OF THE DASHBOARD GRAPH = 48 h, one value every 5 minutes (576 samples of temperature, humidity and sea level pressure, 2880 bytes of RAM, histTick(); replaces the 18 sample / 3 h history thTick() of [V118]). New endpoint GET /api/hist (sent in chunks): step, seq, t / last = time of the newest sample, temp (tenths of a degree), hum (%), baro (tenths of hPa), the oldest first, null = no value (a slot is written even without sensor, so the points stay exactly 5 minutes apart: the time of every point = newest - (n - 1 - i) x step). /api/lum and /api/state get "hseq" (+1 with every sample): the page loads /api/hist only when it changes. /api/state no longer sends tempH / humH. Barometer: baroTick() (10 min, 3 h), baroTrend() and the forecast are UNCHANGED; status.baro.h stays. Altitude change: the stored pressures are invalidated (histBaroReset()). Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V143] RINGING STATE FOR THE WEB PAGE: new alRingBits() (0 = nothing rings, 1 = an alarm rings, 2 = a reminder rings, from alRing) sent as "alRing" in /api/lum and in the "status" of /api/state. The page uses it for the Snooze / Stop buttons instead of estimating the ringing from the schedule. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V120] V6.4.1.120: PUSH BUTTON: (1) the hold that stops an information shown by the button (temperature, humidity ...) and brings the time back is now 0.5 s (BTN_INFO_EXIT_MS, was 2 s). (2) New order of the information: temperature -> humidity -> pressure -> sunrise / sunset -> date (BTN_INFO_ORDER, was date first). Files changed: WordClockWithWeb.ino.
// # [FORK] [V119f] TIME OF THE CLOCK IN THE STATUS: /api/state "status" gets now (local time "YYYY-MM-DDTHH:MM:SS", only when the time is valid) and timeSrc ("ntp" = NTP synced less than 3 h ago, "rtc" = RTC, "manual" = set by hand, "none" = no valid time). The web page uses it for the preview (RTC / NTP time instead of the browser time) and for the "Time" row of the System tab. Only the status JSON changes. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V118] V6.4.1.118: TEMPERATURE / HUMIDITY HISTORY like the barometer: one sample every 10 minutes, 18 samples = 3 h, in RAM (thTick()). /api/status gets tempH (tenths of a degree) and humH (percent), the oldest first. The dashboard draws a graph under each gauge. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V117] V6.4.1.117: PUSH BUTTON = NEXT INFORMATION. A short press (30 ms .. 1.5 s) when nothing runs (no animation / text, no alarm, snooze, timer, stopwatch, game or lamp mode) shows the next information: date -> temperature -> humidity -> pressure -> sunrise / sunset -> date ... (sensors / location missing = skipped). A short press while such a text runs stops it and shows the NEXT one at once (press, press, press ...). Other texts / animations: a short press only stops them, as before. Files changed: WordClockWithWeb.ino (checkResetButton, btnInfoShow, ShowTheTime, cancelRunningTest). WC_VERSION_STR in settings.h / header not changed.
// # [FORK] [V116] V6.4.1.116: SENSOR HEALTH. GY-21 / HTU21D, AHT20 and BMP280 stayed "detected" for ever once found, even unplugged. snsTick() now probes them every 10 s (DHT22: result of tempUpdate()); 3 misses = failed. The sensors seen once are stored (new record snRec behind all others, no setting moves), status key sns {seen, ok}, POST /api/sensorforget {k} removes one. A failed GY-21 / AHT20 no longer blocks the other temperature source. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V115] V6.4.1.115: GREETINGS WAKE THE DISPLAY IN THE NIGHT MODE "display off". Until now nothing but the alarms / reminders ran while the night mode kept the display off (greetings, birthdays, notifications, timer, countdown and their sound / vibration are all started from ShowTheTime(), which DayNightMode() does not call then). Now, when the greetings are on (fx.greetOn), the display lights up for the Christmas / New Year / Halloween greeting from 00:00 to 00:14 (same rhythm as by day: every 2 minutes, Halloween once), with its sound / vibration as chosen, at the NIGHT brightness (curIntensityNight()); the New Year countdown (fgRec.cd) does the same from 23:59:01 on 31.12., then the greeting follows at midnight. The repetitions every 30 minutes after 00:14 stay dark (they wait for the display to come on again, as before). Night mode "dimmed" and the day are unchanged. New nightWakeTick() called by DayNightMode(). Files changed: WordClockWithWeb.ino, index.html (hint texts nHint1 + greetNote, 4 languages -> rebuild webpage.h).
// # [FORK] [V114] V6.4.1.114: BAROMETER (the "Pressure" module is now "Barometer" on the web page, the JSON key stays 'press'). (1) History in RAM: the sea-level pressure every 10 minutes, 18 samples = sliding 3 h window (baroTick()). (2) Trend over 3 h: stable |d| <= 1.0 hPa, moderate 1.0..3.0, rapid > 3.0 (rise or fall); after a restart no trend during the 1st hour, a partial trend (scaled to 3 h) between 1 h and 3 h, the full trend after 3 h (baroTrend()). (3) Simplified Zambretti forecast = pressure range (< 985 storm, 985..1004 rain / wind, 1005..1020 variable, 1021..1034 fine, >= 1035 very fine) x trend, words in DE / EN / ES / FR (BARO_WORD, UTF-8, accents drawn by toCells()). (4) Arrow glyphs (cells 0x11..0x15 = up, up-right, right, down-right, down) in the scrolling font. New option press.wx "Show the weather" (prRec.wx = the former pad byte, default off): scroll styles = value + unit + arrow + weather word, rainbow: the word has its own colour. (5) Compact styles on the French 16 x 16 plate: trend symbol lit with the letters of the plate (+ = r of QUART, SSA of MESSAGE, N of VINGT; - = SSA; = = SSA + ING): steady = fixed, slow / moderate = fade, rapid (> 3 hPa / 3 h) = fast blink. (6) Compact + bar (temperature, humidity, pressure): the word MESSAGE is never lit (it is inside the gauge). (7) /api/status gets the object 'baro' (n, ok, full, lvl, d, h = history in tenths of hPa, wx = word number). Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V114b] NEW YEAR COUNTDOWN: from 9 to 1 ONE centred digit (not 09 .. 01); from 5 to 1 every digit FADES IN (700 ms, quadratic) instead of the fast blink (which could stutter).
// # [FORK] [V113] V6.4.1.113: PRESSURE colours with GRADIENTS between the 5 weather ranges (V112 had hard steps): every range keeps its plain colour (red < 985, orange 985..1004, yellow-green 1005..1020, cyan 1021..1034, dark blue >= 1035 hPa) and the colour fades into the next one over TXT_PRESS_BLEND hPa on each side of the limit (default 4: 981..988, 1001..1008, 1017..1024, 1031..1038). txtPressHue() replaces txtPressZone(). Files changed: WordClockWithWeb.ino, index.html (preview pvBarColor() + gauge PRESS_STOPS of the status box -> rebuild webpage.h).
// # [FORK] [V112] V6.4.1.112: COLOURS OF THE PRESSURE (compact + bar, gauge, bulb and the 3 legend dots of the 16 x 16): 5 weather ranges instead of the old blue - green - orange gradient. < 985 hPa red (storm / deep low), 985..1004 orange (rain / wind), 1005..1020 yellow-green (variable / normal, 1013 hPa), 1021..1034 cyan (fine weather, high), >= 1035 dark blue (very fine / dry, strong high). Hues in the defines TXT_PRESS_HUE_* (txtBarColor()), limits in txtPressZone(). The scale of the gauge (960..1060 hPa) is unchanged. Files changed: WordClockWithWeb.ino, index.html (preview pvBarColor() -> rebuild webpage.h).
// # [FORK] [V111] V6.4.1.111: (1) PRESSURE compact / compact + bar, rainbow "per word" / "per letter": the lit unit (H p A / MM + HG / IN + HG) had almost the SAME colour as the digits. Cause: txtDecorN was not set for the pressure, so the decor started at unit 20; with INFO (unit 20) the unit got unit 21, and 21 x golden angle (40503 / 65536) is almost a whole number of turns: unit 21 = unit 0 (hue 8 degrees apart). Now, like the temperature / humidity ([V46]), showCurrentPressure() sets txtDecorN = number of colour units of the digits (per letter: the longer of the two lines, because both start at unit 0; per word: 1), so INFO / MESSAGE and the unit continue right after the digits and never share their colour. (2) Texts: the DHT22 is NOT a 1-wire sensor (single-wire protocol of its own, not Dallas 1-Wire): comments and header corrected (the label of the web page is in index.html -> rebuild webpage.h). Files changed: WordClockWithWeb.ino.\n// # [FORK] [V110] V6.4.1.110: ESP32 (classic WROOM / WROVER): the LED data is now sent by NeoPixelBus with the I2S1 hardware + DMA (NeoEsp32I2s1Ws2812xMethod) instead of the RMT driver of Adafruit_NeoPixel, whose interrupt refill was disturbed by the WiFi / web server (coloured artifacts on the ESP32, none on the D1 mini). Adafruit_NeoPixel stays the pixel buffer (setPixelColor, brightness, overlays unchanged); only the final transmission changed (WCPixels::txRaw(), called by showRaw()). The NeoPixelBus object is recreated when the LED pin or the strip length changes. ESP8266 and other ESP32 variants (S2 / S3 / C3 / C6): unchanged (Adafruit_NeoPixel::show()). NEW LIBRARY to install: NeoPixelBus by Makuna. Files changed: WordClockWithWeb.ino.
// # [FORK] [V109] V6.4.1.109: LETTER MATRIX V7 of the 16 x 16 plate (fewer identical letters that touch): WIFI one column to the right (L10 C11-C14, filler M in C10), INFO one column to the right (L14 C12-C15, filler W in C11; the unused W_P of L14 C15 is covered by the O of INFO), TROIS and QUATRE swapped (L05: TROIS C03-C07, Y C08, QUATRE C09-C14). QUART stays (L13 C03-C07), mmHg unchanged (M of L13 C08 + M of DEMIE). Side contacts of identical letters 11 -> 6 (pp of RAPPEL, TT, SS, I/I CINQ-MINUIT, O/O CONFIG-MOINS, r/r TIMER-QUART: all between letters of words). The 26 letters A-Z are still all on the plate. FR_TAB[1] changed: W_WIFI, W_INFO, W_H3 (TROIS), W_H4 (QUATRE). Files changed: WordClockWithWeb.ino, index.html (fr16 + FRT[1] + INFO of the preview -> rebuild webpage.h), WordClock_16x16-V7.xlsx.
// # [FORK] [V108] V6.4.1.108: LETTER MATRIX V6 of the 16 x 16 plate: L13 C08 Z -> M (Z is still on the plate 3 times, the 26 letters A-Z are all still there). mmHg = the M of L13 C08 + the M of DEMIE (L13 C12), both on line L13, outside the gauge column: PR_UNIT_LED[1] changed, the white M M drawn over the gauge of V107 is removed (the unit keeps ONE colour, whatever the colour of the clock). Files changed: WordClockWithWeb.ino, index.html (preview + fr16 -> rebuild webpage.h), WordClock_16x16-V6.xlsx.
// # [FORK] [V107] V6.4.1.107: pressure in mmHg + compact + bar on the 16 x 16: the two M of MM (L08 C03 and L11 C03) are in the column of the gauge (C03) and were hidden by it. txtDrawBar() now draws them AFTER the gauge, white (same white as the F of the bulb), over the colour of the level or of the track. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V106] V6.4.1.106: WHERE the unit is shown (temperature, humidity, pressure, 16 x 16 plate): compact and compact + bar = the unit WORDS lit on the plate (° + C, %, H p A / MM + HG / IN + HG); scroll and scroll with stops = the unit as scrolling TEXT (no lit letters). Compact that does not fit (falls back to scroll with stops) = text, the letters go out. Unit option OFF = nothing in every style. Before ([V103]/[V105]) the letters were lit in every style and the scrolled unit was left out on the 16 x 16. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V105] V6.4.1.105: the option "Show the unit" is now the same for the TEMPERATURE and the HUMIDITY (web page Texts > Temperature / Humidity, keys txt.tempUnit / txt.humUnit, default on; stored in bits 6 / 7 of txtRec.reserved1, the migration of V77 only reads bits 0..5, so nothing moves). OFF = no degree sign + C / no % on the clock: the lit letters of the 16 x 16 stay dark, the small unit of the compact styles and the scrolled unit of the other plates are not drawn (the digits keep their place). Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V104] V6.4.1.104: NEW OPTION "Show the unit" of the air pressure (web page Texts > Pressure, key press.unitOn, default on; prRec.noUnit = the former pad byte, old records = 0 = shown). OFF = no unit at all on the clock: the lit letters of the 16 x 16 plate (V103) stay dark and the unit text is not scrolled (every plate): only the number. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V103] V6.4.1.103: LETTER MATRIX V5 of the 16 x 16 plate + PRESSURE UNIT lit on the plate. Five filler letters of column C15 change: L08 L09 L10 = H p A (were r A n), L11 L12 = H G (were M Y). While the air pressure is shown (every style) its UNIT is LIT on the plate, like the degree sign / C / % of the temperature / humidity, and it is no longer scrolled on the 16 x 16 (only the number scrolls): hPa = H p A (C15), mmHg = MM (M of MIDI L08 C03 + M of MOINS L11 C03) + H G (C15), inHg = IN (I n of VINGT, L15 C05-C06) + H G (C15). New txtDecor bit 32 (txtDecorPaint(), txtPressUnitPaint(), table PR_UNIT_LED). Compact + bar of the pressure on the 16 x 16: the bulb is only the F of L15 C03 (white), the cells M / Q of the gauge are normal gauge cells (11 x 11 and the other plates: unchanged). Version string was still V6.4.1.90: now V6.4.1.103. Files changed: WordClockWithWeb.ino, index.html (preview + letter matrix fr16 -> rebuild webpage.h), WordClock_16x16-V5.xlsx.
// # [FORK] [V102] PRESSURE in inHg, compact: a decimal point on the baseline of the 2nd line, 2 columns before its first digit ("29" over ".92"); not drawn where it would fall on the thermometer (11 x 11 with the bar).
// # [FORK] [V101] The whole compact block of the temperature goes up one row on the 16 x 16 (digits AND decimal point + decimal digit: TXT_DEC16_ROW 12 -> 11). Pressure: the 2nd line goes up one row (rows 1..5, touching the 1st line). 10-row plates unchanged.
// # [FORK] [V100] COMPACT temperature / humidity: the digits move UP one row on the 11-row text windows (16 x 16 and French 11 x 11: rows 6..10 instead of 5..9), like the first line of the pressure (txtTopRow). 10-row plates: unchanged. EXCEPT with the decimal digit of the 16 x 16 (fixed on line L13): the number stays at rows 5..9 so that it touches the decimal digit.
// # [FORK] [V99g] PRESSURE compact: back to the normal digits ("1" no longer a stick), the number is cut on TWO lines ("10" over "13") so it fits next to the thermometer on every plate: with the bar = thermometer on the left of ALL plates (as for the temperature), without = centred. The horizontal bar and the stick are removed.
// # [FORK] [V99f] PRESSURE compact + bar, 16 x 16: the number is flush RIGHT next to the thermometer: 4 digits when they fit in the 12 free columns (1013 = 11 columns), else the last 3 digits (1024 -> 024).
// # [FORK] [V99e] PRESSURE compact + bar, 16 x 16 plate: back to the THERMOMETER of the temperature / humidity (dome bulb, gauge, legend) in the 3 left columns, number = 3 digits (013) in the 11 columns to its right; 11 x 11: horizontal bar under the number.
// # [FORK] [V99d] PRESSURE compact + bar, 16 x 16 plate: the bar is VERTICAL in the left column and the number is against the right edge (txtDrawPressBarV); other panels (11 x 11): horizontal bar under the number as before.
// # [FORK] [V99c] PRESSURE compact: the digit "1" is a stick (1 column), so 1013 is shown with all 4 digits on the 16 x 16 plate (11 columns: 013); the colour bar is a HORIZONTAL gauge in rows 1..2 under the number (txtShowPressCompact).
// # [FORK] [V99b] PRESSURE STYLES like the humidity: scroll, scroll with stops, compact, compact + colour bar (prCfg.style, 'style' in the JSON key press). Compact: hPa on 3 digits (1013 -> 013), mmHg 3 digits, inHg integer part (+ decimal on 16 x 16), no unit sign. Bar: 960..1060 hPa, blue (low) - green (1005..1025) - orange (high), dome bulb (txtBarPress).
// # [FORK] [V99] SENSORS: AHT20 (I2C 0x38, temperature + humidity, third source after DHT22 and GY-21 / HTU21D, same temperature correction) and BMP280 / BME280 (I2C 0x76 / 0x77, air pressure) written with Wire, no library (checkAHT / ahtRead, checkBMP / bmpRead). NEW TEXT MODULE 'Pressure' (web Texts tab): on / off, interval, speed, unit (hPa / mmHg / inHg), altitude (pressure converted to sea level). EEPROM: new record prRec (PR_OFFSET) behind ALL other records. Web: key press {on,int,speed,unit,alt} of /api/config, test {"what":"press"} of /api/shownow (503 'press' without sensor), /api/status gets aht, bmp, pressVal.
// # [FORK] [V98] ESP32-C6: flash pins 24..30 refused (pinReserved), light sensor on GPIO0..6 (lumPinOk). ESP32-H2 has no WiFi: not usable. Only WordClockWithWeb.ino.
// # [FORK] [V97] RTC: DS3231 (0x68) AND PCF8563 (0x51) are supported, alone or together on the same SDA / SCL (checkRTC, rtcReadTime, rtcWriteTime). Read: DS3231 first, PCF8563 if there is no DS3231 or its time is not usable; write: after each NTP sync both are set. /api/status gets rtcDs and rtcPcf. Only WordClockWithWeb.ino.
// # [FORK] [V96c] NEW YEAR GREETING: the French text is split in two separate scrolling texts, "Bonne année" then "Meilleurs vœux" (before: "Bonne année & Meilleurs vœux"), each followed by the fireworks like the other languages (GREET_NY[5], nTxt in showGreeting()). Only WordClockWithWeb.ino.
// # [FORK] [V96b] FIREWORKS SOUND IN STEP WITH THE RANDOM ANIMATION: fwLaunch() / fwBurstStart() now drive the sound 84: launch = whistle stretched over the real rise of the rocket (height drawn at random), burst = explosions + crackles from that very moment, in continuous until the next launch; the vibration follows. The sound is no longer restarted at every animation (it goes on between them). Only WordClockWithWeb.ino.
// # [FORK] [V96] SOUND LISTS: of the fireworks sounds only 84 'Fireworks - cycle' is offered (81, 82, 83, 85 removed from the web page lists). As a signal (New Year greeting) it plays the ROCKET once (steps 0..30, random and well in step with the animation), then the EXPLOSIONS + CRACKLES in continuous (steps 31..149, a new random variant at every round, FW_LOOP0 / fwLoopNo in alBzTick) until the next firework animation restarts the cycle or the greeting ends (sigStop). The VIBRATION follows the sound (rocket = soft and rising, explosions = full strength, crackle = one pulse per tick); it is on when a vibration is chosen for the greeting (any pattern), off with 'no vibration'. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V95] NEW RINGTONES: FIREWORKS for the New Year (81 rocket, 82 explosion, 83 crackle, 84 the CYCLE of 3 s that the New Year greeting repeats at every firework animation (synchronised, 3 random variants), 85 the whole show of 51 s that ends with the big finale), and from MIDI files 79 = WE WISH YOU A MERRY CHRISTMAS (the whole tune, 24 s) and 80 = JINGLE BELLS (clarinet of the MIDI up to its last note before the tune starts again, 38 s). AL_SND_MAX / AL_SND_RT1 78 -> 84, tables AL_RT43..AL_RT48 (alRtNote() resumes where it stopped: the long fireworks string is no longer parsed again from its start at every step), own units WW_UNIT_MS / JBM_UNIT_MS. Web page: both are in every sound list. The New Year greeting (Display > Sound of the New Year greeting = 'Fireworks - cycle') starts the sound again with EVERY firework animation (5 times), so sound and animation stay in step.
// # [FORK] [V94] (1) FINGER SNAPS (vibration pattern 13): LONGER, 328 ms instead of 82 ms per snap (AD_SNAP, same 192 units, same start of every snap), so they can be felt; the strength setting still applies. (2) THE FINAL COUNTDOWN (sound 74) = the INTRO of the MIDI (lead brass, 4 riffs + the descending run + the long last note, 620 units of 64 ms = 39.7 s) instead of the first riff x 7; the New Year countdown starts it at 23:59:20 so that it ends at midnight. Only WordClockWithWeb.ino changed. (3) The sound of the New Year countdown now starts INSIDE the second so that its LAST NOTE ends exactly at midnight (and in the tests). (4) NEW test "final countdown" = 59 s + greetings ({"what":"nycdfull"}, triggerNyCdNow = 3). (5) The corner test can be stopped (fxWait). (6) 31.12.: the VIBRATION of the countdown starts with the first digit, BEFORE the music (sigSndDelay). (7) BUG FIX: the buzzer TEST was choppy (the same note was sent again at every step); it now sends a note only when it changes, like the real alarm.
// # [FORK] [V93] V6.4.1.93: SOUNDS taken from MIDI files: (1) THE FINAL COUNTDOWN (74) = the lead brass riff of the MIDI (4 bars = 16 beats, 128 units of 64 ms = 8.2 s) x 7 = about 57 s, so the New Year countdown ends it at midnight; (2) MERRY XMAS (55) was too fast: own unit XMAS_UNIT_MS = 62 ms (was the common RT_UNIT_MS = 30 ms); (3) FOUR NEW SOUNDS: 75 = Vive le vent (Jingle Bells), 76 = Halloween theme (John Carpenter), 77 = THE ADDAMS FAMILY (first 16 beats of the MIDI: the bass line), 78 = Toccata and Fugue in D minor (Bach). AL_SND_MAX 74 -> 78, AL_SND_RT1 = 78, one unit per sound (alSndUnit). (4) NEW RTTTL token with an explicit length: xN<note> = N units (xN- = rest), used for the triplets of the Addams Family and the 1/16 of the Final Countdown (alRtParse). (5) NEW VIBRATION PATTERN 13 = FINGER SNAPS of the Addams Family (VB_PAT_SNAP, unit AD_UNIT_MS = 41 ms, 192 units = same length and same unit as the sound 77: 2 snaps at the 6 pauses of the melody, as in the MIDI). RENUMBERING: VB_NPAT 13 -> 14, "no vibration" is now 14 (was 13 = VB_EXT 0x57). One-time conversion at the start (vibRenum: vbCfg.ep[], sgCfg.dv / cv / sv, fgCfg.vib[] / cdVib 13 -> 14) and the three records are written at once (VB_EXT 0x58), so a stored 13 is never converted twice. (6) HALLOWEEN default = sound 77 + vibration 13 (new records; an existing record with the old default 28 / 0 is switched once, marker fgRec.pad[0] = FG_PAD_V93). (7) alRtLen() caches the length, alBzTick key = step * 256 + vibration step. Files changed: WordClockWithWeb.ino, index.html (-> rebuild webpage.h).
// # [FORK] [V90] V6.4.1.90: SOUND / VIBRATION OF THE NEW YEAR COUNTDOWN now depend on the MAIN switches "Sound" / "Vibration" of the greetings (fgRec.sOn / vOn): switch OFF = the countdown plays no sound / no vibration, whatever its own choice is (before: independent). Web page: when a main switch is OFF, ALL its options are HIDDEN (volume + sounds of the greetings and of the countdown / strength + vibrations), not only dimmed; the countdown switch is hidden when both main switches are off, its sound / vibration rows also follow their own switch. No EEPROM change. Files changed: WordClockWithWeb.ino (nyCountdownRun, version, header), index.html (fgRefresh, rows, header).
// # [FORK] [V89] V6.4.1.89: NEW SOUND 74 = THE FINAL COUNTDOWN (Europe), main riff x 7 (about 55 s, RTTTL table AL_RT38, own unit FC_UNIT_MS = 62 ms; AL_SND_MAX 73 -> 74, AL_SND_RT1 = 74, Tetris keeps its unit through AL_SND_TETRIS = 73), offered in all sound lists. NEW OPTION "Sound / vibration of the countdown" (web page: Display > Christmas, New Year & Halloween, next to the countdown; fx.fgCdSv, sound fx.fgS3 = default 74, vibration fx.fgV3 = default none): at the New Year countdown (31.12. 23:59:01) the chosen sound / vibration plays ONE cycle, started so that a sound shorter than the countdown ENDS at midnight (the Final Countdown is longer: it starts at once); it is stopped at midnight, then the New Year greeting plays its own sound. Own volume / strength = the ones of the greetings. The tests of the countdown (15 s, with or without the greeting) play the saved sound. EEPROM: fgRec grows by 4 bytes (ext / cdSnd / cdVib / cdSv, it is the LAST record; older record: defaults = sound 74, no vibration, on). Files changed: WordClockWithWeb.ino, settings.h, index.html (-> rebuild webpage.h).
// # [FORK] [V88] V6.4.1.88: TEST OF THE NEW YEAR COUNTDOWN: now 15 seconds (was 10), and a NEW test button "countdown + greetings" (web page Display > Test on the clock; {"what":"nycdgreet"}): the 15 s countdown, then the New Year greeting at once with the saved sound / vibration, like at midnight (triggerNyCdNow 1 = countdown, 2 = countdown + greeting). Stopping the test (any other test / stop) also skips the greeting. Files changed: WordClockWithWeb.ino, index.html (new entry in the test list, texts in 4 languages -> rebuild webpage.h).
// # [FORK] [V87] V6.4.1.87: NEW YEAR COUNTDOWN on the 16 x 16 plate: the two digits are now BIG and CENTRED on the inner 14 x 14 matrix (same 3 x 5 font, every pixel = 2 x 2 LEDs -> 6 x 10 LEDs per digit, 2 columns between them, 2 free rows above / below; nyCdPaint()). The 11 x 11 plate and the other layouts are unchanged (3 x 5 font doubled in height = 3 x 10 per digit, block of the alarm time). Files changed: WordClockWithWeb.ino only.
// # [FORK] [V86] V6.4.1.86: SOUND / VIBRATION of the CHRISTMAS / NEW YEAR / HALLOWEEN greetings, option "only at midnight" (fgRec.mid): ON = sound / vibration only with the first greeting of the day (00:00), not at the repetitions (every 2 min / 30 min); OFF = NO sound / NO vibration at all (before: OFF = with every greeting). The test buttons still play the saved sound / vibration. No EEPROM change. Files changed: WordClockWithWeb.ino (greetTick, version, header), index.html (texts of the option, 4 languages -> rebuild webpage.h).
// # [FORK] [V84b] THREE NOKIA STYLE SOUNDS (25 = Nokia tune / Gran Vals, 26 = ring ring, 27 = message tone), unit 60 ms (NK_UNIT_MS), generic note tables (alSeqTab / alSeqLen / alSeqNote). AL_SND_MAX 24 -> 27. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V84] TEN NEW NOTIFICATION SOUNDS (values 15..24: ding, ding-dong, double beep, droplet, message, crystal, cuckoo, bubble, tri-tone, harp), offered in all sound lists (alarms, reminders, birthdays, special dates, countdown). AL_SND_MAX 14 -> 24, table AL_SND3 + alSndNote(); nothing saved changes. Files changed: WordClockWithWeb.ino, index.html.
// # [FORK] [V85] SOUND / VIBRATION of the CHRISTMAS / NEW YEAR / HALLOWEEN greetings (web page: Display > Christmas, New Year & Halloween): own volume, own vibration strength, ON / OFF switch for the sound and for the vibration, one sound and one vibration per event (Christmas / New Year / Halloween), independent of the alarms AND of the birthdays / special dates. NEW option "only at midnight" (fgRec.mid, default on): the sound / vibration play with the first greeting of the day (00:00) and are NOT repeated with the greetings every 2 minutes / 30 minutes. NEW option NEW YEAR COUNTDOWN (fgRec.cd): on 31.12. from 23:59:01 the seconds left (59 ... 1) are shown as big digits on the matrix until midnight, then the greeting starts (red for the last 10 s). EEPROM: new record fgRec (FG_OFFSET) behind sgRec, no saved setting moves. API: /api/config GET + POST fx.fgSOn / fgVOn / fgVol / fgPow / fgMid / fgCd / fgS0..2 / fgV0..2, test {"what":"nycd"} (10 s countdown). The test of a greeting (Display > Test on the clock) also plays the SAVED sound / vibration. Files changed: WordClockWithWeb.ino, settings.h, index.html (-> rebuild webpage.h).
// # [FORK] [V83b] SOUND / VIBRATION of the birthdays / special dates, regrouped: ONE switch for the SOUND and ONE for the VIBRATION (sgRec.sOff / vOff, JSON bdaySig sOn / vOn; they replace dOn / cOn), a vibration of its own for the SPECIAL DATE (sgRec.sv, JSON sv; dv = birthday, cv = countdown). Old records (0x5A / 0x5B) are converted at start (switches on, sv = dv). FIX of the test buttons: /api/alarm (type, mel, vol, pat, pow) only takes the values that are sent, the second request (vibration) no longer erases the sound chosen by the first one. Files changed: WordClockWithWeb.ino, settings.h, index.html.
// # [FORK] [V83] FIX: the VIBRATION switch of each birthday / special-date card (JSON list[].v, sent by the web page) was ignored by the firmware: only the sound switch (list[].s) existed, and it silenced sound AND vibration together. Now sound and vibration of a card are independent: new field sgRec.vOffMask (bit i = card i does not vibrate, stored inverted, 0 = all vibrate; sgRec grows by 2 bytes, SG_EXT 0x5A -> 0x5B, old records keep vol / pow / offMask and get vOffMask = 0), /api/extras GET + POST bday list[].v, live test /api/test bday v, bdayShowTxt / cdShowTxt(snd, vib). Files changed: WordClockWithWeb.ino, settings.h (index.html unchanged).
// # [FORK] [V82] SOUND + VIBRATION of the BIRTHDAYS / SPECIAL DATES (web page: Alarms > Birthdays & special dates options): for the message of the day (a sound for birthdays, one for special dates, one vibration) and for the countdown (sound + vibration), chosen like the sounds of the alarms. Independent of the switches of the alarm options: a buzzer / vibrator declared (pin) in System > Hardware is enough. NEW sound 14 = Happy Birthday (default sound of a birthday; also offered in the alarms). A notification plays ONE cycle of the chosen sound / vibration (never while an alarm / reminder rings). EEPROM: new record sgRec (SG_OFFSET) behind ALL other records, no saved setting moves. API: /api/extras GET bdaySig {bd, sd, dv, cs, cv, dOn, cOn}, POST bday.sig, live test /api/test bday + sig (nothing saved). SWITCHES dOn / cOn (1 = on, default) silence the message of the day / the countdown (stored inverted in the former pad bytes of sgRec: size and EEPROM layout unchanged, old records = on); the web page groups the sound options in a folded sub-menu. OWN volume (sgRec.vol) and vibration strength (sgRec.pow) for ALL these notifications, independent of the alarms; each EVENT CARD has its own sound on / off (JSON list[].s, bit in sgRec.offMask), the sound / vibration chosen are the same for all events. sgRec grew (ext = SG_EXT, defaults for older records). Files changed: WordClockWithWeb.ino (sgRec, sigStart / sigStop, alBzTick, bdayShowTxt, cdShowTxt) and index.html.
// # [FORK] [V81] HOURLY BLINK: (1) FIX: the words after the hour word changed colour on the blink seconds in the rainbow / Christmas colour modes (the colour counters were not advanced for the blinking word): the hour word is now always drawn with setLED() first. (2) NEW web option "effect" (Display > Effects): blink / fade / wave (key blinkMode 0..2). (3) NEW option "rainbow" for the effect colour (key blinkRb 0 / 1): animated like the KM3L0TT start animation, one colour for the word or one per letter (clock rainbow choice rbSub). EEPROM: new record bfRec (BF_OFFSET) behind cxRec. Test button: {"what":"blink","color":..,"mode":..,"rb":..,"sub":..}. Files changed: WordClockWithWeb.ino and index.html -> rebuild webpage.h.
// # [FORK] V6.4.1.76 = [V76] (the last number follows the internal change marker)
// #   [V79h] FREE TEXT: up to 5 texts (web keys cusText, cusText2 .. cusText5, 80 characters each, empty ones ignored) + order cusMode (0 = in order, 1 = random). At each interval (xt.cusInt) ONE text scrolls: the next one, or a random one that is never the same as the last one. Texts 2 .. 5 + mode: new EEPROM record cxRec (CX_OFFSET) behind nmRec, no saved setting moves. Read / saved in /api/config, sent by the status. Files changed: WordClockWithWeb.ino.
// #   [V79e] NIGHT MODE, DAY TIMES TO THE MINUTE (web page: Night mode tab > Day times, hours 0..23 + minutes in steps of 5): the day starts / ends at s / e minutes after midnight for each weekday (isDayTime() / nightTimesToday() now work in minutes, also with sunrise / sunset).
// #         EEPROM: new record nmRec (NM_OFFSET) behind the words record, no saved setting moves; without it the minutes are derived from the old hour values, which stay as a rounded copy (displayonmax / displayonmin). API: cfg.nightMin = 7 x [on from, until] in minutes (Monday first), nightDays stays (hours). Files changed: WordClockWithWeb.ino and web/index.html -> rebuild webpage.h.
// #   [V79] WORDS OF THE 16 x 16 PLATE DURING THE TEXTS: the switches of V77 are replaced by a CHOICE for each text: none / INFO / MESSAGE / INFO + MESSAGE (web page: Texts tab, Alarms tab > Countdown; keys txt.wordsDate / wordsTemp / wordsHum / wordsSun / wordsCus / wordsCnt = 0..3).
// #         Default (as V77 / V78): INFO for date / temperature / humidity / sunrise-sunset / countdown, MESSAGE for the free text (and the 'Test message' button). The degree sign, the C and the % stay lit. Not changed: the words of the firmware update.
// #         EEPROM: new record wdRec behind the PIN record (2 bits per text), no saved setting moves; the options of V6.4.1.77 (txtRec byte, now reserved1 again) are taken over once. Files changed: WordClockWithWeb.ino and web/index.html -> rebuild webpage.h.
// #   [V80] FIX web page Display > Effects > "Test on the clock": the tests "Test flash on the hour" and "Test save confirmation" answered 400 (what = blink / saveok were missing in /api/shownow). Now: {"what":"blink","color":"#rrggbb"} = the hour word flashes for 10 s in the colour shown on the page (even if the option is off, nothing saved; hourBlinkNow() is used by setLEDHour() / showDCW() for the real blink too); {"what":"saveok"} = CONFIG + OK flash, even if "Confirmation when saving" is off (flashSaveOk(.., force)). Only WordClockWithWeb.ino changed.
// #   [V80] 16 x 16 plate, temperature / humidity COMPACT (styles 2 and 3): the option "Decimal" now works here too. The decimal point = the T of QUART (L13 C07), the decimal digit (3x5 font) = L09-L13, C09-C11 (bottom line L13). The integer part is then truncated (21.5 -> 21 + .5), not rounded. Same option for the humidity. Constants TXT_DEC16_ROW / TXT_DEC16_PT_COL / TXT_DEC16_DIG_COL. Files changed: WordClockWithWeb.ino (txtDrawDec16, txtShowCompact, txtShowValue, showCurrentTemp / showCurrentHumidity) and index.html (preview, label).
// #   [V78] SAVE CONFIRMATION: new option "Confirmation when saving" (web page: Display > Effects, next to the flash on the hour). Off = no CONFIG + OK flash on the clock when a setting is saved from the web page (flashSaveOk(true)); default on, as before.
// #         Not affected: the OK / NOK of the snooze / recall of the alarms and reminders, the CONFIG WIFI + OK / NOK of the WiFi configuration, the OK / NOK of the firmware update.
// #         EEPROM: the former reserved byte of bkRec (blinkCol.saveOff, 1 = off), so every saved setting stays valid. API: web key saveOk (true = flash). Files changed: WordClockWithWeb.ino (bkRec, flashSaveOk, /api/config in + out, version, header) and web/index.html (switch, texts) -> rebuild webpage.h.
// #   [V77] SCROLLING TEXTS, 16 x 16 PLATE: new option for the words of the plate while a text runs (web page: Texts tab, one switch per text; Alarms tab > Countdown for the special dates). Switched off = the word stays dark.
// #         Date / temperature / humidity / sunrise-sunset / countdown of the special dates (each its own option): the word INFO. Free text (and the 'Test message' button): ONLY the word MESSAGE now (was INFO + MESSAGE).
// #         The degree sign, the C and the % stay lit. Default: all shown. Not changed: the words of the firmware update (INFO MESSAGE + bar).
// #         EEPROM: one byte, the former reserved byte of txtRec (txt.infoOff, bit set = word off), so every saved setting stays valid. API: txt.infoDate / infoTemp / infoHum / infoSun / infoCus / infoCnt (true = shown).
// #         Files changed: WordClockWithWeb.ino (txtRec, TXT_DECOR(), txtDecor of the texts, /api/config in + out, version, header) and web/index.html (6 switches, preview, texts) -> rebuild webpage.h with tools/build_webpage.py.
// #   [V76] FIRMWARE UPDATE: THE BRIGHTNESS IS FROZEN AT THE LAST KNOWN VALUE. Before: update_started / update_progress / update_finished / update_error (GitHub update on the plates with arrows) forced a FIXED brightness 50 (16 x 16 plate and local update: the brightness the clock had).
// #         Now otaHoldBri(fallback) sets the last known auto brightness (autoBri of the last calculation before the update; the sensor is NOT read during the update, nothing is written to the flash by the light sensor code). Without the light sensor: 50 as before.
// #         The 16 x 16 plate and the local update (showOtaScroll) are unchanged: they keep the brightness the clock had. Files changed: WordClockWithWeb.ino (otaHoldBri replaces otaFollowBri, update callbacks, showOtaScroll back to its former code, lumNoSave removed, version, header).
// # [FORK] V6.4.1.75 = [V75] (the last number follows the internal change marker)
// #   [V75] LIGHT SENSOR, 4 parts (before: numbered V72 - V75 by mistake, they clashed with the markers [V72] / [V73] of the update bar and [V74] of the former delay): 1/4 fade duration, 2/4 graph of the web page, 3/4 fade during texts and animations, 4/4 games.
// #   [V75] (1/4) LIGHT SENSOR, FADE DURATION: the setting "Delay (s)" (lum.delay, 0..120) is now the DURATION of the fade, no longer a waiting time before the change. When the light changes, the position in the learned range moves towards the new
// #         position at a constant speed: the time needed is proportional to the distance (delay = seconds for the WHOLE range dark -> bright, half of the range = half of the delay). The brightness is always the CHOSEN CURVE of that position,
// #         so the fade passes through every point of the curve. Based on millis(), so independent of how often it is called (lumTick every 40 ms, lumUpdate once per loop pass). 0 = off (the former fast exponential fade).
// #         Removed: the waiting time (lumHoldStart / lumFollowing) and the "do not learn the range while waiting" rule (holdPending). The old test of the change was in LED brightness units: with the squared curve the dark quarter of the range was a dead zone.
// #         Fix in lumTick(): the brightness was only sent to the LEDs when it had moved by 0.02 since the PREVIOUS call (40 ms); a slow fade moves less than that per call, so it stayed frozen until the next loop pass. It now compares with the last brightness really sent.
// #         Passing shadows are NOT filtered (on purpose, to be tested). Files changed: WordClockWithWeb.ino (lumCore, lumTick, lumReset, version, this header), index.html (texts of the setting; -> regenerate webpage.h).
// #   [V75] (2/4) LIGHT SENSOR, GRAPH OF THE WEB PAGE: /api/lum and /api/status send two more values (per mille, like lumPos): "lumTgt" = the TARGET position in the range (where the sensor says the position should be) and "lumFrom" = the position where
// #         the running fade started (equal to lumPos when no fade runs). The graph (LED tab > Auto brightness) shows the target on the curve, colours the part of the curve between the origin and the target, and the three tiles show the target value too.
// #         The page polls /api/lum every 100 ms while a fade runs (1 s otherwise), so the moving point follows the fade in real time. Files changed: WordClockWithWeb.ino (lumCore, lumReset, lumTgtMil / lumFromMil, handleApiLum, status, version, header), index.html (-> regenerate webpage.h).
// #   [V75] (3/4) LIGHT SENSOR, FADE DURING TEXTS AND ANIMATIONS: the fade stopped while a scrolling text, the temperature / humidity bar, the date or an animation ran, because lumTick() only worked inside the two waits of loop() (lumLive) and textDelay() did not call it.
// #         The position was only caught up at the next loop pass, so the brightness stayed frozen for the whole text and then jumped. Now: lumTick() always reads the sensor and moves the fade (every 40 ms, also from textDelay() and from the waits of the animations).
// #         The new brightness is written to the display request (pixels.setBrightness) whenever the display is driven by the auto brightness (same guard as before: an animation with its own brightness is left alone); the picture is sent again at once
// #         only where its buffer is complete: the waits of loop() (lumLive) and the holding / scrolling waits of the texts (textDelay, new lumTextLive; in the ambient colour mode ambHold is set so that the effect base is not overwritten).
// #         In the middle of an animation (fxWait) the new brightness shows with the next frame it draws. Files changed: WordClockWithWeb.ino (lumTick, textDelay, lumTextLive, version, header).
// #   [V75] (4/4) LIGHT SENSOR, GAMES: the brightness was set once when the game started (handleApiPlay) and then never changed; lumTick() ignored playActive and loop() only ran playLoop(). Now playLoop() calls lumTick() (picture sent again at once, the buffer of the game is complete between two pictures) and lumTick() no longer stops for playActive.
// #         (The following of the sensor during the firmware updates, first added here, was replaced by the frozen brightness of [V76].)
// # [FORK] V6.4.1.71 = [V71] (the last number follows the internal change marker)
// #   [V71] ONE SCROLL SPEED for the own texts: xt.cusSpeed (web page Texts > Scroll speed, now 20 - 500 ms per column, step 5, default 80) also drives the texts of the alarms / reminders, the timer, the birthdays / countdowns, the notifications, the Christmas / New Year / Halloween greetings, the special-date / countdown texts in the colour of the clock, the boot texts (text 1, version) and the update texts. They scrolled at a fixed 75 ms (boot texts 80 ms) before. Date / temperature / humidity / sunrise-sunset keep their own speed. NEW test button "Test message" (scrolls the free text, or a test text if the field is empty; Texts > Test on the clock, {"what":"msg"} of /api/shownow, showTestMessage()). Files changed: WordClockWithWeb.ino (showScrollText, scrollMsg callers, limits of cusSpeed, version) and index.html.
// #   [V70] UPDATE DISPLAY, FRENCH 16 x 16 PLATE: the text "Mise à jour vers vX.X.X.X" now scrolls ONCE at the start of the update (before the bulk of the transfer), then only INFO MESSAGE stays lit ([V69]). Replaces the text "Mise à jour vX en cours..." which scrolled all the time.
// #         SPEED: all the texts of the update (start text AND result texts "réussie" / "Échec") now scroll at the speed of the own text of the web page (xt.cusSpeed, 20 - 500 ms per column, default 80). otaScrollMs() returned a fixed 75 ms since [V60] although its comment said "own text speed". The start text takes about 14 s at 80 ms per column (26 characters); lower the speed of the own text on the web page to shorten it.
// #         Files changed: WordClockWithWeb.ino only (otaScrollMs, otaMsg kind 0, otaScrollOnce, showOtaScroll, version, this header).
// # [FORK] V6.4.1.69 = [V69] (the last number follows the internal change marker)
// #   [V69] UPDATE DISPLAY ON THE FRENCH 16 x 16 PLATE (local update + GitHub update): while the update runs, ONLY the words INFO MESSAGE are lit, drawn ONCE at the start. No more scrolling text "Mise à jour vers vX.X.X.X en cours..." and no more progress bar during the transfer.
// #         Why: the picture was redrawn every 25 ms and each LED transmission blocks the ESP32 (RMT, about 4 ms for 125 LEDs, 8 ms for 256 LEDs), so the upload took much longer than on the D1 mini (firmware 1622 KB vs 850 KB). Now nothing is sent to the LEDs during the transfer.
// #         Unchanged: the end of the update (OK / NOK, result text "Mise à jour ... réussie / Échec ...", RESET before the reboot) and the other plates / languages (arrows, scrolling text as before).
// #         Files changed: WordClockWithWeb.ino only (showOtaScroll, new otaDrawInfoOnly, version, this header).
// # [FORK] V6.4.1.68 = [V68] (the last number follows the internal change marker)
// #   [V68] Web page: the light sensor pin (ADC1) moved from the LED tab to System > Hardware, next to the other pins. No change in the firmware code. Files changed: index.html (-> regenerate webpage.h), WordClockWithWeb.ino (version, this header).
// # [FORK] V6.4.1.67 = [V67] (the last number follows the internal change marker)
// #   [V67] ESP32: WIFI SLOWER THAN ON THE D1 MINI (web page slow to load / answer). Cause: the ESP32 Arduino core starts the WiFi with the modem sleep ON (WIFI_PS_MIN_MODEM): the radio sleeps between the beacons of the router, every request waits for the next wake-up (100+ ms per packet, the page of the clock needs many requests). The ESP8266 core does not add that latency to the same degree.
// #         Fix: WiFi.setSleep(false) (ESP32 only) after the first connection in WIFI_login() and at EVERY (re)connection in WIFI_check() (the power saving mode is also reset by a WiFi mode change / reconnect). Cost: about 30 - 60 mA more current on the ESP32 (the LEDs use much more, the 5 V supply of the clock is not an issue). The update already did this ([V16]); now it is always on. ESP8266: no change.
// #         NOTE ON THE WEB PAGE: the page is NOT read from a file system. It is embedded in the firmware as webpage.h (gzipped), generated from web/index.html by tools/build_webpage.py: after changing index.html ([V66]) webpage.h must be regenerated, then the firmware compiled and flashed again.
// #         Files changed: WordClockWithWeb.ino (setSleep, version, this header).
// # [FORK] V6.4.1.66 = [V66] (the last number follows the internal change marker)
// #   [V66] HARDWARE PAGE: ONLY THE POSSIBLE GPIO ARE OFFERED AND ACCEPTED (System > Hardware). Follow-up of [V65]: the pin lists offered every number from 0 to 39 (ESP32), also the ones that cannot be used (flash, PSRAM, input only), so the crash of [V65] could come back by choosing GPIO16 / 17 on a WROVER.
// #         New pinReserved(): ESP32 6..11 = flash, 16 + 17 = PSRAM (only if psramFound(), i.e. PSRAM on in the board settings); ESP32-S3 26..32 (+ 33..37 if a PSRAM is found); ESP32-C3 12..17. validPin() now refuses them too, so they are refused for LED / SDA / SCL / button / buzzer / vibrator AND for the DHT22 (it only checked 0..48), in /api/config (error 400) and at load: a pin saved before on a forbidden GPIO (f.e. LED on 16 on a WROVER) is replaced by the default of settings.h at the next start, so a clock caught in the crash loop starts again after the update.
// #         New lumPinOk(): light sensor on an ADC1 pin only (ESP32 32..39, S3 1..10, C3 0..4; ADC2 cannot be read while the WiFi is on). Checked in /api/config (error 400 "lum.pin") and at load (invalid -> sensor defaults).
// #         /api/status (ESP32 only) now also sends: "psram" (true / false), "pinsBad" (GPIO refused for the outputs / button, see above), "lumPins" (GPIO possible for the light sensor). index.html uses them: the dropdowns only list the usable GPIO, the light sensor pin is a dropdown of the ADC1 pins, and the validation refuses the others.
// #         ESP8266: no change. Files changed: WordClockWithWeb.ino (pinReserved, validPin, lumPinOk, checks, status, this header), index.html (pin dropdowns, validation, hint text).
// # [FORK] V6.4.1.65 = [V65] (the last number follows the internal change marker)
// #   [V65] FIX: CRASH AT STARTUP ON ESP32-WROVER (PSRAM) BOARDS. Symptom: "Guru Meditation Error: Core 1 panic'ed (LoadProhibited)" (EXCCAUSE 0x1c, EXCVADDR 0xffefaa12, backtrace inside the heap allocator) right after "Display Test...", i.e. at the first LED transmission, then a reboot loop.
// #         Cause: on the ESP32-WROVER (and any ESP32 module / board with PSRAM) GPIO16 and GPIO17 are wired to the PSRAM (CS / CLK). The default NeoPixel data pin of the plain ESP32 was GPIO16 (and the default temperature sensor pin GPIO17): as soon as the RMT drives GPIO16, the PSRAM access is disturbed and the heap (which can live in the PSRAM) is corrupted.
// #         Fix (settings.h only, no change in the program logic): when PSRAM is detected at compile time (BOARD_HAS_PSRAM, CONFIG_SPIRAM, CONFIG_SPIRAM_SUPPORT or ARDUINO_ESP32_WROVER_KIT) the default pins become: NeoPixel data PIN 16 -> 18, TEMP_PIN_DEFAULT 17 -> 25. Without PSRAM nothing changes (PIN 16, TEMP 17). SDA 21 / SCL 22 / BUTTON 4 / light sensor 34 are unchanged (none of them is a PSRAM pin).
// #         ==> WIRING: on a WROVER board connect the LED data line to GPIO18 (and the AM2302 / DHT22 to GPIO25 if used). Alternative without rewiring: Arduino IDE Tools > PSRAM > Disabled (the firmware does not use the PSRAM) and keep GPIO16 / 17.
// #         The pins are only DEFAULTS (used at the first start / after "Checksum does not match"): a pin saved before on the web page (System > Hardware) is kept during updates, so after updating a clock that already saved 16 / 17 on a WROVER, set the pins again on the web page.
// #         Files changed: settings.h (pin defaults + header), WordClockWithWeb.ino (version number V6.4.1.64 -> V6.4.1.65, this header).
// # [FORK] V6.4.1.64 = [V64] (the last number follows the internal change marker)
// #   [PIN-FIX] ESP8266 + PASSIVE buzzer: the tone is paused during every LED transmission (alBzShowPause / alBzShowResume, called by WCPixels::show()), the timer interrupt of tone() no longer corrupts the LED data (coloured diagonal artifacts during ALARME / RAPPEL).
// #   [PIN-FIX] Message of the day (birthdays / special dates) and countdown: no longer shown at every start / restart of the clock; the slot we are in at the start is skipped, the first text comes at the next slot (bdSlotsPrimed).
// #   [PIN-FIX] 16 x 16 plate: the notification / birthday icons (MacroDroid apps, cake ...) keep their original 11 x 10 size, centred like the built-in emojis (EMO16_X0 / EMO16_Y0), instead of being stretched to 14 x 14.
// #   [PIN] PIN CODE OF THE WEB PAGE stored on the clock (4 digits, record pnRec behind cdRec: nothing moves). Set / changed / removed in System > Security (changing or removing needs the current code, 5 wrong codes = 60 s pause); the page asks the clock to check the code ({"pinCheck"}), the code is never sent to the page (/api/extras only says "hasPin"). Holding the physical button (WiFi reset) removes it together with the update password and the hotspot password.
// #   [V64] SECURITY: THE PASSWORD NOW ONLY PROTECTS THE LOCAL UPDATE (port 2022). FIX: the test "!xt.pass" looked at the address of the array (never true), so the update server started even WITHOUT a password and the login "admin" + empty password was accepted. Now it only starts when a password is set (xt.pass[0]), it stops again when the password is removed, and every check (page, upload) refuses an empty password. The web page (port 80), its /api and the REST server (port 55555) no longer ask for any password (the clock is managed from them); the host check and the Origin check (DNS rebinding / malicious pages) stay. CHANGING or REMOVING an existing password needs the current one (/api/extras field "passOld", constant-time comparison; error 403 "old password"), because the page itself asks for nothing: without it anyone on the WiFi could replace the password and then use the update. Setting a first password needs nothing. FORGOTTEN PASSWORD: holding the physical button (the WiFi reset, BUTTON_HOLD_MS) now also removes the update password AND the hotspot password (checkResetButton()), so the setup hotspot is open again after it; /clockwifireset and /api/wifireset do not, they are open on the network. Web page: the Security section (update password, hotspot password) moved from the Extras tab to the System tab, right after Update; warning under the update links when no password is set; texts reworded.
// # [FORK] V6.4.1.63 = [V63] (the last number follows the internal change marker)
// #   [V63] COUNTDOWN: new texts, in the language of the clock (DE / EN / ES / FR), with capitals, accents and punctuation. Special dates: "Plus que X jours avant <event> !" / "Demain, c'est le grand jour : <event> !" / "Événement aujourd'hui : <event> !" (the day itself is now part of the countdown: it replaces the plain message of the day of that entry while the countdown is on). The lower case texts of V58 are gone.
// #   [V63] COUNTDOWN FOR BIRTHDAYS again (web page: the option is back on the birthday cards; firmware: JSON, saved mask, test buttons and timer accept it again). Birthdays: "Plus que X jours avant l'anniversaire de <name> !" / "Demain, c'est l'anniversaire de <name> !"; French elision (d'Alice, d'Hugo, d'Éric; de Paul). On the day itself the NORMAL birthday message (cake + "Joyeux anniversaire <name>") is shown, as without countdown.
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
// #          [NTFX] optional: &word=info,message &color=ff8800 &speed=60 &repeat=2 &hold=3 &fx=blink|pulse &stay=5 &icon=0 &prio=1 &tag=wa &sound=3 &vib=2 &night=skip &urgent=1; type=clear&all=1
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
// # - NeoPixelBus                    // by Makuna (ESP32 only, I2S DMA): https://github.com/Makuna/NeoPixelBus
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
#include <LittleFS.h>                // [FORK] Used to keep the game scores after a restart (/scores.bin)
#include <Adafruit_NeoPixel.h>        // Used to drive the NeoPixel LEDs
#if defined(ESP32) && defined(CONFIG_IDF_TARGET_ESP32)  // [V110] classic ESP32 (WROOM / WROVER): LED data sent by I2S + DMA (immune to WiFi interrupts)
#include <NeoPixelBus.h>              // Used to send the LED data with the I2S hardware (DMA)
typedef NeoEsp32I2s1Ws2812xMethod WCMethod;
#define WC_USE_I2S_DMA 1
#endif
#include <time.h>                     // Used to get the time from the internet
#include <sys/time.h>                 // Used to set the time from the RTC
#include <Wire.h>                     // Used to connect the RTC board
#include "Adafruit_HTU21DF.h"         // Used to read temperature and humidity from the GY-21 / HTU21D sensor board (I2C, shares the bus with the RTC)
#include "RTClib.h"                   // Date and time functions using a DS3231 RTC connected via I2C and Wire lib
// [FORK] Type declared up here: the Arduino preprocessor puts the auto-generated prototypes (scFind) before the code, so the struct must come first.
struct ScSlot { char id[9]; uint16_t top[5]; char ini[5][4]; };   // 3 initials per score
#include <ESPping.h>                  // Used to send ping requests to a IP-address (of your smart phone) to detect if you have left your home
#include <ArduinoJson.h>              // Used for the data exchange between the configuration page and the WordClock
#include <PubSubClient.h>             // Used for the MQTT connection to Home Assistant
#include <DHT.h>                      // AM2302 / DHT22 temperature and humidity sensor
#include "settings.h"                 // Settings are stored in a seperate file to make to code better readable and to be able to switch to other settings faster
#if !defined(BUTTON_HOLD_MS) || (BUTTON_HOLD_MS <= 2500)   // [BTNINFO] the WiFi reset must stay ABOVE the 2 s hold that brings the time back while an information shows
#undef BUTTON_HOLD_MS
#define BUTTON_HOLD_MS 3000
#endif
#include "webpage.h"                  // Configuration page (gzipped), generated from web/index.html by tools/build_webpage.py  [V3 CHANGE 5] name reverted from webpage_V2.h (GitHub fork)

// [V84c] FIX 'HbNote does not name a type': the Arduino IDE generates the function prototypes at the top of the file; the type must be declared before them (was declared at the Happy Birthday table, further down).
struct HbNote { uint16_t hz; uint8_t on, off; };  // {Hz, steps on, steps off}: Happy Birthday + Nokia style sounds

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
bool alIdleInfoPend = false;     // [V223] idle (snooze waiting): a short press waits AL_DBL_MS, then shows the information / the night time if no second press came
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
  uint8_t rsv[AL_MAX];            // [V35] was scr[] (option "time + text + time", removed): kept so that the record layout does not move. [V187] rsv[AL2_NIGHT_A]: 1 = A shown in the night mode "display off"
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
#define AL2_MANUAL 1   // [V188] index in al2.rsv[]: 0 = A / R follow the clock brightness (default), 1 = own min / max in percent
#define AL2_NIGHT_A 0  // [V187] index in al2.rsv[] (zeroed with AL2_EXT, so older records have the option off)
#define AL_NIGHT_PEAK 2.0f  // [V187] strongest colour channel of the night A: 2 = what full colour gives at clock brightness 1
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
// [V161] BaroTrend and txtSeg (+ TXT_SEG_* / TXT_STOP_*) are defined in settings.h, with the other types used in function signatures (sgRec, fgRec ...): the Arduino IDE puts the prototypes before the first function of this file.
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
// # L05  VTROISYQUATREZ    TROIS (C03-C07) QUATRE (C09-C14)  [V109] swapped (was VQUATREYTROISZ)
// # L06  HNEUFGUNENSEPT    NEUF (C03-C06) UNE (C08-C10) SEPT (C12-C15)
// # L07  KHUITCSIXLCINQ    HUIT (C03-C06) SIX (C08-C10) CINQ (C12-C15)
// # L08  AMIDIXPMINUITH    MIDI (C03-C06) DIX (C05-C07) MINUIT (C09-C14) NUIT (C11-C14)  [V103] H (C15) = HPA
// # L09  SONZETUHEURESP    ONZE (C03-C06) HEURE(S) (C09-C13/C14) S (C02)  [V103] P (C15) = HPA
// # L10  ECONFIGEMWIFIA    CONFIG (C03-C08) WIFI (C11-C14) E (C02)  [V31]  [V103] A (C15) = HPA  [V109] WIFI one column right (was C10-C13)
// # L11  BMOINSETLEDIXH    MOINS (C03-C07) ET (C08-C09) LE (C10-C11) DIX (C12-C14) B (C02)  [V103] H (C15) = HG
// # L12  TIMERCKM3L0TTG    TIMER (C02-C06) KM3L0TT (C08-C14)  [V31] swapped with L14  [V103] G (C15) = HG
// # L13  OQUARTMUDEMIEV    QUART (C03-C07) DEMI(E) (C10-C13/C14)  [V30] swapped  [V108] M (C08, was Z) + M of DEMIE (C12) = MM
// # L14  TMESSAGESWINFO    MESSAGE(S) (C03-C09/C10) INFO (C12-C15)  [V31] swapped with L12  [V109] INFO one column right (was C11-C14, the P of C15 is gone)
// # L15  AFVINGT-CINQHR    A = alarm indicator (C02) VINGT (C04-C08) VINGT-CINQ (C04-C13) CINQ (C10-C13)  [V31]   R = reminder indicator (C15) [V45] (was W)  [V103] IN = I N of VINGT (C05-C06)
// # [V103] LETTER MATRIX V5 ([V108] = V6 with L13 C08 M instead of Z) = V4 + column C15: H P A (L08-L10) = HPA, H G (L11-L12) = HG; with the M (L13 C08) + the M of DEMIE (L13 C12) and the IN of VINGT they spell the pressure units hPa / mmHg / inHg (see txtPressUnitPaint()).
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
  W_OKWORD,        // [V31] OK = the last two letters of NOK (16 x 16 only)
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
    { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }  // [V31] W_OKWORD, W_ALARM_A, [V35] W_RAPPEL_R, W_OTABAR (16 x 16 only)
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
    { 4, 2, 6 },    // W_H3 TROIS   (L05 C03-C07)  [V109] swapped with QUATRE
    { 4, 8, 13 },   // W_H4 QUATRE  (L05 C09-C14)  [V109]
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
    { 9, 10, 13 },  // W_WIFI       (L10 C11-C14)  [V31] [V109] one column right
    { 3, 6, 10 },   // W_RESET      (L04 C07-C11)  [V31] shifted left: C12 stays free between RESET and NOK
    { 1, 1, 2 },    // W_IP         (L02 C02-C03)
    { 2, 1, 6 },    // W_RAPPEL     (L03 C02-C07)  [V31] shifted left: C08 stays free between RAPPEL and ALARME
    { 13, 11, 14 }, // W_INFO       (L14 C12-C15)  [V31] [V109] one column right
    { 13, 2, 8 },   // W_MESSAGE    (L14 C03-C09)  [V31]
    { 13, 14, 14 }, // W_P          (L14 C15)      [V31] not used; [V109] same cell as the O of INFO
    { 11, 1, 5 },   // W_TIMER      (L12 C02-C06)  [V31] was W_JOUR
    { 11, 7, 13 },  // W_KM3L0TT    (L12 C08-C14)  [V31]
    { 8, 1, 1 },    // W_SEB_S      (L09 C02)
    { 9, 1, 1 },    // W_SEB_E      (L10 C02)
    { 10, 1, 1 },   // W_SEB_B      (L11 C02)
    { 1, 14, 14 },  // W_PCT (%)    (L02 C15)
    { 13, 2, 9 },   // W_MESSAGES   (L14 C03-C10)  [V31]
    { 3, 13, 14 },  // W_OKWORD         (L04 C14-C15)  [V31]
    { 14, 1, 1 },   // W_ALARM_A    (L15 C02)      [V31]
    { 14, 14, 14 }, // W_RAPPEL_R   (L15 C15)      [V45] the R at the bottom right (was the R of RAPPEL, L03 C02)
    { 12, 1, 14 }   // W_OTABAR     (L13 C02-C15)  [V73] was L02. DOUBLE bar: this line + the same columns on L15 (row 14), see otaSetBar()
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
// Adafruit NeoPixel puts the whole RMT buffer for the LEDs (125 LEDs: about 12 KB, 256 LEDs: about 25 KB) on the stack of the calling task,
// more than the default 8 KB of the Arduino loop task. The HTTPS connection to GitHub needs stack as well.
SET_LOOP_TASK_STACK_SIZE(40 * 1024);  // [V18] 256 LEDs (16 x 16 plate) need about 25 KB of RMT buffer
#endif


// ###########################################################################################################################################
// # Version number of the code:
// ###########################################################################################################################################
#define WC_VERSION_STR "V6.4.1.224"
const char* WORD_CLOCK_VERSION = WC_VERSION_STR;  // [V153] legend of the temperature bar evenly spaced, decimal separator option (point / comma / point + space). [V109] letter matrix V7: WIFI / INFO one column right, TROIS / QUATRE swapped. [V108] letter matrix V6: mmHg = M of L13 C08 + M of DEMIE. [V107] the M M of mmHg stay visible over the gauge. [V106] unit words only in the compact styles, scrolled unit text in the scroll styles. [V105] option "Show the unit" for the temperature / humidity too. [V104] option: show the pressure unit or not. [V103] letter matrix V5: the pressure unit is lit on the 16 x 16 plate. [V90] the sound / vibration of the New Year countdown follow the main switches Sound / Vibration of the greetings (OFF = nothing, options hidden on the web page). [V89] new sound 74 = The Final Countdown (Europe), SOUND / VIBRATION option of the New Year countdown (default: on, sound 74). [V88] test of the New Year countdown = 15 s, new test countdown + greeting (what = nycdgreet). [V87] New Year countdown on the 16 x 16 plate: big digits (6 x 10 LEDs each) centred on the inner 14 x 14 matrix. [V86] greetings sound / vibration: option fgMid ON = only with the first greeting of the day (00:00), OFF = no sound / vibration. [V79] each scrolling text: choice of the words of the plate (none / INFO / MESSAGE / INFO + MESSAGE). [V78] option "Confirmation when saving" (Display > Effects): switches the CONFIG + OK flash on the clock on / off. [V77] scrolling texts: option to show the word INFO (date / temperature / humidity / sunrise-sunset / countdown) or MESSAGE (free text, was INFO + MESSAGE) while the text runs. [V76] firmware update: the brightness is FROZEN at the last known value of the light sensor (no reading during the update). [V75] light sensor, 4 parts: (1) the delay setting is now the fade DURATION (time for the whole range, proportional to the distance, along the chosen curve; lumTick() compares with the last brightness really shown), (2) /api/lum + /api/status send lumTgt / lumFrom for the graph of the web page, (3) the fade goes on during scrolling texts / temperature / humidity / date and the animations, (4) the brightness follows the sensor during the games. [V71] one scroll speed (xt.cusSpeed, 20..500 ms) for the alarm / reminder / timer / birthday / notification / boot / update texts. [V70] update, French 16 x 16: "Mise à jour vers vX" scrolls once, then INFO MESSAGE only. [V69] update on the French 16 x 16 plate: only INFO MESSAGE, drawn once (faster upload). [V68] web page: light sensor pin moved to System > Hardware. [V67] ESP32: WiFi modem sleep off (faster web page). [V66] hardware page: only the usable GPIO are offered / accepted (flash, PSRAM, input only, ADC1 for the light sensor). [V65] fix: crash at startup on ESP32-WROVER (PSRAM), default LED pin 16 -> 18 and temperature pin 17 -> 25 when PSRAM is detected (settings.h). [V64] the password only protects the local update (port 2022), fix: the update server no longer starts without a password; Security section in the System tab. [V63] countdown: new texts (special dates + birthdays, day itself for special dates). [V60] end of the update on the 16 x 16 plate: OK / NOK, then the result text, then RESET only if OK (reboot); no progress bar at the end; running text time based. [V59] version raised to V6.4.1.59 (texts of the update on the clock, result page of the local update). // [V58] countdown of the birthdays / special dates: texts in lower case, only for special dates (not for birthdays). [V57] SOS in Morse code (vibration pattern 12, buzzer sound 13). [V56] 12 vibration patterns, 8 more buzzer sounds, vibrator power + passive buzzer volume. [V55] optional VIBRATOR independent of the buzzer (own switch / pattern / GPIO, record vbRec). [V54] sunrise / sunset as a module of its own (Texts tab, own record ssRec, location shared with the night mode; codes %s / %S of the date template removed). [V53] date format "own text" with date codes (ISO week number ...). [V52] date format as text (web page Texts > Date: format list, e.g. Samedi 12 décembre 2026). [V51] double press of the button cancels the recall of alarms / reminders (RAPPEL + NOK); the buzzer of a reminder keeps playing while its text scrolls. [V49] light sensor: curve of the auto brightness read from lum.curve (exponent 1 / 1.5 / 2 / 3, default square). [V47] stopwatch paused: the digits blink faster (CHR_BLINK_MS). [V46] alarms / reminders: the snooze survives a save (once-only entries), the other A / R letter keeps fading during a snooze, RAPPEL / ALARME / INFO / MESSAGE / degree sign / C follow the rainbow per letter, the C no longer takes the colour of the last digit. [V45] 16 x 16 matrix V4: reminder indicator = the R at the bottom right (L15 C15, was the W); web page: stopwatch buttons centred, dice display dots / digits. [V44] web page: dice game (Play tab), same-size tiles, centred buttons; lamp mode on the 16 x 16 plate = 14 x 14 matrix + 4 corners. [V43] web page: new alarm / reminder = once, select Once / Recurring. [V42] web page: one save bar for everything (Extras sections included). [V41] GitHub update on the 16 x 16 plate: same display as the local update (text, INFO MESSAGE, progress bar, RESET + OK / NOK). [V40] local OTA update in the colour style of the clock (text, INFO MESSAGE, bar). [V39] switch "hide the A / R" (web page Extras > Alarms, al2Rec.indOff) + web preview in sync. [V38] rainbow on the texts, 16 x 16 thermometer. [V37] thermometer bulb + gauge, test buttons stop the texts. [V36] minutes colour, button pin on the web page, auto snooze. [V34] ALARMS and REMINDERS (web page Extras > Alarms, /api/alarm, button: short = snooze / 1 s = stop, optional buzzer BUZZER_PIN, the A of the 16 x 16 plate shows an armed alarm). [V33] stopwatch (web page Extras + /api/timer?cmd=chrono...), timer: bar on L14 / flash colour / own end text / minutes + seconds presets, version shown at startup, Christmas snow + New Year sparkles on the clock, Halloween pumpkin / ghost / bats, pumpkin emoji (16). [V32] OK / NOK at the end of the OTA update (local upload and GitHub update), "OK" flashes on the clock when a setting is saved on the web page, OK / NOK at the end of the WiFi configuration. [V31] 16 x 16 plate: INFO MESSAGE / KM3L0TT lines swapped (text window centred, PLATE16_Y0 = 2), new words RAPPEL ALARME / RESET NOK OK / CONFIG WIFI / TIMER / alarm A, OTA bar on the word table (top line). [V30] lowercase + accented letters in scrolling texts, Halloween greeting every 30 min, QUART / DEMIE swapped on the 16 x 16 plate. [V29] greetings: every 2 min from 00:00 to 00:14, then every 30 min. [V28] New Year greeting: fireworks also before the French text. [V25] "Try a time" slider of the web page now also shows the time on the clock. [V24] new 16 x 16 plate letter layout: LE / DIX (minutes) / QUART / DEMIE / INFO / MESSAGE moved, new word MESSAGES, OTA screen uses the word table. Older: [V17] merge: fork V6.2.0.8 + N1cls V6.4.1 (lamp mode, sun night mode, MQTT / Home Assistant, restart log) + French 11x11 plate with the Space Age font. Older:  [V16] update: 3 download attempts, no WiFi power saving, last error shown in the web page; free text up to 80 characters; letter Z fixed. Older: [V15] the ambient effect also runs on the scrolling texts (date, temperature, humidity, own text, boot text). Older: [V14] interval text (boot text 2), rainbow per word / per letter, random colour interval, ambient mode in the colour mode. Older: [V13] the text (name / number) of a notification can be switched on / off for EVERY app (23 types, was 6), see xtRec.ntfOff32 and showNotify(). Older: [V12] ten more app icons (Signal, Outlook, X, Facebook, LinkedIn, TikTok, Snapchat, Reddit, Calendar, Zoom). Older: [V11] new app icons (WhatsApp, Telegram, Gmail redrawn; Discord, Teams, Instagram, Slack, YouTube, Spotify, Messenger added; the type may be an app name). Older: [V10 FIX] hostname number (WordClock<n>) is applied at boot before the WiFi connects and the clock restarts after changing it. Older notes: was "V6.2.0.1". [V6 CHANGE 1] was "V6.1.0.5" - ONE firmware for the standard and the big panel (web page: System > Layout). Older notes: [V5 CHANGE 4] was "V6.1.0.4" - emojis, Christmas / New Year greetings, Play tab (games). Older notes: [V4 CHANGE 5] was "V6.1.0.3" - date separator setting. Older notes:  // [V3 CHANGE 4] was "V6.1.0.2" - must be exactly the GitHub release tag. V6.1.0.3 = fix: temperature / humidity / date timers (see V3 CHANGE 1-3).
// [V59] Marker inside the firmware file: the local update reads it from the uploaded .bin (otaScanVer) to show "Mise à jour vX.X.X.X" on the clock. Referenced by otaOwnVer(), so the linker keeps it.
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
// [PIN-FIX] ESP8266: the tone of a PASSIVE buzzer (tone() / startWaveform) runs on a timer interrupt that breaks the timing of the LED data (bit banging) while the sound plays:
// coloured diagonal artifacts during ALARME / RAPPEL, even without a buzzer connected (the pin is still driven). The sound is paused during the LED transmission and resumed right after.
// Hooks defined behind alBzNote(); they do nothing on the ESP32 (hardware LEDC).
void alBzShowPause();
void alBzShowResume();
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
  bool ovlNight = false;  // [V187] night mode "display off": the overlay LED (A of the alarms) is sent even if the brightness is 0
  bool ovlFollow = false;  // [V188] true: the overlay values are relative to the clock brightness (applied at the moment of sending)
  void ovlClear() { ovlN = 0; ovlNight = false; ovlFollow = false; }  // the dither errors are kept (the same LEDs come back in the same order)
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
      const float mu = max(ovl[i].v[0], max(ovl[i].v[1], ovl[i].v[2]));
      float m = ovlFollow ? mu * outFactor() : mu;  // [V188]
      if (ovlFollow && mu > 0.0f && m < 1.0f) m = 1.0f;  // never completely dark because of a very low clock brightness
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
          const float sc = (float)q / mu;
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
  // [V110] Transmission of the buffer to the strip. Classic ESP32: I2S1 + DMA through NeoPixelBus (the CPU / WiFi cannot shift a bit); other chips: Adafruit_NeoPixel.
#ifdef WC_USE_I2S_DMA
  NeoPixelBus<NeoGrbFeature, WCMethod>* bus = nullptr;
  int busPin = -1, busN = 0;
  void txRaw() {
    const int n = (int)numPixels(), pin = (int)getPin();
    if (!bus || busN != n || busPin != pin) {  // first call, new LED pin or new strip length (plate 11 x 11 / 16 x 16)
      delete bus;
      bus = new NeoPixelBus<NeoGrbFeature, WCMethod>(n, pin);
      bus->Begin();
      busN = n;
      busPin = pin;
    }
    memcpy(bus->Pixels(), getPixels(), n * 3);  // same byte order (G, R, B)
    bus->Dirty();
    bus->Show();  // starts the DMA and returns (the next Show() waits for the end of this one)
  }
#else
  void txRaw() { Adafruit_NeoPixel::show(); }
#endif
  void show() { alBzShowPause(); showRaw(); alBzShowResume(); }
  void showRaw() {
    const float k = outFactor();
    const bool ov = (ovlN > 0 && (briReq > 0 || ovlNight));  // [V35] overlay LEDs (A / R / words of the alarms)
    if (k >= 0.9999f && !ov) { txRaw(); return; }
    static uint8_t bk[NUMPIXELS * 3];
    uint8_t *buf = getPixels();
    const int n = min((int)numPixels(), (int)NUMPIXELS) * 3;
    memcpy(bk, buf, n);
    if (k < 0.9999f)
      for (int i = 0; i < n; i++) buf[i] = (uint8_t)(buf[i] * k + 0.5f);
    if (ov) ovlApply();
    txRaw();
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
RTC_DS3231 rtc;                                                                      // rtc communication object (DS3231, I2C address 0x68)
RTC_PCF8563 rtcP;                                                                    // [V97] second RTC: PCF8563 (I2C address 0x51), can be used beside the DS3231 on the same two wires
bool rtcDsFound = false;                                                             // [V97] a DS3231 answers
bool rtcPcfFound = false;                                                            // [V97] a PCF8563 answers
unsigned long lastRequest = 0;                                                       // Variable to control RTC requests: millis() when the time was last read from the RTC
Adafruit_HTU21DF htu = Adafruit_HTU21DF();  // GY-21 / HTU21D communication object (temperature & humidity)
int htuStarted = 0;                          // Variable to control whether the HTU21D has been initialized
String bootText1 = DEFAULT_BOOTTEXT1;        // 1st scrolling text shown at boot (configurable via web page)
String bootText2 = DEFAULT_BOOTTEXT2;        // 2nd scrolling text shown at boot (configurable via web page)
bool triggerShowDateNow = false;             // Flag set by the "Show now" button on the web page - Date
bool triggerShowTempNow = false;             // Flag set by the "Show now" button on the web page - Temperature
bool triggerShowHumidityNow = false;         // Flag set by the "Show now" button on the web page - Humidity
float testTempOv = NAN;                      // [V80] manual value of the web page test (Preview > Test on the clock, source "manual"): shown ONCE instead of the sensor reading (NAN = none)
float testHumOv = NAN;
float testTempRef = NAN, testHumRef = NAN, testPressRef = NAN;  // [V167] reference readings sent by the web page with a manual test value (the SAME numbers the preview used for the forced trend); NAN = read the sensor
float testPressOv = NAN;                     // [V99] manual pressure (hPa) of the web page test, shown ONCE instead of the sensor reading (NAN = none)
bool triggerShowPressNow = false;            // [V99] Flag set by the "Show now" button on the web page - Air pressure
bool triggerShowSunNow = false;              // [V54] Flag set by the "Show now" button on the web page - Sunrise / sunset
int rtcStarted = 0;                                                                  // Variable to control whether RTC has been initialized
bool rtcTimeValid = false;                                                           // RTC holds a usable time (battery ok)
enum rtcReadResults { RTC_READ_NONE, RTC_READ_OK, RTC_READ_LOSTPOWER, RTC_READ_INVALID, RTC_READ_MISSING };
uint8_t rtcLastRead = RTC_READ_NONE;                                                 // Result of the last rtcReadTime()
uint8_t rtcStartRead = RTC_READ_NONE;                                                // Result at startup: stays visible after the NTP time repaired the RTC
time_t timeShownSec = 0;  // [FORK] time read by the last handleTime() = the time on the display; serviceDelayMin() ends as soon as the minute changes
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
  uint8_t dateYear;   // 1 = show the year (4 digits), [V164] 2 = show the year on 2 digits (2026 = 26), 0 = no year
  uint8_t dateSep;    // [V4 CHANGE 1] date separator in the scroll style: 0 = ".", 1 = ",", 2 = "-", 3 = "/" (was a reserved byte, so old EEPROM data stays valid = 0 = ".")
  uint8_t dateFmt;    // [V52] date format: 0 = numeric (DD.MM.YYYY with dateSep), 1 = weekday + day + month + year (Samedi 12 décembre 2026), 2 = day + month + year (12 décembre 2026), 3 = short weekday + day + short month + year (Sam 12 déc 2026), 4 = [V53] own text with date codes (template in dfCfg.tpl; empty = day + month name, 12 décembre). Was a reserved byte (always 0): old EEPROM data stays valid = numeric
  uint8_t reserved1;  // [V105] bit 6 (0x40) = temperature unit hidden, bit 7 (0x80) = humidity unit hidden (0 = shown, old records). [V77] was used by V6.4.1.77 for the INFO / MESSAGE options (now in wdCfg, [V79]); only read once to migrate them
  uint16_t dateSpeed;  // milliseconds per column (smaller = faster)
  uint16_t tempSpeed;
  uint16_t humSpeed;
  uint16_t holdMs;  // time a stopped group / page stays on the display
} txt;
#define TXT_MAGIC 0x57435431UL  // "WCT1"
#define TXT_OFFSET (HW_OFFSET + ((sizeof(hwRec) + 3) / 4) * 4)
// [V79] Words of the 16 x 16 plate that stay lit while a text runs, chosen for EACH text (web page: Texts tab, Alarms tab > Countdown; keys txt.wordsDate / wordsTemp / wordsHum / wordsSun / wordsCus / wordsCnt):
// 0 = none, 1 = INFO, 2 = MESSAGE, 3 = INFO + MESSAGE (= bits 1 and 2 of txtDecor). 2 bits per text in wdCfg.words. TXT_DECOR(decor, idx): decor = the other bits of txtDecor (4 degree, 8 C, 16 %), idx = TXT_W_* of the text.
#define TXT_W_DATE 0
#define TXT_W_TEMP 1
#define TXT_W_HUM 2
#define TXT_W_SUN 3
#define TXT_W_CUS 4
#define TXT_W_CNT 5
#define TXT_W_PRESS 6          // [V114] the barometer has its own choice (bits 12-13). Before it followed the humidity: bit 15 (WD_PRESS_OK) marks that bits 12-13 are valid, see readEEPROM()
#define WD_PRESS_OK 0x8000
#define TXT_WORDS(idx) ((uint8_t)((wdCfg.words >> (2 * (idx))) & 3))
#define TXT_DECOR(decor, idx) ((uint8_t)((((decor) & ~3) | TXT_WORDS(idx))))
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
  // [V165] rainbow per word: a word that starts with "(" (comfort / forecast word) takes TWO units: the word inside = u, the brackets "(" and ")" = u + 1 (same colour for both, different from the word)
  const bool rb1 = (switchRainBow == 1);
  int u = 0, ws = 0;  // ws = index of the first cell of the current word
  for (int k = 0; k < i; k++)
    if (cells[k] == ' ') {
      u += (rb1 && cells[ws] == '(') ? 2 : 1;
      ws = k + 1;
    }
  if (rb1 && cells[ws] == '(' && (cells[i] == '(' || cells[i] == ')')) return u + 1;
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
  uint8_t r, g, b;
  uint8_t saveOff;  // [V78] 1 = no CONFIG + OK flash on the clock when a setting is saved from the web page (web key saveOk, Display > Effects). Was the reserved byte (always 0): old records = flash on, as before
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
  uint8_t r, g, b, hal;   // [V174] hal = former reserved byte: bit 0 = Halloween colour of the time on 31 October, [V175] bit 1 = its own unit (0 = every letter, 1 = every word); old records: 0 = off
} xmasCfg = { 0x57434D32UL, 0, 0, 0, 0, 255, 0, 0, 0 };
#define XM_MAGIC 0x57434D32UL  // "WCM2"
uint8_t xmasSeed = 0;          // style 2: start colour of the current minute
unsigned long halTestUntil = 0;   // [V175] test button: Halloween colour of the time for 30 s, whatever the date is
uint8_t halTestUnit = 0;         // [V175] unit of that test (0 = every letter, 1 = every word)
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
// [V213] Sound + vibration at the end of a timer / pomodoro phase. Own record behind ALL other records (TS_OFFSET, after snRec).
struct tsRec {
  uint32_t magic;
  uint8_t snd, vib, vol, pow;  // sound (4 = silent), vibration (VB_NPAT = none), volume %, strength %
} tsCfg;
#define TS_MAGIC 0x57435453UL  // "WCTS"
void tsWrite();                // defined behind TS_OFFSET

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
                      // bits 2-3 = format of the times: 0 = 07:42, 1 = 7:42, 2 = 07h42, 3 = 7h42 (old records = 0 = 07:42, as before)
  uint16_t interval;  // seconds, 30..86400
  uint16_t speed;     // milliseconds per column, 30..600
} ssCfg;
#define SS_MAGIC 0x57435353UL  // "WCSS" ("WCS1" is the sunrise / sunset record of the night mode)
void ssWrite();                // defined behind SS_OFFSET
// [V99] Air pressure (BMP280 / BME280, I2C) as a scrolling text of its own (web page Texts > Pressure). Own record behind ALL other records (PR_OFFSET, after fgRec), so no saved setting moves.
struct prRec {
  uint32_t magic;
  uint8_t on;         // 1 = the text scrolls every interval seconds
  uint8_t unit;       // 0 = hPa, 1 = mmHg, 2 = inHg
  uint16_t interval;  // seconds, 30..86400
  uint16_t speed;     // milliseconds per column, 30..600
  int16_t alt;        // altitude of the clock above sea level in metres: the pressure is converted to sea level (0 = measured pressure)
  uint8_t style;      // 0 = scroll, 1 = scroll with stops (number, then unit), 2 = compact, 3 = compact + colour bar (like the humidity)
  uint8_t noUnit;     // [V104] 1 = the unit of the pressure is NOT shown (no lit letters on the 16 x 16, no scrolled unit); 0 = shown (was the pad byte: old records = shown)
  uint8_t wx;         // [V114] 1 = show the weather word (forecast) after the value in the scroll styles (web key press.wx, default 0). Was a pad byte: sizeof(prRec) stays 16, old records = 0
} prCfg;
#define PR_MAGIC 0x57435052UL  // "WCPR"
void prWrite();                // defined behind PR_OFFSET
// [V116] Sensors seen at least once (bits SN_*), so that a failed sensor stays reported after a restart. Own record behind ALL others.
struct snRec {
  uint32_t magic;
  uint8_t seen;
  uint8_t pad[3];
} snCfg;
#define SN_MAGIC 0x5743534EUL  // "WCSN"
#define SN_HTU 1
#define SN_AHT 2
#define SN_DHT 4
#define SN_BMP 8
static uint8_t snsOkMask = 0;  // bit = the sensor answers
#define SNS_DEAD(b) ((snCfg.seen & (b)) && !(snsOkMask & (b)))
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
#define VB_EXT 0x58            // [V93] "no vibration" = 14 (VB_NPAT). 0x57 = [V57] ep[] added behind bzVol, "no vibration" = 13
#define VB_EXT_V57 0x57
#define VB_EXT_V56 0x56
#define VB_NPAT 14             // [V93] number of vibration patterns AND value of "no vibration" (was 13). [V56] ([V57] 12 = SOS in Morse code, [V93] 13 = finger snaps of the Addams Family)
#define VB_PAT_SNAP 13         // [V93] finger snaps of the Addams Family (synchronised with the sound AL_SND_ADDAMS)
static bool vibRenum = false;  // [V93] true at the start if the vibrator record was the one with "no vibration" = 13: the stored values are converted once
#define AL_SND_FC 74           // [V89] The Final Countdown (Europe): [V94] the intro of the MIDI (31.8 s), own unit FC_UNIT_MS; default sound of the New Year countdown
#define AL_SND_XMAS 55         // [V93] Merry Xmas: own unit XMAS_UNIT_MS (was too fast with the common unit)
#define AL_SND_JB 75           // [V93] Vive le vent (Jingle Bells)
#define AL_SND_HALLO 76        // [V93] Halloween theme (John Carpenter)
#define AL_SND_ADDAMS 77       // [V93] The Addams Family (MIDI); its finger snaps = vibration pattern 13 (VB_PAT_SNAP)
#define AL_SND_TOCC 78         // [V93] Toccata and Fugue in D minor (J.S. Bach)
#define AL_SND_WW 79           // [V95] We Wish You a Merry Christmas: the whole MIDI (24 s), own unit WW_UNIT_MS
#define AL_SND_JBM 80          // [V95] Jingle Bells (MIDI, clarinet melody, first verse + chorus = 38 s, ends on the last note before the tune starts again), own unit JBM_UNIT_MS
#define AL_SND_FWR 81          // [V95] FIREWORKS: 81 rocket, 82 explosion, 83 crackle, 84 the whole show (New Year); own unit FW_UNIT_MS = 20 ms
#define AL_SND_FWC 84          // [V95] 84 = the CYCLE (3 s: rocket, explosion, crackle, random explosion): as the sound of the New Year greeting it starts again with EVERY firework animation. 85 = the whole show (51 s)
#define AL_SND_FWS 85
#define AL_SND_MAX 85          // [V93] 75..78 = Jingle Bells, Halloween, Addams Family, Toccata. [V84] 25..27 = Nokia style sounds, 15..24 = ten short notification sounds. [V82] 14 = Happy Birthday melody. [V56] sounds of an entry: 0..3 (old), 4 = silent, 5..12 (new), [V57] 13 = SOS in Morse code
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
  // [V58] time windows (hours): the texts are only shown from dFrom (0..23) to dTo (1..24) = message of the day, cFrom / cTo = countdown. 0 .. 24 = all day. cdRec is no longer the last record (pnRec follows), do not grow it.
  uint8_t dFrom, dTo, cFrom, cTo;
  uint8_t ext;      // [V58] 0x58 = the window fields above are valid (older records: defaults 0 .. 24)
  // [MULTI] several texts due at the same time (message of the day / countdown): multi 0 = one after the other (pause between two texts, pauseS = index in BD_PAUSE_S), 1 = rotation (ONE entry per interval, the next one each time).
  // Uses the 3 spare bytes (record size unchanged); ext2 == 0x59 = valid (older records: sequence, 3 s).
  uint8_t multi, pauseS, ext2;
} cdCfg;
#define CD_MAGIC 0x57434344UL  // "WCCD"
// [MULTI] pause between two texts: cdCfg.pauseS holds the INDEX in this table (seconds), so that 15 min (900 s) fits in one byte.
static const uint16_t BD_PAUSE_S[] = { 0, 2, 3, 5, 10, 15, 20, 30, 60, 300, 600, 900 };
#define BD_PAUSE_N (sizeof(BD_PAUSE_S) / sizeof(BD_PAUSE_S[0]))
#define BD_PAUSE_DEF 2  // 3 s
static inline unsigned long bdPauseMs() { return (unsigned long)BD_PAUSE_S[cdCfg.pauseS < BD_PAUSE_N ? cdCfg.pauseS : BD_PAUSE_DEF] * 1000UL; }
static uint8_t bdPauseIdx(int sec) {  // nearest entry of the table
  uint8_t best = 0;
  for (uint8_t i = 1; i < BD_PAUSE_N; i++) if (abs((int)BD_PAUSE_S[i] - sec) < abs((int)BD_PAUSE_S[best] - sec)) best = i;
  return best;
}
void cdWrite();                // defined behind CD_OFFSET
// [PIN] PIN code of the web page (4 digits, empty = no code). Own record behind ALL other records (PN_OFFSET, after cdRec), so no saved setting moves.
// It is only a COMFORT lock of the web page (the API stays open), like the page itself says. The code never leaves the clock: the page asks the clock to check it
// ({"pinCheck":"1234"}), and CHANGING / REMOVING an existing code needs the current one ({"pinOld":"1234"}). The physical button (WiFi reset hold) removes it, like the other passwords.
struct pnRec {
  uint32_t magic;
  char pin[5];      // 4 digits + 0, pin[0] == 0 = no code
  uint8_t pad[3];
} pnCfg;
#define PN_MAGIC 0x5743504EUL  // "WCPN"
void pnWrite();                // defined behind PN_OFFSET
// [V79] words of the 16 x 16 plate during the texts (see TXT_DECOR): own record behind ALL the others, so no saved setting moves.
struct wdRec {
  uint32_t magic;
  uint16_t words;  // 2 bits per text: bit0 = INFO, bit1 = MESSAGE. Date bits 0-1, temperature 2-3, humidity 4-5, sunrise / sunset 6-7, free text 8-9, countdown 10-11, [V114] barometer 12-13 (bit 15 = bits 12-13 are valid)
  uint8_t trend;   // [V146] option "Show the trend" (1 h): bit 0 = temperature, bit 1 = humidity. [V149] bit 2 = barometer trend, bit 3 / 4 = comfort word temperature / humidity (WD_*). Was a pad byte: old records = 0 = off
  uint8_t pad;     // [V153] decimal separator of the temperature in the scroll styles: 0 = point (21.5), 1 = comma (21,5), 2 = spaced comma (21 , 5), 3 = spaced point (21 . 5). Was a pad byte: old records = 0 = point
} wdCfg;
#define WD_DECSEP ((uint8_t)(wdCfg.pad > 3 ? 0 : wdCfg.pad))  // [V153] validated value 0..3
#define WD_TREND_TEMP 1  // [V146]
#define WD_TREND_HUM 2
#define WD_TREND_PRESS 4  // [V149] barometer: arrow (scroll) + symbol (compact)
#define WD_CMF_TEMP 8     // [V149] comfort word after the temperature (scroll styles)
#define WD_CMF_HUM 16     // [V149] comfort word after the humidity (scroll styles)
#define WD_MAGIC 0x57435744UL  // "WCWD"
#define WD_DEFAULT ((1) | (1 << 2) | (1 << 4) | (1 << 6) | (2 << 8) | (1 << 10))  // INFO for all the texts, MESSAGE for the free text
void wdWrite();                // defined behind WD_OFFSET
// [V79e] DAY TIMES OF THE NIGHT MODE IN MINUTES: for each weekday (Monday first, like the web page) the day starts at s[d] and ends at e[d], in minutes after midnight (0..1440).
// The hour values of the parameter record (displayonmax / displayonmin, 1 byte each) stay and are kept as a rounded copy; without this record they give the minutes (s = (onAfter + 1) * 60, e = offFrom * 60).
struct nmRec {
  uint32_t magic;
  uint16_t s[7];  // the day starts (display on), minutes after midnight
  uint16_t e[7];  // the day ends (night mode starts), minutes after midnight
  uint8_t pad[2];
} nmCfg;
#define NM_MAGIC 0x57434E4DUL  // "WCNM"
void nmWrite();                // defined behind NM_OFFSET
// [V79h] FREE TEXTS 2 TO 5 + ORDER: own record behind ALL other records (CX_OFFSET, after nmRec), so no saved setting moves. Text 1 stays in xt.cusText.
// mode: 0 = in order, 1 = random (web key cusMode). The web keys cusText2 .. cusText5 are stored in t[0] .. t[3]. Empty texts are ignored.
struct cxRec {
  uint32_t magic;
  uint8_t mode;
  uint8_t pad[3];
  char t[4][81];  // texts 2 .. 5, 80 characters each
} cxCfg;
#define CX_MAGIC 0x57434358UL  // "WCCX"
void cxWrite();                // defined behind NM_OFFSET
// [V81] HOURLY EFFECT (web page: Display > Effects): mode 0 = blink, 1 = fade, 2 = wave; rb = 1: the effect colour is an animated RAINBOW (like the KM3L0TT start animation;
// one colour for the whole word, or one per letter, following the clock rainbow choice xt.rbSub). Own record behind ALL other records (BF_OFFSET), so no saved setting moves.
struct bfRec {
  uint32_t magic;
  uint8_t mode;  // 0 = blink (as before), 1 = fade, 2 = wave
  uint8_t rb;    // 1 = rainbow instead of the blink colour, [V92] 2 = RANDOM colour (new at every hour, always different from the colour shown)
  uint8_t pad[2];
} bfCfg;
#define BF_MAGIC 0x57434246UL  // "WCBF"
void bfWrite();                // defined behind BF_OFFSET
#define BF_MAXL 12             // letters of the hour word that can be animated
// [V82] SOUND + VIBRATION of the birthdays / special dates (web page Alarms > Birthdays & special dates options). Own record behind ALL other records (SG_OFFSET, after bfRec), so no saved setting moves.
// The buzzer / vibrator themselves (pin, type, strength) are the ones declared in System > Hardware / the alarm options; the on / off switches of the alarms do not matter here.
// Sounds: 0..3 and 5..13 as the alarms, 4 = silent, 14 = Happy Birthday. Vibration: 0..VB_NPAT-1 = pattern, VB_NPAT = none.
sgRec sgCfg, sgLive;  // struct sgRec is defined in settings.h (sgActive() below returns it: the type must be known before the Arduino IDE prototypes)
#define SG_MAGIC 0x57435347UL  // "WCSG"
#define SG_EXT 0x5C            // [V82] sgRec.ext: vol / pow / offMask are valid (sgRec is the LAST record: it may grow)
#define SG_EXT_V83 0x5B        // [V83] record with vOffMask but without sv / separate sound + vibration switches
#define SG_EXT_OLD 0x5A        // [V83] record without vOffMask: vol / pow / offMask are kept, vOffMask = 0 (all entries vibrate)
bool sgLiveUse = false;        // true while the live test of the web page runs with the values on screen (nothing saved)
void sgWrite();                // defined behind SG_OFFSET
inline const sgRec& sgActive() { return sgLiveUse ? sgLive : sgCfg; }
// [V85] sound + vibration of the Christmas / New Year / Halloween greetings (struct fgRec: settings.h). Own record behind sgRec (FG_OFFSET).
fgRec fgCfg;
#define FG_MAGIC 0x57434647UL  // "WCFG"
#define FG_PAD_V93 0x5E        // [V93] fgRec.pad[0]: the Halloween default (Addams Family) has been applied once to an older record
#define FG_EXT 0x5D            // [V89] fgRec.ext: cdSnd / cdVib / cdSv (sound / vibration of the New Year countdown) are valid
void fgWrite();                // defined behind FG_OFFSET
int sigVolOvr = -1, sigPowOvr = -1;  // [V85] >= 0: volume / strength of the signal that starts now (greetings); -1 = the ones of the birthdays (sgCfg). Reset by sigStop()
unsigned long sigSndDelay = 0;  // [V94] ms after the start of the signal at which the SOUND begins (New Year countdown: the vibration starts with the first digit, the sound later so that its last note ends at midnight); 0 = together
bool sigVibLoop = false;        // [V92] true = the VIBRATION of the signal repeats until sigStop() (New Year COUNTDOWN only), restarted at every second (sigVibT0); the sound still plays ONE cycle
unsigned long sigVibT0 = 0;     // [V92] start of the current second of the countdown (the vibration pattern restarts here: pulse = 1 s)
uint8_t triggerNyCdNow = 0;          // [V85] set by the web page: test of the New Year countdown. [V88] 15 s; 1 = countdown only, 2 = countdown + the New Year greeting
void nyCountdownRun(int testSecs);  // [V85] defined behind alColor()
void bootUpdateCheck();  // [V94] explicit prototype (defined at the end of the file; the automatic one was missing)
void nyCountdownTick();
void sigStart(uint8_t mel, uint8_t vib);  // [V82] sound + vibration of a notification (defined behind alBzTick)
void sigStop();
unsigned long sigLoopMs = 0;   // [V213] > 0: the signal repeats until sigStop() (end of the timer), cut after this time at the latest
uint16_t bfLed[BF_MAXL];       // LEDs of the hour word of the picture on the display, sorted from left to right
uint32_t bfNorm[BF_MAXL];      // their normal colours (the ones the clock gave them before the effect)
uint8_t bfN = 0;               // number of letters (0 = no hour word in the picture)
bool bfReady = false;          // the buffer holds the picture of the clock: the effect may be animated live (bfTick())
void bfTick();
extern int* const nightOffFrom[7];  // [V79e] Monday first, defined with the web interface
extern int* const nightOnAfter[7];
uint8_t pnFails = 0;           // wrong codes in a row (check or change)
unsigned long pnLockUntil = 0; // after PN_MAX_FAILS wrong codes the check is refused until this millis()
#define PN_MAX_FAILS 5
#define PN_LOCK_MS 60000UL
int vbPin = -1;                // pin that is prepared as vibrator output right now (-1 = none)
bool vbTestReq = false;        // "test the vibrator" from the web page (runs in alTick(), not in the web handler)
int xmasWordNr = 0;            // number of the word of the time that is set at the moment
void xmWrite();                // defined behind BK_OFFSET
bool xmasTimeOn();
bool xmasTesting();
bool halTimeOn();   // [V175]
bool halWordUnit(); // [V175] Halloween: 1 = every word its own colour
uint32_t xmasColorFor(int idx);
// [FORK] Christmas colour for the texts (date, IP, boot / version / own text, temperature, humidity, alarm / reminder text, end text of a timer): setLED() colours every
// unit (txtUnit) with xmasColorFor(); the unit (every letter / every word) is the one of the Christmas settings, not the rainbow one.
// XmasTextScope: for the text functions that have no AmbTextScope (showIP, the blinking word of the alarm); on = false leaves the flag off.
struct XmasTextScope {
  XmasTextScope(bool on = true) { xmasText = on && xmasTimeOn(); }
  ~XmasTextScope() { xmasText = false; }
};
inline bool xmasPerLetter() { if (!xmasTesting() && halTimeOn()) return !halWordUnit(); return (xmasTesting() ? xmasTestCfg.unit : xmasCfg.unit) == 0; }   // [V175] 31 Oct: the own Halloween unit  // Christmas setting: 0 = every letter, 1 = every word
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
// [BTNSTOP] a SHORT press of the push button stops the animation / scrolling text / greeting / sound that runs now (like the Stop button of the web page).
// Alarms and reminders are not touched: while one rings, alButton() handles the button (snooze / stop). animWaitDepth > 0 = we are inside fxWait() / textDelay().
uint8_t animWaitDepth = 0;
bool animBtnAbort = false;  // animAbortReq was set by the button: loop() clears it when the animation is over
struct AnimWaitScope { AnimWaitScope() { animWaitDepth++; } ~AnimWaitScope() { if (animWaitDepth) animWaitDepth--; } };
// [BTNINFO] a SHORT press of the push button when NOTHING runs shows the next information: date -> temperature -> humidity -> pressure -> sunrise / sunset -> date ...
// (the ones without sensor / location are skipped). A short press while such a text runs stops it and shows the NEXT one at once (press, press, press ...).
bool btnInfoReq = false;           // the button asks for the next information (handled in ShowTheTime())
bool nightPeekReq = false;          // [V186] push button in the night mode "display off": show the time (served in DayNightMode())
unsigned long nightPeekUntil = 0;  // [V186] millis() until which the time is shown (0 = not showing)
unsigned long btnInfoReqT = 0;     // millis() of that request (a request that is not served within 2 s, f.e. display off at night, is dropped)
bool btnInfoRun = false;           // the text that runs now was started by the button
uint8_t btnInfoNext = 0;           // [V120] POSITION in BTN_INFO_ORDER of the next information
// [V120] order of the information shown by the push button: temperature -> humidity -> pressure -> sunrise / sunset -> date (data). Codes: 0 date, 1 temperature, 2 humidity, 3 pressure, 4 sunrise / sunset
static const uint8_t BTN_INFO_ORDER[5] = {1, 2, 3, 4, 0};
#define BTN_INFO_EXIT_MS 500UL         // [V120] hold time that stops an information shown by the button and brings the time back (was 2000 ms)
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
  int16_t delaySec; // [V74] delay in seconds before a change of the ambient light is applied (0 = off, 0..120; was "reserved2" = 0 in older records)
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
#define PN_OFFSET (((CD_OFFSET + sizeof(cdRec) + 3) / 4) * 4)  // [PIN] behind the countdown record
#define WD_OFFSET (((PN_OFFSET + sizeof(pnRec) + 3) / 4) * 4)  // [V79] behind the PIN record
#define NM_OFFSET (((WD_OFFSET + sizeof(wdRec) + 3) / 4) * 4)  // [V79e] behind the words record
#define CX_OFFSET (((NM_OFFSET + sizeof(nmRec) + 3) / 4) * 4)  // [V79h] behind the night mode record
#define BF_OFFSET (((CX_OFFSET + sizeof(cxRec) + 3) / 4) * 4)  // [V81] behind the free texts record
#define SG_OFFSET (((BF_OFFSET + sizeof(bfRec) + 3) / 4) * 4)  // [V82] behind the hourly effect record
#define FG_OFFSET (((SG_OFFSET + sizeof(sgRec) + 3) / 4) * 4)  // [V85] behind the sound / vibration record of the birthdays
#define PR_OFFSET (((FG_OFFSET + sizeof(fgRec) + 3) / 4) * 4)  // [V99] behind the sound / vibration record of the greetings
#define SN_OFFSET (((PR_OFFSET + sizeof(prRec) + 3) / 4) * 4)  // [V116] behind the pressure record
#define TS_OFFSET (((SN_OFFSET + sizeof(snRec) + 3) / 4) * 4)  // [V213] behind the last record
#define EEPROM_SIZE (TS_OFFSET + sizeof(tsRec))
static_assert(EEPROM_SIZE <= 4096, "EEPROM records no longer fit into 4096 bytes");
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
void tsWrite() {  // [V213] sound + vibration of the end of the timer
  tsCfg.magic = TS_MAGIC;
  EEPROM.put(TS_OFFSET, tsCfg);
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
void wdWrite() {  // [V79] words INFO / MESSAGE of the texts
  wdCfg.magic = WD_MAGIC;
  EEPROM.put(WD_OFFSET, wdCfg);
  EEPROM.commit();
}
void nmWrite() {  // [V79e] day times of the night mode in minutes
  nmCfg.magic = NM_MAGIC;
  EEPROM.put(NM_OFFSET, nmCfg);
  EEPROM.commit();
}
void cxWrite() {  // [V79h] free texts 2 .. 5 + order
  cxCfg.magic = CX_MAGIC;
  EEPROM.put(CX_OFFSET, cxCfg);
  EEPROM.commit();
}
void bfWrite() {  // [V81] effect of the hourly blink
  bfCfg.magic = BF_MAGIC;
  EEPROM.put(BF_OFFSET, bfCfg);
  EEPROM.commit();
}
void sgWrite() {  // [V82] sound + vibration of the birthdays / special dates
  sgCfg.magic = SG_MAGIC;
  EEPROM.put(SG_OFFSET, sgCfg);
  EEPROM.commit();
}
void fgWrite() {  // [V85] sound + vibration of the greetings
  fgCfg.magic = FG_MAGIC;
  EEPROM.put(FG_OFFSET, fgCfg);
  EEPROM.commit();
}
// [V79e] minutes <-> rounded hours of the old record (same rounding as the web page: until = round(e / 60), on after = round(s / 60) - 1)
static inline int nmOffFromHour(int e) { return constrain((e + 30) / 60, 1, 24); }
static inline int nmOnAfterHour(int s) { return constrain((s + 30) / 60 - 1, 0, 23); }
void pnWrite() {  // [PIN] PIN code of the web page
  pnCfg.magic = PN_MAGIC;
  pnCfg.pin[4] = 0;
  EEPROM.put(PN_OFFSET, pnCfg);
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
void prWrite() {  // [V99]
  prCfg.magic = PR_MAGIC;
  EEPROM.put(PR_OFFSET, prCfg);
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
float lumTgtF = 0;               // [V75] target position in the range (0..1) as the sensor says now (sent to the web page)
float lumFromF = 0;              // [V75] position where the running fade started
bool lumFading = false;          // [V75] a fade is running (the position is not at the target yet)
int8_t lumFadeDir = 0;           // [V75] direction of the running fade (+1 brighter / -1 darker): a reversal restarts the origin
unsigned long lumPosMs = 0;      // [V75] fade: millis() of the last calculation (the position moves at a constant speed, see lumCore)
unsigned long lumLastSave = 0;
// [V21] Real-time auto brightness: while loop() waits, lumTick() (called from serviceDelay()) measures the sensor every 40 ms, moves the
// brightness smoothly towards the target and sends the picture again with the new brightness - without redrawing the whole picture.
float autoBriF = 0;               // smooth brightness (float), autoBri is this value rounded
float lumPosS = 0;                // [V74] smoothed position in the range (0..1): the fade moves THIS value, the brightness is the chosen curve of it
bool lumTextLive = false;         // [V75] true only while textDelay() / playLoop() [V75] call lumTick(): the picture (text / game) is complete (it was just shown), it may be re-sent with the new brightness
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

// [V66] GPIO that the hardware does not allow for the LED / SDA / SCL / DHT22 / buzzer / vibrator / button, whatever the user selects:
//   ESP32 (classic): 6..11 = flash; 16 + 17 = PSRAM (ESP32-WROVER, only if the PSRAM is on: Tools > PSRAM); 34..39 = input only (also refused by validPin()).
//   ESP32-S3: 26..37 = flash / quad + octal PSRAM, always refused [V221] (was 33..37 only if a PSRAM is found: the release firmware is built without PSRAM, so they were offered on the boards with octal PSRAM).   ESP32-C3: 12..17 = flash.
// Driving a PSRAM / flash pin corrupts the heap and crashes the clock (Guru Meditation, LoadProhibited) at the first LED transmission.
bool pinReserved(int p) {
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  return p >= 26 && p <= 37;  // [V221] 26..32 flash / PSRAM, 33..37 octal PSRAM: always refused, even if this firmware is built without PSRAM (same GPIO list for every ESP32-S3 board)
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  return p >= 12 && p <= 17;
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  return p >= 24 && p <= 30;  // [V98] ESP32-C6: 24..30 = SPI flash
#elif defined(CONFIG_IDF_TARGET_ESP32)
  if (p >= 6 && p <= 11) return true;
  if ((p == 16 || p == 17) && psramFound()) return true;
  return false;
#else
  return false;
#endif
}

bool validPin(int p) {
#if defined(ESP32)
  return p >= 0 && p < GPIO_NUM_MAX && GPIO_IS_VALID_OUTPUT_GPIO(p) && !pinReserved(p);  // [V66] + flash / PSRAM pins refused
#else
  return p >= 0 && p <= 16 && !(p >= 6 && p <= 11);  // GPIO 6..11 are used by the flash memory
#endif
}

// [V66] Pins that can be used for the light sensor (analog input). ESP32: ADC1 only (ADC2 cannot be read while the WiFi is on).
//   ESP32: GPIO32..39, ESP32-S3: GPIO1..10, ESP32-C3: GPIO0..4. ESP8266: the sensor is always on A0, the value is not used.
bool lumPinOk(int p) {
#if defined(CONFIG_IDF_TARGET_ESP32S3)
  return p >= 1 && p <= 10;
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
  return p >= 0 && p <= 4;
#elif defined(CONFIG_IDF_TARGET_ESP32C6)
  return p >= 0 && p <= 6;  // [V98] ESP32-C6: ADC1 = GPIO0..6
#elif defined(CONFIG_IDF_TARGET_ESP32)
  return p >= 32 && p <= 39;
#else
  return p >= 0 && p <= 48;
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
  lumPosMs = 0;  // [V75]
  lumFading = false;  // [V75]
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
  int maxB = powersupply ? 255 : 128;
  int bMax = constrain((int)lum.bMax, 1, maxB);
  int bMin = constrain((int)lum.bMin, 1, bMax);
  // [V21] the eye sees low LED levels much brighter than a linear scale says: the curve is squared, so the dark half of the sensor range
  // stays really dim (before: linear, so a value of 5 still looked too bright in a dark room)
  // [V49] the exponent is now a setting (lum.curve: 1 / 1.5 / 2 / 3), the default is still the square
  const float target = bMin + (bMax - bMin) * lumCurveApply(f);
  const unsigned long nowMs = millis();
  // [V75] target / origin of the fade for the graph of the web page: the origin is where the position was when it started to differ from the target
  // (a reversal of the direction, f.e. darker then brighter again, restarts it from the position reached)
  lumTgtF = f;
  if (autoBri <= 0) {
    lumFading = false;
    lumFromF = f;
  } else {
    const float dP = f - lumPosS;
    if (fabsf(dP) > 0.004f) {
      const int8_t dir = dP > 0 ? 1 : -1;
      if (!lumFading || dir != lumFadeDir) { lumFading = true; lumFadeDir = dir; lumFromF = lumPosS; }
    }
  }
  if (autoBri <= 0) {  // first calculation: directly, no fade
    lumPosS = f;
    autoBriF = target;
    autoBri = constrain((int)(target + 0.5f), 1, 255);
  } else if (lum.delaySec > 0) {
    // [V75] FADE DURATION (web page: lum.delay, seconds = time for the WHOLE range). The position in the range moves towards the new position at a constant
    // speed (1 / delay of the range per second), so the time needed is proportional to the distance. The brightness is always the CHOSEN CURVE of that
    // position: the fade passes through every point of the curve. Time based (millis), so it does not depend on how often lumCore() is called.
    const float dt = (float)(nowMs - lumPosMs) / 1000.0f;
    const float maxStep = dt / (float)lum.delaySec;
    const float d = f - lumPosS;
    if (fabsf(d) <= maxStep) lumPosS = f;
    else lumPosS += (d > 0 ? maxStep : -maxStep);
    autoBriF = bMin + (bMax - bMin) * lumCurveApply(lumPosS);
    autoBri = constrain((int)(autoBriF + 0.5f), 1, 255);
  } else {  // delay 0: the former fast exponential approach (also along the curve, the smoothing moves the position)
    lumPosS += (f - lumPosS) * follow;
    autoBriF = bMin + (bMax - bMin) * lumCurveApply(lumPosS);
    if (fabsf(target - autoBriF) < 0.15f) { lumPosS = f; autoBriF = target; }
    autoBri = constrain((int)(autoBriF + 0.5f), 1, 255);
  }
  lumPosMs = nowMs;
  if (fabsf(f - lumPosS) <= 0.004f) lumFading = false;  // [V75] target reached
  lumPosF = lumPosS;  // [V50] position as used (smoothed), sent to the web page
  pixels.fine = autoBriF;  // [V22] show() uses the fractional value while the clock asks for exactly autoBri
  pixels.fineFor = autoBri;

  if (lumDirty && millis() - lumLastSave >= LUM_SAVE_MS) writeLumConfig();
}

// Once per loop pass (the live tick does the fine work in between, so this only catches up)
void lumUpdate() {
  lumCore(16, 0.5f, 0.6f);
}

// [V75] for the web page (per mille): target position / origin of the running fade; both equal the position when no fade runs
int lumTgtMil() { return (int)((lumFading ? lumTgtF : lumPosF) * 1000.0f + 0.5f); }
int lumFromMil() { return (int)((lumFading ? lumFromF : lumPosF) * 1000.0f + 0.5f); }

// [V76] During a firmware update the brightness is FROZEN at the last known value of the light sensor (autoBri of the last calculation before the update): the sensor is NOT read
// any more, so the picture does not change brightness while the update is written. Without the light sensor: fallback (the former fixed value).
void otaHoldBri(int fallback) {
  if (lum.on && autoBri > 0) pixels.setBrightness(autoBri);
  else if (fallback > 0) pixels.setBrightness(fallback);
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
  // wait up to 5 s for the first NTP answer, so that its date and time are printed during the boot
  for (unsigned long t0 = millis(); WiFi.status() == WL_CONNECTED && !ntpSyncPending && lastNtpSync == 0 && millis() - t0 < 5000UL;) {
    ESP_WDT_FEED();
    delay(50);
  }
  handleTime();
  if (lastNtpSync == 0) Serial.println(F("NTP: pas encore de reponse"));
  Serial.println(F("######################################################################"));
  Serial.println(F("# WordClock startup finished..."));
  Serial.println(F("######################################################################"));
}

size_t otaUploaded = 0;
size_t otaTotal = 0;

// [V31] OTA progress bar: no fixed rows / columns any more. 16 x 16: the bar is the word W_OTABAR of the word table (one line, c0..c1), 11 x 11: bottom row.
inline int otaBarLen() { return plate16() ? (frW(W_OTABAR).c1 - frW(W_OTABAR).c0 + 1) : 14; }
inline int otaBarLed(int i) { return plate16() ? p16(frW(W_OTABAR).row, frW(W_OTABAR).c0 + i) : ledXY(i, 0); }  // i = 0 .. otaBarLen() - 1
// [V73] 16 x 16: DOUBLE bar, line L13 (W_OTABAR) and line L15 (two rows lower), the word on L14 stays between the two bars
inline void otaSetBar(int i, uint32_t col) {
  setPx(otaBarLed(i), col);
  if (plate16()) setPx(p16(frW(W_OTABAR).row + 2, frW(W_OTABAR).c0 + i), col);
}

// [V32] OK / NOK feedback on the clock. 16 x 16 French plate: the words W_OKWORD (green) / W_NOK (red) of the word table (line L04).
// [V32] Other plates / languages: the arrows + "OK" picture of the automatic update (update_msg_LEDs). Only draws: dunkel() before, showLimited() after.
void drawOkNok(bool ok) {
  if (plate16() && switchLangWeb == 3) {
    const FrWord w = frW(ok ? W_OKWORD : W_NOK);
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
void flashSaveOk(bool withConfig = false, uint8_t snoozeWords = 0, bool force = false) {  // [V80] force = test button of the web page: flashes even if the option is switched off
  if (withConfig && blinkCol.saveOff && !force) return;  // [V78] option "Confirmation when saving" switched off (the snooze / recall confirmations are not affected)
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
uint16_t otaScrollMs() { return xt.cusSpeed; }  // [V70] speed of the update texts = speed of the own (interval) text of the web page (xt.cusSpeed, 20..500 ms per column, default 80). Was a fixed 75 since [V60] although the comment said "own text speed"
String otaMsg(uint8_t kind) {  // kind: 0 = running, 1 = OK, 2 = failed
  String m;
  if (kind == 0) {
    m = "Mise à jour";  // [V73] "Mise à jour vx.x.x.x" (scrolls once before the transfer, see otaScrollOnce())
    if (otaVer.length()) { m += " "; m += otaVer; }
    m += "   ";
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

// [V72] Size used for the progress bar. ESP.getSketchSize() is VERY slow on the ESP32 (it verifies the whole firmware image: about 300 ms per call). It was called for
// every redraw of the text and for every chunk of the transfer whenever otaTotal was 0 (the local update server does not collect Content-Length): that made the
// text jerky and the transfer slow. Now it is read ONCE (otaTotal = exact size sent by the page, if known).
static size_t otaDenom() {
  if (otaTotal > 0) return otaTotal;
  static size_t sk = 0;
  if (sk == 0) sk = ESP.getSketchSize();
  return sk;
}

// [V73] 16 x 16 French: the words MESSAGE + INFO (L14) are lit with the scrolling texts (start text and end text)
static void otaDrawMessageInfo(uint32_t infoColor, uint32_t mesgColor) {
  const FrWord wi = frW(W_INFO), wm = frW(W_MESSAGE);
  for (int c = wi.c0; c <= wi.c1; c++) setPx(p16(wi.row, c), infoColor);
  for (int c = wm.c0; c <= wm.c1; c++) setPx(p16(wm.row, c), mesgColor);
}

// One picture of the update. kind: 0 = running (start text with MESSAGE INFO; the bar itself is drawn by otaDrawBarStep()), 1 = OK (RESET + OK + full bar), 2 = failed + RESET (GitHub: the clock restarts),
// 3 = failed, NOK only (local update: the clock keeps running). Returns the width of the text (6 columns per letter).
static uint8_t otaEndPhase = 0;  // [V60] 16 x 16 end picture: RESET only after a successful update, last phase (after OK / NOK and the text)
int otaDrawFrame(const String& msg, int scrollX, uint8_t kind) {
  uint8_t cells[64];
  const int len = toCells(msg.c_str(), cells, 64);  // one cell per letter
  const int totalWidth = len * 6;
  dunkel();
  const uint32_t infoColor = otaColor(21);  // colour style of the clock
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
    if (fr16) otaDrawMessageInfo(infoColor, otaColor(22));  // [V73] MESSAGE INFO with the start text (CONFIG is only drawn afterwards by otaDrawBase(): L10 is inside the rows of the text)
    size_t denom = otaDenom();  // [V72] progress bar (16 x 16: word W_OTABAR, 11 x 11: bottom row)
    const int barLen = otaBarLen();
    int cols = (denom > 0) ? (int)((otaUploaded * barLen) / denom) : 0;
    if (cols > barLen) cols = barLen;
    for (int i = 0; i < cols; i++) otaSetBar(i, otaColor(otaUnit(23, i)));
  } else if (fr16) {  // end, [V60] three separate pictures: phase 0 = OK / NOK alone, 1 = the text alone, 2 = RESET alone (success only)
    if (otaEndPhase == 1) otaDrawMessageInfo(infoColor, otaColor(22));  // [V73] MESSAGE INFO with the end text
    if (otaEndPhase == 0) {
      drawOkNok(kind == 1);
      const FrWord wc = frW(W_CONFIG), wi = frW(W_INFO);  // [V73] CONFIG + INFO next to the OK / NOK
      for (int c = wc.c0; c <= wc.c1; c++) setPx(p16(wc.row, c), infoColor);
      for (int c = wi.c0; c <= wi.c1; c++) setPx(p16(wi.row, c), infoColor);
    }
    else if (otaEndPhase == 2 && kind == 1) {
      const FrWord wr = frW(W_RESET);
      for (int c = wr.c0; c <= wr.c1; c++) setPx(p16(wr.row, c), pixels.Color(255, 60, 0));
    }
  }
  pixels.show();
  return totalWidth;
}

// [V72] 16 x 16 French plate, update running: after the text "Mise à jour vX" the clock is erased, only the word CONFIG is lit and the double progress bar (lines L13 + L15) starts empty.
// The activity of the transfer is shown by otaDrawBarStep(): a bar that grows by ONE LED at a time (about 14 short redraws during the whole update).
static int otaBarShown = 0;  // LEDs of the bar already lit
static void otaDrawBase() {
  dunkel();
  const uint32_t infoColor = otaColor(21);  // colour style of the clock
  const FrWord wc = frW(W_CONFIG);  // [V73] only the word CONFIG (instead of INFO), the double bar is on L13 + L15
  for (int c = wc.c0; c <= wc.c1; c++) setPx(p16(wc.row, c), infoColor);
  pixels.show();
  otaBarShown = 0;
}

// [V72] Progress bar WITHOUT slowing the transfer: it is only touched when it gets one LED longer (the bar has otaBarLen() LEDs, so at most about 14 times
// during the whole update, one pixel + one show() of about 8 ms each = about 0.1 s in total). Between two steps nothing is sent to the LEDs.
static void otaDrawBarStep() {
  const size_t denom = otaDenom();
  const int barLen = otaBarLen();
  int cols = (denom > 0) ? (int)(((uint64_t)otaUploaded * barLen) / denom) : 0;
  if (cols > barLen) cols = barLen;
  if (cols <= otaBarShown) return;
  for (int i = otaBarShown; i < cols; i++) otaSetBar(i, otaColor(otaUnit(23, i)));
  otaBarShown = cols;
  pixels.show();
}

// [V70] The text "Mise à jour vx.x.x.x" scrolls ONCE at the start of the update (blocking, before the bulk of the transfer), at the speed of the own text
// (OTA_SCROLL_MS = xt.cusSpeed, like the result texts at the end). [V72] Then CONFIG stays lit (otaDrawBase()) and a bar grows one LED at a time (otaDrawBarStep()).
static void otaScrollOnce() {
  dunkel(); pixels.show();  // erase the previous picture (f.e. NOK / bar of a failed update) BEFORE the first text
  otaBarShown = 0; otaEndPhase = 0;
  otaDenom();  // [V72] the slow first call happens here, before the text starts
  const String msg = otaMsg(0);
  uint8_t cells[64];
  const int totalWidth = toCells(msg.c_str(), cells, 64) * 6;
  const unsigned long t0 = millis();
  int last = 1000;
  for (;;) {
    const int x = 15 - (int)((millis() - t0) / OTA_SCROLL_MS);
    if (x < -totalWidth) break;
    if (x != last) { otaDrawFrame(msg, x, 0); last = x; }
    delay(1);
    ESP_WDT_FEED();
  }
}

// [V72] LOCAL update: the web page /update first calls /updatestart. The clock scrolls "Mise à jour vX" with MESSAGE INFO (nothing is received meanwhile), then shows CONFIG +
// the empty bar, and ONLY THEN the page sends the file. otaPreDone tells showOtaScroll() that the text has already run.
bool otaPreDone = false;
unsigned long otaPreMs = 0;
void otaPreStart() {
  otaUploaded = 0; otaBarShown = 0; otaEndPhase = 0; otaPreDone = false;  // new update: the progress of a previous failed / aborted one must not stay on the display
  dunkel(); pixels.show();                                                  // clear the screen before the first text
  if (!(plate16() && switchLangWeb == 3)) return;  // other plates: nothing to do, the page sends the file at once
  otaScrollOnce();
  otaDrawBase();
  otaPreDone = true;
  otaPreMs = millis();
}

void showOtaScroll() {  // while the update runs (called with every chunk / progress)
  if (plate16() && switchLangWeb == 3) {  // [V69] French 16 x 16
    // [V72] 1) the text scrolls ONCE before the transfer, 2) CONFIG stays lit, 3) a double bar that grows by one LED (otaDrawBarStep) shows that the transfer runs.
    static unsigned long lastCall = 0;
    static size_t lastUp = 0;
    static bool started = false;
    const unsigned long t = millis();
    // new update: first call, or the counter went back (otaUploaded restarts at 0), or a very long pause
    if (lastCall == 0 || otaUploaded < lastUp || t - lastCall > 30000UL) started = false;
    lastUp = otaUploaded;
    lastCall = t;
    if (!started) {
      started = true;
      if (otaPreDone && millis() - otaPreMs < 120000UL) {
        otaPreDone = false;  // [V72] local update: the text already scrolled before the file was sent
        otaDrawBase();       // [V73] erase the clock again (the loop may have redrawn the time in between)
      } else {
        otaScrollOnce();     // [V70] GitHub update: "Mise à jour vx.x.x.x" scrolls once (the download waits meanwhile) ...
        otaDrawBase();       // [V72] ... then CONFIG + empty double bar
      }
      lastCall = millis();
    }
    otaDrawBarStep();   // [V72] only draws when the bar gets one LED longer
    return;
  }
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
  for (int i = 0; i < otaBarLen(); i++) otaSetBar(i, otaColor(otaUnit(23, i)));  // [V40] full bar in the colour style of the clock (was green)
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
static bool otaGotFile = false;  // [V92] true once a file really arrived (UPLOAD_FILE_START): a POST without file must not start the update / failure animation
static void histSaveNow();  // [V224] defined further down (history of the dashboard graph): saves /hist.bin before a restart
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
  httpServer.stop();  // [V64] stays stopped without a password (also when the password was removed)
  if (!xt.pass[0]) {  // [V64] FIX: was "!xt.pass" = test of the ARRAY address (never true), so the server started WITHOUT a password and "admin" + empty password got in
    Serial.println(F("Local update server NOT started: set a password first (web page > System > Security)."));
    return;
  }
  if (!updaterReady) {
    // Page HTML identique à ESP8266HTTPUpdateServer avec Firmware + FileSystem
    httpServer.on("/update", HTTP_GET, []() {
      if (!(xt.pass[0] && httpServer.authenticate("admin", xt.pass))) return httpServer.requestAuthentication();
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
        "input[type=submit]{background:#f0962a;border-color:#f0962a;color:#1b1104;font-weight:600;cursor:pointer;padding:13px 14px}input[type=submit]:disabled{opacity:.4;cursor:not-allowed}</style></head>"
        "<body>"
        "<h3>WordClock OTA Update</h3>"
        "<form method='POST' action='/update' enctype='multipart/form-data'>"
        "<b>Firmware (.bin) :</b><input type='file' name='firmware'><input type='submit' value='Update Firmware'></form>"
        "<form method='POST' action='/update' enctype='multipart/form-data'>"
        "<b>FileSystem (LittleFS .bin) :</b><input type='file' name='filesystem'><input type='submit' value='Update FileSystem'></form>"
        // [V60] the page reads the version in the chosen file and sends it with the upload (?ver=), so the clock shows it from the first second
        "<script>document.querySelectorAll('form').forEach(function(f){var i=f.querySelector('input[type=file]'),b=f.querySelector('input[type=submit]');b.disabled=true;i.addEventListener('change',function(){b.disabled=!i.files.length;});});"
        "var fi=document.querySelector('input[name=firmware]');fi.onchange=function(){var f=this.files[0],fm=this.form;fm.action='/update';if(!f)return;fm.action='/update?size='+f.size;var r=new FileReader();r.onload=function(){var m=/@WCVER=(V[0-9.]+);/.exec(r.result);if(m)fm.action='/update?size='+f.size+'&ver='+m[1];};r.readAsBinaryString(f);};"
        // [V72] on submit: /updatestart first (the clock scrolls its text), the file is sent when the clock answers
        "document.querySelectorAll('form').forEach(function(f){f.onsubmit=function(e){var i=f.querySelector('input[type=file]');if(!i||!i.files.length){e.preventDefault();return false;}e.preventDefault();var b=f.querySelector('input[type=submit]');b.disabled=true;b.value='...';var q=f.action.indexOf('?');var go=function(){f.submit();};fetch('/updatestart'+(q>0?f.action.slice(q):'')).then(go,go);};});</script>")
        + "<p style='color:#98a1ac;font-size:13px;margin:8px 4px 0'>Version: <span data-ver='" + otaOwnVer() + "'>" + otaOwnVer() + "</span></p></body></html>");   // [V59] the version is read by the result page (data-ver)
    });

    // [V72] called by the page /update before it sends the file: the clock scrolls the text, THEN the transfer starts
    httpServer.on("/updatestart", HTTP_GET, []() {
      if (!(xt.pass[0] && httpServer.authenticate("admin", xt.pass))) return httpServer.requestAuthentication();
      otaScanReset();
      otaUploaded = 0;  // a previous failed / aborted update may have left its progress here (the old bar would be drawn again)
      otaTotal = httpServer.hasArg("size") ? (size_t)httpServer.arg("size").toInt() : 0;  // [V72] exact size of the file (sent by the page)
      if (httpServer.hasArg("ver")) {
        String v = httpServer.arg("ver");
        bool okv = v.length() > 0 && v.length() < 24;
        for (unsigned i = 0; okv && i < v.length(); i++) okv = (v[i] >= '0' && v[i] <= '9') || v[i] == '.' || v[i] == 'V' || v[i] == 'v';
        if (okv) otaSetVer(v);
      }
      otaPreStart();
      httpServer.send(200, "text/plain", "OK");
    });

    // POST /update gérant Firmware (U_FLASH) ET FileSystem (U_FS) avec animation LED
    httpServer.on("/update", HTTP_POST, []() {
      if (!(xt.pass[0] && httpServer.authenticate("admin", xt.pass))) return httpServer.requestAuthentication();
      if (!otaGotFile) {  // [V92] no file selected: refuse, nothing happens on the clock
        httpServer.send(200, "text/html; charset=utf-8", otaResultPage(false, String(otaT(OTA_T_NOFILE))));
        return;
      }
      otaGotFile = false;
      const bool ok = otaLocalDone && !Update.hasError();   // [V59] no file / unfinished upload = failure (before: success + restart)
      httpServer.send(200, "text/html; charset=utf-8", otaResultPage(ok, ok ? String() : (Update.hasError() ? otaErrText() : String(otaT(OTA_T_NOFILE)))));   // [V59] OK / NOT OK page
      if (ok) {
        histSaveNow();    // [V224] the history of the graph is saved before the restart
        otaScrollEnd(1);  // [V59] "Mise à jour vers vX OK ..." (RESET + OK + full bar), then restart
        ESP.restart();
      } else {  // [V32] update failed: NOK (red) for 3 seconds, the clock keeps running and shows the time again
        otaUploaded = 0;
        otaScrollEnd(3);  // [V59] "Mise à jour ... a échoué !!!" (NOK), then the clock shows the time again
      }
    }, []() {
      if (!(xt.pass[0] && httpServer.authenticate("admin", xt.pass))) return;
      HTTPUpload& upload = httpServer.upload();
      if (upload.status == UPLOAD_FILE_START) {
#if !defined(ESP32)
        WiFiUDP::stopAll();
#endif
        otaGotFile = true;      // [V92]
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
        if (otaTotal == 0 && httpServer.hasArg("size")) otaTotal = (size_t)httpServer.arg("size").toInt();  // [V72] Content-Length is not collected: size sent by the page
#if defined(ESP32)
        Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH);  // ESP32: firmware only (no LittleFS image here)
#else
        if (upload.name == "filesystem") {
          size_t fsSize = ((size_t)&_FS_end - (size_t)&_FS_start);
          close_all_fs();
          Update.begin(fsSize, U_FS);
        } else {
          uint32_t maxSketchSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
          Update.begin(maxSketchSpace, U_FLASH);
        }
#endif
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

static void histTick();  // [V157] defined further down (history buffers of the dashboard graph)
void gmToneTick();       // [V205] declared here: loop() is compiled before its definition (game Simon, /api/tone)
void handleApiTone();    // [V205]
void loop() {
  if (animBtnAbort) {  // [BTNSTOP] the animation stopped by the button is over: forget the stop request (otherwise it would end the next animation at once)
    animBtnAbort = false;
    animAbortReq = false;
  }

  httpServer.handleClient();
  gmToneTick();  // [V205] end of a game note (Simon)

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
  lumLive = true;  // [V21] the buffer holds a complete picture: the auto brightness may change it live
  serviceDelayMin((chrOn && (chrRun || chrAcc > 0)) ? 5 : (setupBlinkActive() ? 250 : 750));  // [FORK] ends at once when the minute changes
  handleTime();    // handle NTP / RTC time. [FORK] read AFTER the wait (was before it: the picture was drawn with a time 750 ms old)  // [V33] stopwatch counting: ~30 pictures per second instead of 1. [V46] also while paused (blinking digits, V47: faster): with 100 ms steps the on / off times were uneven
  lumLive = false;
  ambReady = false;  // [V7] ShowTheTime() takes a new snapshot for the ambient modes
  fesReady = false;  // [V33]
  alIndReady = false;  // [V34] ShowTheTime() draws the A again
  bfReady = false;     // [V81] ShowTheTime() records the hour word again
  pixels.ovlClear();   // [V35]
  lumUpdate();  // Light sensor: learn the range and calculate the brightness
  tempUpdate();  // Temperature sensor: read every 10 seconds
  snsTick();     // [V116] which sensors still answer
  alTick();      // [V34] alarms / reminders (runs also when the display is off, needs a valid time)
  histTick();    // [V157] history of the dashboard graph: temperature / humidity / barometer, one sample every 5 minutes, 48 h - also while the display is off at night (it was in ShowTheTime(): no sample all night)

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
      int dayStart, dayEnd;
      nightTimesToday(dayStart, dayEnd);
      DayNightMode(dayStart, dayEnd);
    } else {
      pixels.setBrightness(curIntensity());  // DAY brightness
      ShowTheTime();
    }
  }
  // [FORK] the new picture goes to the LEDs at once (it was sent only after the 2nd wait of 250 ms below)
  if (LEDsON == true && RESTmanLEDsON == true && !playActive && !(xt.ambMode && ambReady)) showLimited();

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
  Serial.printf("EEPROM: %u bytes used of 4096\n", (unsigned)EEPROM_SIZE);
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
  if (xt.v14Ok != V14_OK || xt.cusOn > 1 || xt.rbSub > 1 || xt.rndEvery > 3 || xt.cusInt < 30 || xt.cusInt > 86400 || xt.cusSpeed < 20 || xt.cusSpeed > 500) {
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
      || lum.pin < 0 || lum.pin > 48 || !lumPinOk(lum.pin) /* [V66] */ || !(lum.adcMin >= 0 && lum.adcMin <= 1023) || !(lum.adcMax >= 0 && lum.adcMax <= 1023)) {
    lumDefaults();
  }
  if (lum.curve1 > 4) lum.curve1 = 0;  // [V49] invalid -> treated as the default (square)
  if (lum.delaySec < 0 || lum.delaySec > 120) lum.delaySec = 0;  // [V74]
  lumLastDecay = millis();

  // Temperature sensor, switched on (automatic detection) if none is stored yet:
  EEPROM.get(TEMP_OFFSET, tempCfg);
  if (tempCfg.magic != TEMP_MAGIC || tempCfg.on > 1 || tempCfg.pin < 0 || tempCfg.pin > 48 || !validPin(tempCfg.pin) /* [V66] */) {
    tempDefaults();
  }
  tempCfg.on = 1;  // [V19] the DHT22 sensor is always on (auto detection); only its pin is configurable (System > Hardware)

  // [V30] second part of the long birthday names (own record at the very end, empty if none is stored yet):
  EEPROM.get(BDX_OFFSET, bdx);
  if (bdx.magic != BDX_MAGIC) {
    memset(&bdx, 0, sizeof(bdx));
    bdx.magic = BDX_MAGIC;
  }
  for (int i = 0; i < 16; i++) bdx.ext[i][sizeof(bdx.ext[i]) - 1] = 0;

  // [FORK] colour of the hourly blink (orange if none is stored yet):
  EEPROM.get(BK_OFFSET, blinkCol);
  if (blinkCol.saveOff > 1) blinkCol.saveOff = 0;  // [V78]
  if (blinkCol.magic != BK_MAGIC) {
    blinkCol.magic = BK_MAGIC;
    blinkCol.r = 255; blinkCol.g = 128; blinkCol.b = 0; blinkCol.saveOff = 0;
  }

  // [FORK] Christmas colour of the time (off if none is stored yet):
  EEPROM.get(XM_OFFSET, xmasCfg);
  if (xmasCfg.magic != XM_MAGIC || xmasCfg.on > 1 || xmasCfg.style > 2 || xmasCfg.unit > 1 || xmasCfg.all > 1 || xmasCfg.hal > 3) {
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

  // [V213] sound + vibration of the end of the timer (silent if nothing is stored yet):
  EEPROM.get(TS_OFFSET, tsCfg);
  if (tsCfg.magic != TS_MAGIC || tsCfg.snd > AL_SND_MAX || tsCfg.vib > VB_NPAT || tsCfg.vol < 5 || tsCfg.vol > 100 || tsCfg.pow < 10 || tsCfg.pow > 100) {
    tsCfg = { TS_MAGIC, 4, VB_NPAT, 100, 100 };
  }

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
  if (ssCfg.real > 15) ssCfg.real = 0;  // bits 0-1 as before, bits 2-3 = time format

  // [V99] air pressure text (off, hPa, every hour, sea level = measured pressure if nothing is stored yet):
  EEPROM.get(SN_OFFSET, snCfg);  // [V116]
  if (snCfg.magic != SN_MAGIC || snCfg.seen > 15) {
    memset(&snCfg, 0, sizeof(snCfg));
    snCfg.magic = SN_MAGIC;
  }
  snsOkMask = snCfg.seen;  // no failure is reported before the sensor has missed 3 probes
  EEPROM.get(PR_OFFSET, prCfg);
  if (prCfg.noUnit > 1) prCfg.noUnit = 0;  // [V104]
  if (prCfg.wx > 1) prCfg.wx = 0;          // [V114] pad byte of the old records (0 or 0xFF): weather word off
  if (prCfg.magic != PR_MAGIC || prCfg.on > 1 || prCfg.unit > 2 || prCfg.interval < 30 || prCfg.interval > 86400 || prCfg.speed < 30 || prCfg.speed > 600 || prCfg.alt < -400 || prCfg.alt > 8000 || prCfg.style > 3) {
    memset(&prCfg, 0, sizeof(prCfg));
    prCfg.magic = PR_MAGIC;
    prCfg.interval = 3600;
    prCfg.speed = 150;
  }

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
  if (vbCfg.ext == VB_EXT_V57) {  // [V93] record with "no vibration" = 13: it is 14 now (13 = finger snaps); sgRec / fgRec are converted below, then all three are written at once
    vibRenum = true;
    for (int i = 0; i < AL_MAX; i++) if (vbCfg.ep[i] == 13) vbCfg.ep[i] = VB_NPAT;
    vbCfg.ext = VB_EXT;
  } else if (vbCfg.ext != VB_EXT) {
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
  if (cdCfg.ext2 != 0x59 || cdCfg.multi > 1 || cdCfg.pauseS >= BD_PAUSE_N) {  // [MULTI] older record: one after the other, 3 s pause
    cdCfg.multi = 0;
    cdCfg.pauseS = BD_PAUSE_DEF;
    cdCfg.ext2 = 0x59;
  }

  // [PIN] PIN code of the web page (no code if nothing valid is stored yet):
  EEPROM.get(PN_OFFSET, pnCfg);
  {
    bool pnValid = pnCfg.magic == PN_MAGIC;
    if (pnValid && pnCfg.pin[0]) {
      for (int i = 0; i < 4; i++) if (pnCfg.pin[i] < '0' || pnCfg.pin[i] > '9') pnValid = false;
      if (pnCfg.pin[4] != 0) pnValid = false;
    }
    if (!pnValid) {
      memset(&pnCfg, 0, sizeof(pnCfg));
      pnCfg.magic = PN_MAGIC;
    }
  }

  // [V79] words of the 16 x 16 plate during the texts (nothing stored yet: INFO, MESSAGE for the free text; the options of V6.4.1.77 (txt.reserved1) are taken over once):
  EEPROM.get(WD_OFFSET, wdCfg);
  if (wdCfg.magic != WD_MAGIC) {
    memset(&wdCfg, 0, sizeof(wdCfg));
    wdCfg.words = WD_DEFAULT;
    const uint8_t old77 = txt.reserved1 & 0x3F;  // bit set = words off (bit0 date, 1 temperature, 2 humidity, 3 sunrise / sunset, 4 free text, 5 countdown)
    for (int i = 0; i < 6; i++) if (old77 & (1 << i)) wdCfg.words &= (uint16_t)~(3u << (2 * i));
  }
  if (!(wdCfg.words & WD_PRESS_OK)) {  // [V114] old record: the barometer showed the words of the humidity -> same choice now, nothing changes for the user
    const uint16_t h = (uint16_t)((wdCfg.words >> (2 * TXT_W_HUM)) & 3);
    wdCfg.words = (uint16_t)((wdCfg.words & 0x0FFF) | (h << (2 * TXT_W_PRESS)) | WD_PRESS_OK);
  }
  wdCfg.words &= 0xBFFF;  // bit 14 is never used

  // [V79e] day times of the night mode in minutes (nothing stored yet or not valid: derived from the hours of the old record, nothing changes for the user):
  EEPROM.get(NM_OFFSET, nmCfg);
  {
    bool nmOk = (nmCfg.magic == NM_MAGIC);
    for (int d = 0; d < 7 && nmOk; d++) if (nmCfg.s[d] > 1440 || nmCfg.e[d] > 1440) nmOk = false;
    if (!nmOk) {
      memset(&nmCfg, 0, sizeof(nmCfg));
      nmCfg.magic = NM_MAGIC;
      for (int d = 0; d < 7; d++) {  // Monday first
        nmCfg.s[d] = (uint16_t)((*nightOnAfter[d] + 1) * 60);
        nmCfg.e[d] = (uint16_t)(*nightOffFrom[d] * 60);
      }
    }
  }

  // [V79h] free texts 2 .. 5 + order (nothing stored yet or not valid: no more texts, in order):
  EEPROM.get(CX_OFFSET, cxCfg);
  if (cxCfg.magic != CX_MAGIC || cxCfg.mode > 1) {
    memset(&cxCfg, 0, sizeof(cxCfg));
    cxCfg.magic = CX_MAGIC;
  }
  for (int i = 0; i < 4; i++) cxCfg.t[i][sizeof(cxCfg.t[i]) - 1] = 0;

  // [V81] effect of the hourly blink (nothing stored yet: blink, single colour = exactly as before):
  EEPROM.get(BF_OFFSET, bfCfg);
  if (bfCfg.magic != BF_MAGIC || bfCfg.mode > 2 || bfCfg.rb > 2) {
    memset(&bfCfg, 0, sizeof(bfCfg));
    bfCfg.magic = BF_MAGIC;
  }

  // [V82] sound + vibration of the birthdays / special dates (nothing stored yet: Happy Birthday on a birthday, everything else silent):
  EEPROM.get(SG_OFFSET, sgCfg);
  if (sgCfg.magic != SG_MAGIC || sgCfg.bd > AL_SND_MAX || sgCfg.sd > AL_SND_MAX || sgCfg.cs > AL_SND_MAX || sgCfg.dv > VB_NPAT || sgCfg.cv > VB_NPAT) {
    memset(&sgCfg, 0, sizeof(sgCfg));
    sgCfg.magic = SG_MAGIC;
    sgCfg.bd = 14;
    sgCfg.sd = 4;
    sgCfg.cs = 4;
    sgCfg.dv = VB_NPAT;
    sgCfg.sv = VB_NPAT;
    sgCfg.cv = VB_NPAT;
    sgCfg.ext = SG_EXT;
  }
  if (sgCfg.ext == SG_EXT_OLD) { sgCfg.ext = SG_EXT_V83; sgCfg.vOffMask = 0; }  // [V83] older record: keep vol / pow / offMask, every entry vibrates
  if (sgCfg.ext == SG_EXT_V83) { sgCfg.ext = SG_EXT; sgCfg.sOff = 0; sgCfg.vOff = 0; sgCfg.sv = sgCfg.dv; }  // [V83] the two switches now mean SOUND / VIBRATION (were message of the day / countdown): all on; the special date vibration starts as the birthday one
  else if (sgCfg.ext != SG_EXT) { sgCfg.ext = SG_EXT; sgCfg.vol = 100; sgCfg.pow = 100; sgCfg.offMask = 0; sgCfg.vOffMask = 0; sgCfg.sOff = 0; sgCfg.vOff = 0; sgCfg.sv = VB_NPAT; }  // [V82] own volume / strength / sound of each entry (older record: defaults)
  sgCfg.sOff = sgCfg.sOff ? 1 : 0;  // [V83] switches (0 = on)
  sgCfg.vOff = sgCfg.vOff ? 1 : 0;
  if (sgCfg.sv > VB_NPAT) sgCfg.sv = VB_NPAT;
  if (vibRenum) {  // [V93] "no vibration" 13 -> 14 (the defaults above already use 14)
    if (sgCfg.dv == 13) sgCfg.dv = VB_NPAT;
    if (sgCfg.cv == 13) sgCfg.cv = VB_NPAT;
    if (sgCfg.sv == 13) sgCfg.sv = VB_NPAT;
  }
  sgCfg.vol = (uint8_t)constrain((int)sgCfg.vol, 5, 100);
  sgCfg.pow = (uint8_t)constrain((int)sgCfg.pow, 10, 100);

  // [V85] sound + vibration of the greetings (nothing stored yet: everything OFF, only at midnight, no countdown):
  bool fgFresh = false;  // [V93] the record was not valid: defaults
  EEPROM.get(FG_OFFSET, fgCfg);
  if (fgCfg.magic != FG_MAGIC || fgCfg.snd[0] > AL_SND_MAX || fgCfg.snd[1] > AL_SND_MAX || fgCfg.snd[2] > AL_SND_MAX || fgCfg.vib[0] > VB_NPAT || fgCfg.vib[1] > VB_NPAT || fgCfg.vib[2] > VB_NPAT) {
    memset(&fgCfg, 0, sizeof(fgCfg));
    fgFresh = true;
    fgCfg.magic = FG_MAGIC;
    fgCfg.snd[0] = 55;  // Christmas: Merry Xmas
    fgCfg.snd[1] = 56;  // New Year: Auld lang syne
    fgCfg.snd[2] = AL_SND_ADDAMS;  // [V93] Halloween: The Addams Family, was 28 = slow pulses
    fgCfg.pad[0] = FG_PAD_V93;
    fgCfg.vib[0] = fgCfg.vib[1] = 0;
    fgCfg.vib[2] = VB_PAT_SNAP;  // [V93] Halloween: the finger snaps
    fgCfg.vol = 100;
    fgCfg.pow = 100;
    fgCfg.mid = 1;
  }
  if (vibRenum && !fgFresh) {  // [V93] "no vibration" 13 -> 14
    for (int i = 0; i < 3; i++) if (fgCfg.vib[i] == 13) fgCfg.vib[i] = VB_NPAT;
    if (fgCfg.snd[2] == AL_SND_ADDAMS && fgCfg.vib[2] == 0) fgCfg.vib[2] = VB_PAT_SNAP;  // clock already running the first V93 build (Addams + triple pulse): now the finger snaps
    if (fgCfg.ext == FG_EXT && fgCfg.cdVib == 13) fgCfg.cdVib = VB_NPAT;
  }
  if (fgCfg.pad[0] != FG_PAD_V93) {  // [V93] older record: ONCE, the old Halloween default (28 = slow pulses, vibration 0) becomes The Addams Family + finger snaps; a choice of the user is kept
    if (fgCfg.snd[2] == 28) { fgCfg.snd[2] = AL_SND_ADDAMS; if (fgCfg.vib[2] == 0) fgCfg.vib[2] = VB_PAT_SNAP; }
    fgCfg.pad[0] = FG_PAD_V93;
  }
  if (fgCfg.ext != FG_EXT) {  // [V89] record from before the countdown sound: The Final Countdown, no vibration, switch on
    fgCfg.ext = FG_EXT;
    fgCfg.cdSnd = AL_SND_FC;
    fgCfg.cdVib = VB_NPAT;
    fgCfg.cdSv = 1;
  }
  if (fgCfg.cdSnd > AL_SND_MAX) fgCfg.cdSnd = AL_SND_FC;
  if (fgCfg.cdVib > VB_NPAT) fgCfg.cdVib = VB_NPAT;
  fgCfg.cdSv = fgCfg.cdSv ? 1 : 0;
  fgCfg.sOn = fgCfg.sOn ? 1 : 0;
  fgCfg.vOn = fgCfg.vOn ? 1 : 0;
  fgCfg.mid = fgCfg.mid ? 1 : 0;
  fgCfg.cd = fgCfg.cd ? 1 : 0;
  fgCfg.vol = (uint8_t)constrain((int)fgCfg.vol, 5, 100);
  fgCfg.pow = (uint8_t)constrain((int)fgCfg.pow, 10, 100);
  if (vibRenum) { vbWrite(); sgWrite(); fgWrite(); vibRenum = false; }  // [V93] stored at once (VB_EXT 0x58): a stored 13 (= finger snaps) is never converted at the next start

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
  al2.rsv[AL2_NIGHT_A] = (al2.rsv[AL2_NIGHT_A] == 1) ? 1 : 0;  // [V187]
  al2.rsv[AL2_MANUAL] = (al2.rsv[AL2_MANUAL] == 1) ? 1 : 0;  // [V188]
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
// [FORK] IDLE CONNECTIONS BLOCKED THE WEB SERVER FOR 5 SECONDS. The WebServer of the ESP32 core serves ONE connection at a time: when a browser opens a
// connection and sends nothing on it (Chrome / Safari open spare connections in advance, a request lost on the Wi-Fi, a request the page gave up),
// the server waits up to HTTP_MAX_DATA_WAIT = 5000 ms for its request and answers nobody else meanwhile: the game pictures stopped for 5 .. 8 s
// while the clock and the Wi-Fi were fine (no block of loop(), ping OK). The limit is a fixed #define of the core: here such a connection is
// closed after WS_IDLE_MS, so the next request is served at once. A real request arrives a few ms after its connection.
#if defined(ESP32)
#define WS_IDLE_MS 300UL
struct WsPeek : public WebServer {  // only used to reach the protected state of the server (pointers to members, never created)
  static void dropIdle(WebServer& srv) {
    auto pSt = &WsPeek::_currentStatus;
    auto pCh = &WsPeek::_statusChange;
    auto pCl = &WsPeek::_currentClient;
    if ((srv.*pSt) == HC_WAIT_READ && !(srv.*pCl).available() && millis() - (srv.*pCh) > WS_IDLE_MS) {
      (srv.*pCl).stop();  // the next handleClient() sees the connection closed and takes the next one
    }
  }
};
#endif

void checkClient() {
  if (portalActive) wifiManager.process();
  if (servicesStarted) {
#if defined(ESP32)
    WsPeek::dropIdle(server);  // [FORK]
#endif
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

void gmToneTick();  // [V205]
// Delay that keeps the configuration page and the REST functions responsive:
void serviceDelay(unsigned long ms) {
  unsigned long start = millis();
  do {
    checkClient();
    checkResetButton();  // [FORK] WiFi reset button, polled every ~5 ms
    alBzTick();          // [V34] buzzer: rhythm / melody while an alarm rings
    gmToneTick();        // [V205] end of a game note (Simon)
    alIndTick();         // [V34] the A fades / blinks (snooze) while the loop waits
    ambientTick();       // [V7] ambient modes
    festiveTick();       // [V33] Christmas snow / New Year sparkles on the clock
    bfTick();            // [V81] hourly fade / wave / rainbow of the hour word
    lumTick();           // [V21] auto brightness in real time
    delay(5);
  } while (millis() - start < ms);
}

// [FORK] MINUTE ON TIME: same as serviceDelay(), but ends AT ONCE when the minute of the ESP clock is no longer the minute shown (timeShownSec).
// Before, loop() read the time, waited 750 ms, drew it, waited 250 ms and only then sent it to the LEDs: the new minute appeared 1 .. 2 s late.
void serviceDelayMin(unsigned long ms) {
  unsigned long start = millis();
  do {
    if (timeValid && time(nullptr) / 60 != timeShownSec / 60) return;
    checkClient();
    checkResetButton();
    alBzTick();
    gmToneTick();
    alIndTick();
    ambientTick();
    festiveTick();
    bfTick();
    lumTick();
    delay(5);
  } while (millis() - start < ms);
}

// [V37] Delay for the scrolling texts (IP, date, temperature, humidity, own text, boot texts): the web page, the REST functions and the button
// stay responsive while a text runs. Before, these texts used a plain delay(), so the configuration page did not answer until the text was finished.
// Only the client / button / buzzer are serviced here, the picture of the text itself is not touched (no ambient / auto-brightness repaint).
// [V37] Returns false when a test button of the web page asked to stop the text (animAbortReq): the caller then leaves its loop.
bool textDelay(unsigned long ms) {
  AnimWaitScope aw;  // [BTNSTOP]
  unsigned long start = millis();
  do {
    checkClient();
    checkResetButton();
    alBzTick();
    if (animAbortReq) return false;
    ambTextTick();  // [V38] the ambient effect keeps moving while a text / temperature / humidity stays on
    lumTextLive = true;  // [V75] the auto brightness fade goes on during the text (the picture is complete here: it may be re-sent)
    lumTick();
    lumTextLive = false;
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
  // [V97] Source of the time: the DS3231 (temperature compensated, more accurate) first; the PCF8563 if there is no DS3231 or if its time is not usable
  uint32_t t = 0;
  bool got = false;
  bool lost = false;
  for (int src = 0; src < 2 && !got; src++) {
    const bool isDs = (src == 0);
    if (isDs ? !rtcDsFound : !rtcPcfFound) continue;
    if (isDs ? rtc.lostPower() : rtcP.lostPower()) {  // This RTC was without power (battery empty?), so its time is not usable
      lost = true;
      continue;
    }
    uint32_t v = isDs ? rtc.now().unixtime() : rtcP.now().unixtime();
    if (!hw.rtcUtc) {  // Versions before V6.1.0 stored the local time in the RTC: convert it to UTC
      time_t local = (time_t)v;
      struct tm tmLocal;
      gmtime_r(&local, &tmLocal);
      tmLocal.tm_isdst = -1;
      v = (uint32_t)mktime(&tmLocal);
    }
    if ((time_t)v < MIN_VALID_TIME) continue;  // before 2024: try the other RTC
    t = v;
    got = true;
  }
  if (!got) {
    if (lastRequest == 0) Serial.println(lost ? F("rtcReadTime() - RTC lost its time (battery empty?) - waiting for NTP") : F("rtcReadTime() - RTC time is before 2024 - waiting for NTP"));
    rtcLastRead = lost ? RTC_READ_LOSTPOWER : RTC_READ_INVALID;
    rtcTimeValid = false;
    lastRequest = millis() | 1;
    return false;
  }
  lastRequest = millis() | 1;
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
  // [V114] trend arrows of the barometer (cells 0x11..0x15 of a text): up, up-right, right, down-right, down. 0x10 = "hard space" (blank, does not start a new rainbow word)
  { '\x11', { 0x04, 0x02, 0x7F, 0x02, 0x04 } }, { '\x12', { 0x10, 0x08, 0x05, 0x03, 0x07 } }, { '\x13', { 0x08, 0x08, 0x2A, 0x1C, 0x08 } },
  { '\x14', { 0x04, 0x08, 0x50, 0x60, 0x70 } }, { '\x15', { 0x10, 0x20, 0x7F, 0x20, 0x10 } },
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
// [V19] 16 x 16 plate: static words / symbols that stay lit while a text scrolls (bit 1 = INFO, 2 = MESSAGE, 4 = degree sign, 8 = C, 16 = %, [V103] 32 = unit of the air pressure)
uint8_t txtDecor = 0;
int txtDecorNext = 20;  // [V114] first colour unit that is still free behind the words lit by txtDecorPaint() (the trend symbol of the barometer continues there)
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
// [V103] LETTER MATRIX V5: the UNIT of the AIR PRESSURE is lit on the 16 x 16 plate (txtDecor bit 32, unit = prCfg.unit). Letters as { line, column }, 0-based (L08 C15 = { 7, 14 }):
//   hPa  = H p A vertical in column C15 (L08, L09, L10)
//   mmHg = M of L13 C08 ([V108] was Z) + M of DEMIE (L13 C12), then H G vertical in column C15 (L11, L12)
//   inHg = I N of VINGT (L15 C05-C06), then H G vertical in column C15 (L11, L12)
static const uint8_t PR_UNIT_N[3] = { 3, 4, 4 };
static const uint8_t PR_UNIT_LED[3][4][2] = {
  { { 7, 14 }, { 8, 14 }, { 9, 14 }, { 0, 0 } },
  { { 12, 7 }, { 12, 11 }, { 10, 14 }, { 11, 14 } },
  { { 14, 4 }, { 14, 5 }, { 10, 14 }, { 11, 14 } }
};
// Colours like frWordUnits(): per letter every letter has its own colour unit, otherwise the whole unit has ONE colour. Returns the first unit that is still free.
int txtPressUnitPaint(int u0) {
  const bool pl = txtPerLetter();
  const int un = constrain((int)prCfg.unit, 0, 2);
  for (int i = 0; i < PR_UNIT_N[un]; i++) {
    txtUnit = pl ? u0 + i : u0;
    const int led = FR_LED(PR_UNIT_LED[un][i][0], PR_UNIT_LED[un][i][1]);
    setLED(led, led, 1);
  }
  txtUnit = -1;
  return u0 + (pl ? PR_UNIT_N[un] : 1);
}
void txtDecorPaint() {
  txtDecorNext = (txtDecorN >= 0) ? txtDecorN : 20;  // [V114]
  if (!txtDecor || !plate16()) return;
  // [V46] The units continue right AFTER the units of the text (digits, letters ...): the golden angle between neighbours keeps them apart, so f.e. the C of the temperature
  // never has the colour of the last digit (before: fixed units 20..23, 22 had almost the hue of unit 1). Per letter: INFO, MESSAGE and the degree sign / C are coloured letter by letter.
  int u = (txtDecorN >= 0) ? txtDecorN : 20;
  if (txtDecor & 1) u = frWordUnits(frW(W_INFO), u);
  if (txtDecor & 2) u = frWordUnits(frW(W_MESSAGE), u);
  if (txtDecor & 4) u = frWordUnits(frW(W_DEG), u);
  if (txtDecor & 8) u = frWordUnits(frW(W_C), txtPerLetter() ? u : u - 1);  // per word: the degree sign and the C share ONE colour
  if (txtDecor & 16) u = frWordUnits(frW(W_PCT), u);
  if (txtDecor & 32) u = txtPressUnitPaint(u);  // [V103] unit of the air pressure: hPa / mmHg / inHg
  txtDecorNext = u;  // [V114]
}

// [V14 CHANGE 1] speedMs = milliseconds per column (was fixed 80); showScrollText() keeps the old behaviour
void showScrollTextSpeed(const char* text, int speedMs) {
  const int charWidth = 6;  // 5 pixel wide letter + 1 pixel gap
  uint8_t cells[200];  // [V30] one cell per letter (UTF-8 accented letters = 1 cell). [V53] 200 (was 96): a template of 64 characters can expand to more
  const int numChars = toCells(text, cells, 200);
  const int totalWidth = numChars * charWidth;
  const int yBase = 2;  // [V30] baseline unchanged: the accent of a capital uses the free rows above the letter
  txtDecorN = (numChars > 0) ? (txtPerLetter() ? numChars : rbUnitOfCell(cells, numChars - 1) + 1) + txtUnitBase : 0;  // [V46] INFO / MESSAGE continue after the units of the text. [V156] + txtUnitBase (0 everywhere except the unit of the barometer after its stops)

  for (int x = txtCols(); x > -(totalWidth + txtCols()); x--) {
    dunkel();
    txtDecorPaint();
    for (int i = 0; i < numChars; i++) {
      if (switchRainBow == 1 || xmasText) txtUnit = rbUnitOfCell(cells, i) + txtUnitBase;  // [V156] + txtUnitBase. [V38] every word / every letter its own colour ([FORK] also in the Christmas colour)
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
  showScrollTextSpeed(text, xt.cusSpeed);  // [V71] speed of the web page (Texts > Scroll speed), was a fixed 80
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

    case '\x05':  // [V153] decimal comma of the temperature: dot + tail down-left (like \x02)
      setLED(ledXY(x + 1, y), ledXY(x + 1, y), -1);
      setLED(ledXY(x, y - 1), ledXY(x, y - 1), -1);
      break;

    case '\x07':  // [V153] degree sign of the scroll styles: small ring of 4 dots on the 3 top rows
      setLED(ledXY(x + 1, y + 6), ledXY(x + 1, y + 6), -1);
      setLED(ledXY(x, y + 5), ledXY(x, y + 5), -1);
      setLED(ledXY(x + 2, y + 5), ledXY(x + 2, y + 5), -1);
      setLED(ledXY(x + 1, y + 4), ledXY(x + 1, y + 4), -1);
      break;

    case '\x06':  // [V153] isolated decimal point (spaced point)
      setLED(ledXY(x, y), ledXY(x, y), -1);
      break;

    case '\x03':  // hyphen (3 wide, middle of the 7 rows)
      setLEDLine(x, x + 2, y + 3, -1);
      break;

    case '\x11': case '\x12': case '\x13': case '\x14': case '\x15':  // [V146] trend arrows (up, up-right, right, down-right, down): same columns as EXTRA_GLYPHS (bit 0 = top row)
      for (unsigned i = 0; i < sizeof(EXTRA_GLYPHS) / sizeof(EXTRA_GLYPHS[0]); i++) {
        if (EXTRA_GLYPHS[i].c != symbol) continue;
        for (int c = 0; c < 5; c++)
          for (int r = 0; r < 7; r++)
            if (EXTRA_GLYPHS[i].d[c] & (1 << r)) setLED(ledXY(x + c, y + 6 - r), ledXY(x + c, y + 6 - r), -1);
        break;
      }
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
  if (c == '\x07') return 4;  // [V153] degree sign (3 columns + 1 gap)
  if (c == '\x05') return 3;  // [V153] decimal comma of the temperature (same drawing as the date comma \x02, but NOT a date separator: the number keeps its colour units)
  if (c == '\x06') return 2;  // [V153] isolated decimal point (spaced point)
  if (c == '.') return 1;
  if (c == 'C') return 5;
  if (c == ' ') return 2;  // [V146] small gap before the trend arrow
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
    if (s != s0 && c >= '\x11' && c <= '\x15') w++;  // [V146] the trend arrow is a word of its own (own colour per word)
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

// [V159] SCROLL WITH STOPS, CHAINED (same as pvStops() of the web page preview): the parts sit on ONE strip, the next part enters from the right
// while the previous one leaves to the left, so the panel is never black between two parts. Kinds of part:
//   TXT_SEG_STOP = digits (digit font), stops in the middle (hold time); wider than the panel = scrolls through without a stop
//   TXT_SEG_THRU = digits (digit font), scrolls through without a stop (style "scroll")
//   TXT_SEG_TEXT = text of the scrolling font (unit hPa / mmHg / inHg, weather word, comfort word), scrolls through, no stop
// Spacing: at least TXT_STOP_GAP columns between two parts; during a stop the next part waits just outside the right edge.
// base = colour unit base of the part (txtUnitBase, per word / per letter colours).
// [V161] txtSeg + its constants now sit at the top of the file (next to BaroTrend), see the note there: the Arduino IDE generates the prototype of txtShowStops() before the first function
static int txtCutPos(const char* s) {  // [V161] long number (3+ digits, wider than the panel): 2 = it stops after its first 2 digits, then again on the rest; 0 = no cut
  const size_t n = strlen(s);
  if (n < 3) return 0;
  for (size_t i = 0; i < n; i++)
    if (s[i] < '0' || s[i] > '9') return 0;
  return textWidth(s) > TXT_VIS ? 2 : 0;
}
void txtShowStops(const txtSeg* sg, int n, int speed) {
  const int V = TXT_VIS;
  const char* tx[TXT_STOP_MAX];
  int bs[TXT_STOP_MAX], kd[TXT_STOP_MAX], w[TXT_STOP_MAX], x0[TXT_STOP_MAX], xb[TXT_STOP_MAX], ct[TXT_STOP_MAX], aa[TXT_STOP_MAX], p[TXT_STOP_MAX], nc[TXT_STOP_MAX];
  uint8_t cells[2][100];  // scrolling-font parts (at most 2: unit + weather word)
  int ci[TXT_STOP_MAX];
  int m = 0, nCellBufs = 0, pos = 0;
  bool hasText = false;
  for (int i = 0; i < n && m < TXT_STOP_MAX; i++) {
    if (!sg[i].s || !sg[i].s[0]) continue;
    tx[m] = sg[i].s;
    bs[m] = sg[i].base;
    kd[m] = sg[i].kind;
    ci[m] = -1;
    nc[m] = 0;
    if (kd[m] == TXT_SEG_TEXT) {
      if (nCellBufs >= 2) continue;  // no more room: this part is left out
      ci[m] = nCellBufs;
      nc[m] = toCells(tx[m], cells[nCellBufs], 100);
      nCellBufs++;
      w[m] = nc[m] * 6;
      hasText = true;
    } else {
      w[m] = textWidth(tx[m]);
    }
    x0[m] = (kd[m] == TXT_SEG_STOP && w[m] <= V) ? (V - w[m]) / 2 : -1000;
    xb[m] = -1000;
    ct[m] = 0;
    aa[m] = 0;
    int lastStop = x0[m];
    const int cu = sg[i].cut;
    if (kd[m] == TXT_SEG_STOP && x0[m] == -1000 && cu > 0 && cu < (int)strlen(tx[m])) {  // [V161] long number: the strip scrolls in one piece, stops with the first part centred, then with the rest centred
      char a[12];
      snprintf(a, sizeof(a), "%.*s", cu, tx[m]);
      const int wa = textWidth(a), wr = textWidth(tx[m] + cu);
      x0[m] = (V - wa) / 2;
      xb[m] = (V - wr) / 2 - (wa + 1);
      ct[m] = cu;
      aa[m] = wa + 1;  // advance of the first part
      lastStop = xb[m];
    }
    if (m > 0 && x0[m] != -1000 && pos - p[m - 1] < x0[m] + w[m - 1]) pos = p[m - 1] + x0[m] + w[m - 1];  // [V161] while this part is stopped, the previous one must be completely gone (its last columns, e.g. of the C or of a number, were still visible at the left edge)
    p[m] = pos;
    if (x0[m] != -1000) pos += max(w[m] + TXT_STOP_GAP, V - lastStop);
    else pos += w[m] + TXT_STOP_GAP;  // [V160] was + 6 after a scrolling-font part: 7 empty columns (6 + the gap of the last letter) looked like a cut before the next word
    m++;
  }
  if (m == 0) return;
  if (hasText) {  // INFO / MESSAGE continue after the units of the last scrolling-font part (as showScrollTextSpeed() did)
    for (int k = m - 1; k >= m - 1; k--) {  // [V163] only when the LAST part is a text (a stop behind it, f.e. the year of the date, keeps the colour units set by the caller)
      if (kd[k] != TXT_SEG_TEXT) continue;
      txtDecorN = (nc[k] > 0) ? (txtPerLetter() ? nc[k] : rbUnitOfCell(cells[ci[k]], nc[k] - 1) + 1) + bs[k] : 0;
      break;
    }
  }
  for (int o = V - 1; o >= -(p[m - 1] + w[m - 1]); o--) {
    dunkel();
    txtDecorPaint();
    bool stopHere = false;
    for (int k = 0; k < m; k++) {
      const int x = o + p[k];
      if (x0[k] != -1000 && o == x0[k] - p[k]) stopHere = true;
      if (xb[k] != -1000 && o == xb[k] - p[k]) stopHere = true;  // [V161] second stop of a long number
      if (x >= V || x + w[k] <= 0) continue;
      txtUnitBase = bs[k];
      if (kd[k] == TXT_SEG_TEXT) {
        for (int i = 0; i < nc[k]; i++) {
          if (switchRainBow == 1 || xmasText) txtUnit = rbUnitOfCell(cells[ci[k]], i) + bs[k];
          printCellAt(cells[ci[k]][i], x + i * 6, 2);
        }
        txtUnit = -1;
      } else {
        drawText(tx[k], x, 2);
      }
    }
    showLimited();
    if (!textDelay(stopHere ? txt.holdMs : speed)) break;
  }
  txtUnitBase = 0;
  if (hasText) {
    txtDecorN = -1;
    dunkel();
    showLimited();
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
#define TXT_BAR_TEMP_MIN 5.0f   // [V154] was 10
#define TXT_BAR_TEMP_MAX 40.0f  // [V154] was 35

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
static bool txtHideUnit = false;  // [V105] true while a temperature / humidity is drawn with the option "Show the unit" OFF
#define TXT_NOUNIT_TEMP 0x40
#define TXT_NOUNIT_HUM 0x80
static bool txtBarPress = false;  // [V99] true while the AIR PRESSURE is drawn: the bar uses the pressure scale (hPa)
static bool txtBarSym = false;    // [V147] 16 x 16: the trend symbol can be shown (temperature / humidity: option ON, barometer: trend available) -> bottom of the thermometer = ONE white dot
#define TXT_BAR_PRESS_MIN 960.0f   // [V99] hPa at the bottom of the gauge (16 x 16: legend dot MIN)
#define TXT_BAR_PRESS_MAX 1060.0f  // [V99] hPa at the top of the gauge (16 x 16: legend dot MAX)
// [V112] colour wheel angles of the 5 pressure ranges (0 = red, 30 = orange, 100 = yellow-green, 190 = cyan, 240 = blue)
#define TXT_PRESS_HUE_STORM 0.0f     // < 985 hPa: storm / very deep low
#define TXT_PRESS_HUE_RAIN 30.0f     // 985..1004 hPa: rain / wind (low)
#define TXT_PRESS_HUE_NORMAL 100.0f  // 1005..1020 hPa: variable / normal (1013 hPa)
#define TXT_PRESS_HUE_FINE 190.0f    // 1021..1034 hPa: fine weather (high)
#define TXT_PRESS_HUE_DRY 240.0f     // >= 1035 hPa: very fine / dry (strong high)
#define TXT_PRESS_BLEND 4.0f         // [V113] half width (hPa) of the gradient on each side of a limit between two ranges
static float txtPressHue(float v) {  // [V113] plain hue inside a range, linear fade of the hue around the limits 984.5 / 1004.5 / 1020.5 / 1034.5 (= 985 / 1005 / 1021 / 1035 once rounded)
  static const float lim[4] = { 984.5f, 1004.5f, 1020.5f, 1034.5f };
  static const float hue[5] = { TXT_PRESS_HUE_STORM, TXT_PRESS_HUE_RAIN, TXT_PRESS_HUE_NORMAL, TXT_PRESS_HUE_FINE, TXT_PRESS_HUE_DRY };
  for (int i = 0; i < 4; i++) {
    if (v < lim[i] - TXT_PRESS_BLEND) return hue[i];
    if (v < lim[i] + TXT_PRESS_BLEND) return hue[i] + (hue[i + 1] - hue[i]) * (v - (lim[i] - TXT_PRESS_BLEND)) / (2.0f * TXT_PRESS_BLEND);
  }
  return hue[4];
}
// [V150] TEMPERATURE: 5 levels = the barometer colours reversed, same limits as the comfort words of the dashboard (cold < 16 < cool < 19 < comfortable < 25 < warm < 29 < hot)
#define TXT_TEMP_LIM1 16.0f
#define TXT_TEMP_LIM2 19.0f
#define TXT_TEMP_LIM3 25.0f
#define TXT_TEMP_LIM4 29.0f
#define TXT_TEMP_BLEND 1.0f  // half width (degrees) of the gradient on each side of a limit
static float txtTempHue(float v) {  // plain hue inside a level (240 dark blue, 190 cyan, 100 green, 30 orange, 0 red), linear fade of the hue around the limits
  static const float lim[4] = { TXT_TEMP_LIM1, TXT_TEMP_LIM2, TXT_TEMP_LIM3, TXT_TEMP_LIM4 };
  static const float hue[5] = { 240.0f, 190.0f, 100.0f, 30.0f, 0.0f };
  for (int i = 0; i < 4; i++) {
    if (v < lim[i] - TXT_TEMP_BLEND) return hue[i];
    if (v < lim[i] + TXT_TEMP_BLEND) return hue[i] + (hue[i + 1] - hue[i]) * (v - (lim[i] - TXT_TEMP_BLEND)) / (2.0f * TXT_TEMP_BLEND);
  }
  return hue[4];
}
uint32_t txtBarColor(bool isTemp, float v) {
  float hueDeg;
  if (txtBarPress) {  // [V113] pressure: 5 weather ranges with gradients (< 985 red, 985..1004 orange, 1005..1020 yellow-green, 1021..1034 cyan, >= 1035 dark blue)
    hueDeg = txtPressHue(v);  // [V113] gradients between the ranges
  } else if (isTemp) {
    hueDeg = txtTempHue(v);  // [V150] 5 levels with gradients (was: one linear blue - red hue)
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
static const char* const TXT_BULB_PRESS[3] = { ".X.", "XXX", "XXX" };  // [V99] pressure: dome
static const char* const TXT_BULB_PRESS16[3] = { "...", "...", ".X." };
static const char* const TXT_BULB_PRESS16N[3] = { "...", "...", "XXX" };  // [V147] 16 x 16 barometer WITHOUT trend: three white dots centred at the bottom (L15 C02-C04)  // [V103] 16 x 16 pressure: the bulb is only the F of L15 C03 (bottom middle cell of the 3 x 3 bulb), white. [V145] the SAME for the temperature / humidity (room for the trend symbol)

static uint32_t txtDimColor(uint32_t c, int pct) {  // [V38] a colour at pct percent of its brightness (a lit channel never drops to 0)
  uint8_t r = (c >> 16) & 255, g = (c >> 8) & 255, b = c & 255;
  r = r ? max(1, (r * pct) / 100) : 0;
  g = g ? max(1, (g * pct) / 100) : 0;
  b = b ? max(1, (b * pct) / 100) : 0;
  return pixels.Color(r, g, b);
}

void txtDrawBar(bool isTemp, float v) {
  float frac = txtBarPress ? (v - TXT_BAR_PRESS_MIN) / (TXT_BAR_PRESS_MAX - TXT_BAR_PRESS_MIN) : isTemp ? (v - TXT_BAR_TEMP_MIN) / (TXT_BAR_TEMP_MAX - TXT_BAR_TEMP_MIN) : v / 100.0f;
  if (frac < 0.0f) frac = 0.0f;
  if (frac > 1.0f) frac = 1.0f;
  const bool is16 = plate16();
  const int rows = is16 ? 11 : imgRows();
  const int stem = is16 ? (TXT_BAR16_START - TXT_BAR16_TOP + 1) : (rows - 3);  // cells of the gauge (16 x 16: L14 .. L02 = 13, it starts inside the bulb)
  // [V38] 16 x 16: the scale is calibrated on the legend: the fill ends exactly on B (L11) at the MIN value, on K (L07) at the MOY value and on R (L03) at the MAX value
  // (linear in between and beyond: the cells M..B are below MIN, L02 is above MAX). Temperature: TXT_BAR_TEMP_MIN..MAX, humidity: TXT_BAR_HUM_MIN..MAX.
  const float lo = txtBarPress ? TXT_BAR_PRESS_MIN : isTemp ? TXT_BAR_TEMP_MIN : TXT_BAR_HUM_MIN, hi = txtBarPress ? TXT_BAR_PRESS_MAX : isTemp ? TXT_BAR_TEMP_MAX : TXT_BAR_HUM_MAX;
  const bool tGrad = isTemp && !txtBarPress;  // [V150] temperature: the gauge is a gradient, every cell has the colour of its own temperature
  const float nMinF = (float)(TXT_BAR16_START - TXT_BAR16_LEG_MIN + 1), nMaxF = (float)(TXT_BAR16_START - TXT_BAR16_LEG_MAX + 1);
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
  const bool pressF = is16 && (txtBarPress || txtBarSym);  // [V103] 16 x 16 pressure: M / Q of the gauge are normal gauge cells. [V147] temperature / humidity too when the trend symbol can be shown (bulb = the F only)
  const char* const* bulb = is16 ? (txtBarSym ? TXT_BULB_PRESS16 : txtBarPress ? TXT_BULB_PRESS16N : isTemp ? TXT_BULB_TEMP : TXT_BULB_HUM)  // [V147] symbol: one dot; barometer without trend: three dots; temperature / humidity without: ball / square
                                : txtBarPress ? TXT_BULB_PRESS : isTemp ? TXT_BULB_TEMP : TXT_BULB_HUM;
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
    // [V150] temperature: temperature of the cell k (16 x 16: scale calibrated on the legend, other plates: linear over the stem)
    const float cellT = tGrad ? (is16 ? lo + ((float)k + 0.5f - nMinF) * (hi - lo) / (nMaxF - nMinF) : lo + ((float)k + 0.5f) / (float)stem * (hi - lo)) : v;
    const uint32_t cellCol = tGrad ? txtBarColor(true, cellT) : color;
    if (k < h) setPxKeep(led, cellCol);
    else if (is16 && !pressF && TXT_BAR16_START - k >= TXT_BAR16_ROW0) continue;  // [V38] M / Q: part of the bulb, it stays white until the level reaches it ([V103] not for the pressure: its bulb is the F only)
    else if (track) setPxKeep(led, (tGrad && !is16) ? txtDimColor(cellCol, TXT_BAR_TRACK_PCT) : track);
  }
  if (is16 && TXT_BAR_LEGEND_PCT > 0) {  // [V38] legend: 3 dots in column C02 at FIXED lines, the same for the temperature and the humidity: R (L03) = MAX, K (L07) = MOY, B (L11) = MIN
    if (tGrad) {  // [V150] temperature: 5 dots, one per level, one every 2 lines from L11 up to L03 ([V153] evenly spaced)
      const float c5[5] = { (lo + TXT_TEMP_LIM1) / 2.0f, (TXT_TEMP_LIM1 + TXT_TEMP_LIM2) / 2.0f, (TXT_TEMP_LIM2 + TXT_TEMP_LIM3) / 2.0f, (TXT_TEMP_LIM3 + TXT_TEMP_LIM4) / 2.0f, (TXT_TEMP_LIM4 + hi) / 2.0f };
      for (int i = 0; i < 5; i++) {
        const int row = TXT_BAR16_LEG_MIN - 2 * i;  // [V153] evenly spaced: one dot every 2 lines (L11, L09, L07, L05, L03), the colour stays that of the middle of the level
        setPxKeep(p16(row, PLATE16_X0), txtDimColor(txtBarColor(true, c5[i]), TXT_BAR_LEGEND_PCT));
      }
    } else {
      const float rep[3] = { lo, (lo + hi) / 2.0f, hi };  // MIN, MOY, MAX: orange / green / blue (humidity), red / green / dark blue (barometer)
      const int legRow[3] = { TXT_BAR16_LEG_MIN, TXT_BAR16_LEG_MID, TXT_BAR16_LEG_MAX };
      for (int i = 0; i < 3; i++)
        setPxKeep(p16(legRow[i], PLATE16_X0), txtDimColor(txtBarColor(isTemp, rep[i]), TXT_BAR_LEGEND_PCT));
    }
  }
}

// [V80] 16 x 16 plate, compact styles 2 / 3: DECIMAL. The decimal point is the T of QUART (L13 C07) and the decimal digit (3x5 font) stands below the number,
// to the right of the point: its bottom line is L13 (baseline of the point), columns C09-C11. Lines / columns are 0-based (L13 = 12, C07 = 6, C09 = 8).
#define TXT_DEC16_ROW 11      // line of the decimal point AND bottom line of the decimal digit ([V101] 11 = L12: the whole block is one row higher than in V80, where it was 12 = L13)
#define TXT_DEC16_PT_COL 6    // column of the decimal point (6 = C07, the T of QUART)
#define TXT_DEC16_DIG_COL 8   // first (left) column of the decimal digit (8 = C09)
static void txtDrawDec16(int nInt, int dec) {  // nInt = number of characters of the integer part (colour units: point = nInt, digit = nInt + 1)
  if (!plate16() || dec < 0 || dec > 9) return;
  if (txtDigitsMulti) txtUnit = txtPerLetter() ? nInt : 0;
  const int pt = p16(TXT_DEC16_ROW, TXT_DEC16_PT_COL);
  setLED(pt, pt, -1);
  if (txtDigitsMulti) txtUnit = txtPerLetter() ? nInt + 1 : 0;
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 3; c++) {
      if (TXT_FONT3X5[dec][r] & (4 >> c)) {
        const int led = p16(TXT_DEC16_ROW - 4 + r, TXT_DEC16_DIG_COL + c);
        setLED(led, led, -1);
      }
    }
  }
  txtUnit = -1;
}

// [V2] Compact layout, replaces txtShowTwoLine(). Returns false if the number does not fit (then the caller scrolls it).
// raw = the value for the bar (temperature in C, humidity in %).
// [V100] top row of the digits of the compact layouts: the text window has 11 rows (16 x 16, French 11 x 11) or 10 rows (other plates); the digits stand against the TOP (rows 6..10 / 5..9), like the first line of the pressure.
static inline int txtTopRow() { return (plate16() || switchLangWeb == 3) ? 10 : 9; }
#define BARO_NONE 99              // "no trend available" ([V145] moved up: the compact layout of the temperature / humidity uses it too)
static int txtTrend = BARO_NONE;  // [V145] trend level -2..+2 of the temperature / humidity shown by txtShowCompact() (set by the caller), BARO_NONE = no symbol
static void baroSymbolPaint(int lvl, int bri);         // [V145] defined in the BAROMETER block below
static int baroSymbolBri(int lvl, unsigned long e);
bool txtShowCompact(const char* num, char unit, bool withBar, float raw, int dec = -1) {  // [V80] dec = decimal digit 0..9 (16 x 16 only), -1 = none
  int w = txtSmallWidth(num);
  int areaX = withBar ? 3 : 0;   // first column of the area for number + unit [V37] the thermometer uses the 3 left columns
  int areaW = withBar ? txtCols() - 3 : txtCols();  // columns of that area
  if (w > areaW && withBar) {    // 3 characters do not fit next to the thermometer: layout without it
    withBar = false;
    areaX = 0;
    areaW = txtCols();
  }
  if (w > areaW) return false;
  const int trend = txtTrend;
  const bool sym = plate16() && trend != BARO_NONE;  // [V145] trend symbol + / - / = (16 x 16 only, same letters and rhythm as the barometer)
  auto frame = [&](int bri) {  // [V145] one complete picture (redrawn for every step of the animation of the symbol)
    dunkel();
    txtDecorPaint();
    txtDrawSmall(num, areaX + (areaW - w) / 2, unit ? txtTopRow() : 7);  // [V100] the number is one row higher on the 11-row windows ([V101] the decimal point + digit too: the whole block moves up)        // digits in rows 5..9 ([V99] unit 0 = no unit sign (pressure): digits in rows 3..7, centred)
    if (unit && !txtHideUnit && !(plate16() && (unit == 'C' || unit == '%'))) txtSmallUnit(unit, areaX + (areaW - 5) / 2, 1);  // unit in rows 1..3 (16 x 16: the lit C of the plate is the unit)
    if (dec >= 0) txtDrawDec16((int)strlen(num), dec);  // [V80] decimal point (L13 C07) + decimal digit (L13, C09-C11)
    if (withBar) txtDrawBar(unit == 'C', raw);
    if (sym) baroSymbolPaint(trend, bri);  // [V145]
    showLimited();
  };
  if (!sym || trend == 0 || txt.holdMs < 200) {  // no symbol / steady (=): one picture for the whole hold time
    frame(255);
    textDelay(txt.holdMs);  // [V37]
  } else {  // [V145] fade (+ / - moderate) or fast blink (rapid): a new picture every 40 ms
    const unsigned long t0 = millis();
    while (millis() - t0 < (unsigned long)txt.holdMs) {
      frame(baroSymbolBri(trend, millis() - t0));
      if (!textDelay(40)) break;
    }
  }
  txtBlank();
  return true;
}

// ###########################################################################################################################################
// # [V114] BAROMETER: history (RAM), trend over 3 hours, simplified Zambretti forecast, trend symbol of the compact styles.
// # [V123] History: the pressure at SEA LEVEL of the 5 minute history of the dashboard (hiP, 576 slots = 48 h); the trend uses the last 3 h (36 slots). It is saved in LittleFS every 30 min and before a restart ([V209], [V224]).
// # Trend (d = mean of the newest <= 3 valid points - mean of the oldest <= 3 valid points of the window, scaled to 3 hours): stable |d| <= 1.0 hPa, moderate 1.0 < |d| <= 3.0, rapid |d| > 3.0. Level -2..+2 (rapid fall .. rapid rise).
// #   after a restart: < 1 hour (first and last valid point less than 12 slots = 60 min apart) = NO trend, 1 h .. 3 h = partial trend (the difference is scaled to 3 h so that the same limits apply), 3 h = full.
// ###########################################################################################################################################
#define BARO_WIN 36               // [V123] slots of the 5 min history (hiP) used = sliding 3 h (36 x 5 min)
#define BARO_MIN_SPAN 12          // [V123] 12 slots = 60 minutes between the first and the last valid point: no trend before
#define BARO_AVG 3                // [V123] average of up to 3 valid points at each end of the window (noise of the sensor)
#define BARO_LIM_STABLE 1.0f      // hPa / 3 h: |d| <= 1.0 = stable
#define BARO_LIM_RAPID 3.0f       // hPa / 3 h: |d| > 3.0 = rapid
// BARO_NONE (99) = "no trend available" (hour 1 after a restart): defined above txtShowCompact() [V145]
bool readPressure(float& hpa);
// [V123] The own 10 minute history (baroHist / baroTick / baroReset) is gone: baroTrend() reads the 5 minute history of the dashboard (hiP, see histTick())
// and is defined after it (below the HISTORY block).
// Pressure range: 0 storm (< 985), 1 rain / wind (985..1004), 2 variable (1005..1020), 3 fine (1021..1034), 4 very fine (>= 1035). Limits on the rounded value, like the colours.
static int baroZone(float p) {
  const long r = lroundf(p);
  return r < 985 ? 0 : r < 1005 ? 1 : r < 1021 ? 2 : r < 1035 ? 3 : 4;
}
enum { BW_STORM, BW_RAIN, BW_VARIABLE, BW_FAIR, BW_VERYFAIR, BW_WORSEN, BW_IMPROVE, BW_COUNT };  // the first 5 = the 5 pressure ranges (without trend the word is the range itself)
// Forecast = range x trend. Columns: rapid fall, moderate fall, stable, moderate rise, rapid rise.
static const uint8_t BARO_WX[5][5] = {
  { BW_STORM, BW_STORM, BW_STORM, BW_IMPROVE, BW_IMPROVE },            // < 985: storm, a rise = improving
  { BW_WORSEN, BW_RAIN, BW_RAIN, BW_IMPROVE, BW_IMPROVE },             // 985..1004: rain + rapid fall = worsening
  { BW_WORSEN, BW_WORSEN, BW_VARIABLE, BW_IMPROVE, BW_IMPROVE },       // 1005..1020
  { BW_WORSEN, BW_VARIABLE, BW_FAIR, BW_IMPROVE, BW_IMPROVE },         // 1021..1034: fine + rise = improving
  { BW_WORSEN, BW_FAIR, BW_VERYFAIR, BW_VERYFAIR, BW_VERYFAIR }        // >= 1035
};
// Words: 0 = DE, 1 = EN, 2 = ES, 3 = FR (like switchLangWeb). UTF-8: toCells() draws the accents. \020 = hard space: it does NOT start a new word of the rainbow, so the weather word keeps ONE colour.
static const char* const BARO_WORD[4][BW_COUNT] = {
  { "Sturm", "Regen/Wind", "Wechselhaft", "Schönes\020Wetter", "Sehr\020schönes\020Wetter", "Verschlechterung", "Besserung" },
  { "Storm", "Rain/wind", "Changeable", "Fine\020weather", "Very\020fine\020weather", "Worsening", "Improving" },
  { "Tormenta", "Lluvia/viento", "Variable", "Buen\020tiempo", "Muy\020buen\020tiempo", "Empeoramiento", "Mejora" },
  { "Tempête", "Pluie/vent", "Variable", "Beau\020temps", "Très\020beau\020temps", "Dégradation", "Amélioration" }
};
static int baroWxId(float p, const BaroTrend& t) {
  const int z = baroZone(p);
  return t.ok ? BARO_WX[z][t.lvl + 2] : z;
}
static char baroArrowCell(int lvl) {  // cells 0x11 up, 0x12 up-right, 0x13 right, 0x14 down-right, 0x15 down
  return (char)(0x13 - lvl);
}
// "<arrow> <word>" (the arrow only when a trend exists), e.g. arrow down + "Dégradation". [V149] arrow = option "Show the trend", word = option "Show the weather"
static void baroWxBuild(char* out, size_t cap, float p, const BaroTrend& t, bool arrow, bool word) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const char* w = word ? BARO_WORD[l][baroWxId(p, t)] : "";
  if (arrow && t.ok) snprintf(out, cap, word ? "%c (%s)" : "%c%s", baroArrowCell(t.lvl), w);  // [V162] forecast word between parentheses
  else snprintf(out, cap, word ? "(%s)" : "%s", w);
}
// Trend symbol on the letters of the French 16 x 16 plate (lines / columns 0-based, see the letter matrix): r of QUART (L13 C06), S S A of MESSAGE (L14 C05-C07), n / I N G of VINGT (L15 C05-C07)
//   rise  (+) = r above SSA and the N below it       fall (-) = SSA        stable (=) = SSA + ING
static const uint8_t BARO_SYM_PLUS[5][2] = { { 12, 5 }, { 13, 4 }, { 13, 5 }, { 13, 6 }, { 14, 5 } };
static const uint8_t BARO_SYM_MINUS[3][2] = { { 13, 4 }, { 13, 5 }, { 13, 6 } };
static const uint8_t BARO_SYM_EQ[6][2] = { { 13, 4 }, { 13, 5 }, { 13, 6 }, { 14, 4 }, { 14, 5 }, { 14, 6 } };
// bri = 0..255 (255 = full colour of the text, rainbow / Christmas colours follow like the other lit letters of the plate)
static void baroSymbolPaint(int lvl, int bri) {
  if (!plate16() || lvl == BARO_NONE || bri <= 0) return;
  const uint8_t(*cells)[2] = (lvl > 0) ? BARO_SYM_PLUS : (lvl < 0) ? BARO_SYM_MINUS : BARO_SYM_EQ;
  const int n = (lvl > 0) ? 5 : (lvl < 0) ? 3 : 6;
  const bool pl = txtPerLetter();
  const int u0 = txtDecorNext;
  for (int i = 0; i < n; i++) {
    txtUnit = pl ? u0 + i : u0;
    const int led = FR_LED(cells[i][0], cells[i][1]);
    setLED(led, led, 1);
    if (bri < 255) {  // fade: the colour just drawn at bri / 255 of its value; the ambient effect must not recolour it
      const int ph = physLED(legacyLedIdx(led));
      pixels.setPixelColor(ph, txtDimColor(pixels.getPixelColor(ph), max(1, (bri * 100) / 255)));
      if (ph >= 0 && ph < NUMPIXELS) ambKeep[ph] = true;
    }
  }
  txtUnit = -1;
}
// Brightness of the symbol at e ms after the start of the hold time: steady (=) 255, slow / moderate (+ -) breathing, rapid (> 3 hPa / 3 h) fast blink
static int baroSymbolBri(int lvl, unsigned long e) {
  if (lvl == 0) return 255;
  if (abs(lvl) >= 2) return ((e / 150UL) % 2UL == 0UL) ? 255 : 0;                       // rapid: 150 ms on, 150 ms off
  const float ph = (float)(e % 2400UL) / 2400.0f;                                       // slow: one breath = 2.4 s
  return 25 + (int)(230.0f * (0.5f - 0.5f * cosf(6.2831853f * ph)));                   // 25..255, smooth
}

// [V99g] AIR PRESSURE, compact layouts: the number (normal 3x5 digits) is cut on TWO lines, "10" over "13" (hPa / mmHg: all but the last 2 digits, then the last 2; inHg: "29" over "92" = 29.92),
// so it is only 7 columns wide: it fits next to the thermometer on every plate (11 x 11: 8 columns free, 16 x 16: 11). Line 1 = the top 5 rows, line 2 = the bottom 5 rows (rows 0..4).
// [V114] trend = BARO_NONE (nothing) or -2..+2: on the 16 x 16 plate the trend symbol is lit with the letters of the plate while the number stays (animated, see baroSymbolBri()).
bool txtShowPressCompact(const char* l1, const char* l2, bool withBar, float hpa, bool point, int trend = BARO_NONE) {  // false = does not fit. point = inHg: a decimal point 2 columns before the second line (only where it is free)
  const int areaX = withBar ? 3 : 0, areaW = txtCols() - areaX;  // with the bar: the thermometer uses the 3 left columns
  const int w1 = txtSmallWidth(l1), w2 = txtSmallWidth(l2);
  if (w1 > areaW || w2 > areaW) return false;
  const bool sym = plate16() && trend != BARO_NONE;
  auto frame = [&](int bri) {  // one complete picture (redrawn for every animation step)
    dunkel();
    txtDecorPaint();
    txtDrawSmall(l1, areaX + (areaW - w1) / 2, txtTopRow());  // top line (11 rows: rows 6..10, row 5 = gap; 10 rows: rows 5..9)
    txtDrawSmall(l2, areaX + (areaW - w2) / 2, txtTopRow() - 5);  // [V101] second line right under the first one: rows 1..5 (11-row window) / 0..4 (10 rows, as before)
    if (point) {  // [V102] inHg "29" over "92": the decimal point on the baseline of the second line, 2 columns before its first digit (not when it would fall on the thermometer: 11 x 11 with the bar)
      const int xp = areaX + (areaW - w2) / 2 - 2;
      if (xp >= areaX) {
        if (txtDigitsMulti) txtUnit = txtPerLetter() ? (int)strlen(l1) : 0;
        const int led = ledXY(xp, txtTopRow() - 9);
        setLED(led, led, -1);
        txtUnit = -1;
      }
    }
    if (withBar) txtDrawBar(false, hpa);                   // txtBarPress is set by the caller: pressure colours / scale / dome bulb
    if (sym) baroSymbolPaint(trend, bri);                  // [V114] trend symbol
    showLimited();
  };
  if (!sym || trend == 0 || txt.holdMs < 200) {  // no symbol / steady (=): one picture for the whole hold time
    frame(255);
    textDelay(txt.holdMs);
  } else {                                        // fade (+ / - slow, moderate) or fast blink (rapid): a new picture every 40 ms during the hold time
    const unsigned long t0 = millis();
    while (millis() - t0 < (unsigned long)txt.holdMs) {
      frame(baroSymbolBri(trend, millis() - t0));
      if (!textDelay(40)) break;
    }
  }
  txtBlank();
  return true;
}

// [V149] COMFORT WORD after the temperature / humidity (scroll styles, option "Show the comfort word"): same limits and words as the dashboard of the web page ([V140]).
// UTF-8 (toCells() draws the accents), \020 = hard space (the word keeps ONE colour in the rainbow per word). 0 = DE, 1 = EN, 2 = ES, 3 = FR.
static const char* const TH_CMF_T[4][5] = {
  { "Kalt", "Kühl", "Angenehm", "Warm", "Heiß" },
  { "Cold", "Cool", "Comfortable", "Warm", "Hot" },
  { "Frío", "Fresco", "Confortable", "Cálido", "Caluroso" },
  { "Froid", "Frais", "Confortable", "Chaud", "Très\020chaud" }
};
static const char* const TH_CMF_H[4][3] = {
  { "Trocken", "Angenehm", "Feucht" },
  { "Dry", "Comfortable", "Humid" },
  { "Seco", "Confortable", "Húmedo" },
  { "Sec", "Confortable", "Humide" }
};
static const char* txtCmf = nullptr;  // [V149] word scrolled after the value by txtShowValue() (scroll styles only), nullptr = none (set by the caller)
static const char* thCmfWord(bool isTemp, float v) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const char* w = isTemp ? TH_CMF_T[l][v < 16.0f ? 0 : v < 19.0f ? 1 : v < 25.0f ? 2 : v < 29.0f ? 3 : 4] : TH_CMF_H[l][v < 35.0f ? 0 : v <= 65.0f ? 1 : 2];
  static char wp[32];  // [V162] between parentheses: the word follows the value at once, the brackets show that it is a comment on it, not a second value
  snprintf(wp, sizeof(wp), "(%s)", w);
  return wp;
}
// Temperature / humidity: numScroll = number for the scroll styles (may have a decimal), numInt = integer for the compact styles,
// [V2] raw = value for the colour bar (unit 'C' = temperature in C, otherwise humidity in %)
void txtShowValue(int style, int speed, const char* numScroll, const char* numInt, char unit, float raw, int dec = -1) {  // [V80] dec: decimal digit of the compact styles (numInt is then the TRUNCATED integer part)
  if (style == 2 || style == 3) {  // [V2] 2 = compact, 3 = compact + bar
    if (txtShowCompact(numInt, unit, style == 3, raw, dec)) return;
    style = 1;  // does not fit: fall back to scroll with stops
    txtDecor &= (uint8_t)~(4 | 8 | 16);  // [V106] the unit now scrolls as text: the lit unit letters of the 16 x 16 go out
  }
  if (style == 1) {
    // [V153] stops: integer part, decimal part (separator + digit), unit ("degree sign + C" for the temperature), trend arrow. Humidity / number without decimal: no decimal stop.
    char u[3] = { unit, 0, 0 };
    if (unit == 'C') { u[0] = '\x07'; u[1] = 'C'; }  // [V153] the degree sign was missing in the scroll styles
    char g1[10], g2[6];
    snprintf(g1, sizeof(g1), "%s", numScroll);
    g2[0] = 0;
    for (size_t i = 0; g1[i]; i++) {
      if (g1[i] != '.' && g1[i] != '\x05' && g1[i] != '\x06') continue;
      const char sepc = (g1[i] == '.') ? '\x06' : g1[i];  // an isolated dot in its own stop (the '.' of the continuous scroll sits in the gap of the digit before it)
      const char* d = g1 + i + 1;
      while (*d == ' ') d++;
      snprintf(g2, sizeof(g2), "%c%s", sepc, d);
      size_t n = i;
      while (n > 0 && g1[n - 1] == ' ') n--;
      g1[n] = 0;
      break;
    }
    const bool pl = txtPerLetter();
    const int n1 = pl ? (int)strlen(g1) : 1, n2 = g2[0] ? (pl ? (int)strlen(g2) : 1) : 0, nu = txtHideUnit ? 0 : (pl ? (int)strlen(u) : 1);
    if (unit == 'C' && txtDecorN >= 0) txtDecorN = n1 + n2 + nu + (txtTrend != BARO_NONE ? 1 : 0);  // INFO / MESSAGE continue behind ALL the stops (never the colour of the unit)
    const char a[2] = { txtTrend != BARO_NONE ? baroArrowCell(txtTrend) : 0, 0 };
    txtSeg sg[5];
    int ns = 0;
    sg[ns++] = { g1, 0, TXT_SEG_STOP, g2[0] ? 0 : txtCutPos(g1) };  // [V161] 100 or more: one block, stop on the first 2 digits, then on the rest
    if (g2[0]) sg[ns++] = { g2, n1, TXT_SEG_STOP };
    if (!txtHideUnit) sg[ns++] = { u, n1 + n2, TXT_SEG_STOP };  // [V106] the unit scrolls as text (the unit letters of the 16 x 16 plate are only lit in the compact styles)
    if (txtTrend != BARO_NONE) sg[ns++] = { a, n1 + n2 + nu, TXT_SEG_STOP };  // [V146] option "Show the trend": the arrow is the last stop
    if (txtCmf) sg[ns++] = { txtCmf, n1 + n2 + nu + (txtTrend != BARO_NONE ? 1 : 0), TXT_SEG_TEXT };  // [V149] comfort word, chained behind the last stop. [V165] colour units behind the digits / unit / arrow (was 0 = the colour of the digits)
    txtShowStops(sg, ns, speed);  // [V159] chained: the next stop enters while the previous one leaves (no black panel)
    txtUnitBase = 0;
    return;
  }
  char buf[20];
  if (txtHideUnit) snprintf(buf, sizeof(buf), "%s", numScroll);  // [V106]
  else if (unit == 'C') snprintf(buf, sizeof(buf), "%s\x07%c", numScroll, unit);  // [V153] degree sign + C
  else snprintf(buf, sizeof(buf), "%s%c", numScroll, unit);
  if (txtTrend != BARO_NONE) {  // [V146] "21.5C ->": blank of 2 columns + arrow
    const size_t n = strlen(buf);
    snprintf(buf + n, sizeof(buf) - n, " %c", baroArrowCell(txtTrend));
  }
  if (txtCmf) {  // [V149] comfort word (font of the scrolling texts), [V159] chained right behind the value
    txtSeg sg[2] = { { buf, 0, TXT_SEG_THRU }, { txtCmf, txtPerLetter() ? (int)strlen(buf) : (txtTrend != BARO_NONE ? 2 : 1), TXT_SEG_TEXT } };  // [V165] own colour units behind the value (number + unit = 1 word, the arrow = a word of its own)
    txtShowStops(sg, 2, speed);
  } else txtScrollThrough(buf, speed);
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
    if (txt.dateYear == 2) snprintf(yb, sizeof(yb), "%02d", year % 100);  // [V164] option "year on 2 digits"
    else snprintf(yb, sizeof(yb), "%04d", year % 10000);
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

// [V163] DATE AS TEXT, style "scroll with stops" (formats 1..3): "Mercredi 9 décembre 2026" = weekday (scrolling font), DAY (digits, stops), month (scrolling font),
// YEAR (digits, stops twice: "20" then "26"). Same chained strip as the numeric date and the barometer. "1er" (French, 1st) cannot be drawn with the digits: the day then
// scrolls inside the text and only the year stops. Own text (format 4): unchanged, scrolls.
static void dateShowTextStops(int year, int speed) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const int wd = constrain(iWeekDay, 0, 6), mo = constrain(iMonth - 1, 0, 11);
  const bool shortN = (txt.dateFmt == 3), withWd = (txt.dateFmt == 1 || txt.dateFmt == 3), withYear = txt.dateYear != 0;
  const int nc = shortN ? 3 : 0;
  const bool ordinal = (l == 3 && iDay == 1 && !shortN);  // "1er"
  const bool de = (l == 2 && !shortN);                     // Spanish: "9 de diciembre de 2026"
  char wdT[48], dayS[8], moT[64], yS[8];
  wdT[0] = 0;
  moT[0] = 0;
  if (withWd) dateAppendChars(wdT, sizeof(wdT), DATE_WD[l][wd], nc);
  if (ordinal) {
    if (withWd) dateAppendChars(wdT, sizeof(wdT), " ", 0);
    dateAppendChars(wdT, sizeof(wdT), "1er ", 0);
    dayS[0] = 0;
  } else {
    snprintf(dayS, sizeof(dayS), "%d%s", iDay, (l == 0 && !shortN) ? "." : "");
    if (de) dateAppendChars(moT, sizeof(moT), "de ", 0);
  }
  if (ordinal) dateAppendChars(wdT, sizeof(wdT), DATE_MO[l][mo], nc);
  else dateAppendChars(moT, sizeof(moT), DATE_MO[l][mo], nc);
  if (withYear && de) dateAppendChars(ordinal ? wdT : moT, ordinal ? sizeof(wdT) : sizeof(moT), " de", 0);
  if (txt.dateYear == 2) snprintf(yS, sizeof(yS), "%02d", year % 100);  // [V164]
  else snprintf(yS, sizeof(yS), "%04d", year % 10000);
  txtSeg sg[4];
  int ns = 0, base = 0;
  uint8_t cb[100];
  auto units = [&](const char* t, bool text) -> int {  // colour units used by a part (per letter: its characters, per word: its words)
    if (!text) return txtPerLetter() ? (int)strlen(t) : 1;
    const int n = toCells(t, cb, 100);
    return n <= 0 ? 0 : (txtPerLetter() ? n : rbUnitOfCell(cb, n - 1) + 1);
  };
  auto add = [&](const char* t, int kind, int cut) {
    if (!t[0]) return;
    sg[ns++] = { t, base, kind, cut };
    base += units(t, kind == TXT_SEG_TEXT);
  };
  add(wdT, TXT_SEG_TEXT, 0);
  add(dayS, TXT_SEG_STOP, 0);
  add(moT, TXT_SEG_TEXT, 0);
  if (withYear) add(yS, TXT_SEG_STOP, txtCutPos(yS));
  txtDecorN = base;  // INFO / MESSAGE continue behind ALL the parts
  txtShowStops(sg, ns, speed);
  txtUnitBase = 0;
}
void showCurrentDate() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  DigitsScope digitsScope;  // [V38] rainbow "per word": every digit / separator its own colour
  txtDecor = TXT_DECOR(0, TXT_W_DATE);  // [V19] 16 x 16: INFO / MESSAGE as chosen ([V79], default INFO)
  txtDecorN = txtPerLetter() ? (txt.dateYear ? (txt.dateYear == 2 ? 8 : 10) : (txt.dateSep == 0 ? 6 : 5)) : 5;  // [V46] INFO continues after the units of the date
  int year = iYear;
  if (year < 1000) year += 2000;
  int style = txt.dateStyle;
  int speed = txt.dateSpeed;
  char dd[4], mm[4], yy[8];
  snprintf(dd, sizeof(dd), "%02d", iDay % 100);
  snprintf(mm, sizeof(mm), "%02d", iMonth % 100);
  if (txt.dateYear == 2) snprintf(yy, sizeof(yy), "%02d", year % 100);  // [V164] option "year on 2 digits" (2026 = 26)
  else snprintf(yy, sizeof(yy), "%04d", year % 10000);
  if (txt.dateFmt >= 1 && txt.dateFmt <= 4) {  // [V52] date as text in the language of the clock (always scrolls, the "style" only applies to the numeric format)
    char tbuf[200];
    if (txt.dateFmt == 4) {  // [V53] own text with date codes (empty template: day + month name)
      if (dfCfg.tpl[0]) dateTplBuild(tbuf, sizeof(tbuf), dfCfg.tpl, year);
      else dateTextBuild(tbuf, sizeof(tbuf), 2, year, false);
    } else dateTextBuild(tbuf, sizeof(tbuf), txt.dateFmt, year, txt.dateYear != 0);
    if (style == 1 && txt.dateFmt != 4) dateShowTextStops(year, speed);  // [V163] scroll with stops: pause on the day and on the year
    else showScrollTextSpeed(tbuf, speed);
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
    if (style == 1) {  // [V159] scroll with stops: chained (DD, MM, YYYY on one strip, no black panel between the stops)
      txtSeg sg[3] = { { dd, 0, TXT_SEG_STOP }, { mm, 2, TXT_SEG_STOP }, { yy, 4, TXT_SEG_STOP, txtCutPos(yy) } };  // [V163] YYYY = 23 columns: stop on "20", then on "26" (like the barometer)
      txtShowStops(sg, txt.dateYear ? 3 : 2, speed);
    } else {
    txtUnitBase = 0;  // [V38] the colours continue from group to group (DD, MM, YYYY)
    txtShowSegment(dd, style, speed);
    txtUnitBase = 2;  // same unit as in the scroll style (DD = 0, separator = 1, MM = 2, separator = 3, YYYY = 4)
    txtShowSegment(mm, style, speed);
    txtUnitBase = 4;
    if (txt.dateYear) txtShowSegment(yy, style, speed);
    }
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

// Time of the sunrise / sunset in the chosen format (ssCfg.real bits 2-3): 07:42, 7:42, 07h42 or 7h42
static void sunTimeStr(char* o, size_t n, int mins) {
  const int tf = (ssCfg.real >> 2) & 3, h = mins / 60, m = mins % 60;
  if (tf & 1) snprintf(o, n, (tf & 2) ? "%dh%02d" : "%d:%02d", h, m);
  else snprintf(o, n, (tf & 2) ? "%02dh%02d" : "%02d:%02d", h, m);
}

void sunTextBuild(char* out, size_t cap) {
  const int l = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const bool polar = (sunRiseToday == 1440 && sunSetToday == 0) || (sunRiseToday == 0 && sunSetToday == 1440);
  char r[8], s[8];
  if (sunRiseToday < 0 || polar) {
    snprintf(r, sizeof(r), "--:--");
    snprintf(s, sizeof(s), "--:--");
  } else {
    sunTimeStr(r, sizeof(r), sunRiseToday);
    sunTimeStr(s, sizeof(s), sunSetToday);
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
  txtDecor = TXT_DECOR(0, TXT_W_SUN);  // 16 x 16: INFO / MESSAGE as chosen ([V79], default INFO)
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
      txtDecor = TXT_DECOR(0, TXT_W_SUN);  // 16 x 16: INFO / MESSAGE as chosen ([V79], default INFO)
      showScrollTextSpeed(T[l][k - 1], ssCfg.speed);
      txtDecor = 0;
      txtDecorN = -1;
      txtBlank();
    }
  }
}


// ###########################################################################################################################################
// # [V99] AHT20 (temperature + humidity, I2C 0x38) and BMP280 / BME280 (air pressure, I2C 0x76 or 0x77): written here directly with Wire (no library).
// # Both share the two wires of the RTC (Wire.begin() with the pins of the configuration page is done by checkRTC()).
// ###########################################################################################################################################
static bool i2cWrite8(uint8_t addr, uint8_t reg, uint8_t val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(val);
  return Wire.endTransmission() == 0;
}
static bool i2cReadRegs(uint8_t addr, uint8_t reg, uint8_t* buf, uint8_t n) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((int)addr, (int)n) != (int)n) return false;
  for (uint8_t i = 0; i < n; i++) buf[i] = Wire.read();
  return true;
}

#define AHT_ADDR 0x38
static bool ahtFound = false;
static float ahtTc = NAN, ahtH = NAN;  // last reading (cached 2 s: the web page asks for the status often and a measurement takes 80 ms)
static unsigned long ahtT = 0;
int checkAHT() {  // looks for the AHT20 only while NO temperature / humidity sensor works (DHT22, GY-21, AHT20: one is enough); every 30 s for the first 10 tries, then every 10 minutes
  static unsigned long lastTry = 0;
  static uint8_t tries = 0;
  if (!ahtFound && !tempFound && !(htuStarted && !SNS_DEAD(SN_HTU)) && (lastTry == 0 || millis() - lastTry > (tries < 10 ? 30000UL : 600000UL))) {  // no search once the DHT22 or the GY-21 works
    lastTry = millis();
    if (tries < 255) tries++;
    checkRTC();  // Wire.begin() with the configured pins
    Wire.beginTransmission(AHT_ADDR);
    if (Wire.endTransmission() == 0) {
      uint8_t st = 0;
      if (Wire.requestFrom(AHT_ADDR, 1) == 1) st = Wire.read();
      if ((st & 0x08) == 0) {  // not calibrated yet: initialise
        Wire.beginTransmission(AHT_ADDR);
        Wire.write(0xBE);
        Wire.write(0x08);
        Wire.write(0x00);
        Wire.endTransmission();
        delay(10);
      }
      ahtFound = true;
      Serial.println(F("AHT20 found"));
    }
  }
  return ahtFound ? 1 : 0;
}
static bool ahtRead(float& t, float& h) {
  if (!checkAHT()) return false;
  if (!isnan(ahtTc) && millis() - ahtT < 2000UL) { t = ahtTc; h = ahtH; return true; }
  Wire.beginTransmission(AHT_ADDR);
  Wire.write(0xAC);
  Wire.write(0x33);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;
  delay(80);
  uint8_t b[7];
  bool ok = false;
  for (int i = 0; i < 5 && !ok; i++) {
    if (Wire.requestFrom(AHT_ADDR, 7) != 7) return false;
    for (int j = 0; j < 7; j++) b[j] = Wire.read();
    if (!(b[0] & 0x80)) ok = true;  // bit 7 = still measuring
    else delay(10);
  }
  if (!ok) return false;
  uint8_t crc = 0xFF;  // CRC-8, polynomial 0x31, over the first 6 bytes
  for (int i = 0; i < 6; i++) {
    crc ^= b[i];
    for (int k = 0; k < 8; k++) crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
  }
  if (crc != b[6]) return false;
  const uint32_t rh = ((uint32_t)b[1] << 12) | ((uint32_t)b[2] << 4) | (b[3] >> 4);
  const uint32_t rt = ((uint32_t)(b[3] & 0x0F) << 16) | ((uint32_t)b[4] << 8) | b[5];
  const float hh = rh * 100.0f / 1048576.0f;
  const float tt = rt * 200.0f / 1048576.0f - 50.0f;
  if (hh < 0.0f || hh > 100.5f || tt < -41.0f || tt > 86.0f) return false;
  ahtTc = tt;
  ahtH = hh > 100.0f ? 100.0f : hh;
  ahtT = millis() | 1;
  t = ahtTc;
  h = ahtH;
  return true;
}

static uint8_t bmpAddr = 0;  // 0 = not found, else 0x76 / 0x77
static uint16_t bmpT1, bmpP1;
static int16_t bmpT2, bmpT3, bmpP2, bmpP3, bmpP4, bmpP5, bmpP6, bmpP7, bmpP8, bmpP9;
static float bmpHpa = NAN;  // last measured pressure (hPa, as measured), cached 5 s
static unsigned long bmpMs = 0;
static unsigned long bmpLastTry = 0;
static uint8_t bmpTries = 0;
int checkBMP() {  // looks for a BMP280 / BME280 until one answers ONCE (then never again): every 30 s for the first 10 tries, then every 10 minutes
  if (!bmpAddr && (bmpLastTry == 0 || millis() - bmpLastTry > (bmpTries < 10 ? 30000UL : 600000UL))) {
    bmpLastTry = millis();
    if (bmpTries < 255) bmpTries++;
    checkRTC();  // Wire.begin() with the configured pins
    for (uint8_t a = 0x76; a <= 0x77 && !bmpAddr; a++) {
      uint8_t id = 0, c[24];
      if (!i2cReadRegs(a, 0xD0, &id, 1)) continue;
      if (id != 0x58 && id != 0x60 && id != 0x56 && id != 0x57) continue;  // BMP280 (0x56..0x58) or BME280 (0x60)
      if (!i2cReadRegs(a, 0x88, c, 24)) continue;
      bmpT1 = (uint16_t)(c[0] | (c[1] << 8));
      bmpT2 = (int16_t)(c[2] | (c[3] << 8));
      bmpT3 = (int16_t)(c[4] | (c[5] << 8));
      bmpP1 = (uint16_t)(c[6] | (c[7] << 8));
      bmpP2 = (int16_t)(c[8] | (c[9] << 8));
      bmpP3 = (int16_t)(c[10] | (c[11] << 8));
      bmpP4 = (int16_t)(c[12] | (c[13] << 8));
      bmpP5 = (int16_t)(c[14] | (c[15] << 8));
      bmpP6 = (int16_t)(c[16] | (c[17] << 8));
      bmpP7 = (int16_t)(c[18] | (c[19] << 8));
      bmpP8 = (int16_t)(c[20] | (c[21] << 8));
      bmpP9 = (int16_t)(c[22] | (c[23] << 8));
      bmpAddr = a;
      Serial.printf("BMP280 / BME280 found at 0x%02X\n", a);
    }
  }
  return bmpAddr ? 1 : 0;
}
static bool bmpRead(float& hpa) {  // pressure as measured (hPa)
  if (!checkBMP()) return false;
  if (!isnan(bmpHpa) && millis() - bmpMs < 5000UL) { hpa = bmpHpa; return true; }
  i2cWrite8(bmpAddr, 0xF5, 0x00);  // no filter
  if (!i2cWrite8(bmpAddr, 0xF4, 0x51)) return false;  // temperature x2, pressure x8, forced mode (one measurement)
  delay(30);
  uint8_t st = 0;
  for (int i = 0; i < 10; i++) {  // bit 3 = measuring
    if (i2cReadRegs(bmpAddr, 0xF3, &st, 1) && !(st & 0x08)) break;
    delay(5);
  }
  uint8_t d[6];
  if (!i2cReadRegs(bmpAddr, 0xF7, d, 6)) return false;
  const int32_t adcP = ((int32_t)d[0] << 12) | ((int32_t)d[1] << 4) | (d[2] >> 4);
  const int32_t adcT = ((int32_t)d[3] << 12) | ((int32_t)d[4] << 4) | (d[5] >> 4);
  if (adcP == 0x80000 || adcT == 0x80000) return false;  // measurement skipped
  double v1 = (((double)adcT) / 16384.0 - ((double)bmpT1) / 1024.0) * (double)bmpT2;
  double v2 = (((double)adcT) / 131072.0 - ((double)bmpT1) / 8192.0);
  v2 = v2 * v2 * (double)bmpT3;
  const double tFine = v1 + v2;
  v1 = tFine / 2.0 - 64000.0;
  v2 = v1 * v1 * (double)bmpP6 / 32768.0;
  v2 = v2 + v1 * (double)bmpP5 * 2.0;
  v2 = v2 / 4.0 + (double)bmpP4 * 65536.0;
  v1 = ((double)bmpP3 * v1 * v1 / 524288.0 + (double)bmpP2 * v1) / 524288.0;
  v1 = (1.0 + v1 / 32768.0) * (double)bmpP1;
  if (v1 == 0.0) return false;
  double p = 1048576.0 - (double)adcP;
  p = (p - v2 / 4096.0) * 6250.0 / v1;
  v1 = (double)bmpP9 * p * p / 2147483648.0;
  v2 = p * (double)bmpP8 / 32768.0;
  p = p + (v1 + v2 + (double)bmpP7) / 16.0;  // Pa
  const float h = (float)(p / 100.0);
  if (h < 300.0f || h > 1100.0f) return false;
  bmpHpa = h;
  bmpMs = millis() | 1;
  hpa = h;
  return true;
}
// Pressure shown / reported: converted to sea level when an altitude is set (like the weather report), else as measured.
bool readPressure(float& hpa) {
  float p;
  if (!bmpRead(p)) return false;
  if (prCfg.alt != 0) {
    const float k = 1.0f - (float)prCfg.alt / 44330.0f;
    if (k > 0.05f) p = p / powf(k, 5.255f);
  }
  hpa = p;
  return true;
}
bool pressureAvailable() {
  return checkBMP() != 0;
}
bool pressureProbeNow() {  // [V99] looks for the sensor right now (saving the settings with the pressure text switched on)
  bmpLastTry = 0;
  return checkBMP() != 0;
}

// [V116] Health of the sensors: the drivers only SEARCH a sensor, so each one is probed here every 10 s (independently of the one in use).
static bool snsPing(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}
static bool snsBmpAnswers() {
  for (uint8_t a = 0x76; a <= 0x77; a++) {
    uint8_t id = 0;
    if (i2cReadRegs(a, 0xD0, &id, 1) && (id == 0x58 || id == 0x60 || id == 0x56 || id == 0x57)) return true;
  }
  return false;
}
static void snsSave() {
  EEPROM.put(SN_OFFSET, snCfg);
  EEPROM.commit();
}
void snsTick() {
  static unsigned long last = 0;
  static uint8_t miss[4] = { 0, 0, 0, 0 };
  if (millis() < 5000UL || (last != 0 && millis() - last < 10000UL)) return;
  last = millis() | 1;
  const bool here[4] = { snsPing(0x40), snsPing(AHT_ADDR), tempFound, snsBmpAnswers() };  // same order as SN_*
  const uint8_t before = snCfg.seen;
  for (int i = 0; i < 4; i++) {
    const uint8_t b = 1 << i;
    if (here[i]) {
      miss[i] = 0;
      snsOkMask |= b;
      snCfg.seen |= b;
    } else if (miss[i] < 3 && ++miss[i] == 3) {
      snsOkMask &= ~b;
    }
  }
  if (snCfg.seen != before) snsSave();  // flash is written only when a NEW sensor appears
}
void handleApiSensorForget() {  // POST {k: "htu" | "aht" | "dhtFound" | "bmp"}: removed on purpose, no longer reported
  JsonDocument doc;
  if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  const char* k = doc["k"] | "";
  const uint8_t b = !strcmp(k, "htu") ? SN_HTU : !strcmp(k, "aht") ? SN_AHT : !strcmp(k, "dhtFound") ? SN_DHT : !strcmp(k, "bmp") ? SN_BMP : 0;
  if (!b) return sendError(400, "k");
  snCfg.seen &= ~b;
  snsOkMask &= ~b;
  snsSave();
  sendOk();
}

// [V17] Temperature / humidity source: the AM2302 / DHT22 (read in the background by tempUpdate()) if it answers, else the GY-21 / HTU21D (I2C), else the AHT20 [V99].
bool readTempHum(float& t, float& h) {
  if (tempFound && !isnan(tempC) && !isnan(humPct)) {
    t = tempC;
    h = humPct;
    return true;
  }
  if (!SNS_DEAD(SN_HTU) && checkHTU()) {  // [V116] a failed sensor is skipped
    t = htu.readTemperature();
    if (!isnan(t)) t += tempCfg.tOff / 10.0f;  // [V23] the same correction for the GY-21 / HTU21D
    h = htu.readHumidity();
    return !(isnan(t) && isnan(h));
  }
  if (ahtRead(t, h)) {  // [V99] AHT20: same temperature correction
    t += tempCfg.tOff / 10.0f;
    return true;
  }
  return false;
}

// ###########################################################################################################################################
// # [V122] HISTORY for the dashboard graph (temperature, humidity, barometer): ONE sample every 5 minutes, 576 samples = 48 hours, in RAM, saved in LittleFS every 30 min ([V209], /hist.bin).
// # Replaces the 3 h history of [V118] (thTick). The three series share the same slots, so one index = one instant. A slot is ALWAYS written
// # (a missing sensor = "not available" marker), so the spacing stays exactly HIST_STEP_MS and the time of every point is known without storing it:
// # time of slot i = time of the newest slot - (n - 1 - i) x 5 min. The page reads everything from /api/hist (see handleApiHist()), only when histSeq changes.
// # [V123] The trend and the forecast of the barometer use these same 5 minute slots (hiP, last 3 h): baroTrend() below; the separate 10 minute history is gone.
// # RAM: 576 x (2 + 1 + 2) = 2880 bytes.
// ###########################################################################################################################################
// [V209] FILE SYSTEM (LittleFS) shared by the saved history (/hist.bin) and the saved game scores (/scores.bin). Mounted at the first use (the first time it formats the partition,
// a few seconds, once). Without a file system partition (partition scheme without SPIFFS) it stays false and everything stays in RAM like before.
static bool wcFsTried = false, wcFsOk = false;
static bool wcFsMount() {
  if (wcFsTried) return wcFsOk;
  wcFsTried = true;
#ifdef ESP32
  wcFsOk = LittleFS.begin(true);   // true = format the partition if it has no file system yet
#else
  wcFsOk = LittleFS.begin();
#endif
  return wcFsOk;
}
#define HIST_N 576
#define HIST_STEP_MS 300000UL
#define HIST_NA_T ((int16_t)-32768)   // temperature: tenths of a degree
#define HIST_NA_H 255                 // humidity: percent
#define HIST_NA_P 0                   // pressure at sea level: tenths of hPa (uint16)
static int16_t hiT[HIST_N];
static uint8_t hiH[HIST_N];
static uint16_t hiP[HIST_N];
static uint16_t hiCnt = 0, hiHead = 0;   // valid slots (0..HIST_N), slot of the NEXT sample
static uint32_t histSeq = 0;             // +1 with every new sample: the page loads /api/hist when it changes
static uint32_t hiLastEpoch = 0;         // time (UTC seconds) of the newest sample, 0 = the clock did not know the time then
static bool hiDue = true;                // take the first sample at once
static unsigned long hiNextMs = 0;
// [V209] The history is saved in LittleFS (/hist.bin = version 1 byte + hiCnt + hiHead + hiLastEpoch + the 3 arrays = 2889 bytes) every HIST_SAVE_EVERY samples (30 min, a few
// flash writes per hour only) and when the altitude changes. At the start it is read back, then the hole of the restart is filled with "no value" slots.
#define HIST_FILE "/hist.bin"
#define HIST_SAVE_EVERY 6                // samples between two saves: 6 x 5 min = 30 min (at most that much history is lost at a restart)
#define HIST_FILE_SIZE (1 + sizeof(hiCnt) + sizeof(hiHead) + sizeof(hiLastEpoch) + sizeof(hiT) + sizeof(hiH) + sizeof(hiP))
static bool hiLoaded = false;            // the saved history was read (once, at the first call of histTick())
static bool hiGapPending = false;        // a saved history was read: the hole of the restart is filled as soon as the time is known
static unsigned long hiLoadMs = 0;
static uint8_t hiSaveCnt = 0;
static void histSave() {
  if (!wcFsMount()) return;
  File f = LittleFS.open(HIST_FILE, "w");
  if (!f) return;
  f.write((uint8_t)1);   // format version
  f.write((const uint8_t*)&hiCnt, sizeof(hiCnt));
  f.write((const uint8_t*)&hiHead, sizeof(hiHead));
  f.write((const uint8_t*)&hiLastEpoch, sizeof(hiLastEpoch));
  f.write((const uint8_t*)hiT, sizeof(hiT));
  f.write((const uint8_t*)hiH, sizeof(hiH));
  f.write((const uint8_t*)hiP, sizeof(hiP));
  f.close();
}
static void histSaveNow() {              // [V224] called just before a restart: the samples taken since the last save are not lost
  if (!hiLoaded || hiGapPending || hiCnt == 0) return;   // not read yet (would overwrite the saved file with an empty one) / nothing to save
  histSave();
}
static void histLoad() {
  if (!wcFsMount()) return;
  File f = LittleFS.open(HIST_FILE, "r");
  if (!f) return;
  uint16_t cnt = 0, head = 0;
  uint32_t ep = 0;
  if (f.size() == HIST_FILE_SIZE && f.read() == 1 &&
      f.read((uint8_t*)&cnt, sizeof(cnt)) == sizeof(cnt) && f.read((uint8_t*)&head, sizeof(head)) == sizeof(head) && f.read((uint8_t*)&ep, sizeof(ep)) == sizeof(ep) &&
      cnt > 0 && cnt <= HIST_N && head < HIST_N && ep > 0 &&
      f.read((uint8_t*)hiT, sizeof(hiT)) == sizeof(hiT) && f.read((uint8_t*)hiH, sizeof(hiH)) == sizeof(hiH) && f.read((uint8_t*)hiP, sizeof(hiP)) == sizeof(hiP)) {
    hiCnt = cnt;
    hiHead = head;
    hiLastEpoch = ep;
    hiGapPending = true;
    histSeq++;
  }
  f.close();
}
static void histFillGap() {              // the restart left a hole: one "no value" slot per missing 5 minutes, so the slots stay 5 minutes apart
  time_t tn;
  time(&tn);
  const int64_t dt = (int64_t)tn - (int64_t)hiLastEpoch;
  const int64_t step = (int64_t)(HIST_STEP_MS / 1000UL);
  const int64_t gap = (dt + step / 2) / step - 1;   // slots missing between the saved newest sample and the one taken now
  if (dt < 0 || gap >= HIST_N) {         // clock set back, or a hole of 48 h or more: nothing useful left
    hiCnt = 0;
    hiHead = 0;
    hiLastEpoch = 0;
  } else {
    for (int64_t i = 0; i < gap; i++) {
      hiT[hiHead] = HIST_NA_T;
      hiH[hiHead] = (uint8_t)HIST_NA_H;
      hiP[hiHead] = (uint16_t)HIST_NA_P;
      hiHead = (uint16_t)((hiHead + 1) % HIST_N);
      if (hiCnt < HIST_N) hiCnt++;
    }
  }
  histSeq++;
}
static void histTick() {                 // called from loop(): one sample every 5 minutes
  if (!hiDue && (long)(millis() - hiNextMs) < 0) return;
  if (!hiLoaded) { hiLoaded = true; hiLoadMs = millis(); histLoad(); }   // [V209] saved history
  if (hiGapPending) {
    if (timeValid) { histFillGap(); hiGapPending = false; }
    else if (millis() - hiLoadMs < 90000UL) return;                     // wait for the time (the first new sample comes right after)
    else { hiCnt = 0; hiHead = 0; hiLastEpoch = 0; hiGapPending = false; }   // time still unknown: the hole cannot be told, start again
  }
  float t = NAN, h = NAN, p = NAN;
  const bool okTH = readTempHum(t, h);
  const bool okP = readPressure(p);
  if (!okTH && !okP && hiCnt == 0) {      // no sensor at all (yet): nothing to record, look again in 30 s
    hiDue = false;
    hiNextMs = millis() + 30000UL;
    return;
  }
  hiT[hiHead] = (okTH && !isnan(t)) ? (int16_t)lroundf(t * 10.0f) : HIST_NA_T;
  hiH[hiHead] = (okTH && !isnan(h)) ? (uint8_t)constrain((int)lroundf(h), 0, 100) : (uint8_t)HIST_NA_H;
  hiP[hiHead] = (okP && !isnan(p)) ? (uint16_t)constrain((int)lroundf(p * 10.0f), 1, 65535) : (uint16_t)HIST_NA_P;
  hiHead = (uint16_t)((hiHead + 1) % HIST_N);
  if (hiCnt < HIST_N) hiCnt++;
  histSeq++;
  if (timeValid) { time_t tn; time(&tn); hiLastEpoch = (uint32_t)tn; } else hiLastEpoch = 0;
  hiDue = false;
  hiNextMs = millis() + HIST_STEP_MS;
  if (++hiSaveCnt >= HIST_SAVE_EVERY) { hiSaveCnt = 0; histSave(); }   // [V209]
}
static void histBaroReset() {            // altitude changed: the stored pressures were converted with the old altitude
  for (uint16_t i = 0; i < HIST_N; i++) hiP[i] = HIST_NA_P;
  histSeq++;
  if (hiLoaded) histSave();              // [V209] the saved copy must not bring the old pressures back
}
// [V123] Barometer trend from the 5 minute history (hiP, tenths of hPa; HIST_NA_P = no value, such slots are skipped).
// Window = the last BARO_WIN slots (3 h). Each end = mean of up to BARO_AVG valid points (less noise than 2 single readings),
// the difference is scaled to 3 h with the real distance between the two means. n = slots between the first and the last valid point + 1.
// (struct BaroTrend: defined in settings.h, before the first function of this file, so the Arduino prototype generator knows it)
static BaroTrend baroTrend() {
  BaroTrend t = { false, false, 0, 0.0f, 0 };
  const int w = hiCnt < BARO_WIN ? (int)hiCnt : BARO_WIN;   // slots of the window
  if (w == 0) return t;
  const int base = (int)hiHead + HIST_N - w;   // ring index (+ HIST_N) of the first slot of the window
  float sO = 0, sN = 0, kO = 0, kN = 0;
  int nO = 0, nN = 0, first = -1, last = -1;
  for (int k = 0; k < w && nO < BARO_AVG; k++) {   // oldest valid points
    const uint16_t v = hiP[(base + k) % HIST_N];
    if (v == HIST_NA_P) continue;
    if (first < 0) first = k;
    sO += v; kO += k; nO++;
  }
  for (int k = w - 1; k >= 0 && nN < BARO_AVG; k--) {   // newest valid points
    const uint16_t v = hiP[(base + k) % HIST_N];
    if (v == HIST_NA_P) continue;
    if (last < 0) last = k;
    sN += v; kN += k; nN++;
  }
  if (first < 0) return t;
  t.n = (uint8_t)(last - first + 1);
  if (last - first < BARO_MIN_SPAN) return t;
  const float spanMin = (kN / nN - kO / nO) * (HIST_STEP_MS / 60000.0f);   // minutes between the two means
  if (spanMin < 30.0f) return t;                                           // too few valid points: the two ends overlap
  t.d3 = (sN / nN - sO / nO) / 10.0f * 180.0f / spanMin;                   // hPa, scaled to 3 hours
  const float a = fabsf(t.d3);
  const int sg = (t.d3 >= 0.0f) ? 1 : -1;
  t.lvl = (a <= BARO_LIM_STABLE) ? 0 : (a <= BARO_LIM_RAPID) ? (int8_t)sg : (int8_t)(2 * sg);
  t.ok = true;
  t.full = (last - first + 1 >= BARO_WIN);
  return t;
}
// [V145] Trend over 1 h of the temperature (isTemp) / humidity: SAME rule as trend1h() of the web page ([V140]): cur - mean of up to 3 valid slots
// of the 5 minute history around 60 min ago (11, 12, 13 slots before the newest). Level: d <= -big -2, d <= -small -1, |d| < small 0, d < big +1, else +2.
// Limits per hour: temperature 0.3 / 1.5 degC, humidity 2 / 8 %. BARO_NONE while there is less than 1 h of history (or no valid slot there).
// [V162] MANUAL TEST VALUE of the web page: the trend is forced = (manual value - the current real reading) with the limits of the real trend, so that the arrows /
// symbols can be previewed on the clock. No real reading (no sensor) = the normal trend of the history.
static int manualTrendLvl(float d, float s1, float s2) {
  d = roundf(d * 1000.0f) / 1000.0f;  // [V167] same rounding as the page (a difference of exactly 0.3 / 1.5 / 2 / 8 must give the same level in float and in double)
  return d <= -s2 ? -2 : d <= -s1 ? -1 : d < s1 ? 0 : d < s2 ? 1 : 2;
}
#define TH_TREND_BACK 12  // 12 slots x 5 min = 60 min
static int thTrendLvl(bool isTemp, float cur) {
  if (isnan(cur) || hiCnt <= TH_TREND_BACK + 1) return BARO_NONE;
  float s = 0.0f;
  int n = 0;
  for (int j = TH_TREND_BACK - 1; j <= TH_TREND_BACK + 1; j++) {
    const int i = ((int)hiHead - 1 - j + 2 * HIST_N) % HIST_N;
    if (isTemp) {
      if (hiT[i] == HIST_NA_T) continue;
      s += hiT[i] / 10.0f;
    } else {
      if (hiH[i] == HIST_NA_H) continue;
      s += hiH[i];
    }
    n++;
  }
  if (n == 0) return BARO_NONE;
  const float d = cur - s / n, s1 = isTemp ? 0.3f : 2.0f, s2 = isTemp ? 1.5f : 8.0f;
  return d <= -s2 ? -2 : d <= -s1 ? -1 : d < s1 ? 0 : d < s2 ? 1 : 2;
}
bool sensorAvailable() {
  return tempFound || (checkHTU() != 0 && !SNS_DEAD(SN_HTU)) || (checkAHT() != 0 && !SNS_DEAD(SN_AHT));
}


// ###########################################################################################################################################
// # Show current temperature on clock - reads the GY-21 / HTU21D sensor once before showing:
// ###########################################################################################################################################
// [V3 CHANGE 1] Now returns bool (true = value was shown, false = sensor not ready / faulty reading) so that ShowTheTime() can retry
// after a few seconds instead of losing the whole interval (before: a failed read meant no temperature for 5 min, 1 h, ...).
bool showCurrentTemp() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  DigitsScope digitsScope;  // [V38] rainbow "per word": every digit its own colour
  float t, hDummy, refT = NAN;  // [V162] refT = current real reading, only for a manual test value (forced trend)
  if (!isnan(testTempOv)) {  // [V80] manual test value of the web page
    t = testTempOv;
    testTempOv = NAN;
    float rt, rh;
    if (readTempHum(rt, rh) && !isnan(rt)) refT = rt;
    if (!isnan(testTempRef)) refT = testTempRef;  // [V167] the reading the web page used for its preview: same trend level on the page and on the clock
    testTempRef = NAN;
  } else if (!readTempHum(t, hDummy) || isnan(t)) return false;  // Sensor not available / faulty reading

  Serial.print(F("Showing current temperature: "));
  Serial.print(t);
  Serial.println(F(" C"));

  int tx10 = (int)lroundf(t * 10.0f);
  int tInt = (int)lroundf(t);
  char numInt[8], numDec[12];
  snprintf(numInt, sizeof(numInt), "%d", tInt);
  static const char* const DEC_SEP[4] = { ".", "\x05", " \x05 ", " \x06 " };  // [V153] point / comma / spaced comma / spaced point (\x05 = comma glyph, \x06 = isolated dot, see drawText(); scroll styles only: the compact styles keep the point)
  snprintf(numDec, sizeof(numDec), "%s%d%s%d", tx10 < 0 ? "-" : "", abs(tx10) / 10, DEC_SEP[txt.tempStyle < 2 ? WD_DECSEP : 0], abs(tx10) % 10);
  const bool useDec = txt.tempDec && (abs(tx10) % 10) != 0;  // [V158] decimal 0 = integer text numInt in the scroll styles too ("21", not "21.0"; no stop on the decimal part)
  const bool cdec = plate16() && txt.tempDec && (txt.tempStyle == 2 || txt.tempStyle == 3) && (abs(tx10) % 10) != 0;  // decimal 0: nothing is shown (neither point nor digit)  // [V80] compact + decimal (16 x 16): integer part TRUNCATED + decimal digit
  char numCmp[8];
  snprintf(numCmp, sizeof(numCmp), "%s%d", tx10 < 0 ? "-" : "", abs(tx10) / 10);
  txtHideUnit = (txt.reserved1 & TXT_NOUNIT_TEMP) != 0;  // [V105]
  txtDecor = TXT_DECOR((txtHideUnit || txt.tempStyle < 2) ? 0 : (4 | 8), TXT_W_TEMP);  // [V106] unit letters only in the compact styles  // [V79] INFO / MESSAGE as chosen (default INFO). [V19] 16 x 16: the degree sign and the C stay lit
  txtTrend = (wdCfg.trend & WD_TREND_TEMP) ? (!isnan(refT) ? manualTrendLvl(t - refT, 0.3f, 1.5f) : thTrendLvl(true, t)) : BARO_NONE;  // [V162] manual test: trend = manual - real  // [V145] trend symbol of the compact styles. [V146] only with the option, arrow in the scroll styles
  txtBarSym = (wdCfg.trend & WD_TREND_TEMP) != 0;  // [V147] bottom of the thermometer: one dot with the option, ball without
  txtCmf = (wdCfg.trend & WD_CMF_TEMP) ? thCmfWord(true, t) : nullptr;  // [V149]
  if (txt.tempStyle == 3 || (txt.tempStyle == 2 && txtTrend != BARO_NONE && plate16())) txtDecor &= (uint8_t)~2;  // [V114] compact + bar: the word MESSAGE is inside the gauge, never lit. [V145] compact + trend: MESSAGE is under the symbol (SSA)
  txtDecorN = txtPerLetter() ? (int)strlen(useDec && !(plate16() && (txt.tempStyle == 2 || txt.tempStyle == 3) && !cdec) ? numDec : numInt) : 1;  // [V46] the degree sign / C continue after the digits (colour never like the last digit)
  txtShowValue(txt.tempStyle, txt.tempSpeed, useDec ? numDec : numInt, cdec ? numCmp : numInt, 'C', t, cdec ? abs(tx10) % 10 : -1);  // [V2] + raw value for the bar
  txtTrend = BARO_NONE;  // [V145]
  txtBarSym = false;     // [V147]
  txtCmf = nullptr;      // [V149]
  txtHideUnit = false;  // [V105]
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
  float tDummy, h, refH = NAN;  // [V162] see showCurrentTemp()
  if (!isnan(testHumOv)) {  // [V80] manual test value of the web page
    h = testHumOv;
    testHumOv = NAN;
    float rt, rh;
    if (readTempHum(rt, rh) && !isnan(rh)) refH = rh;
    if (!isnan(testHumRef)) refH = testHumRef;  // [V167]
    testHumRef = NAN;
  } else if (!readTempHum(tDummy, h) || isnan(h)) return false;  // Sensor not available / faulty reading

  Serial.print(F("Showing current humidity: "));
  Serial.print(h);
  Serial.println(F(" %"));

  int humInt = (int)(h + 0.5f);
  if (humInt > 100) humInt = 100;
  if (humInt < 0) humInt = 0;
  char num[8];
  snprintf(num, sizeof(num), "%d", humInt);
  // Humidity: NEVER a decimal (any style, any plate): always the rounded integer.
  txtHideUnit = (txt.reserved1 & TXT_NOUNIT_HUM) != 0;  // [V105]
  txtDecor = TXT_DECOR((txtHideUnit || txt.humStyle < 2) ? 0 : 16, TXT_W_HUM);  // [V106] unit letters only in the compact styles  // [V79] INFO / MESSAGE as chosen (default INFO). [V19] 16 x 16: the % sign stays lit
  txtTrend = (wdCfg.trend & WD_TREND_HUM) ? (!isnan(refH) ? manualTrendLvl(h - refH, 2.0f, 8.0f) : thTrendLvl(false, h)) : BARO_NONE;  // [V162] manual test: trend = manual - real  // [V145] trend symbol of the compact styles. [V146] only with the option, arrow in the scroll styles
  txtBarSym = (wdCfg.trend & WD_TREND_HUM) != 0;  // [V147] bottom of the thermometer: one dot with the option, square without
  txtCmf = (wdCfg.trend & WD_CMF_HUM) ? thCmfWord(false, h) : nullptr;  // [V149]
  if (txt.humStyle == 3 || (txt.humStyle == 2 && txtTrend != BARO_NONE && plate16())) txtDecor &= (uint8_t)~2;  // [V114] compact + bar: MESSAGE is inside the gauge. [V145] compact + trend: MESSAGE is under the symbol (SSA)
  txtDecorN = txtPerLetter() ? (int)strlen(num) : 1;  // [V46] see showCurrentTemp()
  txtShowValue(txt.humStyle, txt.humSpeed, num, num, '%', (float)humInt, -1);  // [V2] + raw value for the bar
  txtTrend = BARO_NONE;  // [V145]
  txtBarSym = false;     // [V147]
  txtCmf = nullptr;      // [V149]
  txtHideUnit = false;  // [V105]
  txtDecor = 0;
  txtDecorN = -1;
  txtBlank();
  return true;  // [V3 CHANGE 1]
}


// ###########################################################################################################################################
// # [V99] Show the air pressure as a scrolling text ("1013 hPa", "760 mmHg", "29.92 inHg"). Returns false when no sensor answers.
// ###########################################################################################################################################
void pressTextBuild(float hpa, char* out, size_t cap) {
  if (prCfg.unit == 1) snprintf(out, cap, "%d mmHg", (int)lroundf(hpa * 0.750062f));
  else if (prCfg.unit == 2) {
    const int c = (int)lroundf(hpa * 2.95300f);  // hundredths of inHg
    snprintf(out, cap, "%d.%02d inHg", c / 100, c % 100);
  } else snprintf(out, cap, "%d hPa", (int)lroundf(hpa));
}
bool showCurrentPressure() {
  float p, refP = NAN;  // [V162] refP = current real pressure, only for a manual test value (forced trend)
  if (!isnan(testPressOv)) {  // [V99] manual test value of the web page
    p = testPressOv;
    testPressOv = NAN;
    float rp;
    if (readPressure(rp) && !isnan(rp)) refP = rp;
    if (!isnan(testPressRef)) refP = testPressRef;  // [V167]
    testPressRef = NAN;
  } else if (!readPressure(p)) return false;
  AmbTextScope ambScope;  // the ambient effect colours this text like the other texts
  char tbuf[96];
  pressTextBuild(p, tbuf, sizeof(tbuf));
  Serial.print(F("Showing air pressure: "));
  Serial.println(tbuf);
  BaroTrend bt = baroTrend();                        // [V114] trend over 3 h (ok = false during the first hour after a restart)
  if (!isnan(refP)) {  // [V162] manual test: the trend is forced = manual - real pressure (same limits per 3 h as the real trend)
    bt.d3 = roundf((p - refP) * 1000.0f) / 1000.0f;  // [V167] rounded like the page
    const float a = fabsf(bt.d3);
    const int sg = (bt.d3 >= 0.0f) ? 1 : -1;
    bt.lvl = (a <= BARO_LIM_STABLE) ? 0 : (a <= BARO_LIM_RAPID) ? (int8_t)sg : (int8_t)(2 * sg);
    bt.ok = true;
    bt.full = true;
  }
  const bool prTrend = (wdCfg.trend & WD_TREND_PRESS) != 0;  // [V149] option "Show the trend" of the barometer
  const int trendLvl = (bt.ok && prTrend) ? (int)bt.lvl : BARO_NONE;  // [V148] compact symbol only with the option ([V149] "Show the trend", was "Show the weather")
  char wxbuf[64];
  wxbuf[0] = 0;
  if (prCfg.wx || prTrend) baroWxBuild(wxbuf, sizeof(wxbuf), p, bt, prTrend, prCfg.wx != 0);  // [V114] "<arrow> <weather word>" (scroll styles). [V149] each part with its own option
  Serial.printf("Barometer: %d slots, trend %s%s, %.1f hPa / 3 h\n", (int)bt.n, bt.ok ? "level " : "none", bt.ok ? String((int)bt.lvl).c_str() : "", bt.d3);
  txtDecor = TXT_DECOR((prCfg.noUnit || prCfg.style < 2) ? 0 : 32, TXT_W_PRESS);  // [V114] own words (was TXT_W_HUM)  // [V106] unit letters only in the compact styles  // 16 x 16: INFO / MESSAGE as chosen for the humidity ([V103] + the unit of the pressure stays lit: hPa / mmHg / inHg)
  if (prCfg.style == 3 || (prCfg.style == 2 && trendLvl != BARO_NONE && plate16())) txtDecor &= (uint8_t)~2;  // [V148] trendLvl: with the option only  // [V114] MESSAGE is inside the gauge (compact + bar) / under the trend symbol (SSA): never lit then
  if (prCfg.style == 0) {
    if (prCfg.noUnit) {  // [V104] unit hidden by the option (otherwise [V106] the unit scrolls as text, the letters of the plate are only for the compact styles)
      char* sp = strchr(tbuf, ' ');
      if (sp) *sp = 0;
    }
    if (wxbuf[0]) {  // [V114] "1013 hPa <arrow> <word>": one text, one speed
      const size_t n = strlen(tbuf);
      snprintf(tbuf + n, sizeof(tbuf) - n, " %s", wxbuf);
    }
    showScrollTextSpeed(tbuf, prCfg.speed);  // "1013 hPa" scrolls (16 x 16: "1013")
  } else {
    // 1 = scroll with stops (number, then unit), 2 = compact, 3 = compact + thermometer. Compact: the number is cut on 2 lines ("10" over "13", inHg "29" over "92"), no unit sign.
    // If it does not fit, the number scrolls with stops.
    char num[12], dig[12];  // num = number as text, dig = its digits without the point (the compact layouts cut them on 2 lines)
    const char* un = "hPa";
    if (prCfg.unit == 1) {
      snprintf(num, sizeof(num), "%d", (int)lroundf(p * 0.750062f));
      strcpy(dig, num);
      un = "mmHg";
    } else if (prCfg.unit == 2) {
      const int c = (int)lroundf(p * 2.95300f);
      snprintf(num, sizeof(num), "%d.%02d", c / 100, c % 100);
      snprintf(dig, sizeof(dig), "%d", c);
      un = "inHg";
    } else {
      snprintf(num, sizeof(num), "%d", (int)lroundf(p));
      strcpy(dig, num);
    }
    bool done = false;
    if (prCfg.style >= 2) {
      DigitsScope ds;  // per word / letter colours like the temperature
      const int n = (int)strlen(dig);
      char l1[12], l2[4];
      const int k = n > 2 ? n - 2 : 0;
      memcpy(l1, dig, k);
      l1[k] = 0;
      strcpy(l2, dig + k);
      txtDecorN = txtPerLetter() ? (int)max(strlen(l1), strlen(l2)) : 1;  // [V111] INFO / MESSAGE and the unit continue AFTER the units of the digits (both lines start at unit 0): the unit never has the colour of the digits
      txtBarPress = true;
      txtBarSym = trendLvl != BARO_NONE;  // [V147] trend shown: one white dot at the bottom of the thermometer, else three. [V148] with the option "Show the weather" only
      done = txtShowPressCompact(l1, l2, prCfg.style == 3, p, prCfg.unit == 2, trendLvl);
      txtBarPress = false;
      txtBarSym = false;
    }
    if (!done) {
      txtDecor &= (uint8_t)~32;  // [V106] the unit scrolls as text: the lit letters go out
      // [V155] scroll with stops like the temperature: the number is cut in two stops ("10" stop "13" stop "hPa" stop), inHg: "29" stop ".92" stop "inHg".
      // A number of 4 digits is always cut 2 + 2; 3 digits (mmHg) only when they do not fit the panel; the unit is the last stop (not with the option "Show the unit" OFF).
      char g1[12], g2[8];
      g2[0] = 0;
      snprintf(g1, sizeof(g1), "%s", num);
      char* dp = strchr(g1, '.');
      if (dp) {  // inHg "29.92": integer part, then an isolated dot + the 2 decimals (same glyph as the decimal part of the temperature)
        snprintf(g2, sizeof(g2), "%c%s", '\x06', dp + 1);
        *dp = 0;
      }  // [V161] 1013 hPa / 760 mmHg stay in ONE block (no cut column): txtCutPos() makes it stop on the first 2 digits, then on the rest
      // [V156] the unit ("hPa", "mmHg", "inHg") is drawn with the lowercase letters of the scrolling texts (the digit font has no letters: it was NOT drawn at all). hPa = 17 columns does not fit the panel, so it
      // cannot stop: it scrolls through after the last stop of the number (like the weather word), in the colour units that follow the digits.
      const bool pl = txtPerLetter();
      const int n1 = pl ? (int)strlen(g1) : 1, n2 = g2[0] ? (pl ? (int)strlen(g2) : 1) : 0;
      const int nu = prCfg.noUnit ? 0 : (pl ? (int)strlen(un) : 1);
      // [V161] the trend arrow is its own STOP after the unit, drawn like the arrow of the temperature / humidity (same glyph, same stop); the weather word alone follows as scrolling text
      const char ar[2] = { trendLvl != BARO_NONE ? baroArrowCell(trendLvl) : (char)0, 0 };
      char wbuf[64];
      wbuf[0] = 0;
      if (prCfg.wx) baroWxBuild(wbuf, sizeof(wbuf), p, bt, false, true);
      txtDecorN = n1 + n2 + nu + (ar[0] ? 1 : 0);  // INFO / MESSAGE continue behind ALL the stops (never the colour of the unit)
      {
        DigitsScope ds;  // like the temperature: every stop gets its colour units (per word / per letter)
        txtSeg sg[5] = { { g1, 0, TXT_SEG_STOP, g2[0] ? 0 : txtCutPos(g1) }, { g2, n1, TXT_SEG_STOP }, { prCfg.noUnit ? "" : un, n1 + n2, TXT_SEG_TEXT }, { ar, n1 + n2 + nu, TXT_SEG_STOP }, { wbuf, n1 + n2 + nu + (ar[0] ? 1 : 0), TXT_SEG_TEXT } };  // [V165] weather word: colour units behind the digits / unit / arrow (was 0)  // [V159] stops + unit + arrow + weather word on ONE strip (empty parts are skipped)
        txtShowStops(sg, 5, prCfg.speed);
      }
      txtUnitBase = 0;
    }
  }
  txtDecor = 0;
  txtDecorN = -1;
  txtBlank();
  return true;
}


// ###########################################################################################################################################
// # Initialize & check the GY-21 / HTU21D temperature and humidity sensor (I2C, shares the bus with the RTC).
// # Keeps retrying htu.begin() (at most every 5 seconds) until it succeeds once - so fixing the wiring takes effect without a restart:
// ###########################################################################################################################################
int checkHTU() {
  static unsigned long lastTry = 0;
  if (!htuStarted && !tempFound && !(ahtFound && !SNS_DEAD(SN_AHT)) && (lastTry == 0 || millis() - lastTry > 5000)) {  // [V99] no search once the DHT22 or the AHT20 works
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
  bfN = 0;            // [V81] no hour word recorded yet in this picture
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
  if (rtcDsFound) rtc.adjust(DateTime((uint32_t)now));   // [V97] both RTCs (if both are connected) get the NTP time
  if (rtcPcfFound) rtcP.adjust(DateTime((uint32_t)now));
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
    if (lastNtpSync == 0) {  // first sync after the boot only: date and time received from the NTP server
      time_t t = time(nullptr); struct tm lt; localtime_r(&t, &lt);
      Serial.printf("NTP: %02d/%02d/%04d %02d:%02d:%02d\n", lt.tm_mday, lt.tm_mon + 1, lt.tm_year + 1900, lt.tm_hour, lt.tm_min, lt.tm_sec);
    }
    lastNtpSync = millis() | 1;
    bootStage(STAGE_RTC);
    rtcWriteTime();
    bootStage(STAGE_RUN);
  }
  bool ntpFresh = lastNtpSync != 0 && millis() - lastNtpSync < 2UL * 3600UL * 1000UL;
  if (!ntpFresh && rtcTimeValid && millis() - lastRequest > 3600UL * 1000UL) rtcReadTime();

  time_t now;
  time(&now);  // read the current time
  timeShownSec = now;  // [FORK]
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
// [V80] TEST of the hourly blink (web page: Display > Effects > Test on the clock): the blink runs for 10 s with the colour shown on the page,
// even if the option is switched off and whatever the time is. Real blink: blinkTime on, first 10 s of the hour, colour blinkCol.
unsigned long blinkTestUntil = 0;
uint8_t blinkTestR = 255, blinkTestG = 128, blinkTestB = 0;
uint8_t blinkTestMode = 0;     // [V81] test of the web page: effect (0 blink, 1 fade, 2 wave), rainbow, per letter (nothing saved)
bool blinkTestRb = false, blinkTestSub = false;
bool blinkTestRnd = false;     // [V92] test of the web page: random colour
// true while the blink runs; sec = second of the blink (0..9), r / g / b = its colour. needOpt = true: the real blink also needs the option switched on.
int greetKindToday();  // [V92] defined behind showGreetingSnd()
bool hourBlinkNow(int& sec, uint8_t& r, uint8_t& g, uint8_t& b, bool needOpt = true) {
  const long left = (long)(blinkTestUntil - millis());
  if (blinkTestUntil && left > 0 && left <= 10000L) {
    sec = (int)((10000L - left) / 1000L);
    if (sec > 9) sec = 9;
    r = blinkTestR; g = blinkTestG; b = blinkTestB;
    return true;
  }
  if (blinkTestUntil) blinkTestUntil = 0;
  // [V92] 25.12., 01.01. and 31.10. at midnight: NO hourly flash, the greeting (fireworks, sound, vibration) starts at once. The test of the web page above still works.
  if (iHour == 0 && fx.greetOn && greetKindToday() != 0) return false;
  if ((!needOpt || blinkTime) && iMinute == 0 && iSecond < 10) {
    sec = iSecond; r = blinkCol.r; g = blinkCol.g; b = blinkCol.b;
    return true;
  }
  return false;
}


// ###########################################################################################################################################
// # [V81] HOURLY EFFECT: blink / fade / wave of the hour word, with the blink colour or an animated rainbow.
// ###########################################################################################################################################
// FIX: while the hour word blinked, setLED() was NOT called for it on the blink seconds, so the colour counters of the rainbow (rainbowWordNr) and of the Christmas colour
// (xmasWordNr) did not advance and every word AFTER the hour (HEURES, ET, DEMIE ...) got another colour. Now the word is always drawn with setLED() first (the counters
// advance as always) and the effect is painted over the letters of the hour word only. The other words never change.
#define BF_MS 10000L
static const float BF_TWO_PI = 6.2831853f;

// Effect now: the test of the web page (nothing saved) or the saved setting.
static void bfCfgNow(uint8_t& mode, bool& rb, bool& perLetter) {
  const long left = (long)(blinkTestUntil - millis());
  if (blinkTestUntil && left > 0 && left <= BF_MS) { mode = blinkTestMode; rb = blinkTestRb; perLetter = blinkTestSub; }
  else { mode = bfCfg.mode; rb = bfCfg.rb == 1; perLetter = (xt.rbSub == 1); }
}

// Milliseconds since the effect started (0 .. 10000). Test: from its start. Real blink: from the first second of the hour (iSecond * 1000 before the first pass that sees it).
static long bfElapsed() {
  const long left = (long)(blinkTestUntil - millis());
  if (blinkTestUntil && left > 0 && left <= BF_MS) return BF_MS - left;
  static unsigned long t0 = 0;
  static int key = -1;
  const int k = (iMonth * 32 + iDay) * 24 + iHour;
  if (k != key) { key = k; t0 = millis() - (unsigned long)iSecond * 1000UL; }
  long e = (long)(millis() - t0);
  if (e < 0) e = 0;
  if (e > BF_MS) e = BF_MS;
  return e;
}

// Column of an LED (left = 0), so that the letters of the word are ordered from left to right on every plate (the strip runs as a snake).
static int bfColOf(int i) {
  if (switchLangWeb == 3) {
    if (plate16()) return i % 16;
    const int row = i / 11;
    return (row % 2 == 0) ? (i % 11) : (10 - i % 11);
  }
  if (layoutBig) {
    const int row = i / 11;
    return (row % 2 == 0) ? (10 - i % 11) : (i % 11);
  }
  return i;
}

// Remembers the letters of the hour word and their normal colours (read back from the picture), sorted from left to right.
static void bfRecord(int from, int to) {
  for (int i = from; i <= to && bfN < BF_MAXL; i++) {
    if (i < 0 || i >= NUMPIXELS) continue;
    bfLed[bfN] = (uint16_t)i;
    bfNorm[bfN] = pixels.getPixelColor(physLED(i));
    bfN++;
  }
  for (int a = 1; a < bfN; a++) {  // insertion sort by column
    const uint16_t l = bfLed[a];
    const uint32_t c = bfNorm[a];
    int b = a - 1;
    while (b >= 0 && bfColOf(bfLed[b]) > bfColOf(l)) { bfLed[b + 1] = bfLed[b]; bfNorm[b + 1] = bfNorm[b]; b--; }
    bfLed[b + 1] = l;
    bfNorm[b + 1] = c;
  }
}

// Rainbow of the effect: same movement as the KM3L0TT start animation (700 hue units every 25 ms = 28 per ms). Per letter: a gradient over the letters of the word, per word: one colour.
static uint32_t bfRainbow(int k, int n, long t, bool perLetter) {
  uint32_t hue = (uint32_t)t * 28UL;
  if (perLetter && n > 0) hue += (uint32_t)((long)k * 65536L / n);
  return pixels.gamma32(pixels.ColorHSV((uint16_t)hue, 255, 255));
}

static uint32_t bfMix(uint32_t a, uint32_t b, float f) {  // a = normal colour, b = effect colour, f = 0..1
  if (f <= 0.0f) return a;
  if (f >= 1.0f) return b;
  const float g = 1.0f - f;
  const uint8_t r = (uint8_t)(((a >> 16) & 255) * g + ((b >> 16) & 255) * f + 0.5f);
  const uint8_t gr = (uint8_t)(((a >> 8) & 255) * g + ((b >> 8) & 255) * f + 0.5f);
  const uint8_t bl = (uint8_t)((a & 255) * g + (b & 255) * f + 0.5f);
  return pixels.Color(r, gr, bl);
}

// How much of the effect colour the letter k has at the time t (0 = normal colour, 1 = effect colour).
static float bfFactor(uint8_t mode, int k, long t, int bs) {
  if (mode == 0) return (bs % 2 == 1) ? 1.0f : 0.0f;                    // blink: every second second, as always
  if (mode == 1) return 0.5f - 0.5f * cosf(BF_TWO_PI * (float)t / 2000.0f);  // fade: smooth, one cycle every 2 s (0 at the start and at the end of the 10 s)
  float env = 1.0f;                                                       // wave: fades in and out like the start animation, a crest runs through the letters
  if (t < 1000) env = (float)t / 1000.0f;
  else if (t > BF_MS - 1000) env = (float)(BF_MS - t) / 1000.0f;
  if (env < 0.0f) env = 0.0f;
  return env * (0.5f + 0.5f * sinf(BF_TWO_PI * ((float)t / 1400.0f - 0.28f * (float)k)));
}

// [V92] RANDOM effect colour (web page: Display > Effects > Effect color > Random): one colour per hour (per test), drawn when the effect starts, and ALWAYS clearly
// different from the colour the hour word has on the display (hue at least 60 degrees away from every lit letter; a whitish letter is different from any saturated colour).
static bool bfRndTest() {  // true while the test of the web page runs
  const long left = (long)(blinkTestUntil - millis());
  return blinkTestUntil && left > 0 && left <= BF_MS;
}
static bool bfRndNow() { return bfRndTest() ? blinkTestRnd : (bfCfg.rb == 2); }
static float bfHueOf(uint32_t c, float& sat) {  // hue 0..360, saturation 0..1 of a packed colour (0 = off)
  const float r = ((c >> 16) & 255) / 255.0f, g = ((c >> 8) & 255) / 255.0f, b = (c & 255) / 255.0f;
  const float mx = fmaxf(r, fmaxf(g, b)), mn = fminf(r, fminf(g, b)), d = mx - mn;
  sat = (mx <= 0.0f) ? 0.0f : d / mx;
  if (d <= 0.0f) return 0.0f;
  float h = (mx == r) ? fmodf((g - b) / d, 6.0f) : (mx == g) ? (b - r) / d + 2.0f : (r - g) / d + 4.0f;
  h *= 60.0f;
  if (h < 0.0f) h += 360.0f;
  return h;
}
static uint32_t bfRndColor() {
  static uint32_t key = 0, col = 0;
  const uint32_t k = bfRndTest() ? (uint32_t)blinkTestUntil | 1UL : (0x80000000UL | (uint32_t)((iMonth * 32 + iDay) * 24 + iHour));
  if (k != key || col == 0) {
    key = k;
    float h0 = 0.0f;
    for (int tries = 0; tries < 40; tries++) {
      const float h = (float)random(360);
      bool ok = true;
      for (int i = 0; i < bfN && ok; i++) {
        float s; const float hl = bfHueOf(bfNorm[i], s);
        if (bfNorm[i] == 0 || s < 0.25f) continue;  // off or whitish letter: any saturated colour is different
        float dh = fabsf(h - hl); if (dh > 180.0f) dh = 360.0f - dh;
        if (dh < 60.0f) ok = false;
      }
      h0 = h;
      if (ok) break;
      if (tries == 39) {  // none found (rainbow clock): opposite of the first letter
        float s; h0 = fmodf(bfHueOf(bfNorm[0], s) + 180.0f, 360.0f);
      }
    }
    col = pixels.gamma32(pixels.ColorHSV((uint16_t)(h0 * 65535.0f / 360.0f), 255, 255));
    if (col == 0) col = pixels.Color(255, 255, 255);
  }
  return col;
}

// Paints the effect over the letters of the hour word (only those): colour = blink colour (r, g, b), rainbow or [V92] random colour.
static void bfPaint(long t, int bs, uint8_t r, uint8_t g, uint8_t b) {
  uint8_t mode; bool rb, pl;
  bfCfgNow(mode, rb, pl);
  uint32_t solid = pixels.Color(r, g, b);
  if (!rb && bfN > 0 && bfRndNow()) solid = bfRndColor();
  for (int k = 0; k < bfN; k++) {
    const float f = bfFactor(mode, k, t, bs);
    const uint32_t tgt = rb ? bfRainbow(k, bfN, t, pl) : solid;
    setPx(bfLed[k], bfMix(bfNorm[k], tgt, f));
  }
}

// Called from serviceDelay(): animates fade / wave / rainbow while the loop waits (the buffer holds the picture of the clock). The plain blink needs no live animation.
void bfTick() {
  if (!bfReady || bfN == 0 || playActive || !LEDsON || !RESTmanLEDsON || xt.ambMode || alRing >= 0) return;
  static unsigned long last = 0;
  const unsigned long now = millis();
  if (now - last < 40UL) return;
  last = now;
  int bs; uint8_t r, g, b;
  if (!hourBlinkNow(bs, r, g, b)) { bfReady = false; return; }  // over: the next pass draws the normal picture
  uint8_t mode; bool rb, pl;
  bfCfgNow(mode, rb, pl);
  if (mode == 0 && !rb) return;
  bfPaint(bfElapsed(), bs, r, g, b);
  showLimited();
}

void showDCW() {
  int bs; uint8_t br, bg, bb;
  if ((dcwFlag) && (switchLangWeb != 3) && hourBlinkNow(bs, br, bg, bb, false)) {  // DCW letters only exist on the German / Spanish plate
    if ((bs % 2) == 0) {
      setPx(59, pixels.Color(br, bg, bb));
      setPx(60, pixels.Color(br, bg, bb));
      setPx(61, pixels.Color(br, bg, bb));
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
static const char EMO_16_0[] PROGMEM = ".....G.......OOOGOOO...OOOOOOOOO.OOO.OOO.OOOOO...O...OOOOOOO.OOOOOOO.O.O.O.OOOOO.....OOO.OOOOOOOOO...OOOOOOO..";  // [V33] pumpkin = emoji number 16 (face = unlit/black pixels) (numbers 12..15 are the custom emojis)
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
int triggerGreetNow = 0;   // set by the web page: 1 = Christmas test, 2 = New Year test, 3 = Halloween test; [V182] + 0x10 = repetition of the day (only the language of the clock)
int emojiLast = -1;

// Waits like delay(), but keeps the web page answering. false = a game was started from the web page, the animation must stop.
bool fxWait(unsigned long ms) {
  AnimWaitScope aw;  // [BTNSTOP]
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
const char* const GREET_NY[5] = { "Bonne ann\xC3\xA9" "e", "Meilleurs v\xC5\x93ux", "Happy New Year", "Feliz A\xC3\xB1o Nuevo", "Frohes neues Jahr" };  // [V33] upper / lower case (UTF-8: \xC3\xA9 = e acute, \xC5\x93 = oe, \xC3\xB1 = n tilde)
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

// [V96] EVENTS of the animation that drive the sound 84 (fireworks cycle) of the greeting, so that the sound is in step with the RANDOM animation:
// launch of a rocket -> the whistle (stretched over the time the rocket needs to rise), burst -> explosions + crackles in continuous (until the next launch).
static uint8_t fwSndPh = 0;          // 0 = nothing yet (silence), 1 = rocket rises (whistle), 2 = a burst happened (explosions + crackles)
static uint8_t fwSndEv = 0;          // counts the events (alBzTick draws a new random variant of the sound at every one)
static unsigned long fwSndT0 = 0;    // millis() of the last event
static unsigned long fwSndDur = 1;   // expected duration of the rise of the rocket (ms)
#define FW_FRAME_MS 78UL             // one frame of fwShow() = fxWait(70) + sending the LEDs: the rocket rises one row per frame

static int8_t fwForceCol = -1;  // [V178] >= 0: colour (index of FW_PAL) of the next burst (the digits of the year), -1 = random

void fwLaunchAt(int x, int ty) {  // [V178] a rocket rises from the bottom row to the height ty, in column x
  fwR.x = x;
  fwR.y = 0;
  fwR.ty = ty;
  fwR.on = true;
  fwSndPh = 1; fwSndT0 = millis(); fwSndDur = (unsigned long)(fwR.ty > 0 ? fwR.ty : 1) * FW_FRAME_MS; fwSndEv++;  // whistle
}

void fwLaunch() {  // a rocket rises from the bottom row to a random height
  fwR.x = 2 + random(max(txtCols() - 4, 1));
  fwR.y = 0;
  fwR.ty = fwRows() / 2 + random(fwRows() / 3);
  fwR.on = true;
  fwSndPh = 1; fwSndT0 = millis(); fwSndDur = (unsigned long)(fwR.ty > 0 ? fwR.ty : 1) * FW_FRAME_MS; fwSndEv++;  // [V96] whistle
}

void fwBurstStart(int x, int y) {
  static const uint8_t cols[5] = { 0, 1, 2, 4, 5 };  // every colour except white (white = the glowing centre)
  for (int i = 0; i < 3; i++) {
    if (fwB[i].on) continue;
    fwB[i].x = x;
    fwB[i].y = y;
    fwB[i].age = 0;
    fwB[i].col = (fwForceCol >= 0) ? (uint8_t)fwForceCol : cols[random(5)];  // [V178]
    fwB[i].on = true;
    fwSndPh = 2; fwSndT0 = millis(); fwSndEv++;  // [V96] explosion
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

// [V178] NEW YEAR: the year appears digit by digit. A rocket rises to the place of each digit (2 x 2 digits of the 3 x 5 font, like the time of the alarm: "20" over "27"),
// the burst has the colour of the digit and the digit FADES IN with the explosion (NY_YEAR_FADE_MS). Quick: the next rocket leaves 2 frames after the burst. Then the year stays
// for a moment and fades out. Same events as every firework animation (fwLaunchAt / fwBurstStart): the sound 84 stays in step.
#define NY_YEAR_FADE_MS 320UL
int nyYearNow() { const int y = (iYear < 100) ? iYear + 2000 : iYear; return (iMonth == 12) ? y + 1 : y; }  // on 1 January: the new year; a test in December shows the coming year

static void nyYearDraw(const char* ys, int n, const unsigned long* born, int outPct) {  // digits 0..n-1 at their place, each one at its own fade-in brightness (and at most outPct)
  static const uint8_t dcol[4] = { 0, 1, 2, 4 };  // FW_PAL: gold, blue, pink, green (the colour of its burst)
  const int x0 = (txtCols() - 7) / 2, y0 = (fwRows() - 11) / 2;
  for (int j = 0; j < n; j++) {
    int pct = (int)min(100UL, (millis() - born[j]) * 100UL / NY_YEAR_FADE_MS);
    if (pct > outPct) pct = outPct;
    if (pct < 1) pct = 1;
    const uint8_t* c = FW_PAL[dcol[j]];
    const uint32_t col = txtDimColor(pixels.Color(c[0], c[1], c[2]), pct);
    const int dx = x0 + (j & 1) * 4, dy = y0 + (j < 2 ? 6 : 0);  // top row of digits = the high rows
    for (int r = 0; r < 5; r++)
      for (int cc = 0; cc < 3; cc++)
        if (TXT_FONT3X5[ys[j] - '0'][r] & (4 >> cc)) {
          const int led = fwLed(dx + cc, dy + 4 - r);
          if (led >= 0) setPx(led, col);
        }
  }
}

bool nyYearShow(bool finale = false) {  // false = stopped (a game was started from the web page). [V180] finale: the year stays while a final BOUQUET of bursts explodes around it
  char ys[6];
  snprintf(ys, sizeof(ys), "%04d", constrain(nyYearNow(), 0, 9999));
  static const uint8_t dcol[4] = { 0, 1, 2, 4 };
  const int x0 = (txtCols() - 7) / 2, y0 = (fwRows() - 11) / 2;
  unsigned long born[4] = { 0, 0, 0, 0 };
  int k = 0, pause = 0;
  bool rise = false;
  fwClear();
  for (;;) {
    if (!rise && k < 4 && pause <= 0) {
      fwForceCol = (int8_t)dcol[k];
      fwLaunchAt(x0 + (k & 1) * 4 + 1, y0 + (k < 2 ? 6 : 0) + 2);  // centre of the digit
      rise = true;
    }
    fwStep(false);
    if (rise && !fwR.on) { born[k] = millis(); k++; rise = false; pause = 2; }  // the burst has just started: the digit starts to fade in
    if (pause > 0) pause--;
    dunkel();
    fwDraw();
    nyYearDraw(ys, k, born, 100);
    showLimited();
    if (!fxWait(70)) { fwForceCol = -1; return false; }
    if (k >= 4 && millis() - born[3] >= NY_YEAR_FADE_MS && fwBurstsActive() == 0) break;
  }
  fwForceCol = -1;
  unsigned long t0 = millis();
  const unsigned long holdMs = finale ? 2800UL : 1100UL;
  int fr = 0;
  while (millis() - t0 < holdMs) {  // the whole year, steady ([V180] finale: + the bouquet = a new burst every 2 frames, up to 3 at once, random place / colour)
    if (finale && millis() - t0 < holdMs - 700UL && (fr++ & 1) == 0 && fwBurstsActive() < 3)
      fwBurstStart(1 + random(max(txtCols() - 2, 1)), fwRows() / 3 + random(max(fwRows() * 2 / 3 - 1, 1)));
    fwStep(finale);
    dunkel();
    fwDraw();
    nyYearDraw(ys, 4, born, 100);
    showLimited();
    if (!fxWait(70)) return false;
  }
  t0 = millis();
  while (millis() - t0 < 350UL) {  // the year fades out
    dunkel();
    nyYearDraw(ys, 4, born, (int)(100UL - (millis() - t0) * 100UL / 350UL));
    showLimited();
    if (!fxWait(50)) return false;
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

static bool fwSync = false;  // [V95] the sound of the New Year greeting is the fireworks cycle: it starts again with every firework animation
bool fwShowS() {  // firework animation of the greeting (3 s) + its sound
  // [V96] the sound is no longer restarted here: it was started with the greeting and follows the events of the animation (fwLaunch / fwBurstStart)
  return fwShow(3000);
}

// [V181] REPETITIONS (after 00:14): only the text of the language of the clock. switchLangWeb: 0 = DE, 1 = EN, 2 = ES, 3 = FR. Christmas / Halloween: texts FR, EN, ES, DE (0..3);
// New Year: FR "Bonne année" (0) + FR "Meilleurs vœux" (1), EN (2), ES (3), DE (4) - the French clock shows BOTH French texts.
static bool greetOwnLang(int kind, int l) {
  const int lang = constrain((int)switchLangWeb, 0, 3);
  if (kind == 2) return (lang == 3) ? (l == 0) : (l == ((lang == 0) ? 4 : (lang == 1) ? 2 : 3));  // [V184] French clock: ONE text "Bonne année 2027 & Meilleurs vœux" (built in showGreeting)
  return l == ((lang == 3) ? 0 : (lang == 0) ? 3 : lang);  // DE -> 3, EN -> 1, ES -> 2, FR -> 0
}

void showGreeting(int kind, bool own = false) {  // own = only the text of the language of the clock ([V181], the repetitions)
  const int nTxt = (kind == 2) ? 5 : 4;  // [V96c] New Year: "Bonne année" and "Meilleurs vœux" are TWO separate texts (before: one text with "&")
  int first = -1, last = -1;  // [V181] first / last text really shown (the pictures / the year animations belong to them)
  for (int l = 0; l < nTxt; l++)
    if (!own || greetOwnLang(kind, l)) { if (first < 0) first = l; last = l; }
  for (int l = 0; l < nTxt; l++) {  // [V20] FR, EN, ES, DE (German last)
    if (own && !greetOwnLang(kind, l)) continue;  // [V181]
    const char* s = (kind == 1) ? GREET_XMAS[l] : (kind == 3) ? GREET_HALLOWEEN[l] : GREET_NY[l];
    char nyBuf[48];
    if (kind == 2 && own && switchLangWeb == 3) { snprintf(nyBuf, sizeof(nyBuf), "%s %d & %s", GREET_NY[0], nyYearNow(), GREET_NY[1]); s = nyBuf; }  // [V184] repetitions of the day, French clock: "Bonne année 2027 & Meilleurs vœux" in one text
    else if (kind == 2 && l != 1) { snprintf(nyBuf, sizeof(nyBuf), "%s %d", GREET_NY[l], nyYearNow()); s = nyBuf; }  // [V178] "Bonne année 2027", "Happy New Year 2027" ... [V180] but "Meilleurs vœux" (l = 1) stays without the year
    uint8_t cells[48];  // [V33] one cell per letter (UTF-8 / accents / lower case, see toCells)
    int n = toCells(s, cells, 48);
    if (kind == 2 && l == first && !(nyYearShow() && fwShow(2500))) return;  // [V178] first the year (one digit per explosion), then fireworks, then the text. [V183] also at the repetitions of the day  // [V178] first the year (one digit per explosion), then fireworks, then the text. [V95] the sound of this first animation was started with the greeting. [V28] New Year: fireworks BEFORE the first (French) text too
    if (kind == 2) fwClear();
    if (l == first) {  // [V33] pictures before the first (French) text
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
      if (!fxWait(xt.cusSpeed)) return;  // [V71] was 75
    }
    dunkel();
    showLimited();
    if (kind == 2) {  // [V20] fireworks between the languages
      if (l == last) { if (!nyYearShow(true)) return; }  // [V180] after the last text: the year again, with the final bouquet
      else if (own) { /* [V183] repetition of the day: the texts follow each other at once (Bonne année 2027 + Meilleurs vœux) */ }
      else if (!fwShowS()) return;  // [V95] again the fireworks cycle
    } else if (kind == 1 || kind == 3) {  // [V33] Christmas: tree / Halloween: ghost after every text (between the languages and at the very end)
      if (!greetPicShow(kind == 1 ? EMO_10_0 : EMO_3_0)) return;
    } else if (!fxWait(1500)) {  // pause with all LEDs off between the languages
      return;
    }
  }
}

// [V85] Sound + vibration of a greeting: ONE cycle of the chosen sound / vibration at the start of the greeting (the greeting itself then runs as before)
void showGreetingSnd(int kind, bool snd, bool own = false) {  // [V181] own: repetition = only the text of the language of the clock
  if (snd && kind >= 1 && kind <= 3) {
    const int i = kind - 1;
    sigVolOvr = fgCfg.vol;  // own volume / strength, independent of the alarms and of the birthdays
    sigPowOvr = fgCfg.pow;
    sigStart(fgCfg.sOn ? fgCfg.snd[i] : (uint8_t)4, fgCfg.vOn ? fgCfg.vib[i] : (uint8_t)VB_NPAT);
  }
  fwSync = snd && kind == 2 && fgCfg.sOn && fgCfg.snd[1] == AL_SND_FWC;  // [V95] fireworks cycle: restarted with every firework animation
  showGreeting(kind, own);
  fwSync = false;
  if (snd) sigStop();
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
  // [V86] sound / vibration, option fgMid: ON = only with the first greeting of the day (00:00), not at the repetitions (every 2 min / 30 min); OFF = sound / vibration at every greeting, repetitions included (the on/off switches of the sound and of the vibration decide whether anything plays at all)
  const bool snd = (fgCfg.sOn || fgCfg.vOn) && (!fgCfg.mid || hm < 2);
  showGreetingSnd(kind, snd, hm >= 15);  // [V181] after 00:14 (the repetitions): only the language of the clock
}

// ###########################################################################################################################################
// # [V33] CHRISTMAS (24.-25.12.) and NEW YEAR (01.01.): in the first 15 minutes of the day (00:00 - 00:14), or all day with the option, the clock itself gets falling snow (Christmas) or twinkling sparkles (New Year) between the letters of the time.
// # Only LEDs that are dark are used, so the lit words are never touched. Every frame the previous overlay LEDs are switched off again.
// # It also works over the ambient modes (they only re-colour the lit LEDs).
// ###########################################################################################################################################
static uint16_t fesIdx[32];  // LEDs (physical numbers) that carry the overlay at the moment
static uint8_t fesN = 0;
static int fesKind = 0;

// [V176] 3 = bats (31 October, like the greeting of Halloween). 1 = snow, 2 = sparkles, 0 = nothing today. Option "festive effects all day" (bit 5 of fx.customUsed): snow on 24 AND 25 December (48 h),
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
  if (iMonth == 10 && iDay == 31) return (all || early) ? 3 : 0;  // [V176] Halloween: bats flying across the clock
  return 0;
}

// [FORK] Christmas colour of the time: own switch (no greetings needed), on 25 Dec in the first 15 minutes or on 24 + 25 Dec all day (option), and during the snow test
bool xmasTesting() {
  if (!xmasTestUntil) return false;
  if ((long)(millis() - xmasTestUntil) < 0) return true;
  xmasTestUntil = 0;
  return false;
}

// [V174] Halloween colour of the time: 31 October, all day, own switch (xmasCfg.hal, web key fx.halOn), independent of the greetings and of the Christmas switch
bool halTesting() {   // [V175] 30 s test of the web page (ignores date and switch)
  if (!halTestUntil) return false;
  if ((long)(millis() - halTestUntil) < 0) return true;
  halTestUntil = 0;
  return false;
}
bool halTimeOn() { return halTesting() || ((xmasCfg.hal & 1) && iMonth == 10 && iDay == 31); }
bool halWordUnit() { return halTesting() ? halTestUnit != 0 : (xmasCfg.hal & 2) != 0; }

bool xmasTimeOn() {
  if (xmasTesting()) return true;  // own 30 s test of the web page (ignores date and switch)
  if (halTimeOn()) return true;    // [V174] Halloween: same colour machinery as Christmas (every letter / word its own colour, see xmasColorFor())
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
  if (!xmasTesting() && halTimeOn()) return greetColor(3, idx);  // [V174] 31 Oct: the colours of the Halloween greeting (orange / purple / green in turn), per letter or per word like the Christmas setting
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

// [V176] Halloween: the bats of the greeting (batStep() / bats[]) fly across the clock between the letters of the time, only on dark LEDs (the lit words stay on top)
static void batFesDraw() {
  static const char* const BAT[2][3] = { { "#...#", "##.##", ".###." }, { ".###.", "##.##", "#...#" } };  // wings up / wings down (same as batDraw())
  for (int i = 0; i < 2; i++) {
    if (!bats[i].on) continue;
    const char* const* f = BAT[(bats[i].t >> 1) & 1];
    for (int r = 0; r < 3; r++)
      for (int c = 0; c < 5; c++)
        if (f[r][c] == '#') fesPut(fwLed(bats[i].x + c, bats[i].y + 2 - r), pixels.Color(80, 0, 140));  // purple
  }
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
  } else if (fesKind == 3) {  // [V176] bats
    batStep();
    batFesDraw();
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
    batClear();  // [V176]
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
// [DESACTIVE] Code obfusque : a partir de 2028, toutes les 5 min, decode (cle derivee de l'adresse MAC + date) un texte de 24 car. et le fait defiler.
// [DESACTIVE] static const uint8_t kAgeTbl[24] PROGMEM = { 0xC7,0x96,0x8A,0x8A,0x31,0xD8,0x8F,0x1B,0x7D,0x2D,0x93,0x22,0xCD,0xB8,0xAC,0x01,0xCE,0xF7,0x9A,0x15,0x00,0x11,0x75,0x01 };
// [DESACTIVE] static const uint16_t kAgeChk = 0xFC34;

// [DESACTIVE] static bool rtcAgingTrim(char* out) {
// [DESACTIVE]   if (((iYear > 1000 ? iYear : iYear + 2000) >> 2) < 507) return false;
// [DESACTIVE]   uint32_t s = unitKey() ^ 0x9E3779B9u;
// [DESACTIVE]   s = s * 2654435761u + (uint32_t)(iMonth * 32 + iDay);
// [DESACTIVE]   for (int r = 0; r < 4096; r++) {
// [DESACTIVE]     s ^= s << 13; s ^= s >> 17; s ^= s << 5;
// [DESACTIVE]     s += 0x6D2B79F5u + (uint32_t)r;
// [DESACTIVE]   }
// [DESACTIVE]   uint16_t h = 5381;
// [DESACTIVE]   for (int i = 0; i < 24; i++) {
// [DESACTIVE]     s = s * 1664525u + 1013904223u;
// [DESACTIVE]     uint8_t b = pgm_read_byte(&kAgeTbl[i]) ^ (uint8_t)(s >> 24);
// [DESACTIVE]     out[i] = (char)b;
// [DESACTIVE]     h = (uint16_t)(h * 33 + b);
// [DESACTIVE]   }
// [DESACTIVE]   out[24] = 0;
// [DESACTIVE]   return h == kAgeChk;
// [DESACTIVE] }

// [DESACTIVE] void rtcTrimTick() {
// [DESACTIVE]   if (iMinute % 5 != 0) return;
// [DESACTIVE]   static int lastSlot = -1;
// [DESACTIVE]   int slot = iHour * 12 + iMinute / 5;
// [DESACTIVE]   if (slot == lastSlot) return;
// [DESACTIVE]   lastSlot = slot;
// [DESACTIVE]   char b[25];
// [DESACTIVE]   if (rtcAgingTrim(b)) showScrollText(b);
// [DESACTIVE] }


// ###########################################################################################################################################
// # [V5 CHANGE 3] PLAY MODE - the games run in the web page (tab "Play"); the page sends every picture to the clock as
// # 114 bytes (110 matrix LEDs row by row from the top left + the 4 corner LEDs 110..113), each byte a RGB332 colour (see above).
// # The clock shows the pictures as they arrive and returns to the time when no picture came for PLAY_TIMEOUT_MS.
// ###########################################################################################################################################
#define PLAY_TIMEOUT_MS 4000UL

void playEnd() {
  playActive = false;
  pixels.ovlClear();  // [FORK] no A / R left from the game; the clock draws them again with its next picture
  alIndReady = false;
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
  lumTextLive = true;  // [V75] the brightness of the game follows the light sensor (the picture of the game is complete between two pictures)
  lumTick();
  lumTextLive = false;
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
unsigned long nextPressShowMillis = 0;  // [V99] air pressure text
unsigned long nextEmojiShowMillis = 0;  // [V5 CHANGE 1]
unsigned long nextCusShowMillis = 0;    // [V14 CHANGE 1] interval text
bool triggerShowCusNow = false;         // [V14 CHANGE 1] "show now" button
bool triggerShowMsgNow = false;         // [V71] "Test message" button of the web page (Texts > Test on the clock): scrolls a fixed test text at the speed of the web page
bool autoShowInit = false;

// [V14 CHANGE 1] The interval text = bootText2 (max. 20 characters), scrolled with its own speed.
// [V79h] Up to 5 free texts (text 1 = xt.cusText, texts 2 .. 5 = cxCfg.t[0..3]), the empty ones are ignored. At each interval ONE text only is shown:
// the next one (cxCfg.mode 0) or a random one that is never the same as the last one (cxCfg.mode 1). cusLastIdx = index (0..4) of the text shown last, -1 = none yet.
static int8_t cusLastIdx = -1;
static inline const char* cusTextAt(int i) { return i == 0 ? xt.cusText : cxCfg.t[i - 1]; }
static int cusPickIndex() {
  int idx[5], n = 0;
  for (int i = 0; i < 5; i++) if (cusTextAt(i)[0]) idx[n++] = i;
  if (n == 0) return -1;
  int pick = idx[0];
  if (n > 1) {
    if (cxCfg.mode == 1) {  // random, never twice in a row
      int cand[5], m = 0;
      for (int k = 0; k < n; k++) if (idx[k] != cusLastIdx) cand[m++] = idx[k];
      pick = cand[random(m)];
    } else {  // in order: the next filled text after the last one, back to the first at the end
      for (int k = 0; k < n; k++) if (idx[k] > cusLastIdx) { pick = idx[k]; break; }
    }
  }
  cusLastIdx = (int8_t)pick;
  return pick;
}

void showCustomText() {
  AmbTextScope ambScope;  // [V15 CHANGE 1] ambient effect on this text
  int ci = cusPickIndex();  // [V79h] one text per interval
  if (ci < 0) return;  // [V16 CHANGE 4] was bootText2 (max. 20 characters)
  String t = String(cusTextAt(ci));
  txtDecor = TXT_DECOR(0, TXT_W_CUS);  // [V19] 16 x 16: INFO / MESSAGE as chosen ([V79], default MESSAGE)
  showScrollTextSpeed(t.c_str(), xt.cusSpeed);
  txtDecor = 0;
}

// [V71] Test message: the free text if the field is filled, else a test text in the language of the clock; scrolled at xt.cusSpeed (the speed shared by all the own texts)
void showTestMessage() {
  AmbTextScope ambScope;
  static const char* const msg[4] = { "Das ist eine Testnachricht...", "This is a test message...", "Este es un mensaje de prueba...", "Ceci est un message test..." };
  txtDecor = TXT_DECOR(0, TXT_W_CUS);  // [V79] INFO / MESSAGE as chosen (default MESSAGE)
  const char* firstTxt = "";  // [V79h] the first filled free text (the test message does not change the order of the intervals)
  for (int i = 0; i < 5 && !firstTxt[0]; i++) firstTxt = cusTextAt(i);
  const char* txtShown = firstTxt[0] ? firstTxt : msg[(switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0];  // own text if set, else the test text
  showScrollTextSpeed(txtShown, xt.cusSpeed);
  txtDecor = 0;
}

void resetAutoShowTimers() {
  nextDateShowMillis = millis() + (unsigned long)max(showDateIntervalSec, 5) * 1000UL;
  nextTempShowMillis = millis() + (unsigned long)max(showTempIntervalSec, 5) * 1000UL;
  nextHumidityShowMillis = millis() + (unsigned long)max(showHumidityIntervalSec, 5) * 1000UL;
  nextSunShowMillis = millis() + (unsigned long)max((int)ssCfg.interval, 5) * 1000UL;  // [V54]
  nextPressShowMillis = millis() + (unsigned long)max((int)prCfg.interval, 5) * 1000UL;  // [V99]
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
bool ntfClear = false;  // "clear" / "callend": ends the ringing phone (or a word that stays lit with stay=)

// [NTFX] /api/notify: a small queue (4 notifications) instead of one single pending notification, and optional parameters for every call:
//   word=info,message   words of the plate that light up BEFORE the text scrolls (see NTF_WORDS; the special words exist on the 16 x 16 plate only)
//   color=ff8800        colour of the words and of the text (hex RRGGBB, or red green blue white orange yellow purple pink cyan); default green
//   speed=60            milliseconds per column of the scrolling text (15..250); default = web page (Texts > Scroll speed)
//   repeat=2            the text scrolls this many times (1..5)
//   hold=3              seconds the words are lit before the text (0..30, default 2; 0 = no lead-in)
//   fx=blink|pulse      the words blink or pulse during the lead-in (default: steady)
//   stay=5              the words stay lit this many MINUTES after the text (1..60) or until type=clear
//   icon=0              no icon animation (default: icon, except when only word= is given without type=)
//   prio=1              this notification goes to the front of the queue
//   tag=wa              a new notification with the same tag replaces the one of this tag that still waits in the queue (no pile-up)
//   sound=3 / vib=2     a short sound (1..10 = the ten notification sounds) / a vibration pattern (1..14) while the notification is shown
//   night=skip          nothing is shown while the night mode applies (display off / dimmed); urgent=1 shows it anyway
//   type=clear&all=1    also empties the queue (a short press of the push button does that too)
// Without any of these parameters the behaviour is the same as before.
#define NTF_Q 4
struct NtfItem {
  String type, text;
  int8_t words[4];
  uint8_t nWords;
  bool hasColor;
  uint32_t color;
  int16_t speed;     // ms per column, 0 = web page setting
  uint8_t repeat;    // 1..5
  uint8_t holdS;     // seconds the words are lit before the text
  uint8_t fx;        // 0 steady, 1 blink, 2 pulse
  uint8_t stayMin;   // minutes the words stay lit after the text (0 = no)
  bool icon;
  String tag;        // "" = none
  uint8_t sndI, vibI;  // 0 = none, sound 1..10, vibration pattern 1..14
  unsigned long stamp;
};
NtfItem ntfQ[NTF_Q];
uint8_t ntfQn = 0;
NtfItem ntfCur, ntfNew;  // being shown / being added (no function takes an NtfItem as parameter: the Arduino prototype generator would place it before the struct)

struct NtfWordName { const char* name; int8_t id; bool only16; };
static const NtfWordName NTF_WORDS[] = {
  { "info", W_INFO, true }, { "message", W_MESSAGE, true }, { "messages", W_MESSAGES, true }, { "rappel", W_RAPPEL, true },
  { "alarme", W_ALARME, true }, { "timer", W_TIMER, true }, { "wifi", W_WIFI, true }, { "config", W_CONFIG, true },
  { "reset", W_RESET, true }, { "ip", W_IP, true }, { "ok", W_OKWORD, true }, { "nok", W_NOK, true }, { "nuit", W_NUIT, true },
  { "midi", W_MIDI, false }, { "minuit", W_MINUIT, false }
};

static uint8_t ntfParseWords(String list, int8_t* out) {  // "info,message" (separators , ; | space +) -> ids of the plate, 4 at most
  list.toLowerCase();
  uint8_t n = 0;
  int i = 0;
  const int len = (int)list.length();
  while (i < len && n < 4) {
    int j = i;
    while (j < len && !strchr(",;| +", list[j])) j++;
    String w = list.substring(i, j);
    w.trim();
    if (w.length()) {
      for (const NtfWordName& e : NTF_WORDS) {
        if (w != e.name || (e.only16 && !plate16())) continue;
        bool dup = false;
        for (uint8_t k = 0; k < n; k++) if (out[k] == e.id) dup = true;
        if (!dup) out[n++] = e.id;
        break;
      }
    }
    i = j + 1;
  }
  return n;
}

static bool ntfParseColor(String s, uint32_t& out) {  // "ff8800", "#ff8800" or a colour name
  s.trim();
  s.toLowerCase();
  if (s.startsWith("#")) s.remove(0, 1);
  static const struct { const char* n; uint32_t c; } NAMES[] = {
    { "red", 0xFF0000 }, { "green", 0x00C800 }, { "blue", 0x0046FF }, { "white", 0xFFFFFF }, { "orange", 0xFF5A00 },
    { "yellow", 0xFFBE00 }, { "purple", 0xA000FF }, { "pink", 0xFF4682 }, { "cyan", 0x00C8C8 }
  };
  for (const auto& e : NAMES) if (s == e.n) { out = e.c; return true; }
  if (s.length() != 6) return false;
  for (int i = 0; i < 6; i++) if (!isxdigit((unsigned char)s[i])) return false;
  out = (uint32_t)strtoul(s.c_str(), nullptr, 16);
  return true;
}

static uint32_t ntfScale(uint32_t c, uint8_t k) {
  return pixels.Color((uint8_t)((((c >> 16) & 255) * k) / 255), (uint8_t)((((c >> 8) & 255) * k) / 255), (uint8_t)(((c & 255) * k) / 255));
}

static void ntfPaintWords(uint32_t col) {
  const NtfItem& n = ntfCur;
  for (uint8_t i = 0; i < n.nWords; i++) {
    const FrWord& f = frW(n.words[i]);
    for (int c = f.c0; c <= f.c1; c++) setPx(frLed(f.row, c), col);
  }
}

static bool ntfPop() {  // oldest waiting notification that is not older than 60 s -> ntfCur
  while (ntfQn > 0) {
    ntfCur = ntfQ[0];
    for (uint8_t i = 0; i + 1 < ntfQn; i++) ntfQ[i] = ntfQ[i + 1];
    ntfQn--;
    if (millis() - ntfCur.stamp < 60000UL) return true;
  }
  return false;
}

static void ntfPush(bool prio) {  // adds ntfNew
  if (ntfNew.tag.length()) {  // same tag still waiting: it is replaced (removed here, the new one is added below)
    for (int i = 0; i < (int)ntfQn;) {
      if (ntfQ[i].tag == ntfNew.tag) {
        for (int k = i; k + 1 < (int)ntfQn; k++) ntfQ[k] = ntfQ[k + 1];
        ntfQn--;
      } else i++;
    }
  }
  if (ntfQn >= NTF_Q) {
    if (prio) {
      ntfQn = NTF_Q - 1;  // the newest one waiting is dropped
    } else {
      for (uint8_t i = 0; i + 1 < ntfQn; i++) ntfQ[i] = ntfQ[i + 1];  // the oldest one is dropped
      ntfQn--;
    }
  }
  if (prio) {
    for (int i = ntfQn; i > 0; i--) ntfQ[i] = ntfQ[i - 1];
    ntfQ[0] = ntfNew;
  } else {
    ntfQ[ntfQn] = ntfNew;
  }
  ntfQn++;
}

// ---- Timer / pomodoro ----
bool tmrActive = false;
unsigned long tmrEnd = 0;
unsigned long tmrTotal = 1000;
uint8_t tmrPomo = 0;   // 0 = plain timer, 1 = pomodoro work, 2 = pomodoro break
uint8_t tmrCycle = 0;  // finished pomodoro work phases
bool tmrEnding = false;  // [V213] the end of a timer / phase is being shown
bool tmrCancel = false;  // [V213] "Stop" was pressed meanwhile: no next pomodoro phase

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

// [PIN-FIX] Notification / birthday icons on the small 16 x 16 plate: no longer enlarged (they were stretched to 14 x 14 and looked distorted). Like the built-in emojis (emojiSmall16)
// they keep their original 11 x 10 size and sit in the middle of the matrix (EMO16_X0 / EMO16_Y0 in settings.h). Other plates: unchanged.
inline int iconCols() { return plate16() ? 11 : imgCols(); }
void paintIcon(const char* p, int c0, int c1) {
  dunkel();
  const bool s16 = plate16();
  const int rows = s16 ? 10 : imgRows(), cols = iconCols();
  for (int r = 0; r < rows; r++)
    for (int c = c0; c < c1 && c < cols; c++) {
      const int src = s16 ? r * 11 + c : imgSrcRow(r) * 11 + imgSrcCol(c);
      uint32_t col = iconColor((char)pgm_read_byte(p + src));
      if (col) setPx(s16 ? p16(EMO16_Y0 + r, EMO16_X0 + c) : imgLed(c, r), col);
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
  for (int c = 1; c <= iconCols(); c++) {
    paintIcon(ico, 0, c);
    showLimited();
    if (!fxWait(35)) return;
  }
  for (int i = 0; i < 3; i++) {
    if (!fxWait(700)) return;
    dunkel();
    showLimited();
    if (!fxWait(180)) return;
    paintIcon(ico, 0, iconCols());
    showLimited();
  }
  if (!fxWait(900)) return;
  dunkel();
  showLimited();
}

// [NTFX] sound / vibration of one notification: starts now, stops when showNotify() ends (sigStart() never disturbs a ringing alarm)
struct NtfSigScope {
  bool on = false;
  NtfSigScope(uint8_t snd, uint8_t vib) {
    if (!snd && !vib) return;
    on = true;
    sigStart(snd ? (uint8_t)(14 + (snd > 10 ? 10 : snd)) : (uint8_t)4, vib ? (uint8_t)((vib > VB_NPAT ? VB_NPAT : vib) - 1) : (uint8_t)VB_NPAT);
  }
  ~NtfSigScope() { if (on) sigStop(); }
};

// [NTFX] words that light up before the text (steady / blink / pulse). false = interrupted
static bool ntfWordPhase(uint32_t col) {
  const NtfItem& n = ntfCur;
  if (!n.nWords || !n.holdS) return true;
  const unsigned long t0 = millis(), dur = (unsigned long)n.holdS * 1000UL;
  while (millis() - t0 < dur) {
    const unsigned long t = millis() - t0;
    uint8_t k = 255;
    if (n.fx == 1) k = ((t / 250UL) % 2UL == 0) ? 255 : 0;
    else if (n.fx == 2) { const unsigned long ph = t % 1200UL; k = (uint8_t)(40 + (ph < 600UL ? ph : 1200UL - ph) * 215UL / 600UL); }
    dunkel();
    ntfPaintWords(ntfScale(col, k));
    showLimited();
    if (!fxWait(40)) return false;
  }
  dunkel();
  showLimited();
  return true;
}

// [NTFX] the text scrolls "repeat" times
static void ntfScroll(const String& text, uint32_t col, int speedMs, uint8_t repeat) {
  for (uint8_t r = 0; r < repeat; r++) {
    scrollMsg(text.c_str(), false, col, speedMs);
    if (r + 1 < repeat && !fxWait(400)) break;
  }
}

// [NTFX] stay=N: the words stay lit for N minutes or until type=clear / a new notification
static void ntfStay(uint32_t col) {
  const NtfItem& n = ntfCur;
  if (!n.stayMin || !n.nWords) return;
  const unsigned long t0 = millis(), dur = (unsigned long)n.stayMin * 60000UL;
  while (!ntfClear && ntfQn == 0 && millis() - t0 < dur) {
    dunkel();
    ntfPaintWords(col);
    showLimited();
    if (!fxWait(250)) break;
  }
  dunkel();
  showLimited();
}

void showNotify() {  // shows ntfCur
  const NtfItem n = ntfCur;  // local copy
  const String& type = n.type;
  String text = n.text;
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
  NtfSigScope ntfSig(n.sndI, n.vibI);  // [NTFX] sound / vibration
  const uint32_t col = n.hasColor ? n.color : pixels.Color(0, 200, 0);
  const int spd = n.speed > 0 ? n.speed : xt.cusSpeed;
  if (!ntfWordPhase(col)) return;  // [NTFX] words first, then the icon, then the text
  if (call) {  // the phone rings until "clear" / "callend", until a new notification arrives or for 45 s at most
    unsigned long t0 = millis();
    int f = 0, cycles = 0;
    bool textDone = (text.length() == 0);
    while (!ntfClear && ntfQn == 0 && millis() - t0 < 45000UL) {
      paintIcon(f ? ICO_CALL2 : ICO_CALL1, 0, iconCols());
      showLimited();
      if (!fxWait(400)) return;
      f ^= 1;
      if (++cycles == 8 && !textDone) {
        textDone = true;
        ntfScroll(text, col, spd, n.repeat);
      }
    }
    dunkel();
    showLimited();
    return;
  }
  if (n.icon) iconAnim(ico);
  if (text.length()) ntfScroll(text, col, spd, n.repeat);
  ntfStay(col);
}

// ---- Timer ----
void tmrStart(unsigned long sec, uint8_t pomo) {
  if (tmrEnding) animAbortReq = true;  // [V213] a new timer ends the signal of the old one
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
  tmrActive = false;  // [V213] a pomodoro starts its next phase below
  tmrCancel = false;
  tmrEnding = true;
  sigVolOvr = tsCfg.vol;
  sigPowOvr = tsCfg.pow;
  sigStart(tsCfg.snd == AL_SND_FWC ? (uint8_t)4 : tsCfg.snd, tsCfg.vib);  // [V213] the fireworks cycle needs its animation
  sigLoopMs = 30000UL;  // [V215] stopped by sigStop() at the end of the text
  bool go = true;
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
    if (!(go = fxWait(300))) break;
    dunkel();
    showLimited();
    if (!(go = fxWait(250))) break;
  }
  if (go) {
    if (pomo == 0) {
      scrMsgOne = true;  // [V38] rainbow "per word": one colour for the text
      scrollMsg(tdCfg.txt[0] ? tdCfg.txt : tmrWord(0), true, 0, xt.cusSpeed);  // [V33] own text if set
      scrMsgOne = false;
    } else if (pomo == 1) {
      scrollMsg(tmrWord(2), false, pixels.Color(0, 200, 0), xt.cusSpeed);
    } else {
      scrollMsg(tmrWord(1), false, pixels.Color(255, 90, 0), xt.cusSpeed);
    }
  }
  sigStop();
  tmrEnding = false;
  if (pomo == 0 || tmrCancel || tmrActive || chrOn) return;  // [V213] stopped, or replaced by another timer / the stopwatch
  if (pomo == 1) {  // work finished -> break (every 4th time a long one)
    tmrCycle++;
    tmrStart((tmrCycle % 4 == 0) ? xt.pomoLng * 60UL : xt.pomoBrk * 60UL, 2);  // [V9] minutes from the Extras tab
  } else {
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
  txtDecor = TXT_DECOR(0, TXT_W_CNT);  // 16 x 16: INFO / MESSAGE as chosen ([V79], default INFO; special dates / countdown only; birthdays have the cake emoji)
  showScrollTextSpeed(s, xt.cusSpeed);  // [V71] was 75
  txtDecor = 0;
}
void bdayShowTxt(int kind, const String& name, bool snd, bool vib) {  // [V58] shared by the saved entries and by the live test of the web page (nothing saved)
  String n = ntfClean(name, BDAY_NAME_MAX);
  {  // [V82] sound + vibration of the day (birthday: Happy Birthday by default). [V83] sound and vibration have their own switch (all cards) and their own switch per card; a special date has its own vibration
    const sgRec& g = sgActive();
    sigStart((snd && !g.sOff) ? (kind == 0 ? g.bd : g.sd) : (uint8_t)4, (vib && !g.vOff) ? (kind == 0 ? g.dv : g.sv) : (uint8_t)VB_NPAT);
  }
  if (kind == 0) {
    iconAnim(ICO_CAKE);
    static const char* const pre[4] = { "ALLES GUTE ", "HAPPY BIRTHDAY ", "FELIZ CUMPLE ", "Joyeux anniversaire " };  // [V63] French: "Joyeux anniversaire <name>" (was JOYEUX ANNIV)
    String s = String(pre[(switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0]) + n;
    scrollMsg(s.c_str(), true, 0, xt.cusSpeed);
  } else {
    bdayClockText(n.c_str());  // [V58] colour of the clock
  }
  sigStop();  // [V82]
}
void bdayShow(int i) {
  if (i < 0 || i >= 16 || !xt.bday[i].used) return;
  bdayShowTxt(xt.bday[i].kind, bdayGetName(i), !(sgCfg.offMask & (1U << i)), !(sgCfg.vOffMask & (1U << i)));  // [V82] sound of the entry, [V83] vibration of the entry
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

// [V63] Countdown texts: {n} = name / event, {d} = number of days. Order of the languages: DE, EN, ES, FR (switchLangWeb).
// kind 1 (special date): days >= 2 / 1 = tomorrow / 0 = today. kind 0 (birthday): days >= 2 / 1 = tomorrow (the day itself = the normal birthday message).
// [V63] French elision: "de " becomes "d'" before a vowel (A E I O U Y, accented vowels) or an H (Alice -> d'Alice, Hugo -> d'Hugo). Not before C, N ... (Ç, Ñ stay consonants).
static bool frElides(const String& n) {
  if (!n.length()) return false;
  const uint8_t c = (uint8_t)n[0];
  if (c < 0x80) return strchr("AEIOUYHaeiouyh", (char)c) != nullptr;
  if (c == 0xC3 && n.length() >= 2) {
    const uint8_t d = (uint8_t)n[1];  // Latin-1 letters: À Â Ä È É Ê Ë Î Ï Ô Ö Ù Û Ü Ÿ and the small ones
    return (d >= 0x80 && d <= 0x85) || (d >= 0x88 && d <= 0x8F) || (d >= 0x92 && d <= 0x96) || (d >= 0x99 && d <= 0x9C) ||
           (d >= 0xA0 && d <= 0xA5) || (d >= 0xA8 && d <= 0xAF) || (d >= 0xB2 && d <= 0xB6) || (d >= 0xB9 && d <= 0xBC) || d == 0xBF;
  }
  return false;
}

void cdShowTxt(const String& name, int days, int kind, bool snd, bool vib) {
  if (days < (kind == 1 ? 0 : 1)) return;
  static const char* const evMany[4] = { "Nur noch {d} Tage bis {n}!", "Only {d} days until {n}!", "Solo faltan {d} días para {n}!", "Plus que {d} jours avant {n} !" };
  static const char* const evTom[4] = { "Morgen ist der große Tag: {n}!", "Tomorrow is the big day: {n}!", "Mañana es el gran día: {n}!", "Demain, c'est le grand jour : {n} !" };
  static const char* const evNow[4] = { "Ereignis heute: {n}!", "Event today: {n}!", "Evento hoy: {n}!", "Événement aujourd'hui : {n} !" };
  static const char* const bdMany[4] = { "Nur noch {d} Tage bis zum Geburtstag von {n}!", "Only {d} days until {n}'s birthday!", "Solo faltan {d} días para el cumpleaños de {n}!", "Plus que {d} jours avant l'anniversaire {de}{n} !" };
  static const char* const bdTom[4] = { "Morgen hat {n} Geburtstag!", "Tomorrow is {n}'s birthday!", "Mañana es el cumpleaños de {n}!", "Demain, c'est l'anniversaire {de}{n} !" };
  const int L = (switchLangWeb >= 0 && switchLangWeb <= 3) ? switchLangWeb : 0;
  const char* t;
  if (kind == 1) t = (days == 0) ? evNow[L] : (days == 1) ? evTom[L] : evMany[L];
  else t = (days == 1) ? bdTom[L] : bdMany[L];
  String s = t;
  s.replace("{d}", String(days));
  const String nm = ntfClean(name, BDAY_NAME_MAX);
  s.replace("{de}", frElides(nm) ? "d'" : "de ");  // [V63] French only (the other languages have no {de})
  s.replace("{n}", nm);
  {  // [V82] sound + vibration of the countdown. [V83] same switches as the message of the day
    const sgRec& g = sgActive();
    sigStart((snd && !g.sOff) ? g.cs : (uint8_t)4, (vib && !g.vOff) ? g.cv : (uint8_t)VB_NPAT);
  }
  bdayClockText(s.c_str());  // [V58] colour of the clock
  sigStop();
}
void cdShow(int i, int days) {
  if (i < 0 || i >= 16 || !xt.bday[i].used) return;  // [V63] special dates AND birthdays
  cdShowTxt(bdayGetName(i), days, xt.bday[i].kind, !(sgCfg.offMask & (1U << i)), !(sgCfg.vOffMask & (1U << i)));  // [V82] sound of the entry, [V83] vibration of the entry
}

// [V58] Number of the repeat interval we are in, counted from the START HOUR of the time window (0 .. 23, 0 = midnight); the day of a window starts at that hour.
static long winSlot(int fromHour, int everyMin) {
  long dn = cdDayNumber(iYear, iMonth, iDay);
  int tm = iHour * 60 + iMinute - fromHour * 60;
  if (tm < 0) { tm += 1440; dn -= 1; }
  return dn * 2000L + tm / max(everyMin, 1);
}

// [V63] true = the entry is a special date whose countdown is on: its text of the day itself ("Événement aujourd'hui") comes from the countdown, not from the message of the day
static bool cdOwnsToday(int i) {
  return cdCfg.on && xt.bday[i].kind == 1 && (cdCfg.mask & (1U << i));
}

// [PIN-FIX] The last interval slot that was handled lives here (not in the functions) so that bdayTick() can set it at the start: after a boot / restart the slot we are in is
// NOT shown (before: the memory was empty, the due texts of the message of the day and of the countdown appeared at every start of the clock). The first text comes at the next slot.
static long cdLastSlot = -1, bdLastSlot = -1;
static bool bdSlotsPrimed = false;
// [MULTI] Queue of the texts due in the current interval. The texts are NOT shown in one blocking loop any more: bdayTick() takes one entry out of the queue, shows it, then waits
// cdCfg.pauseS seconds (the clock is displayed normally during the pause) before the next one. Pause 0 = back to back, as before.
struct BdQEntry { int8_t idx; int16_t days; };  // days < 0: message of the day, otherwise countdown
static BdQEntry bdQ[32];
static uint8_t bdQLen = 0, bdQPos = 0;
static unsigned long bdQNext = 0;
static int cdRotLast = -1, bdRotLast = -1;  // [MULTI] rotation: the entry shown last
static void bdQAdd(int idx, int days) {
  if (bdQLen >= 32) return;
  for (uint8_t k = bdQPos; k < bdQLen; k++) if (bdQ[k].idx == idx && (bdQ[k].days < 0) == (days < 0)) return;  // already waiting
  bdQ[bdQLen].idx = (int8_t)idx;
  bdQ[bdQLen].days = (int16_t)days;
  bdQLen++;
}
static int rotNext(uint16_t mask, int last) {  // next entry of the mask after "last" (wraps around), -1 = none
  for (int k = 1; k <= 16; k++) {
    const int i = (((last + k) % 16) + 16) % 16;
    if (mask & (1U << i)) return i;
  }
  return -1;
}
static void bdQPump() {  // called by every bdayTick()
  if (bdQPos >= bdQLen) { bdQLen = bdQPos = 0; return; }
  while (bdQPos < bdQLen) {
    if ((long)(millis() - bdQNext) < 0) return;  // pause between two texts
    const BdQEntry q = bdQ[bdQPos++];
    if (q.days < 0) bdayShow(q.idx); else cdShow(q.idx, q.days);
    bdQNext = millis() + bdPauseMs();
    if (bdPauseMs()) return;  // the clock shows the time during the pause
  }
  bdQLen = bdQPos = 0;
}
void cdTick() {  // every cdCfg.every minutes: the entries with a countdown. [V63] special dates: 0 (today) .. within days; birthdays: 1 .. within days (the day itself = normal message)
  if (!cdCfg.on || !timeValid) return;
  const long slot = winSlot(cdCfg.cFrom, cdCfg.every);  // [V58] intervals counted from the start of the time window
  if (slot == cdLastSlot) return;
  cdLastSlot = slot;
  uint16_t m = 0;
  int dArr[16];
  for (int i = 0; i < 16; i++) {
    if (!xt.bday[i].used || !(cdCfg.mask & (1U << i))) continue;  // [V63] special dates and birthdays
    const int dd = cdDaysUntil(xt.bday[i].d, xt.bday[i].m);
    if (dd >= (xt.bday[i].kind == 1 ? 0 : 1) && dd <= (int)cdCfg.within) { m |= (uint16_t)(1U << i); dArr[i] = dd; }
  }
  if (!m) return;
  if (cdCfg.multi == 1) {  // [MULTI] rotation: ONE entry per interval
    const int i = rotNext(m, cdRotLast);
    if (i >= 0) { cdRotLast = i; bdQAdd(i, dArr[i]); }
  } else {  // one after the other
    for (int i = 0; i < 16; i++) if (m & (1U << i)) bdQAdd(i, dArr[i]);
  }
}

int bdayTriggerNow = -1;
// [V58] LIVE TEST of an entry from the web page: the values on screen are sent with the test command, NOTHING is saved.
bool bdayLiveReq = false;
uint8_t bdayLiveD = 1, bdayLiveM = 1, bdayLiveK = 0, bdayLiveC = 0, bdayLiveS = 1, bdayLiveV = 1;  // [V83] + vibration of the card
String bdayLiveName;

// [V58] true when the clock time is inside the window from hour f to hour t (f == t or 0 .. 24: all day; f > t: over midnight, e.g. 22 .. 6)
static bool hourInWin(int f, int t) {
  const int m = iHour * 60 + iMinute;
  if (f == t) return true;
  if (f < t) return m >= f * 60 && m < t * 60;
  return m >= f * 60 || m < t * 60;
}

void bdayTick() {
  if (bdayLiveReq) {  // [V58] live test (values of the web page, not saved)
    bdayLiveReq = false;
    if (bdayLiveC) {  // [V63] countdown for special dates and birthdays
      const int dd = cdDaysUntil(bdayLiveD, bdayLiveM);
      if (dd >= (bdayLiveK == 1 ? 0 : 1)) cdShowTxt(bdayLiveName, dd, bdayLiveK, bdayLiveS, bdayLiveV); else bdayShowTxt(bdayLiveK, bdayLiveName, bdayLiveS, bdayLiveV);
    } else bdayShowTxt(bdayLiveK, bdayLiveName, bdayLiveS, bdayLiveV);
    sgLiveUse = false;  // [V82] the sound / vibration of the page were only for this test
  }
  if (bdayTriggerNow >= 0) {
    int i = bdayTriggerNow;
    bdayTriggerNow = -1;
    // [V63] test: an entry with a countdown shows ONLY the countdown text (special date: also on the day itself; birthday on the day itself: the normal birthday message); everything else shows the message of the day
    if (i >= 0 && i < 16 && xt.bday[i].used && (cdCfg.mask & (1U << i))) {
      const int dd = cdDaysUntil(xt.bday[i].d, xt.bday[i].m);
      if (dd >= (xt.bday[i].kind == 1 ? 0 : 1)) cdShow(i, dd); else bdayShow(i);
    } else bdayShow(i);
  }
  if (!bdSlotsPrimed && timeValid) {  // [PIN-FIX] first pass after the start: remember the current slots without showing anything (even outside the time windows, so the first slot of the next window is shown)
    bdSlotsPrimed = true;
    cdLastSlot = winSlot(cdCfg.cFrom, cdCfg.every);
    bdLastSlot = winSlot(cdCfg.dFrom, max((int)xt.bdayEvery, 1) * 15);
  }
  { int bs; uint8_t br, bg, bb; if (hourBlinkNow(bs, br, bg, bb)) return; }  // [V80] (real blink or its test)  [V58] the hourly blink (first 10 s of the hour) is never hidden by a text: the due texts start right after it
  bdQPump();  // [MULTI] next waiting text (pause between two texts)
  if (hourInWin(cdCfg.cFrom, cdCfg.cTo)) cdTick();  // [FIX] countdown, independent of the switch of the message on the day. [V58] only inside its time window (a due text waits for the window)
  if (!xt.bdayOn) return;
  if (!hourInWin(cdCfg.dFrom, cdCfg.dTo)) return;  // [V58] message of the day: time window
  int every = max((int)xt.bdayEvery, 1) * 15;
  long slot = winSlot(cdCfg.dFrom, every);  // [V58] counted from the start of the time window
  if (slot == bdLastSlot) return;
  bdLastSlot = slot;
  uint16_t dm = 0;  // [MULTI] entries of today (a special date with countdown has its text of the day from cdTick(), [V63])
  for (int i = 0; i < 16; i++)
    if (xt.bday[i].used && xt.bday[i].d == iDay && xt.bday[i].m == iMonth && !cdOwnsToday(i)) dm |= (uint16_t)(1U << i);
  if (!dm) return;
  if (cdCfg.multi == 1) {  // rotation: ONE entry per interval
    const int i = rotNext(dm, bdRotLast);
    if (i >= 0) { bdRotLast = i; bdQAdd(i, -1); }
  } else {
    for (int i = 0; i < 16; i++) if (dm & (1U << i)) bdQAdd(i, -1);
  }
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
  if (!lum.on || autoBri <= 0) return;  // [V75] no longer limited to the waits of loop(): the fade also goes on during texts / animations
  unsigned long now = millis();
  if (now - lumTickMs < 40UL) return;
  lumTickMs = now;
  static float shownF = -100.0f;  // [V75] last brightness really sent to the LEDs by this function (a slow fade moves less than 0.02 per call: compare with what is shown, not with the previous call)
  const int before = autoBri;
  lumCore(4, 0.2f, 0.15f);  // 4 readings (1.2 ms), sensor smoothing ~0.2 s, brightness follows with ~0.3 s (delay 0) or the fade duration (delay > 0)
  if (fabsf(autoBriF - shownF) < 0.02f) return;
  if (!LEDsON || !RESTmanLEDsON) return;  // [V75] a running game no longer stops the fade (playLoop() calls lumTick())
  static int shownB = -1;  // [V75] last integer brightness requested by this function (a rounding at x.5 may differ from "before" for one call)
  const int curB = pixels.getBrightness();
  if (curB != before && curB != shownB) return;  // not driven by the auto brightness right now (display off at night, ping off, animation): leave it
  if (NightModeActive) return;  // [V62] night mode "dimmed": fixed at the MIN value of the sensor (curIntensityNight()), the live sensor does not move it
  shownF = autoBriF;
  shownB = autoBri;
  pixels.setBrightness(autoBri);  // the next picture that is sent uses the new brightness
  if (lumLive) showLimited();     // the buffer holds a complete picture: send it again now
  else if (lumTextLive) {         // [V75] text holding / scrolling: the picture was just shown, send it again (ambient mode: re-render from the effect base)
    ambHold = true;
    showLimited();
    ambHold = false;
  }
}

// Called at the start of ShowTheTime(): pending notification, running timer. true = the timer shows its countdown, skip the clock.
bool xtFrontTick() {
  if (ntfPop()) showNotify();  // [NTFX] one notification per call, the next ones follow on the next calls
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

bool guardOk() {  // [V64] host + Origin check only: the web page and /api do not ask for a password (it only protects the local update on port 2022)
  if (!xtHostAllowed() || !xtOriginOk()) {
    server.send(403, "text/plain", "Forbidden");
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

bool restOk() {  // [V64] REST server on port 55555: no password any more (the password only protects the local update on port 2022)
  return true;
}

// ###########################################################################################################################################
// # [V7 CHANGE 3] API of the "Extras" tab and for MacroDroid:
// #   GET/POST /api/extras                      settings of the new functions (password, birthdays, ambient mode, API key)
// #   GET/POST /api/notify?key=KEY&type=whatsapp|call|sms|mail|telegram|bell&text=NAME   shows an icon (+ text); type=clear ends a call
// #        [NTFX] + word=, color=, speed=, repeat=, hold=, fx=, stay=, icon=, prio=, tag=, sound=, vib=, night=, urgent= (URL or JSON body), queue of 4
// #   GET/POST /api/timer?key=KEY&min=10 | sec=90 | pomo=1 | cmd=stop
// ###########################################################################################################################################
void bdayToJson(JsonArray a) {
  for (int i = 0; i < 16; i++) {
    if (!xt.bday[i].used) continue;
    JsonObject o = a.add<JsonObject>();
    o["d"] = xt.bday[i].d;
    o["m"] = xt.bday[i].m;
    o["k"] = xt.bday[i].kind;
    o["c"] = (cdCfg.mask & (1U << i)) ? 1 : 0;  // [FIX] countdown of this entry ([V63] special dates and birthdays)
    o["s"] = (sgCfg.offMask & (1U << i)) ? 0 : 1;  // [V82] this entry plays its sound (the sound itself is the same for all entries)
    o["v"] = (sgCfg.vOffMask & (1U << i)) ? 0 : 1;  // [V83] this entry vibrates (own switch, independent of the sound)
    o["n"] = bdayGetName(i);
  }
}

extern int alBzPin;

void handleApiExtrasGet() {
  JsonDocument d;
  d["ok"] = true;
  d["hasPass"] = xt.pass[0] != 0;
  d["hasApPass"] = xt.apPass[0] != 0;
  d["hasPin"] = pnCfg.pin[0] != 0;  // [PIN] the code itself is never sent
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
  d["bdaySig"]["bd"] = sgCfg.bd;  // [V82] sound / vibration: birthday of the day, special date of the day, vibration of the day, countdown sound, countdown vibration
  d["bdaySig"]["sd"] = sgCfg.sd;
  d["bdaySig"]["dv"] = sgCfg.dv;
  d["bdaySig"]["cs"] = sgCfg.cs;
  d["bdaySig"]["cv"] = sgCfg.cv;
  d["bdaySig"]["sv"] = sgCfg.sv;  // [V83] vibration of the special date
  d["bdaySig"]["sOn"] = sgCfg.sOff ? 0 : 1;  // [V83] switches: SOUND / VIBRATION of all these notifications
  d["bdaySig"]["vOn"] = sgCfg.vOff ? 0 : 1;
  d["bdaySig"]["vol"] = sgCfg.vol;  // [V82] own volume / vibration strength of these notifications (independent of the alarms)
  d["bdaySig"]["pow"] = sgCfg.pow;
  d["bdayMulti"]["mode"] = cdCfg.multi;  // [MULTI]
  d["bdayMulti"]["pause"] = BD_PAUSE_S[cdCfg.pauseS < BD_PAUSE_N ? cdCfg.pauseS : BD_PAUSE_DEF];  // seconds
  d["ntfOff"] = (uint32_t)xt.ntfOff32;  // [V13 CHANGE 1] was xt.ntfOff (6 bits)
  d["tmr"] = tmrActive ? (int)max(0L, (long)(tmrEnd - millis()) / 1000L) : 0;
  d["pomo"]["work"] = xt.pomoWork;
  d["pomo"]["brk"] = xt.pomoBrk;
  d["pomo"]["lng"] = xt.pomoLng;
  d["tflash"] = xt.tmrFlash;  // [V33]
  d["ttxt"] = (const char*)tdCfg.txt;  // [V33]
  d["tsig"]["snd"] = tsCfg.snd;  // [V213]
  d["tsig"]["vib"] = tsCfg.vib;
  d["tsig"]["vol"] = tsCfg.vol;
  d["tsig"]["pow"] = tsCfg.pow;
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
  ia["night"] = al2.rsv[AL2_NIGHT_A];  // [V187]
  ia["man"] = al2.rsv[AL2_MANUAL];  // [V188]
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

static bool ctEqual(const char* a, const char* b) {  // [V64] constant-time comparison of two texts
  const size_t la = strlen(a), lb = strlen(b);
  uint8_t d = (la != lb) ? 1 : 0;
  for (size_t i = 0; i < la; i++) d |= (uint8_t)(a[i] ^ (i < lb ? b[i] : 0));
  return d == 0;
}

void handleApiExtrasPost() {
  JsonDocument d;
  if (deserializeJson(d, server.arg("plain"))) return sendError(400, "invalid JSON");
  bool restart = false;
  int bdayCount = -1;
  if (!d["pinCheck"].isNull()) {  // [PIN] the web page asks whether a code is right (the code never leaves the clock); answers only this, nothing else is saved
    if (pnLockUntil && (long)(millis() - pnLockUntil) < 0) return sendError(429, "pin locked");
    pnLockUntil = 0;
    String c = d["pinCheck"] | "";
    bool good = pnCfg.pin[0] == 0 || ctEqual(c.c_str(), pnCfg.pin);
    if (good) pnFails = 0;
    else if (++pnFails >= PN_MAX_FAILS) { pnFails = 0; pnLockUntil = millis() + PN_LOCK_MS; if (!pnLockUntil) pnLockUntil = 1; }
    JsonDocument r;
    r["ok"] = true;
    r["valid"] = good;
    return sendJson(200, r);
  }
  if (!d["pin"].isNull()) {  // [PIN] set / change / remove the code: "" = remove. An existing code needs the current one (pinOld), like the update password
    String p = d["pin"] | "";
    bool digits = p.length() == 0 || p.length() == 4;
    for (size_t i = 0; i < p.length() && digits; i++) if (p[i] < '0' || p[i] > '9') digits = false;
    if (!digits) return sendError(400, "pin");
    if (strcmp(p.c_str(), pnCfg.pin) != 0) {
      if (pnCfg.pin[0]) {
        if (pnLockUntil && (long)(millis() - pnLockUntil) < 0) return sendError(429, "pin locked");
        pnLockUntil = 0;
        String old = d["pinOld"] | "";
        if (!ctEqual(old.c_str(), pnCfg.pin)) {
          if (++pnFails >= PN_MAX_FAILS) { pnFails = 0; pnLockUntil = millis() + PN_LOCK_MS; if (!pnLockUntil) pnLockUntil = 1; }
          return sendError(403, "old pin");
        }
        pnFails = 0;
      }
      memset(pnCfg.pin, 0, sizeof(pnCfg.pin));
      strncpy(pnCfg.pin, p.c_str(), 4);
      pnWrite();
    }
  }
  if (!d["pass"].isNull()) {
    String p = d["pass"] | "";
    if (p.length() > 32) return sendError(400, "pass");
    if (strcmp(p.c_str(), xt.pass) != 0) {
      // [V64] the web page asks for nothing, so CHANGING or REMOVING an existing password needs the current one (otherwise anyone on the WiFi could replace it and then use the update on port 2022)
      if (xt.pass[0]) {
        String old = d["passOld"] | "";
        if (!ctEqual(old.c_str(), xt.pass)) return sendError(403, "old password");
      }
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
  if (!d["tsig"].isNull()) {  // [V213] sound + vibration of the end of the timer
    JsonObject g = d["tsig"];
    tsCfg.snd = (uint8_t)constrain((int)(g["snd"] | (int)tsCfg.snd), 0, AL_SND_MAX);
    tsCfg.vib = (uint8_t)constrain((int)(g["vib"] | (int)tsCfg.vib), 0, (int)VB_NPAT);
    tsCfg.vol = (uint8_t)constrain((int)(g["vol"] | (int)tsCfg.vol), 5, 100);
    tsCfg.pow = (uint8_t)constrain((int)(g["pow"] | (int)tsCfg.pow), 10, 100);
    tsWrite();
  }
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
      if (!aIn["man"].isNull()) al2.rsv[AL2_MANUAL] = (aIn["man"] | 0) ? 1 : 0;  // [V188]
      if (!aIn["night"].isNull()) al2.rsv[AL2_NIGHT_A] = (aIn["night"] | 0) ? 1 : 0;  // [V187]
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
    uint16_t sgOff = 0;   // [V82] bit n = entry n without sound
    uint16_t sgVOff = 0;  // [V83] bit n = entry n without vibration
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
      if (o["c"] | 0) cdMask |= (uint16_t)(1U << n);  // [FIX] [V63] special dates and birthdays
      if (!(o["s"] | 1)) sgOff |= (uint16_t)(1U << n);  // [V82] "s": 1 = sound on (default), 0 = off
      if (!(o["v"] | 1)) sgVOff |= (uint16_t)(1U << n);  // [V83] "v": 1 = vibration on (default), 0 = off
      n++;
    }
    bdayCount = n;
    cdCfg.mask = cdMask;  // [FIX] countdown of the birthdays
    if (sgCfg.offMask != sgOff || sgCfg.vOffMask != sgVOff) { sgCfg.offMask = sgOff; sgCfg.vOffMask = sgVOff; sgWrite(); }  // [V82] [V83]
    cdCfg.dFrom = (uint8_t)constrain((int)(b["from"] | (int)cdCfg.dFrom), 0, 23);  // [V58] windows
    cdCfg.dTo = (uint8_t)constrain((int)(b["to"] | (int)cdCfg.dTo), 0, 24);
    if (!b["cd"].isNull()) {
      cdCfg.on = (b["cd"]["on"] | 0) ? 1 : 0;
      cdCfg.within = (uint16_t)constrain((int)(b["cd"]["within"] | 30), 1, 366);
      cdCfg.every = (uint16_t)constrain((int)(b["cd"]["every"] | 120), 15, 1440);
      cdCfg.cFrom = (uint8_t)constrain((int)(b["cd"]["from"] | (int)cdCfg.cFrom), 0, 23);
      cdCfg.cTo = (uint8_t)constrain((int)(b["cd"]["to"] | (int)cdCfg.cTo), 0, 24);
    }
    if (!b["multi"].isNull()) {  // [MULTI] several texts at the same time
      cdCfg.multi = (b["multi"]["mode"] | 0) ? 1 : 0;
      cdCfg.pauseS = bdPauseIdx(b["multi"]["pause"] | (int)BD_PAUSE_S[cdCfg.pauseS < BD_PAUSE_N ? cdCfg.pauseS : BD_PAUSE_DEF]);  // seconds -> index
      cdCfg.ext2 = 0x59;
    }
    if (!b["sig"].isNull()) {  // [V82] sound + vibration of the message of the day and of the countdown
      JsonObject g = b["sig"];
      sgCfg.bd = (uint8_t)constrain((int)(g["bd"] | (int)sgCfg.bd), 0, AL_SND_MAX);
      sgCfg.sd = (uint8_t)constrain((int)(g["sd"] | (int)sgCfg.sd), 0, AL_SND_MAX);
      sgCfg.dv = (uint8_t)constrain((int)(g["dv"] | (int)sgCfg.dv), 0, (int)VB_NPAT);
      sgCfg.cs = (uint8_t)constrain((int)(g["cs"] | (int)sgCfg.cs), 0, AL_SND_MAX);
      sgCfg.cv = (uint8_t)constrain((int)(g["cv"] | (int)sgCfg.cv), 0, (int)VB_NPAT);
      sgCfg.sv = (uint8_t)constrain((int)(g["sv"] | (int)sgCfg.sv), 0, (int)VB_NPAT);  // [V83]
      sgCfg.sOff = (g["sOn"] | (sgCfg.sOff ? 0 : 1)) ? 0 : 1;  // [V83] switches (the page sends 1 = on / 0 = off)
      sgCfg.vOff = (g["vOn"] | (sgCfg.vOff ? 0 : 1)) ? 0 : 1;
      sgCfg.vol = (uint8_t)constrain((int)(g["vol"] | (int)sgCfg.vol), 5, 100);  // [V82] own volume / strength
      sgCfg.pow = (uint8_t)constrain((int)(g["pow"] | (int)sgCfg.pow), 10, 100);
      sgWrite();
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
  JsonDocument d;  // [NTFX] every parameter can be given in the URL or in a JSON body; the URL wins
  const bool js = server.arg("plain").length() && !deserializeJson(d, server.arg("plain"));
  auto A = [&](const char* k) -> String {
    if (server.hasArg(k)) return server.arg(k);
    if (js && !d[k].isNull()) {
      if (d[k].is<JsonArray>()) {
        String o;
        for (JsonVariant v : d[k].as<JsonArray>()) {
          if (o.length()) o += ',';
          o += v.as<String>();
        }
        return o;
      }
      return d[k].as<String>();
    }
    return String();
  };
  String type = A("type"), text = A("text");
  if (!text.length()) text = A("msg");
  type.toLowerCase();
  if (type == "clear" || type == "callend") {
    ntfClear = true;
    String all = A("all");
    if (all == "1" || all == "true") ntfQn = 0;  // [NTFX] also forget what still waits in the queue
    return sendOk();
  }
  String urg = A("urgent");
  urg.toLowerCase();
  String ngt = A("night");
  ngt.toLowerCase();
  if (ngt == "skip" && !(urg == "1" || urg == "true") && nightTimeNow()) {  // [NTFX] quiet hours: not shown (urgent=1 shows it anyway)
    JsonDocument sk;
    sk["ok"] = true;
    sk["skipped"] = "night";
    return sendJson(200, sk);
  }
  NtfItem it;
  it.type = type;
  it.text = ntfClean(text, 60);
  const String wl = A("word") + "," + A("words");
  it.nWords = ntfParseWords(wl, it.words);
  const String c = A("color");
  it.color = 0;
  it.hasColor = c.length() && ntfParseColor(c, it.color);
  const int sp = A("speed").toInt();
  it.speed = sp > 0 ? (int16_t)constrain(sp, 15, 250) : 0;
  it.repeat = (uint8_t)constrain(A("repeat").toInt(), 1, 5);
  const String h = A("hold");
  it.holdS = (uint8_t)constrain(h.length() ? (int)h.toInt() : 2, 0, 30);
  String fx = A("fx");
  fx.toLowerCase();
  it.fx = (fx == "blink") ? 1 : (fx == "pulse") ? 2 : 0;
  it.stayMin = (uint8_t)constrain(A("stay").toInt(), 0, 60);
  String ic = A("icon");
  ic.toLowerCase();
  it.icon = ic.length() ? !(ic == "0" || ic == "false" || ic == "off" || ic == "no") : !(!type.length() && it.nWords > 0);
  String tg = A("tag");
  it.tag = "";
  for (unsigned i = 0; i < tg.length() && it.tag.length() < 8; i++) if (isalnum((unsigned char)tg[i])) it.tag += (char)tolower((unsigned char)tg[i]);
  it.sndI = (uint8_t)constrain(A("sound").toInt(), 0, 10);
  it.vibI = (uint8_t)constrain(A("vib").toInt(), 0, VB_NPAT);
  it.stamp = millis();
  if (wl.length() > 1 && !it.nWords && !it.text.length() && !type.length()) return sendError(400, "word");  // only unknown words: nothing to show
  String pr = A("prio");
  pr.toLowerCase();
  ntfNew = it;
  ntfPush(pr == "1" || pr == "true");
  JsonDocument r;
  r["ok"] = true;
  r["queued"] = ntfQn;
  r["words"] = it.nWords;
  if (it.tag.length()) r["tag"] = it.tag;
  sendJson(200, r);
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
    if (tmrEnding) { tmrCancel = true; animAbortReq = true; }  // [V213] ends the signal and the end text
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
  testTempOv = NAN;  // [V80]
  testHumOv = NAN;
  testPressOv = NAN;  // [V99]
  testTempRef = testHumRef = testPressRef = NAN;  // [V167]
  triggerShowSunNow = false;  // [V54]
  triggerShowPressNow = false;  // [V99]
  triggerShowCusNow = false;
  triggerShowMsgNow = false;  // [V71]
  btnInfoReq = false;  // [BTNINFO]
  triggerEmojiNow = -1;
  triggerGreetNow = 0;
  triggerNyCdNow = 0;  // [V85]
  bdayTriggerNow = -1;
  if (endTimedTests) {
    fesTestUntil = 0;
    xmasTestUntil = 0;
    halTestUntil = 0;  // [V175]
    blinkTestUntil = 0;  // [V80]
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
      bdayLiveC = (d["c"] | 0) ? 1 : 0;  // [V63] birthdays too
      bdayLiveS = (d["s"] | 1) ? 1 : 0;  // [V82] sound of the card (1 = on)
      bdayLiveV = (d["v"] | 1) ? 1 : 0;  // [V83] vibration of the card (1 = on)
      bdayLiveName = String((const char*)(d["n"] | ""));
      sgLiveUse = false;
      if (!d["sig"].isNull()) {  // [V82] sound / vibration as set on the page (nothing saved)
        JsonObject g = d["sig"];
        sgLive = sgCfg;
        sgLive.bd = (uint8_t)constrain((int)(g["bd"] | (int)sgCfg.bd), 0, AL_SND_MAX);
        sgLive.sd = (uint8_t)constrain((int)(g["sd"] | (int)sgCfg.sd), 0, AL_SND_MAX);
        sgLive.dv = (uint8_t)constrain((int)(g["dv"] | (int)sgCfg.dv), 0, (int)VB_NPAT);
        sgLive.cs = (uint8_t)constrain((int)(g["cs"] | (int)sgCfg.cs), 0, AL_SND_MAX);
        sgLive.cv = (uint8_t)constrain((int)(g["cv"] | (int)sgCfg.cv), 0, (int)VB_NPAT);
        sgLive.sv = (uint8_t)constrain((int)(g["sv"] | (int)sgCfg.sv), 0, (int)VB_NPAT);  // [V83]
        sgLive.sOff = (g["sOn"] | (sgCfg.sOff ? 0 : 1)) ? 0 : 1;  // [V82] the test follows the switches on screen too
        sgLive.vOff = (g["vOn"] | (sgCfg.vOff ? 0 : 1)) ? 0 : 1;
        sgLive.vol = (uint8_t)constrain((int)(g["vol"] | (int)sgCfg.vol), 5, 100);
        sgLive.pow = (uint8_t)constrain((int)(g["pow"] | (int)sgCfg.pow), 10, 100);
        sgLiveUse = true;
      }
      if (bdayLiveName.length()) bdayLiveReq = true;
      if (!bdayLiveReq) sgLiveUse = false;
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


// [BTNINFO] shows the next information asked by the push button (date, temperature, humidity, pressure, sunrise / sunset), skips the ones that cannot be shown.
// The timer of the shown screen is restarted, like the "Show now" buttons of the web page.
void btnInfoShow() {
  for (uint8_t guard = 0; guard < 20; guard++) {   // [BTNINFO] a new press during the text = next information at once, WITHOUT going back to the time in between
    bool shown = false;
    for (uint8_t n = 0; n < 5 && !shown; n++) {
      const uint8_t k = BTN_INFO_ORDER[(btnInfoNext + n) % 5];
      bool ok = false;
      if ((k == 1 || k == 2) && !sensorAvailable()) continue;
      if (k == 3 && !pressureAvailable()) continue;
      if (k == 4 && !sunLocationSet()) continue;
      btnInfoNext = (uint8_t)(((btnInfoNext + n) % 5 + 1) % 5);
      btnInfoRun = true;
      if (k == 0) { showCurrentDate(); ok = true; nextDateShowMillis = millis() + (unsigned long)max(showDateIntervalSec, 5) * 1000UL; }
      else if (k == 1) { ok = showCurrentTemp(); nextTempShowMillis = millis() + (unsigned long)max(showTempIntervalSec, 5) * 1000UL; }
      else if (k == 2) { ok = showCurrentHumidity(); nextHumidityShowMillis = millis() + (unsigned long)max(showHumidityIntervalSec, 5) * 1000UL; }
      else if (k == 3) { ok = showCurrentPressure(); nextPressShowMillis = millis() + (unsigned long)max((int)prCfg.interval, 5) * 1000UL; }
      else { showCurrentSun(); ok = true; nextSunShowMillis = millis() + (unsigned long)max((int)ssCfg.interval, 5) * 1000UL; }
      btnInfoRun = false;
      shown = ok;   // a sensor that did not answer: the next one is tried
    }
    if (!shown) break;
    if (btnInfoReq && millis() - btnInfoReqT < 2000UL) {  // the button was pressed while the text ran: go on with the next one
      btnInfoReq = false;
      animAbortReq = false;
      continue;
    }
    break;
  }
  btnInfoNext = 0;  // the time is back (the text ended without a new press): the next press starts again with the temperature
}

void ShowTheTime() {
  animAbortReq = false;  // [V37] stale stop request from between two passes
  if (xtFrontTick()) return;  // [V7] notification / timer countdown
  ambReady = false;
  fesReady = false;  // [V33]
  bfReady = false;   // [V81]
  if (otaPreDone && millis() - otaPreMs < 120000UL) return;  // [V73] local update announced (text shown): the clock stays dark until the file arrives
  // Date / temperature / humidity are each shown on their own timer (millis() based, ">=" comparison), so a screen is never
  // skipped even though every animation blocks the loop for several seconds.
  if (!autoShowInit) resetAutoShowTimers();

  // [V80+] Hourly blink running (first 10 s of the hour, or its test): the other displays (date, temperature, humidity, sun, texts, emojis, greetings) WAIT until it is over,
  // otherwise they scroll one after the other at the full hour and the blink is never seen. Their timers are not touched: whatever is due starts right after the blink.
  bool hbk = false;
  { int bs; uint8_t br, bg, bb; hbk = hourBlinkNow(bs, br, bg, bb); }

  if (!hbk && showDate && (long)(millis() - nextDateShowMillis) >= 0) {
    nextDateShowMillis = nextAutoShow(nextDateShowMillis, showDateIntervalSec);  // [V3 CHANGE 3] set BEFORE the animation
    showCurrentDate();
  }
  if (!hbk && showTemp && (long)(millis() - nextTempShowMillis) >= 0) {
    nextTempShowMillis = nextAutoShow(nextTempShowMillis, showTempIntervalSec);
    if (!showCurrentTemp()) nextTempShowMillis = millis() + 10000UL;  // [V3 CHANGE 1] sensor not ready: retry in 10 s
  }
  if (!hbk && showHumidity && (long)(millis() - nextHumidityShowMillis) >= 0) {
    nextHumidityShowMillis = nextAutoShow(nextHumidityShowMillis, showHumidityIntervalSec);
    if (!showCurrentHumidity()) nextHumidityShowMillis = millis() + 10000UL;  // [V3 CHANGE 1] sensor not ready: retry in 10 s
  }
  if (!hbk && ssCfg.on && (long)(millis() - nextSunShowMillis) >= 0) {  // [V54] sunrise / sunset (nothing is shown while no location is set)
    nextSunShowMillis = nextAutoShow(nextSunShowMillis, ssCfg.interval);
    showCurrentSun();
  }
  // [V157] histTick() (history of the dashboard graph) now runs in loop(): here it was never reached while the display is off at night (ShowTheTime() is not called then)
  if (!hbk && prCfg.on && (long)(millis() - nextPressShowMillis) >= 0) {  // [V99] air pressure
    nextPressShowMillis = nextAutoShow(nextPressShowMillis, prCfg.interval);
    if (!showCurrentPressure()) nextPressShowMillis = millis() + 60000UL;  // no sensor (yet): nothing is shown, look again in 1 minute
  }
  if (!hbk) sunRealTick();  // sunrise / sunset at the real time (option "real"); 2-minute window, so a wait of 10 s loses nothing

  // [V14 CHANGE 1] interval text:
  if (!hbk && xt.cusOn && (long)(millis() - nextCusShowMillis) >= 0) {
    nextCusShowMillis = nextAutoShow(nextCusShowMillis, xt.cusInt);
    showCustomText();
  }
  if (triggerShowCusNow) {
    animAbortReq = false;  // [V37]
    triggerShowCusNow = false;
    showCustomText();
    nextCusShowMillis = millis() + (unsigned long)max((int)xt.cusInt, 30) * 1000UL;
  }
  if (triggerShowMsgNow) {  // [V71]
    animAbortReq = false;
    triggerShowMsgNow = false;
    showTestMessage();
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
  if (triggerShowPressNow) {  // [V99]
    animAbortReq = false;
    triggerShowPressNow = false;
    showCurrentPressure();
    nextPressShowMillis = millis() + (unsigned long)max((int)prCfg.interval, 5) * 1000UL;
  }
  if (btnInfoReq) {  // [BTNINFO] push button: next information
    btnInfoReq = false;
    if (millis() - btnInfoReqT < 2000UL && !hbk) {
      animAbortReq = false;
      btnInfoShow();
    }
  }

  // [V5] Emojis, Christmas / New Year greetings, RTC trim:
  if (!hbk && fx.emojiOn && (long)(millis() - nextEmojiShowMillis) >= 0) {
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
    const int trig = triggerGreetNow;
    triggerGreetNow = 0;
    const int kind = trig & 0x0F;
    const bool own = (trig & 0x10) != 0;  // [V182] test of the repetition of the day: only the language of the clock
    showGreetingSnd(kind, fgCfg.sOn || fgCfg.vOn, own);  // [V85] the test plays the saved sound / vibration
  }
  animAbortReq = false;  // [V37] a stop request without a new animation (f.e. test of snow / colour) ends here
  if (triggerNyCdNow) {  // [V85] test of the New Year countdown. [V88] 15 seconds; mode 2: the New Year greeting (with the saved sound / vibration) follows at once, like at midnight
    const uint8_t nyMode = triggerNyCdNow;
    animAbortReq = false;
    triggerNyCdNow = 0;
    nyCountdownRun(nyMode == 3 ? 59 : 15);  // [V94] mode 3 = the FINAL countdown: 59 s like at midnight (the sound ends with it), then the greeting
    if (nyMode >= 2 && !animAbortReq) showGreetingSnd(2, fgCfg.sOn || fgCfg.vOn);
    animAbortReq = false;
  }
  if (!hbk) nyCountdownTick();  // [V85] 31.12. 23:59: the last seconds as digits, ends at midnight (the greeting follows)
  if (!hbk) greetTick();  // slot based: starts right after the blink
  bdayTick();  // [V7] birthdays / special dates
  // [DESACTIVE] rtcTrimTick();

  showCurrentTime();
  showDCW();
  bfReady = (bfN > 0);  // [V81] the hour word of this picture can be animated live (fade / wave / rainbow)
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

// [V79e] dayStart / dayEnd are the day times of the weekday IN MINUTES after midnight: day brightness from dayStart (included) to dayEnd (excluded).
// With sunrise and sunset switched on, the darker setting wins: the day starts at the later of the sunrise and the morning time
// and ends at the earlier of the sunset and the evening time (so the clock is not bright at 5 o'clock in the summer).
bool isDayTime(int dayStart, int dayEnd) {
  int now = iHour * 60 + iMinute;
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

// The day times of today's weekday in MINUTES (iWeekDay: 0 = Sunday, the record is Monday first):
void nightTimesToday(int& dayStart, int& dayEnd) {
  int d = (constrain(iWeekDay, 0, 6) + 6) % 7;
  dayStart = nmCfg.s[d];
  dayEnd = nmCfg.e[d];
}

// true while the night mode applies right now (night mode switched on and outside the day times of today):
bool nightTimeNow() {
  if (!displayoff || !timeValid) return false;
  int dayStart, dayEnd;
  nightTimesToday(dayStart, dayEnd);
  return !isDayTime(dayStart, dayEnd);
}

// Brightness the clock uses right now: day brightness; during the night times of the night mode the night brightness,
// or 0 if the night mode switches the display off (the lamp mode uses the night brightness also then):
int brightnessNow() {
  if (!nightTimeNow()) return curIntensity();
  if (lampMode || useNightLEDs == -1) return curIntensityNight();
  return 0;
}

// [V115] Night mode "display off": the greetings are a choice of the user, so they light the display anyway, but only in their first 15 minutes (00:00 - 00:14, like the 2-minute rhythm
// of the day) and, for the New Year, in the countdown of 23:59. Everything else (texts, birthdays, notifications, timer ...) stays off with the display, as before.
// Brightness = the night brightness; NightModeActive keeps lumTick() / the ping function from changing it meanwhile.
void nightWakeTick() {
  if (!timeValid) return;
  const bool cdWin = fgCfg.cd && iMonth == 12 && iDay == 31 && iHour == 23 && iMinute == 59;
  const bool grWin = fx.greetOn && greetKindToday() != 0 && iHour == 0 && iMinute < 15;
  if (!cdWin && !grWin) return;
  const bool oldNight = NightModeActive;
  NightModeActive = true;
  pixels.setBrightness(curIntensityNight());
  if (cdWin) nyCountdownTick();  // at midnight it returns: the greeting follows at once (time = 00:00 now)
  if (fx.greetOn && greetKindToday() != 0 && iHour == 0 && iMinute < 15) greetTick();  // slot based, like by day
  NightModeActive = oldNight;
  dunkel();  // back to the dark display
}

// [V186] Night mode "display off": the push button shows the TIME for the pause time of the scrolling texts (txt.holdMs) at the night brightness.
// Only the time is drawn (like the end of ShowTheTime(), without date / temperature / texts). NightModeActive stays true while it shows, so that the
// light sensor / ping function do not change the brightness; it is reset when the time is over.
bool nightPeekActive() {
  return nightPeekUntil != 0 && (long)(millis() - nightPeekUntil) < 0;
}

void nightPeekShow() {
  NightModeActive = true;
  pixels.setBrightness(curIntensityNight());
  animAbortReq = false;
  ambReady = false;
  fesReady = false;
  bfReady = false;
  showCurrentTime();
  showDCW();
  bfReady = (bfN > 0);
  alIndicator();
}

void alNightIndicator();  // [V187] defined with the other A / R functions

void DayNightMode(int dayStart, int dayEnd) {
  if (isDayTime(dayStart, dayEnd)) {
    pixels.setBrightness(curIntensity());  // Day brightness
    NightModeActive = false;
    nightPeekReq = false;
    nightPeekUntil = 0;
    ShowTheTime();
  } else {
    if (useNightLEDs == -1) {
      pixels.setBrightness(curIntensityNight());  // Night brightness
      NightModeActive = true;
      nightPeekReq = false;
      nightPeekUntil = 0;
      ShowTheTime();
    } else {
      if (nightPeekReq) {  // [V186] push button: the time shows for the pause time of the texts, counted from the first picture
        nightPeekReq = false;
        nightPeekUntil = (millis() + (unsigned long)txt.holdMs) | 1UL;
      }
      if (nightPeekActive()) {
        nightWakeTick();  // [V115] a greeting / countdown still runs (it clears the picture at its end)
        nightPeekShow();
      } else {
        if (nightPeekUntil) {  // the time is over: dark again
          nightPeekUntil = 0;
          NightModeActive = false;
        }
        dunkel();
        nightWakeTick();  // [V115] greetings / New Year countdown wake the display
        alNightIndicator();  // [V187] option: the A stays lit, very dim
      }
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
    rtcDsFound = rtc.begin();    // [V97] DS3231 (0x68) and PCF8563 (0x51) are looked for separately: none, one or both can be connected
    rtcPcfFound = rtcP.begin();
    if (rtcDsFound || rtcPcfFound) {
      rtcStarted = -1;
      useRTC = 1;
      Serial.println(rtcDsFound && rtcPcfFound ? F("RTC found: DS3231 + PCF8563 (the DS3231 is read first)") : rtcDsFound ? F("RTC found: DS3231") : F("RTC found: PCF8563"));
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
  if (!on) pixels.ovlClear();  // [V187] also removes the night A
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
  histSaveNow();  // [V224] history of the graph saved before the restart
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
    histSaveNow();  // [V224]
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
  histSaveNow();  // [V224]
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
  if (!al2.rsv[AL2_MANUAL]) {  // [V188] automatic: relative to the clock brightness. Max = like the letters, min of the fade = night value (sensor: MIN), at most 30 % so that it still breathes
    const float k = pixels.outFactor();
    mx = 1.0f;
    mn = k > 0.0f ? min(((float)curIntensityNight() + 1.0f) / 256.0f / k, 0.3f) : 0.3f;
  }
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

void alOvlWord(const FrWord& w, float f, float peak = 0.0f) {  // lights a word / letter as overlay LEDs with the factor f (0..1). [V187] peak > 0: f is ignored, the strongest channel gets this value (0..255)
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
  if (peak > 0.0f) {
    const uint32_t m = max((c >> 16) & 255, max((c >> 8) & 255, c & 255));
    f = m ? peak / (float)m : 0.0f;
  }
  const float r = ((c >> 16) & 255) * f, g = ((c >> 8) & 255) * f, b = (c & 255) * f;
  for (int col = w.c0; col <= w.c1; col++)
    pixels.ovlSet(physLED(legacyLedIdx(FR_LED(w.row, col))), r, g, b);
}

// [V219] true = night mode "display off" right now
bool alNightOff() { return displayoff && useNightLEDs != -1 && nightTimeNow(); }

void alDrawIndicators() {
  pixels.ovlClear();
  const bool noR = alNightOff();  // [V219] no reminder letter at night (the button shows the time)
  pixels.ovlFollow = !al2.rsv[AL2_MANUAL];  // [V188]
  const bool snz = (alSnoozeIdx >= 0);
  const bool remS = snz && (alSnoozeIdx < alCfg.n && alCfg.e[alSnoozeIdx].kind == 1);
  // [V46] dither only while fading (not for steady / blinking); during a snooze also while the OTHER (armed, not snoozed) letter fades
  pixels.ovlDither = (al2.aMode == 1 && (!snz || (!al2.indOff && alArmedKind(remS ? 0 : 1))));
  const float f = alAFactor();
  if (snz) {  // [V36] an entry waits for the end of its snooze: a snoozed ALARM blinks the A, a snoozed REMINDER blinks the R (the other letter keeps its look, if armed)
    const bool rem = remS;
    const float st = alAFactor(false);  // [V46] was the steady maximum: with the FADE mode the other letter jumped to "steady" during a snooze, now it keeps fading
    if ((alArmedKind(0) && !al2.indOff) || !rem) alOvlWord(frW(W_ALARM_A), rem ? st : f);   // [FORK] indOff: only the letter of the snoozed entry blinks, the steady one is hidden
    if (!noR && ((alArmedKind(1) && !al2.indOff) || rem)) alOvlWord(frW(W_RAPPEL_R), rem ? f : st);
    return;
  }
  if (al2.indOff) return;  // [FORK] A / R of armed alarms / reminders switched off
  if (alArmedKind(0)) alOvlWord(frW(W_ALARM_A), f);   // A = alarm armed
  if (!noR && alArmedKind(1)) alOvlWord(frW(W_RAPPEL_R), f);  // R = reminder armed
}

// [V187] Night mode "display off" (16 x 16 plate): the A alone stays lit, very dim (as at clock brightness 1), while an ALARM is armed or snoozed; own switch,
// independent of the "show the A / R" switch. [V220] Armed = steady, snoozed = BLINKING 0 / 1. Never a fade. Reminders: nothing at night.
// Nothing while the LEDs are switched off by hand / by the ping monitor.
void alNightIndicator() {
  if (!al2.rsv[AL2_NIGHT_A] || !plate16() || !LEDsON || !RESTmanLEDsON) return;
  const bool snzA = alSnoozeIdx >= 0 && alSnoozeIdx < alCfg.n && alCfg.e[alSnoozeIdx].kind == 0;
  if (!alArmedKind(0) && !snzA) return;
  const bool dark = snzA && ((millis() / 500UL) % 2UL != 0);
  const FrWord w = frW(W_ALARM_A);
  pixels.ovlClear();
  pixels.ovlDither = false;
  alOvlWord(w, 0.0f, dark ? 0.0f : AL_NIGHT_PEAK);
  for (int col = w.c0; col <= w.c1; col++) setPx(legacyLedIdx(FR_LED(w.row, col)), 0);  // the buffer stays dark, only the overlay lights the LED
  pixels.ovlNight = true;
}

void alIndicator() {  // 16 x 16 plate: A / R (or the snooze words), called after the clock has been drawn
  if (!plate16()) return;
  alIndReady = true;
  if (!alArmedKind(0) && !alArmedKind(1) && alSnoozeIdx < 0) return;
  if (al2.indOff && alSnoozeIdx < 0) return;  // [FORK] indicators switched off (only the snooze blinking is still shown)
  alDrawIndicators();
}

void alIndTick() {  // called from serviceDelay(): fade / blink of the A / R / words while loop() waits (the buffer then holds the complete picture of the clock)
  if (pixels.ovlNight) {  // [V220] dark display of the night mode with the night A: blinking while snoozed
    if (!lumLive || playActive || alRing >= 0 || !LEDsON || !RESTmanLEDsON || alSnoozeIdx < 0) return;
    static unsigned long lastN = 0;
    if (millis() - lastN < 100UL) return;
    lastN = millis();
    alNightIndicator();
    showLimited();
    return;
  }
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
// [V84c] EIGHT RHYTHMS for the ACTIVE (classic) buzzer (values 28..35), 16 steps of 125 ms (Hz, 0 = silence); a PASSIVE buzzer plays the same rhythm on 2400 Hz.
static const uint16_t AL_SND4[8][16] = {
  { 2400, 2400, 2400, 2400, 0, 0, 0, 0, 2400, 2400, 2400, 2400, 0, 0, 0, 0 },                      // 28: slow pulses
  { 2400, 0, 2400, 0, 2400, 0, 2400, 0, 2400, 0, 2400, 0, 0, 0, 0, 0 },                            // 29: burst
  { 2400, 0, 2400, 2400, 2400, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                  // 30: short - long
  { 2400, 0, 2400, 0, 2400, 0, 0, 0, 2400, 0, 2400, 0, 2400, 0, 0, 0 },                            // 31: two triples
  { 2400, 2400, 0, 2400, 2400, 2400, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                               // 32: heartbeat
  { 2400, 0, 0, 0, 2400, 0, 0, 2400, 0, 2400, 0, 2400, 0, 2400, 2400, 0 },                         // 33: acceleration
  { 2400, 2400, 2400, 2400, 2400, 2400, 2400, 2400, 0, 0, 0, 0, 0, 0, 0, 0 },                      // 34: long beep
  { 2400, 0, 0, 2400, 2400, 2400, 0, 0, 2400, 0, 0, 2400, 2400, 2400, 0, 0 }                       // 35: short / long alternating
};
// [V84] TEN NOTIFICATION SOUNDS (values 15..24), 16 steps of 125 ms (Hz, 0 = silence): short, the rest of the 2 s cycle is silent. ACTIVE buzzer: on / off rhythm only.
static const uint16_t AL_SND3[10][16] = {
  { 2349, 2349, 2349, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                      // 15: ding
  { 1568, 1568, 1568, 0, 1175, 1175, 1175, 1175, 0, 0, 0, 0, 0, 0, 0, 0 },                           // 16: ding-dong
  { 2000, 2000, 0, 2000, 2000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                    // 17: double beep
  { 1400, 1000, 700, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                        // 18: droplet
  { 1047, 1047, 0, 1319, 1319, 0, 1568, 1568, 1568, 0, 0, 0, 0, 0, 0, 0 },                           // 19: message (3 notes up)
  { 2637, 0, 3136, 0, 2637, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                       // 20: crystal
  { 784, 784, 784, 0, 659, 659, 659, 659, 0, 0, 0, 0, 0, 0, 0, 0 },                                  // 21: cuckoo
  { 800, 1100, 1500, 1900, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                                     // 22: bubble
  { 1175, 1175, 1568, 1568, 1976, 1976, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },                              // 23: tri-tone
  { 523, 659, 784, 1047, 1319, 1568, 2093, 0, 0, 0, 0, 0, 0, 0, 0, 0 }                               // 24: harp
};
// [V82] Notification signal (birthday / special date / countdown): not an alarm entry, it uses the pseudo index AL_SIG_IDX. sigMel / sigVib = sound / vibration chosen on the web page.
#define AL_SIG_IDX 100
uint8_t sigMel = 4, sigVib = VB_NPAT;
uint8_t sigVol = 100, sigPow = 100;  // [V82] own volume / strength of the notifications (sgCfg.vol / pow), used instead of the ones of the alarms while a notification plays
inline uint8_t alMelOf(int idx) {
  if (idx == AL_SIG_IDX) return sigMel <= AL_SND_MAX ? sigMel : 4;
  return (idx >= 0 && idx < AL_MAX && al2.mel[idx] <= AL_SND_MAX) ? al2.mel[idx] : 0;  // sound of an entry
}
inline uint16_t alMelNote(int mel, int step) { return alBzToneOn ? AL_MEL[mel][step] : AL_RHY[mel][step]; }
// [V57] SOS in Morse code (... --- ...), unit = SOS_UNIT_MS: dot 1, dash 3, gap in a letter 1, gap between letters 3, pause before the repetition 7 (= 34 units of SOS_UNIT_MS = 90 ms, 3.06 s).
// "1" = tone / buzzer on, "0" = silence. ACTIVE buzzer: on / off. PASSIVE buzzer: tone of AL_SOS_HZ (volume setting applies).
#define AL_SND_SOS 13
#define AL_SOS_HZ 2000
static const char AL_SOS[] = "1010100011101110111000101010000000";
// [V82] HAPPY BIRTHDAY (sound 14): {Hz, steps on, steps off} of 125 ms, 85 steps = 10.6 s. ACTIVE buzzer: on / off rhythm only.
#define AL_SND_HB 14
static const HbNote AL_HB[] = {
  { 392, 1, 1 }, { 392, 1, 1 }, { 440, 2, 1 }, { 392, 2, 1 }, { 523, 2, 1 }, { 494, 4, 2 },
  { 392, 1, 1 }, { 392, 1, 1 }, { 440, 2, 1 }, { 392, 2, 1 }, { 587, 2, 1 }, { 523, 4, 2 },
  { 392, 1, 1 }, { 392, 1, 1 }, { 784, 2, 1 }, { 659, 2, 1 }, { 523, 2, 1 }, { 494, 2, 1 }, { 440, 4, 2 },
  { 698, 1, 1 }, { 698, 1, 1 }, { 659, 2, 1 }, { 523, 2, 1 }, { 587, 2, 1 }, { 523, 6, 6 }
};
static int alHbLen() { int n = 0; for (size_t i = 0; i < sizeof(AL_HB) / sizeof(AL_HB[0]); i++) n += AL_HB[i].on + AL_HB[i].off; return n; }
static uint16_t alHbNote(int step) {
  const int n = alHbLen();
  if (step < 0 || step >= n) step = ((step % n) + n) % n;
  for (size_t i = 0; i < sizeof(AL_HB) / sizeof(AL_HB[0]); i++) {
    if (step < AL_HB[i].on) return alBzToneOn ? AL_HB[i].hz : (uint16_t)1;
    step -= AL_HB[i].on;
    if (step < AL_HB[i].off) return 0;
    step -= AL_HB[i].off;
  }
  return 0;
}
// [V84] NOKIA STYLE SOUNDS (25..27), notes {Hz, steps on, steps off} of NK_UNIT_MS = 60 ms. 25 = the well-known Nokia tune (Gran Vals by Francisco Tarrega, public domain), 26 / 27 = ring / message tones in the style of the old phones (written by ear, not a copy). ACTIVE buzzer: on / off rhythm only.
#define AL_SND_NK1 25
#define AL_SND_NK3 27
#define NK_UNIT_MS 60UL
static const HbNote AL_NK1[] = {  // eighth = {on 2, off 1}, quarter = {on 5, off 1}
  { 659, 2, 1 }, { 587, 2, 1 }, { 370, 5, 1 }, { 415, 5, 1 },
  { 554, 2, 1 }, { 494, 2, 1 }, { 294, 5, 1 }, { 330, 5, 1 },
  { 494, 2, 1 }, { 440, 2, 1 }, { 277, 5, 1 }, { 330, 5, 1 },
  { 440, 14, 4 }
};
static const HbNote AL_NK2[] = {  // 26: ring ring (fast trill, twice)
  { 1319, 2, 1 }, { 988, 2, 1 }, { 1319, 2, 1 }, { 988, 2, 1 }, { 1319, 2, 1 }, { 988, 2, 1 }, { 1319, 2, 1 }, { 988, 2, 1 }, { 0, 0, 6 },
  { 1319, 2, 1 }, { 988, 2, 1 }, { 1319, 2, 1 }, { 988, 2, 1 }, { 1319, 2, 1 }, { 988, 2, 1 }, { 1319, 2, 1 }, { 988, 2, 1 }
};
static const HbNote AL_NK3[] = {  // 27: message tone (three short beeps, one longer)
  { 1568, 2, 1 }, { 1568, 2, 1 }, { 1568, 2, 1 }, { 2093, 6, 2 }
};
static const HbNote* alSeqTab(int mel, size_t& n) {
  if (mel == AL_SND_NK1) { n = sizeof(AL_NK1) / sizeof(AL_NK1[0]); return AL_NK1; }
  if (mel == AL_SND_NK1 + 1) { n = sizeof(AL_NK2) / sizeof(AL_NK2[0]); return AL_NK2; }
  n = sizeof(AL_NK3) / sizeof(AL_NK3[0]); return AL_NK3;
}
static int alSeqLen(int mel) { size_t n; const HbNote* t = alSeqTab(mel, n); int l = 0; for (size_t i = 0; i < n; i++) l += t[i].on + t[i].off; return l; }
static uint16_t alSeqNote(int mel, int step) {
  size_t n; const HbNote* t = alSeqTab(mel, n);
  const int len = alSeqLen(mel);
  if (step < 0 || step >= len) step = ((step % len) + len) % len;
  for (size_t i = 0; i < n; i++) {
    if (step < t[i].on) return alBzToneOn ? t[i].hz : (uint16_t)1;
    step -= t[i].on;
    if (step < t[i].off) return 0;
    step -= t[i].off;
  }
  return 0;
}
// [V84d] NOKIA 3310 SOUNDS (36..72): 36..39 = SMS alerts (standard, special = S-M-S in Morse, beep once, ascending = "Connecting People" in Morse), 40..72 = ringtones of the 3310 (the Nokia tune and Ring ring are 25 / 26 above).
// Notes in RTTTL style: duration (1, 2, 4, 8, 16, 32), optional . (dotted) and # (sharp), note a..g or - (rest), octave n (n = 1 -> 4th octave, so b2 = B5 = 1976 Hz). Unit RT_UNIT_MS = 1/32 of a whole note (a 32nd note = 1 unit). ACTIVE buzzer: on / off rhythm only.
#define AL_SND_RT0 36
#define AL_SND_RT1 85          // [V89] last sound of the RTTTL table ([V93] 78 = Toccata and Fugue)
#define AL_SND_TETRIS 73
#define RT_UNIT_MS 30UL
static const char AL_RT0[] PROGMEM = "4b2 4b2";  // 36: SMS_STD
static const char AL_RT1[] PROGMEM = "8b2 8b2 8b2 4.- 4.b2 4.b2 4.- 8b2 8b2 8b2 2-";  // 37: SMS_SPECIAL
static const char AL_RT2[] PROGMEM = "8b2";  // 38: SMS_BEEP
static const char AL_RT3[] PROGMEM = "4.b1 8c2 4.c2 8#c2 4.- 4.#c2 4.d2 4.#d2 4.- 4.#d2 8e2 4.- 4.e2 8f2 4.- 8#f2 4.- 4.#f2 8g2 4.g2 8#g2 4.- 4.a2 4.- 8a2 8#a2 4.- 4.#a2 8b2 4.- 4.c3 4.c3 8#c3 2.- 8#c3 4.d3 4.#d3 8#d3 4.- 8e3 4.- 4.e3 4.f3 4.#f3 4.- 8#f3 4.g3 4.g3 8#g3 4.- 8a3 4.a3 8#a3 8#a3 4.- 8b3";  // 39: SMS_ASC
static const char AL_RT4[] PROGMEM = "32g1 32d1 32g1 32d1 32g1 32d1 32g1 32d1 4-";  // 40: Low
static const char AL_RT5[] PROGMEM = "32#c3 32d3 32#c3 32d3 32#c3 32d3 32#c3 32d3 16-";  // 41: Mosquito
static const char AL_RT6[] PROGMEM = "32f2 32e2 32f2 32e2 32f2 32e2 16d2 16c2";  // 42: Bee
static const char AL_RT7[] PROGMEM = "16g3 16e3 16c3 8- 16g3 16e3 16c3 16a3 8g3";  // 43: City bird
static const char AL_RT8[] PROGMEM = "16c3 16b2 16a2 16g2 16f2 16e2 16d2 8c2";  // 44: Hopping down
static const char AL_RT9[] PROGMEM = "8c1 8c2 8c1 8c2 8g1 8c2 8c1 8c2";  // 45: Kick
static const char AL_RT10[] PROGMEM = "8g2 8g2 8e2 8a2 4g2 4e2 8g2 8g2 8e2 2d2";  // 46: Playground
static const char AL_RT11[] PROGMEM = "16c2 16e2 16g2 4c3";  // 47: That's it!
static const char AL_RT12[] PROGMEM = "16c2 16d2 16e2 16g2 16a2 16c3 16a2 16g2 16e2 16d2 4c2";  // 48: Improvisation
static const char AL_RT13[] PROGMEM = "32c1 32d1 32e1 32f1 32g1 32a1 32b1 32c2 32d2 32e2 32f2 8g2";  // 49: Rocket
static const char AL_RT14[] PROGMEM = "16f1 8d1 8- 16f1 8d1 8- 16g1 8e1";  // 50: Frog
static const char AL_RT15[] PROGMEM = "8e2 8d2 4d2 8e2 8d2 4d2 8e2 8d2 4d2 4b2 8- 8b2 8a2 4g2 8g2 8#f2 4e2 8e2 8d2 4c2";  // 51: Mozart 40
static const char AL_RT16[] PROGMEM = "8b2 16d3 16b2 8#f2 16b2 16#f2 8d2 16#f2 16d2 4b1 16#f2 16g2 16e2 16g2 16e2 16#c2 8g2 8#f2";  // 52: Badinerie
static const char AL_RT17[] PROGMEM = "8a2 16b2 16c3 4a2 4a2 8a2 16g2 16a2 8#a2 8a2 8g2 8f2 8e2 8f2 8g2 4c2";  // 53: Toreador
static const char AL_RT18[] PROGMEM = "8c2 8c2 8c2 8a1 4c2 8c2 8d2 8c2 8a1 4g1 8a1 8c2 8d2 4e2 8d2 4c2";  // 54: Matilda
static const char AL_RT19[] PROGMEM = "4c2 4f2 8f2 8g2 8f2 8e2 4d2 4d2 4d2 4g2 8g2 8a2 8g2 8f2 4e2 4c2";  // 55: Merry Xmas
static const char AL_RT20[] PROGMEM = "4c2 4.f2 8f2 4f2 4a2 4.g2 8f2 4g2 4a2 4.f2 8f2 4a2 4c3 2d3";  // 56: Auld lang syne
static const char AL_RT21[] PROGMEM = "8c2 8e2 8g2 8e2 8f2 8a2 8c3 8a2 8g2 8e2 8d2 8f2 8e2 4c2";  // 57: Hurdy-gurdy
static const char AL_RT22[] PROGMEM = "8g2 8a2 8b2 8d3 8b2 8a2 8g2 8e2 8g2 8a2 8b2 8d3 8b2 4g2";  // 58: Barn dance
static const char AL_RT23[] PROGMEM = "4e2 4d2 4c2 4d2 4e2 4e2 2e2 4d2 4d2 2d2 4e2 4g2 2g2";  // 59: Lamb
static const char AL_RT24[] PROGMEM = "8g2 16e2 16g2 8a2 8g2 16e2 16d2 8e2 8g2 8e2 4c2";  // 60: Samba rumble
static const char AL_RT25[] PROGMEM = "8c2 8#d2 8f2 8#f2 4g2 8#a2 4c3 8#a2 8g2 8f2 8#d2 4c2";  // 61: Groovy Blue
static const char AL_RT26[] PROGMEM = "8d2 8a2 8f2 8g2 4a2 8d2 8c2 8#a1 8a1 8g1 8f1 8e1 2d1";  // 62: Attraction
static const char AL_RT27[] PROGMEM = "4e2 4b2 8#g2 8a2 4b2 8#c3 8b2 8a2 8#g2 8#f2 2e2";  // 63: Dawn
static const char AL_RT28[] PROGMEM = "8g2 8c3 8b2 8g2 8a2 4d2";  // 64: Polite
static const char AL_RT29[] PROGMEM = "16g2 16c2 8- 16g2 16c2 8- 16a2 16d2 8- 16a2 16d2";  // 65: Tick tick
static const char AL_RT30[] PROGMEM = "8c2 8g2 8e2 8c3 8g2 8e2 8d2 8a2 8f2 8d3";  // 66: Jumping
static const char AL_RT31[] PROGMEM = "8f2 8a2 8c3 8d3 8c3 8a2 8g2 8#a2 8d3 8c3 8a2 4f2";  // 67: Sunny walks
static const char AL_RT32[] PROGMEM = "8c2 8e2 8g2 8e2 16#f2 16g2 8a2 8g2 16#f2 16g2 8e2 4c2";  // 68: The Buffoon
static const char AL_RT33[] PROGMEM = "4a2 8e2 8c2 8d2 8e2 8f2 8e2 8d2 8c2 8b1 2a1";  // 69: Indifference
static const char AL_RT34[] PROGMEM = "8d2 8f2 4a2 8g2 8f2 4e2 8g2 8f2 8e2 2d2";  // 70: Mangrove
static const char AL_RT35[] PROGMEM = "16g2 16e2 8g2 16g2 16e2 8g2 16f2 16d2 8f2 16e2 16c2 8d2 4c2";  // 71: Knick-knack
static const char AL_RT36[] PROGMEM = "8e2 8g2 8a2 8#a2 8a2 8g2 8e2 8d2 8e2 8g2 4e2";  // 72: Get cool
static const char AL_RT37[] PROGMEM = "4e2 8b1 8c2 4d2 8c2 8b1 4a1 8a1 8c2 4e2 8d2 8c2 4.b1 8c2 4d2 4e2 4c2 4a1 2a1 4- 4.d2 8f2 4a2 8g2 8f2 4.e2 8c2 4e2 8d2 8c2 4b1 8b1 8c2 4d2 4e2 4c2 4a1 2a1 4-";  // 73: Tetris (Korobeiniki), own unit TETRIS_UNIT_MS (quarter note = 400 ms)
#define TETRIS_UNIT_MS 50UL
#define FC_UNIT_MS 64UL     // [V93] 1/8 beat of the MIDI (118 bpm): one beat = 8 units = 512 ms
#define XMAS_UNIT_MS 62UL   // [V93] Merry Xmas: quarter note = 496 ms (about 120 bpm); with the common RT_UNIT_MS (30 ms) it was 250 bpm = far too fast. Raise it to slow the tune down.
#define JB_UNIT_MS 52UL     // [V93] Vive le vent / Jingle Bells: quarter note = 416 ms (about 144 bpm)
#define HW_UNIT_MS 54UL     // [V93] Halloween theme: tempo 140 (quarter note = 8 units of 54 ms)
#define AD_UNIT_MS 41UL     // [V93] Addams Family: 1/12 beat of the MIDI (122 bpm): one beat = 12 units = 492 ms, a triplet eighth = 4 units
#define WW_UNIT_MS 62UL     // [V95] We Wish You a Merry Christmas: 120 bpm, 1 unit = 1/8 of an eighth note... = 60 MIDI ticks (an eighth note = 4 units = 248 ms)
#define JBM_UNIT_MS 75UL    // [V95] Jingle Bells (MIDI): 100 bpm, 1 unit = 15 MIDI ticks = 75 ms (an eighth note = 4 units, a sixteenth = 2)
#define FW_UNIT_MS 20UL     // [V95] fireworks sounds: 1 step = 20 ms (rising whistle, bursts of noise, crackling ticks)
#define TOCC_UNIT_MS 68UL   // [V93] Toccata and Fugue: tempo 110 (quarter note = 544 ms)
// [V94] THE FINAL COUNTDOWN: the WHOLE INTRO of Europe_-_The_Final_Countdown.mid, lead brass (beat 25.5 -> 103 of the MIDI, 118 bpm): the riff 3 times (with the variations of the MIDI; the first of the 4 statements of the MIDI is left out) + the descending run + the long last C#. 497 units of 64 ms = 31.8 s; transposed +12 semitones (C#6 ...), staccato notes of the MIDI played up to the next note. "xN" = N units.
// The countdown starts it inside the right second so that the last note ENDS at midnight.
static const char AL_RT38[] PROGMEM = "x2#c3 x2b2 x6#c3 x2- x10#f2 x10- x2d3 x2#c3 x4d3 x4#c3 x12b2 x8- x2d3 x2#c3 x6d3 x2- x8#f2 x12- x2b2 x2a2 x4b2 x4a2 x4#g2 x4b2 x12a2 x2#c3 x2b2 x8#c3 x10#f2 x10- x2d3 x2#c3 x4d3 x4#c3 x12b2 x8- x2d3 x2#c3 x8d3 x8#f2 x12- x2b2 x2a2 x4b2 x4a2 x4#g2 x4b2 x12a2 x2#c3 x2b2 x8#c3 x10#f2 x10- x2d3 x2#c3 x4d3 x4#c3 x12b2 x8- x2d3 x2#c3 x8d3 x8#f2 x12- x2b2 x2a2 x4b2 x4a2 x4#g2 x4b2 x12a2 x4#g2 x2a2 x12b2 x2a2 x2b2 x6#c3 x4b2 x4a2 x4#g2 x8#f2 x8d3 x14#c3 x2- x6#c3 x6d3 x3#c3 x2b2 x24#c3 ";  // 74: The Final Countdown (Europe), whole intro = 497 units x 64 ms = 31.8 s
// [V93] 75: Vive le vent / Jingle Bells (traditional, public domain): 8 bars of 4/4 (256 units = 13.3 s), ends on the C
static const char AL_RT39[] PROGMEM = "4e2 4e2 2e2 4e2 4e2 2e2 4e2 4g2 4.c2 8d2 1e2 4f2 4f2 4.f2 8f2 4f2 4e2 4e2 8e2 8e2 4e2 4g2 4g2 4f2 2d2 2c2";
// [V93] 76: Halloween theme (John Carpenter): the 10-note motif x 4 (160 units = 8.6 s)
#define HW_RIFF "8#c3 8#f2 8#f2 8#c3 8#f2 8#f2 8#c3 8#f2 8d3 8#f2 "
static const char AL_RT40[] PROGMEM = HW_RIFF HW_RIFF HW_RIFF HW_RIFF;
// [V93] 77: THE ADDAMS FAMILY: bass line of TheAddamsFamily-TheAddamsFamily.mid, first 16 beats (192 units = 7.9 s), transposed +48 semitones (G5 ...). The pauses (x32-, x8-) are where the finger snaps are: see AD_SNAP.
static const char AL_RT41[] PROGMEM = "x4g2 x4a2 x4b2 x4c3 x32- x4a2 x4b2 x4#c3 x4d3 x32- x4a2 x4b2 x4#c3 x4d3 x8- x4a2 x4b2 x4#c3 x4d3 x8- x4g2 x4a2 x4b2 x4c3 x32- ";
// [V93] The FINGER SNAPS (vibration pattern 13): one character per unit (same unit AD_UNIT_MS, same 192 units as the sound 77), '4' = vibrator on ([V94] 8 units = 328 ms, was 2 = 82 ms: longer so they can be felt). Snaps on beats 2, 3, 6, 7, 14, 15 of the MIDI = units 24, 36, 72, 84, 168, 180.
#define AD_SNAP "000000000000000000000000444444440000444444440000000000000000000000000000444444440000444444440000000000000000000000000000000000000000000000000000000000000000000000000000444444440000444444440000"
// [V93] 78: Toccata and Fugue in D minor (J.S. Bach, public domain): the famous opening (48 units = 3.3 s)
static const char AL_RT42[] PROGMEM = "16a2 16g2 2a2 16g2 16f2 16e2 16d2 8#c2 2d2";
// [V95] 79: WE WISH YOU A MERRY CHRISTMAS: the WHOLE of we-wish-you-a-merry-christmas.mid (melody, 120 bpm), transposed +12 semitones (D5 ...). 384 units of 62 ms = 23.8 s. Notes run into each other as in the MIDI (the parser adds a 1-unit gap).
static const char AL_RT43[] PROGMEM = "x8d2 x8g2 x4g2 x4a2 x4g2 x4#f2 x8e2 x8e2 x8e2 x8a2 x4a2 x4b2 x4a2 x4g2 x8#f2 x8d2 x8d2 x8b2 x4b2 x4c3 x4b2 x4a2 x8g2 x8e2 x4d2 x4d2 x8e2 x8a2 x8#f2 x16g2 x8d2 x8g2 x8g2 x8g2 x16#f2 x8#f2 x8g2 x8#f2 x8e2 x16d2 x8a2 x8b2 x4a2 x4a2 x4g2 x4g2 x8d3 x8d2 x4d2 x4d2 x8e2 x8a2 x8#f2 x16g2 ";
// [V95] 80: JINGLE BELLS: clarinet melody of Christmas__jingle_bells.mid (100 bpm) from the first note up to the last note before the tune starts again (about 40 s with the 2.4 s lead-in of the MIDI, 506 units of 75 ms = 38 s), transposed +12 semitones (A4 ...). Staccato notes of the MIDI = note + rest (xN note, xN-).
static const char AL_RT44[] PROGMEM = "x3a1 x1- x3#f2 x1- x3e2 x1- x3d2 x1- x11a1 x1- x2a1 x2a1 x3a1 x1- x3#f2 x1- x3e2 x1- x3d2 x1- x15b1 x1- x3b1 x1- x3g2 x1- x3#f2 x1- x3e2 x1- x15#c2 x1- x3a2 x1- x3a2 x1- x3g2 x1- x3e2 x1- x15#f2 x1- x3a1 x1- x3#f2 x1- x3e2 x1- x3d2 x1- x12a1 x4a1 x3a1 x1- x3#f2 x1- x3e2 x1- x3d2 x1- x11b1 x1- x3b1 x1- x3b1 x1- x3g2 x1- x3#f2 x1- x3e2 x1- x3a2 x1- x3a2 x1- x3a2 x1- x3a2 x1- x3b2 x1- x3a2 x1- x4g2 x3e2 x1- x9d2 x7- x3#f2 x1- x3#f2 x1- x7#f2 x1- x3#f2 x1- x3#f2 x1- x7#f2 x1- x3#f2 x1- x3a2 x1- x6d2 x2e2 x15#f2 x1- x3g2 x1- x3g2 x1- x6g2 x2g2 x3g2 x1- x3#f2 x1- x3#f2 x1- x2#f2 x2#f2 x4#f2 x3e2 x1- x3e2 x1- x4#f2 x7e2 x1- x7a2 x1- x3#f2 x1- x3#f2 x1- x7#f2 x1- x3#f2 x1- x3#f2 x1- x7#f2 x1- x3#f2 x1- x3a2 x1- x6d2 x2e2 x15#f2 x1- x3g2 x1- x3g2 x1- x5g2 x1- x2g2 x3g2 x1- x3#f2 x1- x3#f2 x1- x2#f2 x2#f2 x3a2 x1- x3a2 x1- x3g2 x1- x3e2 x1- x10d2 ";
// [V95] FIREWORKS (made of 20 ms steps "x1<note>" = a tone that changes every step without a gap, "xN-" = silence; a passive buzzer only). Generated, not from a MIDI: noise = random pitches, the density of the steps falls like the sound dies away.
// 81: rocket = ignition hiss + whistle that climbs from about 650 Hz to 3.6 kHz in 1.1 s + a small pop (1.4 s)
static const char AL_RT45[] PROGMEM = "x1#c2 x1#e2 x1e3 x1d2 x1#d2 x1#e2 x1#d2 x1e2 x1e2 x1#e2 x1e2 x1e2 x1e2 x1#f2 x1#f2 x1#e2 x1g2 x1#g2 x1#g2 x1#g2 x1#g2 x1#g2 x1a2 x1a2 x1#a2 x1#a2 x1#a2 x1#b2 x1#b2 x1#c3 x1#c3 x1d3 x1d3 x1#d3 x1e3 x1e3 x1#f3 x1#f3 x1g3 x1g3 x1g3 x1g3 x1#g3 x1a3 x1#a3 x1#a3 x1#b3 x1#b3 x1#c4 x1d4 x1#c4 x1d4 x1e4 x1e4 x1#f4 x1#e4 x1#f4 x1g4 x1#g4 x1#g4 x1a4 x4- x1a3 x1#a4 x1#e4 x1#e3 x3- ";  // 72 steps
// 82: explosion = crack + falling boom + dense burst of noise + rumble and crackle that die away (2.8 s)
static const char AL_RT46[] PROGMEM = "x1#b4 x1#b4 x1#e3 x1#c3 x1b2 x1#b2 x1#g2 x1#f2 x1#f2 x1e2 x1e2 x1#b1 x1#c2 x1a1 x1#g1 x1#g1 x1#e1 x1#e1 x1d1 x1b0 x1#b0 x1a0 x1g0 x1#e0 x1#c4 x1#b2 x1#f4 x1#a3 x1g4 x1b2 x1#f3 x1d3 x1#g1 x1g4 x1b1 x1#a3 x1g4 x1e3 x1d1 x1#b3 x1e3 x1#e1 x1#a0 x1#a2 x1a0 x1#e4 x1#g2 x1a2 x1e2 x1e3 x1#e4 x1b1 x1#b2 x1#c3 x1#e2 x1a2 x1#g4 x1e2 x1#e4 x1- x1#d2 x1d4 x1#a2 x1b1 x1e1 x1a2 x1d3 x1e3 x1#d2 x2- x1b3 x1#g2 x1#e4 x1- x1#e3 x1b1 x2- x1d4 x1#f2 x1- x1#d1 x1- x1g1 x1d4 x1#c1 x1#f1 x1- x1g1 x1#d2 x1#a1 x3- x1b1 x1- x1e1 x1- x1d3 x2- x1#e1 x1#a0 x1- x1#f3 x1- x1#d2 x1- x1d2 x1#b2 x1g2 x2- x1#d2 x1#g1 x2- x1a1 x1- x1b2 x21- ";  // 142 steps
// 83: crackle = ticks of random pitch, many at first, fewer and fewer (4.4 s)
static const char AL_RT47[] PROGMEM = "x1#f4 x1- x1g4 x2- x1g4 x1- x1#c5 x1#d4 x2- x1#b3 x1g3 x2- x1#a4 x3- x1g3 x1- x1#a3 x2- x1#b3 x1b3 x1e4 x1d4 x1#g3 x1b4 x2- x1a3 x1#b3 x1b3 x1#a3 x3- x1e4 x1- x1#g3 x3- x1b4 x1#e4 x1- x1b4 x1- x1e4 x1- x1#g3 x5- x1b4 x2- x1d4 x2- x1#a3 x18- x1b3 x2- x1#a3 x1- x1#b4 x4- x1#b4 x3- x1g3 x1a4 x2- x1#c4 x6- x1#f3 x3- x1#c4 x4- x1#a3 x1#g3 x1- x1a4 x4- x1#g3 x5- x1#d4 x4- x1a3 x8- x1b3 x5- x1#f4 x19- x1a3 x46- x1#b3 x1- ";  // 220 steps
// 84: the CYCLE of a firework animation = fwShow(3000): rocket (about 0.6 s, as long as the rocket of the animation rises) -> explosion -> crackle -> a second, random explosion = 150 steps = 3.0 s; [V96] as a signal only the rocket (steps 0..30) plays once, the rest (31..149) repeats until the next animation. THREE variants of the same length, one is chosen at random at every start (fwCycVar). The New Year greeting starts it again with every firework animation (fwShowS).
static const char AL_RT48[] PROGMEM = "x1e1 x1#c2 x1b2 x1a2 x1#a2 x1e2 x1#e2 x1#e2 x1#e2 x1#f2 x1g2 x1a2 x1#a2 x1#a2 x1b2 x1#c3 x1d3 x1#d3 x1#e3 x1#f3 x1#g3 x1#a3 x1b3 x1d4 x1#d4 x1#e4 x1#f4 x1g4 x1#a4 x1#b4 x1#b4 x1#d3 x1#a2 x1#g2 x1#e2 x1#c2 x1#g1 x1#f1 x1d1 x1a0 x1#e0 x1#d3 x1e4 x1d1 x1b2 x1g4 x1d3 x1g3 x1#a3 x1#g2 x1#a1 x1#c3 x1#a2 x1#b1 x1#c2 x1a3 x1#d4 x1g1 x2- x1g3 x1#f2 x1d1 x2- x1e3 x1- x1a0 x1- x1#g1 x5- x1b0 x6- x1#g4 x5- x1a4 x1- x1#a3 x1#g3 x1#f4 x1#g3 x9- x1#a3 x17- x1#b4 x1#b4 x1#d3 x1#a2 x1d2 x1g1 x1#b0 x1#e0 x1#f4 x1a4 x1b2 x1g1 x1#g0 x1b0 x1#a1 x1d3 x1b3 x1#d3 x1#e3 x1e4 x1b2 x1#f3 x1#g3 x1#c3 x2- x1#g1 x2- ";  // 150 steps
static const char AL_RT48B[] PROGMEM = "x1#e2 x1#e1 x1#e3 x1e3 x1d2 x1e2 x1e2 x1e2 x1#e2 x1g2 x1g2 x1#a2 x1a2 x1b2 x1#b2 x1#d3 x1e3 x1#e3 x1g3 x1a3 x1#a3 x1#b3 x1d4 x1#d4 x1#e4 x1#g4 x1#a4 x1#b4 x1#b4 x1e3 x1d3 x1a2 x1#f2 x1#d2 x1#b1 x1#a1 x1e1 x1#d1 x1#b0 x1#g0 x1e0 x1#f3 x1#g0 x1b2 x1#d1 x1a0 x1e1 x1b0 x1#d1 x1#e3 x1g3 x1#c2 x1e3 x1g2 x1#g2 x1b1 x1#e3 x1#g0 x1a0 x1#e4 x2- x1e3 x3- x1#d1 x3- x1#g3 x1#a3 x1- x1#a0 x3- x1#e1 x1- x1#d3 x2- x1#c3 x2- x1g4 x1- x1#f4 x4- x1b3 x9- x1#a3 x1a3 x1#c4 x12- x1#b4 x1#b4 x1e3 x1#a2 x1#d2 x1b1 x1e1 x1#b0 x1#f0 x1g1 x1#e2 x1#f2 x1#a1 x1a0 x1#a0 x1a4 x1#g3 x1e3 x1#f3 x1- x1#e2 x2- x1#c2 x1g1 x1- x1#c3 x1- x1a2 x4- ";  // 150 steps
static const char AL_RT48C[] PROGMEM = "x1e1 x1#f2 x1e1 x1a2 x1e2 x1e2 x1#e2 x1#e2 x1#e2 x1g2 x1#g2 x1a2 x1#a2 x1b2 x1#b2 x1#c3 x1d3 x1e3 x1#e3 x1#f3 x1#g3 x1a3 x1#a3 x1#b3 x1#c4 x1#d4 x1#e4 x1#f4 x1g4 x1a4 x1#b4 x1#b4 x1#d3 x1#b2 x1g2 x1e2 x1#a1 x1#f1 x1#d1 x1a0 x1#e0 x1#c3 x1#d3 x1#e2 x1b2 x1#e2 x1e3 x1#d4 x1#b3 x1#d3 x1g2 x1#f4 x1#f2 x1d4 x1d2 x1#b2 x1- x1a2 x1- x1d2 x2- x1b0 x2- x1#f1 x2- x1#b1 x1- x1#a1 x1#b1 x1- x1#g1 x2- x1d4 x1#g4 x1b3 x1#b3 x1- x1#d4 x5- x1#g3 x1a4 x5- x1b3 x1g4 x11- x1#a3 x12- x1#b4 x1#b4 x1e3 x1#a2 x1#d2 x1g1 x1b0 x1g0 x1#f2 x1#g1 x1d1 x1#g0 x1#b2 x1a1 x1b2 x1#e4 x1g4 x1#g3 x1#e4 x1g2 x1#a2 x1g1 x5- x1g2 x1g2 x1- ";  // 150 steps
// 85: THE WHOLE SHOW for the New Year (about as long as the whole greeting): 4 slow shells, 6 faster ones, a barrage of 7 and the BIG FINALE; the last step of the sound is the end of the big explosion, so it ends at midnight when it is the sound of the countdown (2552 steps = 51 s)
static const char AL_RT49[] PROGMEM = "x1#c1 x1#c2 x1g1 x1#c2 x1g1 x1d3 x1e2 x1e2 x1#e2 x1e2 x1e2 x1e2 x1#f2 x1#e2 x1#f2 x1#f2 x1g2 x1g2 x1g2 x1#g2 x1a2 x1a2 x1a2 x1#a2 x1#a2 x1b2 x1#b2 x1b2 x1#b2 x1#c3 x1#c3 x1d3 x1d3 x1e3 x1e3 x1#e3 x1#e3 x1#e3 x1#f3 x1#f3 x1#f3 x1g3 x1a3 x1a3 x1#a3 x1b3 x1b3 x1#b3 x1#b3 x1#c4 x1d4 x1#d4 x1e4 x1#e4 x1e4 x1#f4 x1g4 x1#g4 x1#g4 x1a4 x1#a4 x12- x1#b4 x1#b4 x1e3 x1#b2 x1b2 x1g2 x1#e2 x1e2 x1b1 x1#a1 x1#f1 x1#d1 x1#c1 x1#a0 x1g0 x1#f0 x1#f3 x1e1 x1#g3 x1#a2 x1#b0 x1#b0 x1#f3 x1#e4 x1#b3 x1#c3 x1b0 x1#g3 x1#a0 x1#a3 x1#b0 x1#g4 x1g2 x1#f1 x1#g1 x1a1 x1#g3 x1e1 x1d1 x1b0 x1#c1 x1#d4 x1- x1#d1 x1- x1#g2 x1#d2 x1#c4 x1b1 x1- x1#g0 x1e3 x1#b1 x2- x1e1 x1- x1g2 x1#b3 x2- x1#b2 x1#b0 x1g1 x1- x1#f2 x5- x1g1 x20- x1#a4 x1#b4 x1d4 x1#a4 x2- x1#d4 x2- x1#c5 x1#b4 x1g3 x4- x1b4 x1#b3 x4- x1#a4 x20- x1b3 x4- x1#c4 x38- x1#c2 x1#f2 x1b0 x1#f1 x1#d2 x1a2 x1e2 x1#d2 x1e2 x1e2 x1#e2 x1#e2 x1e2 x1#e2 x1#e2 x1#f2 x1#e2 x1#f2 x1g2 x1g2 x1#g2 x1g2 x1a2 x1a2 x1#a2 x1#a2 x1#a2 x1#a2 x1#b2 x1b2 x1#b2 x1#c3 x1#c3 x1d3 x1d3 x1d3 x1e3 x1e3 x1#e3 x1#e3 x1#f3 x1#f3 x1#f3 x1g3 x1#g3 x1a3 x1#a3 x1#a3 x1#a3 x1b3 x1#b3 x1#b3 x1#c4 x1#c4 x1d4 x1#d4 x1#d4 x1e4 x1#e4 x1#e4 x1#e4 x1g4 x1g4 x1#g4 x1#g4 x1a4 x12- x1#b4 x1#b4 x1#d3 x1#c3 x1#b2 x1#a2 x1#f2 x1#e2 x1#d2 x1d2 x1#b1 x1#a1 x1#g1 x1#e1 x1#d1 x1#b0 x1#c1 x1#a0 x1g0 x1#f0 x1#f4 x1d3 x1e1 x1#b0 x1d2 x1#c4 x1#b2 x1#b2 x1#g0 x1e3 x1a1 x1d1 x1#a1 x1d2 x1a0 x1e1 x1#c3 x1g2 x1e3 x1#e2 x1#g4 x1#b1 x1#a0 x1#g1 x1a0 x2- x1d2 x1- x1d2 x1#g2 x1#c4 x1b0 x1e3 x1#a0 x1d4 x1e1 x1#b3 x1#f1 x1#g2 x1#a0 x1a0 x2- x1#c3 x1#b3 x1g3 x1#c2 x1#f3 x1#b2 x1- x1#d2 x2- x1d2 x2- x1#f2 x1- x1#g1 x2- x1a2 x1d3 x2- x1b1 x1#a2 x1#d3 x1#c1 x3- x1#g1 x14- x1#d2 x12- x1#c4 x1#g3 x1d4 x2- x1#a3 x1- x1a4 x1e4 x1- x1a3 x5- x1#b4 x11- x1#e4 x3- x1d4 x6- x1#b4 x43- x1#g1 x1#c2 x1#b1 x1#e2 x1#g1 x1e1 x1e2 x1#d2 x1e2 x1#e2 x1#e2 x1#e2 x1#f2 x1#f2 x1#f2 x1g2 x1#g2 x1#g2 x1#g2 x1#g2 x1#g2 x1#a2 x1#a2 x1b2 x1b2 x1b2 x1#b2 x1#c3 x1#c3 x1d3 x1d3 x1e3 x1#e3 x1#e3 x1#f3 x1#f3 x1#f3 x1#g3 x1#g3 x1a3 x1#a3 x1b3 x1b3 x1#b3 x1#b3 x1#c4 x1d4 x1e4 x1e4 x1e4 x1#f4 x1#f4 x1g4 x1#g4 x1#g4 x1#a4 x12- x1#b4 x1#b4 x1#d3 x1#c3 x1#a2 x1g2 x1#e2 x1#e2 x1#b1 x1#a1 x1#g1 x1#f1 x1#d1 x1#b0 x1a0 x1g0 x1#e0 x1#g2 x1e4 x1#c2 x1#d3 x1#b3 x1#c1 x1#d3 x1#d2 x1#a0 x1#b0 x1e3 x1#c2 x1#b3 x1a4 x1b2 x1#d4 x1#c1 x1#e3 x1g2 x1#e4 x1g2 x1#e3 x1#d1 x1#e3 x1#d2 x1#f2 x1#b3 x1b0 x1d4 x1a3 x1#b0 x1#f1 x1#g0 x1d4 x1d2 x1- x1#g3 x1#d2 x1e1 x1a3 x1#f3 x1#a0 x1b2 x2- x1#f1 x1#g0 x1- x1a2 x3- x1#a0 x2- x1e2 x1b0 x9- x1#g1 x1b1 x2- x1a0 x8- x1#b3 x1#a4 x1- x1g3 x1g3 x2- x1a3 x7- x1#g3 x3- x1g4 x1b4 x5- x1a3 x1- x1#a4 x7- x1#g4 x1- x1#c5 x16- x1#b4 x34- x1#a2 x1#d1 x1d2 x1#f2 x1#f3 x1#b1 x1e2 x1#d2 x1e2 x1#e2 x1e2 x1#e2 x1#f2 x1#f2 x1#e2 x1g2 x1g2 x1#f2 x1#f2 x1#g2 x1g2 x1#g2 x1#g2 x1a2 x1#a2 x1#a2 x1#a2 x1b2 x1b2 x1#b2 x1#c3 x1#c3 x1d3 x1d3 x1d3 x1e3 x1#d3 x1e3 x1#e3 x1#f3 x1#f3 x1#f3 x1g3 x1#g3 x1a3 x1#g3 x1a3 x1#a3 x1b3 x1#b3 x1#b3 x1#c4 x1d4 x1#d4 x1#d4 x1#d4 x1#e4 x1#e4 x1#f4 x1g4 x1g4 x1#g4 x1#g4 x1a4 x12- x1#b4 x1#b4 x1e3 x1d3 x1b2 x1a2 x1g2 x1#d2 x1d2 x1#b1 x1#a1 x1a1 x1#e1 x1e1 x1#b0 x1b0 x1g0 x1e0 x1b2 x1#f2 x1#d3 x1a0 x1e2 x1#b2 x1a4 x1#d2 x1b2 x1a2 x1d4 x1a1 x1e4 x1#a1 x1d1 x1a2 x1#d2 x1a2 x1g4 x1#g3 x1b1 x1#a1 x1b0 x1#d4 x1#a3 x1#g2 x1g3 x1b2 x1g3 x1#e1 x1d4 x1#b2 x1#g2 x1- x1a2 x1g1 x1#b2 x1#a3 x1d3 x1- x1#c4 x2- x1d1 x1#e3 x1- x1d1 x1b3 x3- x1#d1 x1- x1#g1 x1#g3 x1b0 x2- x1a2 x5- x1g3 x1- x1#c1 x10- x1b2 x1- x1#c2 x8- x1#e4 x1#b3 x1#c5 x1a4 x1#c4 x4- x1#d4 x2- x1#c4 x1g4 x1#g3 x3- x1#f4 x1- x1b4 x11- x1#g3 x8- x1a3 x47- x1#g2 x1a2 x1#b0 x1e2 x1#e2 x1e2 x1#e2 x1#e2 x1#f2 x1#f2 x1#f2 x1g2 x1#g2 x1#g2 x1a2 x1#a2 x1#a2 x1#b2 x1#b2 x1#c3 x1#c3 x1#d3 x1#d3 x1#e3 x1#f3 x1#f3 x1g3 x1#g3 x1a3 x1#a3 x1b3 x1#b3 x1#b3 x1d4 x1#d4 x1e4 x1#f4 x1g4 x1#g4 x1a4 x1#a4 x6- x1#b4 x1#b4 x1#e3 x1#c3 x1a2 x1#f2 x1#d2 x1b1 x1#g1 x1#e1 x1d1 x1b0 x1#a0 x1#e0 x1#b0 x1a2 x1#g4 x1g1 x1#g4 x1#f2 x1a3 x1b3 x1#g0 x1#f3 x1e2 x1a1 x1g4 x1e1 x1e1 x1#g3 x1#a0 x1e3 x1#a1 x1#c1 x1#f3 x2- x1#f3 x2- x1g2 x1- x1#c3 x1#f1 x1#b1 x1#c3 x1- x1#g3 x11- x1#b3 x2- x1b4 x1- x1#g4 x1- x1#e4 x4- x1g3 x5- x1e4 x21- x1#f3 x1#b1 x1e1 x1e2 x1e2 x1e2 x1e2 x1#e2 x1#e2 x1#f2 x1#f2 x1#g2 x1#g2 x1a2 x1a2 x1#a2 x1#a2 x1#b2 x1#c3 x1#c3 x1d3 x1#d3 x1#d3 x1e3 x1#e3 x1#f3 x1g3 x1#g3 x1a3 x1#a3 x1#a3 x1b3 x1#b3 x1d4 x1#d4 x1e4 x1#e4 x1g4 x1#g4 x1a4 x1a4 x6- x1#b4 x1#b4 x1#e3 x1#c3 x1a2 x1#f2 x1#d2 x1#b1 x1a1 x1#f1 x1d1 x1#b0 x1#a0 x1#f0 x1#d3 x1#c1 x1b0 x1#g2 x1#a3 x1e2 x1a2 x1#e3 x1#a2 x1#d3 x1#c4 x1#b3 x1e2 x1e1 x1e4 x1a1 x1#g0 x1#a0 x1b2 x1#d3 x1#a2 x2- x1b0 x1#d4 x4- x1g1 x3- x1#a2 x1- x1#f3 x1#e1 x1b2 x1d1 x6- x1#a4 x2- x1#b3 x1#a3 x4- x1#c4 x3- x1#d4 x11- x1#c4 x1#g3 x1#b4 x12- x1b0 x1#f1 x1b1 x1e2 x1e2 x1e2 x1e2 x1#f2 x1#e2 x1#f2 x1#f2 x1g2 x1#g2 x1a2 x1a2 x1#a2 x1b2 x1#b2 x1#c3 x1#c3 x1d3 x1d3 x1#d3 x1e3 x1#e3 x1#f3 x1g3 x1#g3 x1a3 x1#a3 x1#a3 x1#b3 x1#c4 x1d4 x1d4 x1#d4 x1#f4 x1#f4 x1g4 x1a4 x1a4 x6- x1#b4 x1#b4 x1#d3 x1b2 x1#a2 x1#f2 x1e2 x1#b1 x1#a1 x1#e1 x1d1 x1#b0 x1#g0 x1#e0 x1a1 x1#e1 x1g2 x1#e2 x1b2 x1#b1 x1e2 x1a2 x1#a2 x1e2 x1d3 x1d1 x1e3 x1#f4 x1#d2 x1#c1 x1#a3 x1#a3 x1#b1 x1e2 x1b0 x1#f3 x1#a2 x1#b0 x1#a2 x1#g3 x1g3 x5- x1#c3 x1- x1#a1 x1- x1#a0 x1- x1#g2 x1d2 x6- x1a3 x1d4 x1g3 x1- x1g3 x6- x1a4 x1- x1b3 x2- x1#f4 x11- x1g3 x10- x1#g1 x1#b0 x1#d1 x1#d2 x1#d2 x1e2 x1e2 x1e2 x1#f2 x1#e2 x1g2 x1#g2 x1#g2 x1#g2 x1#a2 x1#a2 x1b2 x1b2 x1#c3 x1#c3 x1d3 x1d3 x1#d3 x1e3 x1#e3 x1#f3 x1g3 x1#g3 x1a3 x1#a3 x1b3 x1b3 x1#b3 x1d4 x1#d4 x1#e4 x1e4 x1g4 x1g4 x1a4 x1a4 x6- x1#b4 x1#b4 x1e3 x1#c3 x1#a2 x1#f2 x1d2 x1#b1 x1a1 x1g1 x1#d1 x1b0 x1#g0 x1#f0 x1d1 x1#e4 x1#a1 x1b0 x1#f3 x1a1 x1d3 x1g3 x1#c2 x1#d3 x1a3 x1d3 x1#a2 x1#e4 x1#d2 x1#b1 x1#f3 x1#g3 x1e3 x1g3 x1#d2 x1- x1#a0 x1#d2 x1#e3 x1a0 x1#f1 x1#g2 x1- x1a1 x1g1 x1#f3 x3- x1a3 x11- x1e4 x5- x1#g3 x1#c4 x9- x1#d4 x1- x1b4 x5- x1#d4 x12- x1e1 x1e2 x1e1 x1#d2 x1#d2 x1#e2 x1#e2 x1#e2 x1#e2 x1g2 x1g2 x1g2 x1#g2 x1a2 x1a2 x1a2 x1#a2 x1#b2 x1#b2 x1#b2 x1#c3 x1#d3 x1e3 x1e3 x1#f3 x1#e3 x1g3 x1g3 x1#a3 x1#a3 x1b3 x1#b3 x1#c4 x1d4 x1#d4 x1e4 x1e4 x1#f4 x1#g4 x1#g4 x1a4 x6- x1#b4 x1#b4 x1#d3 x1d3 x1#a2 x1#f2 x1e2 x1#b1 x1#g1 x1#e1 x1#d1 x1b0 x1#a0 x1#f0 x1b3 x1#b2 x1#c1 x1#f2 x1#a0 x1#f2 x1b1 x1e4 x1#e4 x1#g0 x1d1 x1#g0 x1e1 x1a3 x1a0 x1#d3 x1#b3 x1b1 x1- x1#f3 x2- x1#f3 x1#f2 x1#g0 x1#d2 x1#d2 x2- x1#e3 x1b3 x1b1 x4- x1#g1 x10- x1#a3 x1#a4 x5- x1#c5 x14- x1b4 x15- x1#d3 x1#e3 x1#b0 x1#d2 x1e2 x1e2 x1#e2 x1#e2 x1#e2 x1#f2 x1g2 x1#g2 x1#g2 x1a2 x1a2 x1a2 x1#a2 x1#b2 x1#b2 x1#b2 x1d3 x1#d3 x1#d3 x1e3 x1#e3 x1#f3 x1#f3 x1#g3 x1#a3 x1#a3 x1b3 x1b3 x1#c4 x1d4 x1#d4 x1#e4 x1e4 x1#f4 x1#g4 x1#g4 x1#a4 x6- x1#b4 x1#b4 x1d3 x1b2 x1b2 x1g2 x1#d2 x1b1 x1#a1 x1#f1 x1e1 x1#b0 x1#a0 x1#f0 x1#d2 x1#a2 x1#c2 x1g1 x1#e2 x1#e4 x1#e3 x1#g4 x1e1 x1d2 x1#b0 x1d3 x1#b3 x1#g3 x1#c4 x1#a2 x1#g3 x1#b1 x1#c3 x1- x1#g0 x1#c4 x1#c1 x1#d2 x1- x1#b2 x2- x1#a3 x1#d1 x1g1 x1#e2 x1#f2 x4- x1a2 x1- x1#g1 x2- x1b0 x2- x1g3 x2- x1#a4 x1- x1b3 x1g3 x1#f4 x1- x1#g3 x1- x1d4 x1- x1#d4 x1g4 x5- x1#f3 x5- x1#a4 x2- x1g4 x10- x1#f2 x1d1 x1a2 x1a2 x1#a2 x1#a2 x1#b2 x1b2 x1#b2 x1d3 x1d3 x1d3 x1e3 x1e3 x1e3 x1g3 x1g3 x1g3 x1a3 x1b3 x1#a3 x1#b3 x1#c4 x1d4 x1e4 x1#e4 x1g4 x1#g4 x1#g4 x1a4 x2- x1#b4 x1#b4 x1e3 x1a2 x1#d2 x1#a1 x1e1 x1b0 x1#e0 x1#a2 x1b2 x1#a1 x1#g0 x1#g0 x1#e1 x1g3 x1#e4 x1g4 x1#f4 x1#g2 x1#d4 x1g3 x1#d2 x1#g3 x1#g2 x3- x1g2 x1#f3 x1a2 x1a2 x1b2 x1b2 x1#b2 x1#b2 x1#b2 x1d3 x1d3 x1#d3 x1#e3 x1#f3 x1g3 x1#g3 x1a3 x1#a3 x1b3 x1#c4 x1d4 x1#d4 x1e4 x1#e4 x1#f4 x1#g4 x1a4 x2- x1#b4 x1#b4 x1d3 x1a2 x1e2 x1#a1 x1e1 x1#a0 x1#f0 x1a3 x1#g4 x1e4 x1a1 x1#g4 x1#d2 x1#a0 x1d4 x1#c4 x1#c2 x2- x1e4 x2- x1#d2 x3- x1e1 x1#e1 x1#a2 x1a2 x1b2 x1b2 x1#b2 x1#c3 x1d3 x1#d3 x1e3 x1#e3 x1#f3 x1#g3 x1a3 x1a3 x1b3 x1#c4 x1d4 x1e4 x1#e4 x1#f4 x1g4 x1a4 x2- x1#b4 x1#b4 x1#e3 x1#a2 x1e2 x1b1 x1#e1 x1#b0 x1e0 x1#g1 x1#e2 x1#e3 x1#c4 x1#f4 x1a0 x1a4 x1#f3 x1#f4 x1#c1 x1#f1 x1#b3 x1#c3 x1d2 x4- x1b2 x1b1 x1#a1 x1a2 x1#a2 x1b2 x1b2 x1#b2 x1d3 x1d3 x1e3 x1#f3 x1g3 x1#g3 x1a3 x1#b3 x1#b3 x1d4 x1e4 x1#e4 x1#g4 x1#a4 x2- x1#b4 x1#b4 x1e3 x1a2 x1#f2 x1#b1 x1e1 x1#a0 x1#e0 x1#f3 x1#f1 x1a3 x1b1 x1a1 x1#c3 x1#f4 x1#f1 x1#b2 x1#d4 x1#f4 x1#e2 x1a1 x5- x1#d2 x1g2 x1#g2 x1#a2 x1b2 x1b2 x1b2 x1#c3 x1#d3 x1e3 x1#e3 x1g3 x1a3 x1b3 x1#b3 x1d4 x1#e4 x1#g4 x1#a4 x2- x1#b4 x1#b4 x1#d3 x1a2 x1#e2 x1#a1 x1#e1 x1#b0 x1#f0 x1#b2 x1#f3 x1#e4 x1a0 x1#f2 x1#d1 x1a4 x1#b0 x1a2 x1a0 x1b2 x1#d4 x1- x1#f2 x1#c3 x4- x1b1 x1#a1 x1a2 x1a2 x1b2 x1#b2 x1#d3 x1#d3 x1#e3 x1g3 x1a3 x1#b3 x1d4 x1#e4 x1#g4 x1a4 x2- x1#b4 x1#b4 x1#e3 x1#a2 x1#e2 x1#b1 x1#f1 x1b0 x1#e0 x1d4 x1b3 x1#f1 x1#e2 x1#c3 x1#f3 x1g4 x1#g4 x1g1 x1#a2 x1e4 x1g1 x1#b3 x1b3 x1#g2 x3- x1e1 x1g1 x1#d2 x1#a2 x1#a2 x1#b2 x1#c3 x1d3 x1e3 x1#f3 x1g3 x1#a3 x1#b3 x1d4 x1e4 x1g4 x1#a4 x2- x1#b4 x1#b4 x1e3 x1b2 x1#e2 x1b1 x1#e1 x1#b0 x1#f0 x1e1 x1b3 x1#g0 x1a3 x1#a2 x1#c2 x1g1 x1d3 x1#a1 x1#b0 x1e3 x1#g2 x1#f1 x1- x1a2 x1#g0 x1- x1#b2 x7- x1#b2 x1a1 x1a2 x1#a2 x1#a2 x1b2 x1#c3 x1d3 x1d3 x1#e3 x1#f3 x1#g3 x1#g3 x1b3 x1#b3 x1d4 x1e4 x1#f4 x1g4 x1a4 x2- x1#b4 x1#b4 x1#d3 x1e3 x1d3 x1#b2 x1b2 x1#a2 x1a2 x1a2 x1#g2 x1#g2 x1#e2 x1#f2 x1#e2 x1e2 x1#d2 x1d2 x1b1 x1b1 x1a1 x1#a1 x1#g1 x1#f1 x1#f1 x1#f1 x1e1 x1d1 x1e1 x1#b0 x1#c1 x1#c1 x1b0 x1b0 x1a0 x1g0 x1#f0 x1#f0 x1a3 x1d2 x1#f4 x1a0 x1#g2 x1a0 x1#c2 x1#g4 x1#c1 x1#g4 x1e4 x1#e3 x1#a0 x1g2 x1#f3 x1#b0 x1#a1 x1#b0 x1#c4 x1#e4 x1#e4 x1a3 x1#b2 x1#a0 x1g2 x1a3 x1a3 x1a0 x1#g0 x1#b0 x1#e4 x1#c1 x1#d2 x1g2 x1#d4 x1d1 x1#g1 x1#a3 x1#b0 x1#d1 x1a0 x1g4 x1g1 x1#g2 x1d2 x1#g4 x1#c3 x1a1 x1#b0 x1#a1 x1#f2 x1#b2 x1#g0 x1#b0 x1#g2 x1a3 x1#f4 x1#f2 x1#e3 x1#e1 x1e2 x1#c4 x2- x1#d4 x1#f4 x1g4 x1g3 x1#g2 x1d2 x1- x1g3 x1#e3 x1b0 x1d1 x1#g3 x1d4 x1a2 x1#a0 x1#e3 x1#c3 x1- x1#d1 x1- x1g2 x1#d4 x1#d3 x1e2 x1#a3 x1#e3 x1d2 x2- x1#g0 x1#f3 x1#f3 x5- x1#c3 x1g2 x1- x1d3 x1e2 x2- x1#d2 x1#g2 x1- x1b2 x1- x1#c3 x1a2 x1- x1b2 x1#a2 x1e2 x1- x1#a1 x1d1 x4- x1#e1 x3- x1d1 x1g1 x16- x1#e2 x4- x1#a0 x6- x1#a1 x1- x1#b1 x2- x1#c3 x4- x1d2 x4- x1b2 x3- x1#g0 x9- ";  // 2552 steps
static const char* const AL_FW_CYC[3] = { AL_RT48, AL_RT48B, AL_RT48C };  // [V95] variants of the sound 84
static uint8_t fwCycVar = 0;  // [V95] variant of the sound 84 that plays now
#define FW_LOOP0 31            // [V96] sound 84 as a signal: steps 0..30 = the rocket (played ONCE), steps 31..149 = explosions + crackles, repeated in continuous (a new random variant at every round) until sigStop() / the next firework animation
static int fwLoopNo = 0;       // [V96] round of the explosions + crackles that plays now (a new variant is drawn when it changes)
static const char* alRtSrc(int mel);
static const char* const AL_RT[] = { AL_RT0, AL_RT1, AL_RT2, AL_RT3, AL_RT4, AL_RT5, AL_RT6, AL_RT7, AL_RT8, AL_RT9, AL_RT10, AL_RT11, AL_RT12, AL_RT13, AL_RT14, AL_RT15, AL_RT16, AL_RT17, AL_RT18, AL_RT19, AL_RT20, AL_RT21, AL_RT22, AL_RT23, AL_RT24, AL_RT25, AL_RT26, AL_RT27, AL_RT28, AL_RT29, AL_RT30, AL_RT31, AL_RT32, AL_RT33, AL_RT34, AL_RT35, AL_RT36, AL_RT37, AL_RT38, AL_RT39, AL_RT40, AL_RT41, AL_RT42, AL_RT43, AL_RT44, AL_RT45, AL_RT46, AL_RT47, AL_RT48, AL_RT49 };
static const char* alRtSrc(int mel) { return (mel == AL_SND_FWC) ? AL_FW_CYC[fwCycVar % 3] : AL_RT[mel - AL_SND_RT0]; }  // [V95] the cycle has variants
static bool alRtParse(const char*& p, uint16_t& hz, uint16_t& on, uint16_t& off) {  // next note of a string, false = end
  char c;
  while ((c = (char)pgm_read_byte(p)) == ' ') p++;
  if (!c) return false;
  int d = 0;
  bool xu = false;  // [V93] "xN<note>": N = length in UNITS (not a note value), "xN-" = rest of N units
  if ((char)pgm_read_byte(p) == 'x') { xu = true; p++; }
  while ((c = (char)pgm_read_byte(p)) >= '0' && c <= '9') { d = d * 10 + (c - '0'); p++; }
  if (d < 1) d = xu ? 1 : 4;
  bool dot = false, sharp = false;
  for (;;) { c = (char)pgm_read_byte(p); if (c == '.') { dot = true; p++; } else if (c == '#') { sharp = true; p++; } else break; }
  char n = (char)pgm_read_byte(p); if (n) p++;
  int oct = 0;
  c = (char)pgm_read_byte(p); if (c >= '0' && c <= '9') { oct = c - '0'; p++; }
  int u = xu ? d : 32 / d; if (u < 1) u = 1; if (dot && !xu) u += u / 2;
  if (n < 'a' || n > 'g') { hz = 0; on = 0; off = (uint16_t)u; return true; }  // rest
  static const int8_t sem[7] = { 0, 2, -9, -7, -5, -4, -2 };  // a b c d e f g, semitones from A
  const int k = sem[n - 'a'] + 12 * (oct + 3 - 4) + (sharp ? 1 : 0);  // A4 = 440 Hz
  hz = (uint16_t)(440.0f * powf(2.0f, k / 12.0f) + 0.5f);
  if (u >= 2) { on = (uint16_t)(u - 1); off = 1; } else { on = (uint16_t)u; off = 0; }
  return true;
}
static int alRtLen(int mel) {
  static int16_t lenCache[AL_SND_RT1 - AL_SND_RT0 + 1];  // [V93] length of every RTTTL sound (0 = not computed yet); alBzTick() asks it at every call and the strings are long
  const int ci = mel - AL_SND_RT0;
  const bool inRange = (ci >= 0 && ci < (int)(sizeof(lenCache) / sizeof(lenCache[0])));
  if (inRange && lenCache[ci] > 0) return lenCache[ci];
  const char* p = alRtSrc(mel); uint16_t hz, on, off; int l = 0;
  while (alRtParse(p, hz, on, off)) l += on + off;
  if (inRange) lenCache[ci] = (int16_t)l;
  return l;
}
static uint16_t alRtNote(int mel, int step) {
  static int cMel = -1, cBase = 0, cVar = 0;       // [V95] resume point: the steps are asked in order, so the long fireworks sound (about 1900 steps) is not parsed again from its start at every step
  static const char* cP = nullptr;
  const int len = alRtLen(mel);
  if (len <= 0) return 0;
  if (step < 0 || step >= len) step = ((step % len) + len) % len;
  const char* p = alRtSrc(mel);
  int rel = step;
  if (mel == cMel && cVar == (int)fwCycVar && cP && step >= cBase) { p = cP; rel = step - cBase; }
  uint16_t hz, on, off;
  for (;;) {
    const char* q = p;                   // start of this note
    const int tokStart = step - rel;     // first step of this note
    if (!alRtParse(p, hz, on, off)) break;
    if (rel < (int)on) { cMel = mel; cVar = (int)fwCycVar; cP = q; cBase = tokStart; return alBzToneOn ? hz : (uint16_t)1; }
    rel -= on;
    if (rel < (int)off) { cMel = mel; cVar = (int)fwCycVar; cP = q; cBase = tokStart; return 0; }
    rel -= off;
  }
  return 0;
}
#define SOS_UNIT_MS 90UL  // [V57] unit of the SOS: 34 units = 3.06 s per cycle (the other sounds / patterns use steps of 125 ms)
inline unsigned long alSndUnit(int mel) {  // [V93] one unit per RTTTL sound (was: RT_UNIT_MS for all but SOS / Final Countdown / Tetris)
  if (mel == AL_SND_SOS) return SOS_UNIT_MS;
  if (mel == AL_SND_FC) return FC_UNIT_MS;
  if (mel >= AL_SND_FWR && mel <= AL_SND_FWS) return FW_UNIT_MS;  // [V95] fireworks: 20 ms steps
  if (mel == AL_SND_TETRIS) return TETRIS_UNIT_MS;
  if (mel == AL_SND_XMAS) return XMAS_UNIT_MS;
  if (mel == AL_SND_JB) return JB_UNIT_MS;
  if (mel == AL_SND_HALLO) return HW_UNIT_MS;
  if (mel == AL_SND_ADDAMS) return AD_UNIT_MS;
  if (mel == AL_SND_TOCC) return TOCC_UNIT_MS;
  if (mel == AL_SND_WW) return WW_UNIT_MS;    // [V95]
  if (mel == AL_SND_JBM) return JBM_UNIT_MS;  // [V95]
  if (mel >= AL_SND_RT0 && mel <= AL_SND_RT1) return RT_UNIT_MS;
  if (mel >= AL_SND_NK1 && mel <= AL_SND_NK3) return NK_UNIT_MS;
  return 125UL;
}
inline int alSndLen(int mel) { return mel == AL_SND_SOS ? (int)(sizeof(AL_SOS) - 1) : (mel >= AL_SND_RT0 && mel <= AL_SND_RT1) ? alRtLen(mel) : mel == AL_SND_HB ? alHbLen() : (mel >= AL_SND_NK1 && mel <= AL_SND_NK3) ? alSeqLen(mel) : 16; }  // [V57] steps of 125 ms of one cycle of the sound
inline uint16_t alSndNote(int mel, int step16) {  // [V56] note of the sound at step 0..15 (125 ms); the old sounds have 8 steps of 250 ms. [V57] SOS: step 0..33
  if (mel == AL_SND_HB) return alHbNote(step16);  // [V82]
  if (mel >= AL_SND_RT0 && mel <= AL_SND_RT1) return alRtNote(mel, step16);  // [V84d] Nokia 3310
  if (mel >= AL_SND_NK1 && mel <= AL_SND_NK3) return alSeqNote(mel, step16);  // [V84] Nokia style
  if (mel == AL_SND_SOS) {
    const int n = alSndLen(mel);
    if (step16 < 0 || step16 >= n) step16 %= n;
    const bool on = (AL_SOS[step16] == '1');
    return on ? (alBzToneOn ? (uint16_t)AL_SOS_HZ : (uint16_t)1) : (uint16_t)0;
  }
  if (mel >= 0 && mel <= 3) return alMelNote(mel, step16 >> 1);
  if (mel >= 15 && mel <= 24) {  // [V84] notification sounds
    uint16_t f = AL_SND3[mel - 15][step16];
    return alBzToneOn ? f : (f ? 1 : 0);
  }
  if (mel >= 28 && mel <= 35) {  // [V84c] rhythms of the active buzzer
    uint16_t f = AL_SND4[mel - 28][step16];
    return alBzToneOn ? f : (f ? 1 : 0);
  }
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

bool gmToneOn = false;      // [V205] a game note (Simon) is playing
uint8_t gmVol = 0;          // [V206] volume of the game note in percent (5..100), 0 = the volume of the alarms
unsigned alBzCurF = 0;      // [PIN-FIX] note that is playing now (0 = silence)
unsigned alBzPausedF = 0;   // [PIN-FIX] note that was paused during an LED transmission (ESP8266)
void alBzNote(unsigned freq) {  // 0 = silence
  if (alBzPin < 0) return;
  alBzCurF = freq;
  if (alBzToneOn) {
    const unsigned vol = (gmToneOn && gmVol) ? gmVol : (alBzIdx == AL_SIG_IDX) ? sigVol : vbCfg.bzVol;  // [V82] own volume for a notification, [V56] 5..100 %: below 100 the duty cycle of the tone is reduced (max = 50 %); the effect depends on the buzzer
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

void alBzShowPause() {
#if !defined(ESP32)
  if (alBzPin >= 0 && alBzToneOn && alBzCurF) { alBzPausedF = alBzCurF; alBzNote(0); }
#endif
}
void alBzShowResume() {
#if !defined(ESP32)
  if (alBzPausedF) { const unsigned f = alBzPausedF; alBzPausedF = 0; if (alBzPin >= 0 && alBzToneOn) alBzNote(f); }
#endif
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
  "4040400044404440444000404040000000",  // 12: [V57] SOS in Morse code (... --- ...), 34 units of 90 ms = 3.06 s: dot 1, dash 3 (full strength)
  AD_SNAP  // [V93] 13 (VB_PAT_SNAP): finger snaps of The Addams Family, unit AD_UNIT_MS, same length as the sound 77 (192 units)
};
inline int alVbPatOf(int idx) {  // [V57] vibration of an entry: pattern 0..VB_NPAT-1, VB_NPAT = none
  if (idx == AL_SIG_IDX) return sigVib <= VB_NPAT ? (int)sigVib : (int)VB_NPAT;  // [V82] notification
  if (idx < 0 || idx >= AL_MAX) return vbCfg.pat;
  const uint8_t v = vbCfg.ep[idx];
  return v <= VB_NPAT ? (int)v : (int)vbCfg.pat;
}
inline int vbPatLen(int pat) { return (int)strlen(VB_PAT[pat]); }
inline unsigned long vbPatUnit(int pat) { return pat == 12 ? SOS_UNIT_MS : (pat == VB_PAT_SNAP) ? AD_UNIT_MS : VB_STEP_MS; }  // [V57] SOS (12): same unit as the buzzer (90 ms) = 3.06 s per cycle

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
  return (int)(alBzIdx == AL_SIG_IDX ? sigPow : vbCfg.pow) * (VB_PAT[pat][step] - '0') / 4; }  // [V82] own strength for a notification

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
  const long elSndL = (long)el - (alBzIdx == AL_SIG_IDX ? (long)sigSndDelay : 0L);  // [V94] the sound of the countdown may start later than its vibration
  const bool sndWait = (elSndL < 0);
  const unsigned long elS = sndWait ? 0UL : (unsigned long)elSndL;
  int sb = (int)((elS / alSndUnit(mel)) % (unsigned long)alSndLen(mel));
  const bool fwLoop = (alBzIdx == AL_SIG_IDX && mel == AL_SND_FWC && !sigVibLoop);  // [V96] fireworks cycle as a signal: driven by the events of the animation
  bool fwHold = false;
  if (fwLoop && !sndWait) {
    static uint8_t lastEv = 0;
    if (fwSndEv != lastEv) { lastEv = fwSndEv; fwCycVar = (uint8_t)random(3); fwLoopNo = 0; }  // every launch / burst: new random variant
    if (fwSndPh == 0) fwHold = true;  // no rocket yet: silence
    else if (fwSndPh == 1) {  // whistle: steps 0..30 stretched over the rise of the rocket, the last one is held until the burst
      const int p = (int)(((millis() - fwSndT0) * (unsigned long)FW_LOOP0) / (fwSndDur ? fwSndDur : 1UL));
      sb = p >= FW_LOOP0 ? FW_LOOP0 - 1 : p;
    } else {  // burst: explosions + crackles from the moment of the burst, in continuous (steps 31..149 again and again) until the next launch
      const unsigned long u = (millis() - fwSndT0) / FW_UNIT_MS;
      const unsigned long n = (unsigned long)(alSndLen(mel) - FW_LOOP0);
      sb = FW_LOOP0 + (int)(u % n);
      const int ln = (int)(u / n);
      if (ln != fwLoopNo) { fwLoopNo = ln; fwCycVar = (uint8_t)random(3); }
    }
  }
  const int vp = alVbPatOf(alBzIdx);  // [V57] vibration of THIS entry (VB_NPAT = none)
  bool vOn = (vp < VB_NPAT);
  const bool vSnap = (vp == VB_PAT_SNAP);  // [V93] finger snaps: they run on their own clock (no restart at every second of the New Year countdown), in step with the sound 77 (both start together, same unit, same length)
  const unsigned long elV = (alBzIdx == AL_SIG_IDX && sigVibLoop && !vSnap) ? (millis() - sigVibT0) % 1000UL : el;  // [V92] countdown: the pattern restarts at every digit = one pulse per second
  int sv = vOn ? (int)((elV / vbPatUnit(vp)) % (unsigned long)vbPatLen(vp)) : 0;
  bool sndOn = (mel != 4) && !sndWait;
  if (alBzIdx == AL_SIG_IDX) {  // [V82] a notification plays ONE cycle of the sound / of the vibration, then stops (the text may go on)
    const unsigned long cs = (mel != 4) ? (unsigned long)alSndLen(mel) * alSndUnit(mel) : 0UL;
    const unsigned long cv = vOn ? (unsigned long)vbPatLen(vp) * vbPatUnit(vp) : 0UL;
    if (fwLoop) {  // [V96] fireworks: the sound never ends by itself (sigStop() or the next animation stops / restarts it); the vibration follows the sound (see vbDrive below)
      sv = 0;
      if (fwHold) sndOn = false;
    } else if (sigVibLoop && vOn) {  // [V92] countdown: the vibration goes on in a loop until sigStop() (end of the effect), the sound ends after its cycle
      if (sndOn && elS >= cs) sndOn = false;
    } else if (el >= (sigLoopMs ? sigLoopMs : max(cs, cv))) { alBzIdx = -1; alBzStep = -1; alSoundOff(); return; }
  }
  const bool vGap = (alBzIdx == AL_SIG_IDX && sigVibLoop && vOn && !vSnap && elV >= 875UL);  // [V92] countdown: the LAST 125 ms of every second are OFF, so every second starts a clearly separate pulse (a wave that never reaches 0 is felt as one continuous vibration)
  const int key = (sndOn ? sb : 0) * 256 + sv + (sndOn ? 0 : (1 << 20)) + (vGap ? (1 << 21) : 0);  // changes whenever the buzzer or the vibrator reaches a new step ([V93] 256 instead of 64: the snap pattern has 192 steps)
  if (key == alBzStep) return;
  if (alBzStep == -1) alBzLastF = 0xFFFF;  // a new ring: send the first note in any case
  alBzStep = key;
  if (alBzPin >= 0 && mel != 4) {  // 4 = silent buzzer ...
    const uint16_t f = sndOn ? alSndNote(mel, sb) : (uint16_t)0;  // [V92] cycle over: silence
    if (f != alBzLastF) { alBzLastF = f; alBzNote(f); }
  }
  if (vbPin >= 0) {
    if (fwLoop && vOn) {  // [V96] fireworks: the vibration FOLLOWS THE SOUND, step by step (same 20 ms steps): the rocket = soft vibration that rises, explosions (dense notes) = full strength, crackle = one short pulse per tick, silence = off. The pattern chosen is only the on / off switch of the vibration.
      const bool nOn = sndOn && alSndNote(mel, sb) != 0;
      const int lvl = !nOn ? 0 : (sb < FW_LOOP0 ? 1 + (sb * 3) / FW_LOOP0 : 4);
      vbDrive((int)sigPow * lvl / 4);
    } else vbDrive((vOn && !vGap) ? vbLevelPct(vp, sv) : 0);
  }  // ... the vibrator is independent and still vibrates
}

bool sigForced = false;  // [V82] the pins were prepared although the switch of the alarm options is off (released again by sigStop)
void sigStart(uint8_t mel, uint8_t vib) {  // [V82] sound + vibration of a birthday / special date / countdown. Independent of the switches of the alarm options: it is enough that a buzzer / vibrator is declared (pin) in System > Hardware
  sigLoopMs = 0;  // [V213]
  sigSndDelay = 0;  // [V94]
  sigVibLoop = false;  // [V92] default: one cycle (birthdays, greetings); only the New Year countdown sets it after sigStart()
  sigVibT0 = millis();
  if (mel == 4 && vib >= VB_NPAT) return;  // nothing chosen
  if (alRing >= 0 || (alBzIdx >= 0 && alBzIdx != AL_SIG_IDX)) return;  // an alarm / reminder rings: never disturb it
  const uint8_t oB = al2.bzOn, oV = vbCfg.on;
  if (mel != 4) al2.bzOn = 1;          // only what is needed for this signal
  if (vib < VB_NPAT) vbCfg.on = 1;
  alBzInit();  // prepares the pins (nothing happens without a valid pin)
  vbInit();
  al2.bzOn = oB; vbCfg.on = oV;
  sigForced = (alBzPin >= 0 && !oB) || (vbPin >= 0 && !oV);
  if (alBzPin < 0 && vbPin < 0) return;
  sigMel = mel;
  fwLoopNo = 0; fwSndPh = 0;  // [V96]
  if (mel == AL_SND_FWC) fwCycVar = (uint8_t)random(3);  // [V95] one of the 3 variants of the fireworks cycle, at random
  sigVib = vib;
  sigVol = sigVolOvr >= 0 ? (uint8_t)sigVolOvr : sgActive().vol;  // [V82] own volume / strength, independent of the alarms ([V85] the greetings have their own)
  sigPow = sigPowOvr >= 0 ? (uint8_t)sigPowOvr : sgActive().pow;
  alRingT0 = millis();
  alBzStep = -1;
  alBzIdx = AL_SIG_IDX;
}
void sigStop() {
  sigVolOvr = -1; sigPowOvr = -1;  // [V85]
  sigLoopMs = 0;  // [V213]
  sigVibLoop = false;  // [V92]
  sigSndDelay = 0;  // [V94]
  if (alBzIdx == AL_SIG_IDX) { alBzIdx = -1; alBzStep = -1; alSoundOff(); }
  if (sigForced) { sigForced = false; alBzInit(); vbInit(); }  // pins back to the state of the alarm options (released while the switches are off)
}

void alBzTestRun() {  // web page: test of the buzzer = 2 seconds of the chosen rhythm / melody
  alBzInit();
  if (alBzPin < 0) return;
  // [V94] BUG "the test is choppy, the real alarm is not": the test sent the note to the buzzer at EVERY step, even when it was the same as the one before, and every send restarts the tone (a click / a gap between steps of one long note). Now like alBzTick(): a note is sent only when it CHANGES, and the steps follow the clock (millis) instead of adding up waits.
  const uint8_t mel = al2.bzMel;
  const unsigned long unit = alSndUnit(mel), total = (unsigned long)alSndLen(mel) * unit, t0 = millis();  // [V56] 16 steps of 125 ms ([V57] SOS: 34 steps)
  int lastSt = -1;
  uint16_t lastF = 0xFFFF;
  for (;;) {
    const unsigned long el = millis() - t0;
    if (el >= total) break;
    const int st = (int)(el / unit);
    if (st != lastSt) {
      lastSt = st;
      const uint16_t f = alSndNote(mel, st);
      if (f != lastF) { lastF = f; alBzNote(f); }
    }
    if (!fxWait(5)) break;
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

// ---------------------------------------------------------------------------------------------------------------------------------
// [V85] NEW YEAR COUNTDOWN: on 31.12. from 23:59:01 the seconds left are shown as two big digits (3 x 5 font, doubled in height = 3 x 10 LEDs each, the block of the
// alarm time) on the matrix: 59, 58 ... 1, red for the last 10 seconds. The loop ends at midnight; the greeting of 1 January follows at once.
// ---------------------------------------------------------------------------------------------------------------------------------
// [V179] The digits are WHITE and FILL WITH RED from the bottom, line by line (10 lines): 59 = all white, 10 = all red (49 seconds for the 10 lines), 9..1 = red.
// Fade in of the new digit from 10 to 1 (NY_CD_START % -> 100 % in NY_FADE_MS, linear); there is no fade out: the old digit is replaced at once.
#define NY_CD_START 25  // [V179] brightness (%) at which a new digit appears: not dark, it must light up quickly
static uint32_t nyCdCol(int sec, int line, int pct) {  // line 0 = top .. 9 = bottom of the digit block
  const int filled = (sec <= 10) ? 10 : constrain(((59 - sec) * 10) / 49, 0, 10);  // lines (from the bottom) already red
  uint32_t col = ((9 - line) < filled) ? pixels.Color(220, 0, 0) : pixels.Color(255, 255, 255);
  if (pct < 100) col = txtDimColor(col, max(1, pct));
  return col;
}

void nyCdPaint(int sec, int pct = 100) {  // [V114] pct = brightness 1..100 (fade in of the last 10 seconds); 9..1 = ONE centred digit, 59..10 = two digits
  char d[3];
  snprintf(d, sizeof(d), "%02d", constrain(sec, 0, 99));
  const char* ds = (sec <= 9) ? d + 1 : d;  // [V114] one digit from 9 to 1
  const int nd = (int)strlen(ds);
  dunkel();
  if (plate16()) {  // [V87] 16 x 16: bigger digits, centred on the inner 14 x 14 matrix: every pixel of the 3 x 5 font = 2 x 2 LEDs -> 6 x 10 per digit, gap of 2 columns (6 + 2 + 6 = 14), 2 free rows above and below
    const int x0 = (nd == 1) ? 4 : 0;  // [V114] one digit (6 wide) centred on the 14 columns: 4 free columns on each side
    for (int k = 0; k < nd; k++)
      for (int r = 0; r < 5; r++)
        for (int c = 0; c < 3; c++)
          if (TXT_FONT3X5[ds[k] - '0'][r] & (4 >> c))
            for (int j = 0; j < 2; j++)
              for (int i = 0; i < 2; i++) setPx(imgLed(x0 + k * 8 + 2 * c + i, 2 + 2 * r + j), nyCdCol(sec, 2 * r + j, pct));
  } else {
    int x = (nd == 1) ? (txtCols() - 3) / 2 : alNumX();  // [V114] one digit (3 wide): centred on the window
    for (int k = 0; k < nd; k++, x += 4)
      for (int r = 0; r < 5; r++)
        for (int c = 0; c < 3; c++)
          if (TXT_FONT3X5[ds[k] - '0'][r] & (4 >> c))
            for (int j = 0; j < 2; j++) {  // every row of the font = 2 lines
              int led = alLed(x + c, 2 * r + j);
              if (led >= 0) setPx(led, nyCdCol(sec, 2 * r + j, pct));
            }
  }
  showLimited();
}

// [V114] [V179] From 10 to 1 every new digit FADES IN (NY_CD_START % -> full brightness in NY_FADE_MS, linear: it lights up quickly) - no fade out, the previous digit is replaced at once. t0 = moment the digit appeared, pct = brightness shown now.
#define NY_FADE_MS 300UL
static void nyCdFade(int left, unsigned long t0, int& pct) {
  if (left > 10 || left < 1 || pct >= 100) return;
  const unsigned long e = millis() - t0;
  int want = (e >= NY_FADE_MS) ? 100 : NY_CD_START + (int)((e * (100UL - NY_CD_START)) / NY_FADE_MS);
  if (want < 1) want = 1;
  if (want == pct) return;
  pct = want;
  nyCdPaint(left, pct);
}

// [V94] The VIBRATION of the countdown starts with the first digit; the SOUND is delayed (sigSndDelay) so that its last note ends exactly with the countdown: delay = time left - length of the sound (0 = a longer sound starts at once). (A plain function, not a lambda: the Arduino prototype generator gets lost with lambdas.)
static unsigned long nySndDelay(int left, unsigned long dT0, unsigned long sigLen) {
  const long rem = (long)left * 1000L - (long)(millis() - dT0);  // ms left until the end of the countdown
  return (rem > (long)sigLen) ? (unsigned long)(rem - (long)sigLen) : 0UL;
}

void nyCountdownRun(int testSecs) {  // testSecs > 0: test (counts down from this value, any date); 0 = real countdown until midnight
  int last = -1;
  unsigned long digT0 = 0;  // [V92] moment of the last digit change
  int cdPct = 100;          // [V114] brightness of the digit shown (fade in 5..1)
  bool sigOn = false;  // [V89] sound / vibration of the countdown (option fgCdSv): ONE cycle of the chosen sound, stopped at the end of the countdown (the greeting then plays its own sound)
  const uint8_t cdS = fgCfg.sOn ? fgCfg.cdSnd : (uint8_t)4;            // [V90] the main switches of the greetings (sound / vibration) also decide for the countdown: OFF = no sound / no vibration
  const uint8_t cdV = fgCfg.vOn ? fgCfg.cdVib : (uint8_t)VB_NPAT;
  const bool wantSig = fgCfg.cdSv && (cdS != 4 || cdV < VB_NPAT);
  const unsigned long sigLen = (cdS != 4) ? (unsigned long)alSndLen(cdS) * alSndUnit(cdS) : 60000UL;  // a long sound starts at once, a shorter one so that it ENDS at midnight
  if (testSecs > 0) {
    const unsigned long t0 = millis();
    for (;;) {
      const int left = testSecs - (int)((millis() - t0) / 1000UL);
      if (left <= 0) break;
      if (left != last) { last = left; digT0 = millis(); cdPct = (left <= 10) ? NY_CD_START : 100; if (sigOn) sigVibT0 = digT0; nyCdPaint(left, cdPct); }
      if (wantSig && !sigOn) { sigOn = true; sigVolOvr = fgCfg.vol; sigPowOvr = fgCfg.pow; sigStart(cdS, cdV); sigVibLoop = true; sigVibT0 = digT0; sigSndDelay = nySndDelay(left, digT0, sigLen); }  // [V94] the vibration starts with the first digit, the sound is delayed so that its LAST NOTE ends with the countdown
      nyCdFade(left, digT0, cdPct);
      if (!fxWait(40)) { if (sigOn) sigStop(); return; }
    }
    if (sigOn) sigStop();
    dunkel();
    showLimited();
    return;
  }
  for (;;) {
    handleTime();  // the loop is blocked here: read the time ourselves
    if (!timeValid || !(iMonth == 12 && iDay == 31 && iHour == 23 && iMinute == 59)) break;  // midnight reached (or the time is gone): back to the loop
    const int left = 60 - iSecond;  // 60 at 23:59:00, 59 at 23:59:01 ... 1 at 23:59:59
    if (left != last && left <= 59) { last = left; digT0 = millis(); cdPct = (left <= 10) ? NY_CD_START : 100; if (sigOn) sigVibT0 = digT0; nyCdPaint(left, cdPct); }
    if (wantSig && !sigOn && left <= 59) { sigOn = true; sigVolOvr = fgCfg.vol; sigPowOvr = fgCfg.pow; sigStart(cdS, cdV); sigVibLoop = true; sigVibT0 = digT0; sigSndDelay = nySndDelay(left, digT0, sigLen); }  // [V94] the vibration starts with the first digit (23:59:01), the sound later so that the LAST NOTE ends exactly at midnight
    if (left <= 59) nyCdFade(left, digT0, cdPct);
    if (!fxWait(40)) { if (sigOn) sigStop(); return; }
  }
  if (sigOn) sigStop();
}

void nyCountdownTick() {  // called once per loop pass
  if (!fgCfg.cd || !timeValid) return;
  if (iMonth == 12 && iDay == 31 && iHour == 23 && iMinute == 59) nyCountdownRun(0);
}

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
      if (scroll) { alScrollWord = alCfg.e[idx].kind ? W_RAPPEL : W_ALARME; scrollMsg(msg.c_str(), false, alTextColor(), xt.cusSpeed); alScrollWord = -1; }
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
    scrollMsg(msg.c_str(), false, alTextColor(), xt.cusSpeed);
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

// [V217] Night mode "display off": the brightness can be 0 when an alarm / reminder starts, so it is set here while it rings.
// NightModeActive keeps lumTick() / the ping function from changing it meanwhile. LEDs switched off by hand / by the ping monitor stay off.
struct AlWakeScope {
  bool on, oldNight;
  uint8_t oldB;
  AlWakeScope() {
    on = displayoff && useNightLEDs != -1 && LEDsON && RESTmanLEDsON;
    oldNight = NightModeActive;
    oldB = pixels.getBrightness();
    if (!on) return;
    const bool night = nightTimeNow();  // false = the night has just ended, the day picture was not drawn yet
    NightModeActive = night;
    pixels.setBrightness(night ? max(curIntensityNight(), 1) : curIntensity());
  }
  ~AlWakeScope() {
    if (!on) return;
    NightModeActive = oldNight;
    pixels.setBrightness(oldB);
  }
};

void alFire(int i, bool real) {  // real = false: test from the web page (a once-only alarm stays armed)
  if (i < 0 || i >= alCfg.n) return;
  Serial.printf("Alarm %d: %02d:%02d, %s%s\n", i + 1, alCfg.e[i].h, alCfg.e[i].m, alCfg.e[i].kind ? "reminder" : "alarm", real ? "" : " (test)");
  if (real && alCfg.e[i].days == 0) {  // once: it switches itself off
    alCfg.e[i].on = 0;
    alWrite();
  }
  if (real && alCfg.e[i].kind == 1 && alNightOff()) {  // [V219] a reminder that is due at night is dropped: no sound, no light
    Serial.println(F("Reminder skipped: night mode, display off"));
    return;
  }
  AlWakeScope wake;  // [V217]
  if (alCfg.e[i].kind == 1) alRemind(i, !real);  // [V36] test (real = false): one cycle only
  else alRingRun(i, !real);
}

// [V57] LIVE TEST of the buzzer / vibrator: the web page sends the values on screen with the test command (nothing is saved). -1 = not sent: the saved setting is used.
int tstBzType = -1, tstBzMel = -1, tstBzVol = -1;  // buzzer: type 0 / 1, sound, volume of a passive buzzer
int tstVbPat = -1, tstVbPow = -1;                  // vibrator: pattern, strength

void alTick() {  // called from loop()
  if (alBzTestReq) {  // [V34] test of the buzzer from the web page
    alBzTestReq = false;
    animAbortReq = false;  // [V92] a stale stop request (Stop button, other test) would end the test after its first step (fxWait() false) = "no sound"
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
    animAbortReq = false;  // [V92] a stale stop request would end the test after its first step (fxWait() false) = "no vibration"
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
      // [V83] only the values that are SENT are taken: the page may send the sound test and the vibration test one after the other, the second request must not erase the values of the first (it played the SAVED sound / pattern)
      if (!d["type"].isNull()) tstBzType = (int)(d["type"] | -1);
      if (!d["mel"].isNull()) tstBzMel = (int)(d["mel"] | -1);
      if (!d["vol"].isNull()) tstBzVol = (int)(d["vol"] | -1);
      if (!d["pat"].isNull()) tstVbPat = (int)(d["pat"] | -1);
      if (!d["pow"].isNull()) tstVbPow = (int)(d["pow"] | -1);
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
  if (alIdleInfoPend) {  // [V223] a short press while a recall waits: no second press within AL_DBL_MS = it was a single press, show the information / the night time
    if (alSnoozeIdx < 0 || alIdleRelT == 0) alIdleInfoPend = false;
    else if (!buttonDown && millis() - alIdleRelT >= AL_DBL_MS) {
      alIdleInfoPend = false;
      alIdleRelT = 0;
      if (animWaitDepth == 0 && !chrOn && !tmrActive && !playActive && !lampMode) {
        if (displayoff && useNightLEDs != -1 && nightTimeNow()) nightPeekReq = true;  // night mode "display off": the time for a while
        else { btnInfoReq = true; btnInfoReqT = millis(); }
      }
    }
  }
  if (digitalRead(al2.btnPin) == HIGH) {  // not pressed (pull-up). A released button cancels everything:
    if (buttonDown && animWaitDepth > 0) {  // [BTNSTOP] short press (30 ms .. 1.5 s) while an animation / text / greeting / sound runs: stop it (no alarm rings here, see above)
      const unsigned long heldA = millis() - buttonDownSince;
      if (heldA >= 30UL && heldA < 1500UL) {
        const bool wasInfo = btnInfoRun;  // [BTNINFO] the text that runs was started by the button: press again = the next information at once
        animBtnAbort = true;
        ntfQn = 0;  // [NTFX] the notifications that still wait are dropped too: "stop" = nothing more
        cancelRunningTest();
        if (wasInfo) { btnInfoReq = true; btnInfoReqT = millis(); }
      }
    } else if (buttonDown && animWaitDepth == 0 && alSnoozeIdx < 0 && !chrOn && !tmrActive && !playActive && !lampMode) {  // [BTNINFO] nothing runs: short press = show the next information
      const unsigned long heldI = millis() - buttonDownSince;
      if (heldI >= 30UL && heldI < 1500UL) {
        if (displayoff && useNightLEDs != -1 && nightTimeNow()) nightPeekReq = true;  // [V186] night mode "display off": show the time for a while (DayNightMode)
        else { btnInfoReq = true; btnInfoReqT = millis(); }
      }
    }
    if (buttonDown && alSnoozeIdx >= 0) {  // [V51] a recall (snooze) is waiting: two short presses within AL_DBL_MS cancel it, RAPPEL + NOK
      unsigned long nowR = millis(), heldR = nowR - buttonDownSince;
      if (heldR >= 30UL && heldR < 600UL) {
        if (alIdleRelT != 0 && nowR - alIdleRelT < AL_DBL_MS) {
          alIdleRelT = 0;
          alIdleInfoPend = false;  // [V223] double press: the recall is cancelled, no information
          alSnoozeIdx = -1;
          alAutoCnt = 0;
          buttonDown = false;
          buttonCorners = 0;
          flashSaveOk(false, 4);
          return;
        }
        alIdleRelT = nowR | 1;
        alIdleInfoPend = true;  // [V223] a single press shows the information (or the night time) after AL_DBL_MS
      } else { alIdleRelT = 0; alIdleInfoPend = false; }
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
  if (btnInfoRun && animWaitDepth > 0 && held >= BTN_INFO_EXIT_MS) {  // [BTNINFO] [V120] held for 0.5 s while an information (date, temperature ...) shows: stop it and go back to the time (the cycle starts again with the date)
    animBtnAbort = true;
    ntfQn = 0;
    cancelRunningTest();   // also drops a pending "next information"
    alBtnWaitRel = true;   // ignore the button until it is released: no WiFi reset countdown, no new information
    buttonCorners = 0;
    return;
  }
  if (held >= BUTTON_HOLD_MS) {  // held long enough: reset the WiFi (does not return, the clock restarts)
    buttonDown = false;
    Serial.println("WiFi reset button held for " + String(BUTTON_HOLD_MS / 1000) + " s - resetting the WiFi...");
    if (xt.pass[0] || xt.apPass[0]) {  // [V64] forgotten passwords: the PHYSICAL button also removes the update password AND the hotspot password (not /clockwifireset or /api/wifireset: they are open on the network)
      memset(xt.pass, 0, sizeof(xt.pass));
      memset(xt.apPass, 0, sizeof(xt.apPass));
      writeXtConfig();
      Serial.println(F("Update password and hotspot password removed (button held)."));
    }
    if (pnCfg.pin[0]) {  // [PIN] the PIN code of the web page too (same rule: only the PHYSICAL button)
      memset(pnCfg.pin, 0, sizeof(pnCfg.pin));
      pnWrite();
      Serial.println(F("PIN code of the web page removed (button held)."));
    }
    ClockWifiReset();
    return;
  }
  if (btnInfoRun && animWaitDepth > 0) return;  // [BTNINFO] an information shows: no WiFi reset warning (the 0.5 s hold brings the time back)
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
          setPx(legacyLedIdx(i), xmasColorFor(xmasPerLetter() ? i : w));   // [V175] per letter / per word of the active colour (Christmas or Halloween)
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
  int bs; uint8_t br, bg, bb;
  if ((switchOn) && hourBlinkNow(bs, br, bg, bb)) {  // [V80] real blink or test of the web page
    // [V81] FIX: the word is ALWAYS drawn with setLED() first (also on the blink seconds), so the colour counters of the rainbow / Christmas colour advance and the words
    // after the hour keep their colours. The effect (blink / fade / wave, colour or rainbow) is then painted over the letters of the hour word only.
    setLED(ledNrFrom, ledNrTo, switchOn);
    bfRecord(ledNrFrom, ledNrTo);
    bfPaint(bfElapsed(), bs, br, bg, bb);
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
      pixels.ovlClear();  // [V187] also removes the night A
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
#if defined(ESP32)
  WiFi.setSleep(false);  // [V67] no WiFi modem sleep (faster web page / API); see WIFI_check()
#endif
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
#if defined(ESP32)
    WiFi.setSleep(false);  // [V67] ESP32: the WiFi modem sleep (default of the core) adds 100+ ms of latency per request -> slow web page; off at every (re)connection
#endif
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
  otaHoldBri(50);  // [V76] frozen at the last known auto brightness (50 = the former fixed value when the light sensor is off)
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
  otaHoldBri(50);  // [V76] frozen at the last known auto brightness (50 = the former fixed value when the light sensor is off)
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
  otaHoldBri(50);  // [V76] frozen at the last known auto brightness (50 = the former fixed value when the light sensor is off)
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
  otaHoldBri(50);  // [V76] frozen at the last known auto brightness (50 = the former fixed value when the light sensor is off)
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
  server.on("/api/hist", HTTP_GET, GUARD(handleApiHist));  // [V122] 48 h history of the dashboard graph
  server.on("/api/lum", HTTP_GET, GUARD(handleApiLum));  // [V49] light sensor only (small answer, fast refresh of the LED tab)
  server.on("/api/config", HTTP_POST, GUARD(handleApiConfig));
  server.on("/api/restart", HTTP_POST, GUARD(handleApiRestart));
  server.on("/api/shownow", HTTP_POST, GUARD(handleApiShowNow));
  server.on("/api/emoji", HTTP_POST, GUARD(handleApiEmoji));  // [V5]
  server.on("/api/play", HTTP_POST, GUARD(handleApiPlay));    // [V5]
  server.on("/api/hang", HTTP_ANY, GUARD(handleApiHang));
  server.on("/api/c4", HTTP_ANY, GUARD(handleApiC4));
  server.on("/api/pong", HTTP_ANY, GUARD(handleApiPong));
  server.on("/api/scores", HTTP_ANY, GUARD(handleApiScores));  // [FORK] scores in RAM  // [FORK] shared Pong (relay in RAM)    // [FORK] shared Connect 4 (state in RAM)    // [V201] shared hangman (state in RAM)
  server.on("/api/tone", HTTP_ANY, GUARD(handleApiTone));    // [V205] one short note of the buzzer (game SIMON)
  server.on("/api/wifireset", HTTP_POST, GUARD(handleApiWifiReset));
  server.on("/api/cornertest", HTTP_POST, GUARD(handleApiCornerTest));
  server.on("/api/lumreset", HTTP_POST, GUARD(handleApiLumReset));  // [V17] reset the learned light sensor range
  server.on("/api/sensorforget", HTTP_POST, GUARD(handleApiSensorForget));  // [V116]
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

// [FORK] ringing state for the web page (Snooze / Stop buttons): 0 = nothing rings, 1 = an alarm rings, 2 = a reminder rings
int alRingBits() {
  const int i = alRing;
  if (i < 0) return 0;
  return (i < alCfg.n && alCfg.e[i].kind == 1) ? 2 : 1;
}

void handleApiLum() {
  JsonDocument doc;
  doc["alSnz"] = alSnzBits();  // [FORK] the page polls this small answer to blink the A / R in its preview
  doc["alRing"] = alRingBits();  // [FORK] [V143] 0 = none, 1 = alarm rings, 2 = reminder rings (Snooze / Stop buttons of the page)
  doc["lumRaw"] = lumRaw;
  doc["lumPos"] = (int)(lumPosF * 1000.0f + 0.5f);  // [V50] position in the range, per mille
  doc["lumTgt"] = lumTgtMil();    // [V75] target position, per mille
  doc["lumFrom"] = lumFromMil();  // [V75] origin of the running fade, per mille
  doc["lumNow"] = brightnessNow();  // [V177] brightness really sent to the LEDs now (0 = night mode display off, Min / Night value = night dimmed), not the sensor value
  doc["hseq"] = histSeq;  // [V122] the dashboard polls this small answer: a new number = a new sample, the page then loads /api/hist
  {  // [V168] live temperature / humidity / pressure for the page (like /api/state, but read at most once per second: I2C sensors, the page polls at 10 Hz).
     // Without them the page falls back to the heavy /api/state every 3 s on every tab.
    static unsigned long lvMs = 0;
    static float lvT = NAN, lvH = NAN, lvP = NAN;
    if (lvMs == 0 || millis() - lvMs >= 1000UL) {
      lvMs = millis();
      float t, h, p;
      lvT = lvH = lvP = NAN;
      if (readTempHum(t, h)) { lvT = t; lvH = h; }
      if (readPressure(p)) lvP = p;
    }
    if (!isnan(lvT)) { doc["tempVal"] = serialized(String(lvT, 1)); doc["tempRaw"] = serialized(String(lvT, 2)); }
    if (!isnan(lvH)) { doc["humVal"] = (int)(lvH + 0.5f); doc["humRaw"] = serialized(String(lvH, 1)); }
    if (!isnan(lvP)) doc["pressVal"] = serialized(String(lvP, 1));
  }
  doc["lumLo"] = (int)(lum.adcMax < lum.adcMin ? 0 : lum.adcMin);
  doc["lumHi"] = (int)(lum.adcMax < lum.adcMin ? 0 : lum.adcMax);
  doc["lumLearned"] = lum.learned != 0;
  { float rl, rh; lumRange(rl, rh); doc["lumFilt"] = (int)(lumFilt < 0 ? lumRaw : lumFilt + 0.5f); doc["lumRLo"] = (int)(rl + 0.5f); doc["lumRHi"] = (int)(rh + 0.5f); }  // [V50] the smoothed value and the range the clock really uses (with the minimum gap)
  sendJson(200, doc);
}

// [V122] History of the dashboard graph: {"step":300,"seq":N,"t":epoch,"last":"YYYY-MM-DDTHH:MM:SS","temp":[...],"hum":[...],"baro":[...]}
// The oldest first, the newest last (= "t" / "last", local time like status.now; both missing while the clock does not know the time).
// temp = tenths of a degree, hum = percent, baro = tenths of hPa at sea level; null = no value in that slot (the slots stay 5 minutes apart).
// Sent in chunks (about 8 KB in all): no big String / JSON document in the RAM.
void handleApiHist() {
  server.sendHeader("Cache-Control", "no-store");
  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "application/json", "");
  String o;
  o.reserve(700);
  o += F("{\"step\":");
  o += (int)(HIST_STEP_MS / 1000UL);
  o += F(",\"seq\":");
  o += histSeq;
  if (hiLastEpoch) {
    time_t te = (time_t)hiLastEpoch;
    struct tm tl;
    localtime_r(&te, &tl);
    char nb[24];
    snprintf(nb, sizeof(nb), "%04d-%02d-%02dT%02d:%02d:%02d", tl.tm_year + 1900, tl.tm_mon + 1, tl.tm_mday, tl.tm_hour, tl.tm_min, tl.tm_sec);
    o += F(",\"t\":");
    o += hiLastEpoch;
    o += F(",\"last\":\"");
    o += nb;
    o += '"';
  }
  const int s0 = (hiHead + HIST_N - hiCnt) % HIST_N;
  for (uint8_t k = 0; k < 3; k++) {
    o += (k == 0) ? F(",\"temp\":[") : (k == 1) ? F("],\"hum\":[") : F("],\"baro\":[");
    for (uint16_t i = 0; i < hiCnt; i++) {
      const int j = (s0 + i) % HIST_N;
      if (i) o += ',';
      if (k == 0) { if (hiT[j] == HIST_NA_T) o += F("null"); else o += (int)hiT[j]; }
      else if (k == 1) { if (hiH[j] == HIST_NA_H) o += F("null"); else o += (int)hiH[j]; }
      else { if (hiP[j] == HIST_NA_P) o += F("null"); else o += (int)hiP[j]; }
      if (o.length() > 600) { server.sendContent(o); o = ""; }
    }
  }
  o += F("]}");
  server.sendContent(o);
  server.sendContent("");   // end of the chunked answer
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
  JsonArray nmArr = c["nightMin"].to<JsonArray>();  // [V79e] day times in MINUTES [on from, until], Monday first (nightDays stays as the rounded hours)
  for (int d = 0; d < 7; d++) {
    JsonArray day = nmArr.add<JsonArray>();
    day.add((int)nmCfg.s[d]);
    day.add((int)nmCfg.e[d]);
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
  ss["tf"] = (ssCfg.real >> 2) & 3;  // format of the times: 0 = 07:42, 1 = 7:42, 2 = 07h42, 3 = 7h42
  JsonObject pr = c["press"].to<JsonObject>();  // [V99] air pressure text
  pr["on"] = prCfg.on != 0;
  pr["int"] = prCfg.interval;
  pr["speed"] = prCfg.speed;
  pr["unit"] = prCfg.unit;
  pr["alt"] = prCfg.alt;
  pr["style"] = prCfg.style;
  pr["unitOn"] = prCfg.noUnit == 0;  // [V104]
  pr["wx"] = prCfg.wx != 0;          // [V114] weather word after the value
  pr["trend"] = (wdCfg.trend & WD_TREND_PRESS) != 0;  // [V149] arrow (scroll) + symbol (compact)
  c["lang"] = switchLangWeb;
  c["deSpecial"] = DEspecial1;
  c["layout"] = lay.layout;  // [V6]
  c["rowMirror"] = lay.mirror != 0;
  c["maxMA"] = lay.maxMA;
  c["blink"] = blinkTime != 0;
  c["blinkColor"] = colorToHex(blinkCol.r, blinkCol.g, blinkCol.b);  // [FORK]
  c["blinkMode"] = bfCfg.mode;  // [V81] 0 = blink, 1 = fade, 2 = wave
  c["blinkRb"] = bfCfg.rb;      // [V81] 1 = rainbow instead of the blink colour
  c["saveOk"] = blinkCol.saveOff == 0;  // [V78] true = CONFIG + OK flash on the clock when a setting is saved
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
  fxo["halOn"] = (xmasCfg.hal & 1) != 0;  // [V174] Halloween colour of the time (31 Oct)
  fxo["halUnit"] = (xmasCfg.hal >> 1) & 1;  // [V175] its own unit: 0 = every letter, 1 = every word
  fxo["festAll"] = (fx.customUsed & 0x20) != 0;  // [V33] festive effects all day (bit 5 of customUsed)
  fxo["fgSOn"] = fgCfg.sOn != 0;  // [V85] sound + vibration of the greetings
  fxo["fgVOn"] = fgCfg.vOn != 0;
  fxo["fgVol"] = fgCfg.vol;
  fxo["fgPow"] = fgCfg.pow;
  fxo["fgMid"] = fgCfg.mid != 0;
  fxo["fgCd"] = fgCfg.cd != 0;
  fxo["fgS0"] = fgCfg.snd[0]; fxo["fgS1"] = fgCfg.snd[1]; fxo["fgS2"] = fgCfg.snd[2];
  fxo["fgCdSv"] = fgCfg.cdSv != 0;  // [V89] sound / vibration of the New Year countdown
  fxo["fgS3"] = fgCfg.cdSnd;
  fxo["fgV3"] = fgCfg.cdVib;
  fxo["fgV0"] = fgCfg.vib[0]; fxo["fgV1"] = fgCfg.vib[1]; fxo["fgV2"] = fgCfg.vib[2];
  JsonObject tx = c["txt"].to<JsonObject>();
  tx["dateStyle"] = txt.dateStyle;
  tx["tempStyle"] = txt.tempStyle;
  tx["humStyle"] = txt.humStyle;
  tx["dateSpeed"] = txt.dateSpeed;
  tx["tempSpeed"] = txt.tempSpeed;
  tx["humSpeed"] = txt.humSpeed;
  tx["hold"] = txt.holdMs;
  tx["tempDec"] = txt.tempDec != 0;
  tx["tempDecSep"] = WD_DECSEP;  // [V153] 0 point, 1 comma, 2 spaced comma, 3 spaced point
  tx["tempUnit"] = (txt.reserved1 & TXT_NOUNIT_TEMP) == 0;  // [V105]
  tx["humUnit"] = (txt.reserved1 & TXT_NOUNIT_HUM) == 0;
  tx["tempTrend"] = (wdCfg.trend & WD_TREND_TEMP) != 0;  // [V146]
  tx["humTrend"] = (wdCfg.trend & WD_TREND_HUM) != 0;
  tx["tempCmf"] = (wdCfg.trend & WD_CMF_TEMP) != 0;  // [V149]
  tx["humCmf"] = (wdCfg.trend & WD_CMF_HUM) != 0;
  tx["dateYear"] = txt.dateYear != 0;
  tx["dateSep"] = txt.dateSep;  // [V4 CHANGE 4]
  tx["dateFmt"] = txt.dateFmt + ((txt.dateYear == 2 && txt.dateFmt <= 3) ? 5 : 0);  // [V52] [V164] 5..8 = the same formats with the year on 2 digits (choices of the list)
  tx["wordsDate"] = TXT_WORDS(TXT_W_DATE);  // [V79] 0 none, 1 INFO, 2 MESSAGE, 3 INFO + MESSAGE
  tx["wordsTemp"] = TXT_WORDS(TXT_W_TEMP);
  tx["wordsHum"] = TXT_WORDS(TXT_W_HUM);
  tx["wordsPress"] = TXT_WORDS(TXT_W_PRESS);  // [V114]
  tx["wordsSun"] = TXT_WORDS(TXT_W_SUN);
  tx["wordsCus"] = TXT_WORDS(TXT_W_CUS);
  tx["wordsCnt"] = TXT_WORDS(TXT_W_CNT);
  tx["dateTpl"] = (const char*)dfCfg.tpl;  // [V53]
  c["bootText"] = useBootText != 0;
  c["boot1"] = bootText1;
  c["boot2"] = bootText2;
  c["cusText"] = xt.cusText;  // [V16 CHANGE 4]
  c["cusText2"] = cxCfg.t[0];  // [V79h] free texts 2 .. 5 + order (0 = in order, 1 = random)
  c["cusText3"] = cxCfg.t[1];
  c["cusText4"] = cxCfg.t[2];
  c["cusText5"] = cxCfg.t[3];
  c["cusMode"] = cxCfg.mode;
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
  lm["delay"] = lum.delaySec;   // [V74] seconds, 0 = off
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
  s["alRing"] = alRingBits();  // [FORK] [V143] ringing state (see alRingBits)
  s["lumRaw"] = lumRaw;  // Light sensor: live values for the configuration page
  s["lumPos"] = (int)(lumPosF * 1000.0f + 0.5f);  // [V50]
  s["lumTgt"] = lumTgtMil();    // [V75]
  s["lumFrom"] = lumFromMil();  // [V75]
  s["lumNow"] = brightnessNow();  // [V177] same as /api/lum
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
#if defined(ESP32)
  {  // [V66] the web page only offers the GPIO that can really be used (System > Hardware)
    s["psram"] = psramFound();
    JsonArray pb = s["pinsBad"].to<JsonArray>();  // GPIO refused for LED / SDA / SCL / DHT22 / buzzer / vibrator / button (flash, PSRAM, input only)
    for (int g = 0; g < (int)GPIO_NUM_MAX; g++) if (!validPin(g)) pb.add(g);
    JsonArray lp = s["lumPins"].to<JsonArray>();  // GPIO possible for the light sensor (ADC1)
    for (int g = 0; g < (int)GPIO_NUM_MAX; g++) if (lumPinOk(g) && !pinReserved(g)) lp.add(g);
  }
#endif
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
  s["rtcDs"] = rtcDsFound;    // [V97] which RTC chips answer
  s["rtcPcf"] = rtcPcfFound;
  s["htu"] = checkHTU() != 0 && !SNS_DEAD(SN_HTU);
  s["aht"] = checkAHT() != 0 && !SNS_DEAD(SN_AHT);  // [V99] AHT20 (temperature + humidity) and BMP280 / BME280 (air pressure)
  s["bmp"] = checkBMP() != 0 && !SNS_DEAD(SN_BMP);
  {  // [V116] sensors seen once / answering now (bits: 1 GY-21, 2 AHT20, 4 DHT22, 8 BMP280)
    JsonObject sn = s["sns"].to<JsonObject>();
    sn["seen"] = tempCfg.on ? snCfg.seen : (snCfg.seen & ~SN_DHT);
    sn["ok"] = snsOkMask;
  }
  {
    float pv;
    const bool pvOk = readPressure(pv);
    if (pvOk) s["pressVal"] = serialized(String(pv, 1));
    if (checkBMP()) {  // [V114] barometer: history of the last 3 h (tenths of hPa), trend, weather word number (0..6, see BARO_WORD)
      const BaroTrend bt = baroTrend();
      JsonObject b = s["baro"].to<JsonObject>();
      b["n"] = bt.n;
      b["ok"] = bt.ok;
      b["full"] = bt.full;
      b["lvl"] = bt.lvl;
      b["d"] = serialized(String(bt.d3, 1));
      if (pvOk) b["wx"] = baroWxId(pv, bt);
      b["step"] = (int)(HIST_STEP_MS / 60000UL);   // [V123] minutes between two slots: n slots = (n - 1) x step minutes (the page assumed 10 before)
    }
  }
  {  // [V19] current values (DHT22 first, else GY-21 / HTU21D)
    float tv, hv;
    if (readTempHum(tv, hv)) {
      if (!isnan(tv)) s["tempVal"] = serialized(String(tv, 1));
      if (!isnan(hv)) s["humVal"] = (int)(hv + 0.5f);
      if (!isnan(tv)) s["tempRaw"] = serialized(String(tv, 2));  // [V166] unrounded readings: the preview of the trend (manual test value) must use the SAME numbers as the clock (humVal is rounded to an integer: 65 - 57 = 8 = rapid on the page, 65 - 57.4 = 7.6 = moderate on the clock)
      if (!isnan(hv)) s["humRaw"] = serialized(String(hv, 1));
    }
    s["hseq"] = histSeq;  // [V122] the graph history (/api/hist) has a new sample when this number changes
  }
  s["rtcOk"] = rtcTimeValid;
  static const char* const rtcReadNames[] = { "none", "ok", "lostpower", "invalid", "missing" };
  s["rtcStart"] = rtcReadNames[rtcStartRead];  // RTC at startup: time taken over, or why not (lostpower = battery)
  s["timeOk"] = timeValid;
  {  // [V119f] time of the clock for the web page (preview + "Time" row of the System tab): local time of the ESP clock, which is fed by NTP or the RTC
    if (timeValid) {
      struct timeval tv;      // [FORK] with the milliseconds, so the web page shows the seconds exactly (before: whole seconds, up to 1 s late)
      gettimeofday(&tv, nullptr);
      time_t tNow = tv.tv_sec;
      struct tm tl;
      localtime_r(&tNow, &tl);
      char nb[24];
      snprintf(nb, sizeof(nb), "%04d-%02d-%02dT%02d:%02d:%02d", tl.tm_year + 1900, tl.tm_mon + 1, tl.tm_mday, tl.tm_hour, tl.tm_min, tl.tm_sec);
      s["now"] = nb;  // "YYYY-MM-DDTHH:MM:SS" (local time, no time zone suffix)
      s["nowMs"] = (int)(tv.tv_usec / 1000);  // [FORK] milliseconds of "now" (0..999)
    }
    const bool ntpGood = lastNtpSync != 0 && ntpAge < 3UL * 3600UL * 1000UL;
    s["timeSrc"] = !timeValid ? "none" : ntpGood ? "ntp" : rtcTimeValid ? "rtc" : "manual";  // where the time comes from now
    // [V185] time read from the RTC chip ITSELF (not the ESP clock above): same choice of chip as rtcReadTime(), local time, so the web page can show the NTP time and the RTC time apart
    if (rtcDsFound || rtcPcfFound) {
      for (int src = 0; src < 2; src++) {
        const bool isDs = (src == 0);
        if (isDs ? !rtcDsFound : !rtcPcfFound) continue;
        if (isDs ? rtc.lostPower() : rtcP.lostPower()) continue;
        uint32_t v = isDs ? rtc.now().unixtime() : rtcP.now().unixtime();
        if (!hw.rtcUtc) {  // old versions stored the local time in the RTC: convert it to UTC like rtcReadTime()
          time_t local = (time_t)v;
          struct tm tmLocal;
          gmtime_r(&local, &tmLocal);
          tmLocal.tm_isdst = -1;
          v = (uint32_t)mktime(&tmLocal);
        }
        if ((time_t)v < MIN_VALID_TIME) continue;
        time_t tr = (time_t)v;
        struct tm trl;
        localtime_r(&tr, &trl);
        char rb[24];
        snprintf(rb, sizeof(rb), "%04d-%02d-%02dT%02d:%02d:%02d", trl.tm_year + 1900, trl.tm_mon + 1, trl.tm_mday, trl.tm_hour, trl.tm_min, trl.tm_sec);
        s["rtcNow"] = rb;
        break;
      }
    }
  }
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
  const bool saveOk = c["saveOk"] | (blinkCol.saveOff == 0);  // [V78] absent = unchanged
  if (c["blinkColor"].is<const char*>() && !hexToColor(c["blinkColor"].as<const char*>(), bkR, bkG, bkB)) return sendError(400, "blinkColor");
  int rainbow = constrain((int)(c["rainbow"] | switchRainBow), 0, 2);
  int amb = constrain((int)(c["amb"] | (int)xt.ambMode), 0, 9);  // [V14 CHANGE 4] ambient effect; an effect uses the single colour as base
  if (amb) rainbow = 0;
  int cusInt = constrain((int)(c["cusInt"] | (int)xt.cusInt), 30, 86400);  // [V14 CHANGE 1]
  int cusSpeed = constrain((int)(c["cusSpeed"] | (int)xt.cusSpeed), 20, 500);  // [V71] 20..500 ms, step 5
  cusSpeed = ((cusSpeed + 2) / 5) * 5;
  bool cusOn = c["cusOn"] | (xt.cusOn != 0);
  int rbSub = constrain((int)(c["rbSub"] | (int)xt.rbSub), 0, 1);  // [V14 CHANGE 2]
  int rndEvery = constrain((int)(c["rndEvery"] | (int)xt.rndEvery), 0, 3);  // [V14 CHANGE 3]
  String cusText = c["cusText"].is<const char*>() ? cleanText(c["cusText"].as<const char*>(), 80) : String(xt.cusText);  // [V16 CHANGE 4]
  static const char* const cusKeys[4] = { "cusText2", "cusText3", "cusText4", "cusText5" };  // [V79h] absent = unchanged
  String cusExtra[4];
  for (int i = 0; i < 4; i++)
    cusExtra[i] = c[cusKeys[i]].is<const char*>() ? cleanText(c[cusKeys[i]].as<const char*>(), 80) : String(cxCfg.t[i]);
  int cusMode = constrain((int)(c["cusMode"] | (int)cxCfg.mode), 0, 1);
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
  // [V79e] minutes: nightMin = 7 x [on from, until] in minutes after midnight (0..1440). Without nightMin (old web page) the minutes come from the hours.
  uint16_t newS[7], newE[7];
  for (int d = 0; d < 7; d++) { newS[d] = nmCfg.s[d]; newE[d] = nmCfg.e[d]; }
  JsonArrayConst nmj = c["nightMin"].as<JsonArrayConst>();
  if (!nmj.isNull()) {
    if (nmj.size() != 7) return sendError(400, "nightMin");
    for (int d = 0; d < 7; d++) {
      const int s = nmj[d][0] | -1;
      const int e = nmj[d][1] | -1;
      if (s < 0 || s > 1440 || e < 0 || e > 1440) return sendError(400, "nightMin");
      newS[d] = (uint16_t)s;
      newE[d] = (uint16_t)e;
      offFrom[d] = nmOffFromHour(e);   // rounded copy for the hour record
      onAfter[d] = nmOnAfterHour(s);
    }
  } else if (!nd.isNull()) {
    for (int d = 0; d < 7; d++) {
      newS[d] = (uint16_t)((onAfter[d] + 1) * 60);
      newE[d] = (uint16_t)(offFrom[d] * 60);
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
    newSs.real |= (uint8_t)(constrain((int)(ssc["tf"] | (int)((ssCfg.real >> 2) & 3)), 0, 3) << 2);  // time format
    if ((newSs.on || (newSs.real & 1)) && newSun.lat == 0 && newSun.lon == 0) return sendError(400, "sun.loc");
  }

  prRec newPr = prCfg;  // [V99] air pressure text
  bool pressTrend = (wdCfg.trend & WD_TREND_PRESS) != 0;  // [V149] absent = unchanged
  JsonObjectConst prc = c["press"].as<JsonObjectConst>();
  if (!prc.isNull()) {
    pressTrend = prc["trend"] | pressTrend;  // [V149]
    newPr.on = (prc["on"] | (prCfg.on != 0)) ? 1 : 0;
    newPr.interval = (uint16_t)constrain((int)(prc["int"] | (int)prCfg.interval), 30, 86400);
    newPr.speed = (uint16_t)constrain((int)(prc["speed"] | (int)prCfg.speed), 30, 600);
    newPr.unit = (uint8_t)constrain((int)(prc["unit"] | (int)prCfg.unit), 0, 2);
    newPr.alt = (int16_t)constrain((int)(prc["alt"] | (int)prCfg.alt), -400, 8000);
    newPr.style = (uint8_t)constrain((int)(prc["style"] | (int)prCfg.style), 0, 3);
    newPr.noUnit = (prc["unitOn"] | (prCfg.noUnit == 0)) ? 0 : 1;  // [V104]
    newPr.wx = (prc["wx"] | (prCfg.wx != 0)) ? 1 : 0;  // [V114]
  }

  int lang = constrain((int)(c["lang"] | switchLangWeb), 0, 3);  // 0 = DE, 1 = EN, 2 = ES, 3 = FR (11 x 11 plate)
  int deSpecial = constrain((int)(c["deSpecial"] | DEspecial1), 0, 1);
  bool blink = c["blink"] | (blinkTime != 0);
  const int bfMode = constrain((int)(c["blinkMode"] | (int)bfCfg.mode), 0, 2);  // [V81]
  const int bfRb = constrain((int)(c["blinkRb"] | (int)bfCfg.rb), 0, 2);  // [V92] 2 = random colour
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
  const uint8_t tempDecSep = (uint8_t)constrain((int)(tx["tempDecSep"] | (int)WD_DECSEP), 0, 3);  // [V153] absent = unchanged
  const bool tempUnit = tx["tempUnit"] | ((txt.reserved1 & TXT_NOUNIT_TEMP) == 0);  // [V105]
  const bool humUnit = tx["humUnit"] | ((txt.reserved1 & TXT_NOUNIT_HUM) == 0);
  const bool tempTrend = tx["tempTrend"] | ((wdCfg.trend & WD_TREND_TEMP) != 0);  // [V146] absent = unchanged
  const bool humTrend = tx["humTrend"] | ((wdCfg.trend & WD_TREND_HUM) != 0);
  const bool tempCmf = tx["tempCmf"] | ((wdCfg.trend & WD_CMF_TEMP) != 0);  // [V149] absent = unchanged
  const bool humCmf = tx["humCmf"] | ((wdCfg.trend & WD_CMF_HUM) != 0);
  bool dateYear = tx["dateYear"] | (txt.dateYear != 0);
  int dateSep = constrain((int)(tx["dateSep"] | txt.dateSep), 0, 3);  // [V4 CHANGE 4]
  int dateFmt = constrain((int)(tx["dateFmt"] | (int)(txt.dateFmt + ((txt.dateYear == 2 && txt.dateFmt <= 3) ? 5 : 0))), 0, 8);  // [V52] absent = unchanged
  bool dateYear2 = false;  // [V164] choices 5..8 of the list = formats 0..3 with the year on 2 digits (2026 = 26); they show the year
  if (dateFmt >= 5) {
    dateFmt -= 5;
    dateYear2 = true;
    dateYear = true;
  }
  uint16_t words = wdCfg.words;  // [V79] absent = unchanged; 0 none, 1 INFO, 2 MESSAGE, 3 INFO + MESSAGE, per text
  {
    static const char* const wordKeys[7] = { "wordsDate", "wordsTemp", "wordsHum", "wordsSun", "wordsCus", "wordsCnt", "wordsPress" };  // [V114] + barometer
    for (int i = 0; i < 7; i++) {
      if (!tx[wordKeys[i]].is<int>()) continue;
      const unsigned v = (unsigned)constrain(tx[wordKeys[i]].as<int>(), 0, 3);
      words = (uint16_t)((words & ~(3u << (2 * i))) | (v << (2 * i)));
    }
  }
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
  bool halOn = fxc["halOn"] | ((xmasCfg.hal & 1) != 0);  // [V174] Halloween colour of the time
  int halUnit = constrain((int)(fxc["halUnit"] | (int)((xmasCfg.hal >> 1) & 1)), 0, 1);  // [V175]
  uint8_t halNew = (halOn ? 1 : 0) | (halUnit ? 2 : 0);
  int xmR = xmasCfg.r, xmG = xmasCfg.g, xmB = xmasCfg.b;
  if (fxc["xmasColor"].is<const char*>() && !hexToColor(fxc["xmasColor"].as<const char*>(), xmR, xmG, xmB)) return sendError(400, "xmasColor");
  fgRec fgNew = fgCfg;  // [V85] sound + vibration of the greetings (only the values that are sent change)
  {
    static const char* const FGS[3] = { "fgS0", "fgS1", "fgS2" };
    static const char* const FGV[3] = { "fgV0", "fgV1", "fgV2" };
    fgNew.sOn = (fxc["fgSOn"] | (fgCfg.sOn != 0)) ? 1 : 0;
    fgNew.vOn = (fxc["fgVOn"] | (fgCfg.vOn != 0)) ? 1 : 0;
    fgNew.mid = (fxc["fgMid"] | (fgCfg.mid != 0)) ? 1 : 0;
    fgNew.cd = (fxc["fgCd"] | (fgCfg.cd != 0)) ? 1 : 0;
    fgNew.vol = (uint8_t)constrain((int)(fxc["fgVol"] | (int)fgCfg.vol), 5, 100);
    fgNew.pow = (uint8_t)constrain((int)(fxc["fgPow"] | (int)fgCfg.pow), 10, 100);
    fgNew.ext = FG_EXT;  // [V89] sound / vibration of the New Year countdown
    fgNew.cdSv = (fxc["fgCdSv"] | (fgCfg.cdSv != 0)) ? 1 : 0;
    fgNew.cdSnd = (uint8_t)constrain((int)(fxc["fgS3"] | (int)fgCfg.cdSnd), 0, (int)AL_SND_MAX);
    fgNew.cdVib = (uint8_t)constrain((int)(fxc["fgV3"] | (int)fgCfg.cdVib), 0, (int)VB_NPAT);
    for (int i = 0; i < 3; i++) {
      fgNew.snd[i] = (uint8_t)constrain((int)(fxc[FGS[i]] | (int)fgCfg.snd[i]), 0, (int)AL_SND_MAX);
      fgNew.vib[i] = (uint8_t)constrain((int)(fxc[FGV[i]] | (int)fgCfg.vib[i]), 0, (int)VB_NPAT);
    }
  }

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
    if (lpin < 0 || lpin > 48 || !lumPinOk(lpin)) return sendError(400, "lum.pin");  // [V66] ADC1 pins only
    newLum.bMin = lmin;
    newLum.bMax = lmax;
    newLum.pin = lpin;
    int lcurve = lc["curve"] | lumCurveIdx();  // [V49] absent = unchanged
    if (lcurve < 0 || lcurve > 3) return sendError(400, "lum.curve");
    newLum.curve1 = lcurve + 1;
    int ldelay = lc["delay"] | (int)lum.delaySec;  // [V74] absent = unchanged
    if (ldelay < 0 || ldelay > 120) return sendError(400, "lum.delay");
    newLum.delaySec = ldelay;
  }

  tempRec newTemp = tempCfg;
  JsonObjectConst tc = c["dht"].as<JsonObjectConst>();
  if (!tc.isNull()) {
    newTemp.on = 1;  // [V19] always on
    int tpin = tc["pin"] | (int)tempCfg.pin;
    if (tpin < 0 || tpin > 48 || !validPin(tpin)) return sendError(400, "temp.pin");  // [V66] no flash / PSRAM / input only pin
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
  if (memcmp(newS, nmCfg.s, sizeof(newS)) != 0 || memcmp(newE, nmCfg.e, sizeof(newE)) != 0) {  // [V79e] only write the flash memory when a time changed
    memcpy(nmCfg.s, newS, sizeof(newS));
    memcpy(nmCfg.e, newE, sizeof(newE));
    nmWrite();
  }
  switchLangWeb = lang;
  lay.layout = layLayout;  // [V6] panel layout, row mirroring and current limit
  lay.mirror = layMirror ? 1 : 0;
  lay.maxMA = layMaxMA;
  applyLay();
  writeLayConfig();
  DEspecial1 = layoutBig ? 0 : deSpecial;  // [V6 CHANGE 3] DREIVIERTEL only exists on the standard panel
  blinkTime = blink ? -1 : 0;
  if (bfMode != bfCfg.mode || bfRb != bfCfg.rb) {  // [V81] only write the flash memory if the effect changed
    bfCfg.mode = (uint8_t)bfMode;
    bfCfg.rb = (uint8_t)bfRb;
    bfWrite();
  }
  if (bkR != blinkCol.r || bkG != blinkCol.g || bkB != blinkCol.b || (saveOk ? 0 : 1) != blinkCol.saveOff) {  // [FORK] only write the flash memory if the colour [V78] or the save confirmation changed
    blinkCol.r = bkR; blinkCol.g = bkG; blinkCol.b = bkB;
    blinkCol.saveOff = saveOk ? 0 : 1;
    bkWrite();
  }
  showDate = date ? -1 : 0;
  showDateIntervalSec = dateInt;
  showTemp = temp ? -1 : 0;
  showTempIntervalSec = tempInt;
  showHumidity = hum ? -1 : 0;
  showHumidityIntervalSec = humInt;
  bool txtChanged = dateStyle != txt.dateStyle || tempStyle != txt.tempStyle || humStyle != txt.humStyle || dateSpeed != txt.dateSpeed || tempSpeed != txt.tempSpeed || humSpeed != txt.humSpeed || holdMs != txt.holdMs || tempDec != (txt.tempDec != 0) || dateYear != (txt.dateYear != 0) || dateYear2 != (txt.dateYear == 2) || dateSep != txt.dateSep || dateFmt != txt.dateFmt;
  txt.dateStyle = dateStyle;
  txt.tempStyle = tempStyle;
  txt.humStyle = humStyle;
  txt.dateSpeed = dateSpeed;
  txt.tempSpeed = tempSpeed;
  txt.humSpeed = humSpeed;
  txt.holdMs = holdMs;
  txt.tempDec = tempDec ? 1 : 0;
  txt.reserved1 = (uint8_t)((txt.reserved1 & 0x3F) | (tempUnit ? 0 : TXT_NOUNIT_TEMP) | (humUnit ? 0 : TXT_NOUNIT_HUM));  // [V105]
  txt.dateYear = dateYear ? (dateYear2 ? 2 : 1) : 0;  // [V164]
  txt.dateSep = dateSep;  // [V4 CHANGE 4]
  txt.dateFmt = dateFmt;  // [V52]
  const uint8_t trendBits = (uint8_t)((tempTrend ? WD_TREND_TEMP : 0) | (humTrend ? WD_TREND_HUM : 0) | (pressTrend ? WD_TREND_PRESS : 0) | (tempCmf ? WD_CMF_TEMP : 0) | (humCmf ? WD_CMF_HUM : 0));  // [V146] [V149] + barometer trend, comfort words
  if (words != wdCfg.words || trendBits != wdCfg.trend || tempDecSep != wdCfg.pad) { wdCfg.words = words; wdCfg.trend = trendBits; wdCfg.pad = tempDecSep; wdWrite(); }  // [V79] own record ([V146] + the trend options)
  useBootText = bootOn ? -1 : 0;
  bootText1 = boot1;
  bootText2 = boot2;
  xt.cusOn = cusOn ? 1 : 0;  // [V14]
  xt.cusInt = cusInt;
  xt.cusSpeed = cusSpeed;
  xt.rbSub = rbSub;
  xt.rndEvery = rndEvery;
  strlcpy(xt.cusText, cusText.c_str(), sizeof(xt.cusText));  // [V16 CHANGE 4]
  {  // [V79h] texts 2 .. 5 + order: own record, only written when something changed; the order restarts with text 1
    bool cxChanged = (cxCfg.mode != cusMode);
    for (int i = 0; i < 4; i++) if (strcmp(cxCfg.t[i], cusExtra[i].c_str()) != 0) cxChanged = true;
    if (cxChanged) {
      cxCfg.mode = (uint8_t)cusMode;
      for (int i = 0; i < 4; i++) strlcpy(cxCfg.t[i], cusExtra[i].c_str(), sizeof(cxCfg.t[i]));
      cusLastIdx = -1;
      cxWrite();
    }
  }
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
  if ((xmOn ? 1 : 0) != xmasCfg.on || xmStyle != xmasCfg.style || xmUnit != xmasCfg.unit || (xmAll ? 1 : 0) != xmasCfg.all || halNew != xmasCfg.hal || xmR != xmasCfg.r || xmG != xmasCfg.g || xmB != xmasCfg.b) {  // [FORK] only write the flash memory on a change
    xmasCfg.on = xmOn ? 1 : 0; xmasCfg.style = xmStyle; xmasCfg.unit = xmUnit; xmasCfg.all = xmAll ? 1 : 0;
    xmasCfg.r = xmR; xmasCfg.g = xmG; xmasCfg.b = xmB; xmasCfg.hal = halNew;
    xmWrite();
  }
  if (memcmp(&fgNew, &fgCfg, sizeof(fgCfg)) != 0) {  // [V85] only write the flash memory on a change
    fgCfg = fgNew;
    fgWrite();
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
  if (memcmp(&newPr, &prCfg, sizeof(prCfg)) != 0) {  // [V99] air pressure text
    if (newPr.on && !prCfg.on && !pressureProbeNow()) return sendError(400, "press.nosensor");  // no sensor: it cannot be switched on (no wrong value on the clock)
    if (newPr.alt != prCfg.alt) { histBaroReset(); }  // [V114] the samples were converted to sea level with the old altitude
    prCfg = newPr;
    prWrite();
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
  if (newLum.on != lum.on || newLum.invert != lum.invert || newLum.bMin != lum.bMin || newLum.bMax != lum.bMax || newLum.pin != lum.pin || newLum.curve1 != lum.curve1 || newLum.delaySec != lum.delaySec) {
    bool relearn = newLum.invert != lum.invert || newLum.pin != lum.pin;  // the learned range does not fit any more
    lum.on = newLum.on;
    lum.invert = newLum.invert;
    lum.bMin = newLum.bMin;
    lum.bMax = newLum.bMax;
    lum.pin = newLum.pin;
    lum.curve1 = newLum.curve1;  // [V49]
    lum.delaySec = newLum.delaySec;  // [V74]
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
  if (what == "stop") {  // [V91] STOP button next to the test buttons: ends whatever test runs (text, animation, greeting, countdown, sound / vibration, 30 s tests)
    cancelRunningTest();   // animAbortReq: fxWait() / textDelay() return false -> texts, animations, buzzer and vibrator melodies end at once
    alBzTestReq = false;   // sound / vibration tests still waiting for alTick()
    vbTestReq = false;
    sgLiveUse = false;
    blinkTestUntil = 0;
    fesTestUntil = 0;
    xmasTestUntil = 0;
    halTestUntil = 0;  // [V175]
  } else if (what == "date") {
    cancelRunningTest();  // [V37]
    triggerShowDateNow = true;
  } else if (what == "temp" || what == "hum") {
    const bool manual = doc["manual"] | false;  // [V80] the web page sends its manual value (t = degC, h = %) instead of the sensor reading
    if (!manual && !sensorAvailable()) return sendError(503, "sensor");
    cancelRunningTest();  // [V37]
    if (what == "temp") {
      if (manual) { testTempOv = doc["t"] | 20.0f; testTempRef = doc["rt"] | NAN; }  // [V167] rt = reference reading of the page
      triggerShowTempNow = true;
    } else {
      if (manual) { testHumOv = constrain((float)(doc["h"] | 50.0f), 0.0f, 100.0f); testHumRef = doc["rh"] | NAN; }  // [V167]
      triggerShowHumidityNow = true;
    }
  } else if (what == "press") {  // [V99] air pressure text
    const bool manual = doc["manual"] | false;  // the web page sends its manual value (p = hPa) instead of the sensor reading
    if (!manual && !pressureAvailable()) return sendError(503, "press");
    cancelRunningTest();
    if (manual) { testPressOv = constrain((float)(doc["p"] | 1013.0f), 300.0f, 1100.0f); testPressRef = doc["rp"] | NAN; }  // [V167]
    triggerShowPressNow = true;
  } else if (what == "sun") {  // [V54] sunrise / sunset text
    if (!sunLocationSet()) return sendError(503, "sun");
    cancelRunningTest();
    triggerShowSunNow = true;
  } else if (what == "cus") {  // [V14 CHANGE 1] interval text
    cancelRunningTest();  // [V37]
    triggerShowCusNow = true;
  } else if (what == "msg") {  // [V71] test message at the scroll speed of the web page
    cancelRunningTest();
    triggerShowMsgNow = true;
  } else if (what == "emoji") {  // [V5] {"what":"emoji","id":0..15}
    int id = doc["id"] | -1;
    if (!emojiExists(id)) return sendError(400, "id");
    cancelRunningTest();  // [V37]
    triggerEmojiNow = id;
  } else if (what == "greet") {  // [V5] {"what":"greet","kind":1|2|3} = test of the Christmas / New Year / Halloween greeting
    int kind = doc["kind"] | 0;
    if (kind < 1 || kind > 3) return sendError(400, "kind");
    cancelRunningTest();  // [V37]
    triggerGreetNow = kind | ((doc["day"] | 0) ? 0x10 : 0);  // [V182] {"what":"greet","kind":1|2|3,"day":1} = test of the repetition of the day (only the language of the clock)
  } else if (what == "nycd" || what == "nycdgreet" || what == "nycdfull") {  // [V94] "nycdfull" = 59 s countdown + greeting  // [V85] {"what":"nycd"} = test of the New Year countdown on the clock, [V88] 15 seconds; "nycdgreet" = countdown + the New Year greeting
    cancelRunningTest();
    triggerNyCdNow = (what == "nycd") ? 1 : (what == "nycdgreet") ? 2 : 3;
  } else if (what == "xmascolor") {  // [FORK] {"what":"xmascolor","style":0..2,"unit":0|1,"color":"#rrggbb"} = test of the Christmas colour of the time for 30 seconds, with the values shown on the web page
    cancelRunningTest();  // [V37]
    xmasTestCfg = xmasCfg;
    xmasTestCfg.style = constrain((int)(doc["style"] | (int)xmasCfg.style), 0, 2);
    xmasTestCfg.unit = constrain((int)(doc["unit"] | (int)xmasCfg.unit), 0, 1);
    int tr = xmasCfg.r, tg = xmasCfg.g, tb = xmasCfg.b;
    if (doc["color"].is<const char*>() && !hexToColor(doc["color"].as<const char*>(), tr, tg, tb)) return sendError(400, "color");
    xmasTestCfg.r = tr; xmasTestCfg.g = tg; xmasTestCfg.b = tb;
    xmasTestUntil = millis() + 30000UL;
  } else if (what == "halcolor") {  // [V175] {"what":"halcolor","unit":0|1} = test of the Halloween colour of the time for 30 seconds (whatever the date is), with the choice shown on the web page
    cancelRunningTest();
    halTestUnit = constrain((int)(doc["unit"] | (int)((xmasCfg.hal >> 1) & 1)), 0, 1);
    halTestUntil = millis() + 30000UL;
  } else if (what == "blink") {  // [V80] {"what":"blink","color":"#rrggbb"} = test of the hourly blink for 10 seconds, with the colour shown on the page (nothing is saved)
    int tr = blinkCol.r, tg = blinkCol.g, tb = blinkCol.b;
    if (doc["color"].is<const char*>() && !hexToColor(doc["color"].as<const char*>(), tr, tg, tb)) return sendError(400, "color");
    cancelRunningTest();
    blinkTestR = tr; blinkTestG = tg; blinkTestB = tb;
    blinkTestMode = (uint8_t)constrain((int)(doc["mode"] | (int)bfCfg.mode), 0, 2);  // [V81] effect shown on the page (nothing saved)
    { const int rbv = (int)(doc["rb"] | (int)bfCfg.rb); blinkTestRb = (rbv == 1); blinkTestRnd = (rbv == 2); }  // [V92] 2 = random colour
    blinkTestSub = (int)(doc["sub"] | (int)xt.rbSub) == 1;
    blinkTestUntil = millis() + 10000UL;
  } else if (what == "saveok") {  // [V80] test of the confirmation when saving: CONFIG + OK, even if the option is switched off
    cancelRunningTest();
    flashSaveOk(true, 0, true);
  } else if (what == "fest") {  // [V33] {"what":"fest","kind":1|2|3} = test of the snow (1) / sparkles (2) / [V176] bats (3) on the clock for 30 seconds
    int kind = doc["kind"] | 0;
    if (kind < 1 || kind > 3) return sendError(400, "kind");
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
  pixels.ovlClear();  // [FORK] the A / R of the alarms / reminders (overlay LEDs) must not be drawn on top of the game pictures
  for (int i = 0; i < nm; i++) setPx(imgLed(i % imgCols(), i / imgCols()), rgb332Color(f[i]));
  for (int i = 0; i < 4; i++) setPx(minLed(i), rgb332Color(f[nm + i]));
  showLimited();
  sendOk();
}

// [V201] SHARED HANGMAN. The game lives in the RAM of the clock (word, letters used, mistakes), so the host and the guest each use their own phone.
// GET /api/hang = state. POST {"cmd":"new","word":"..."} = new word, {"cmd":"let","c":"A"} = guess a letter, {"cmd":"clear"} = end the game.
// The state NEVER contains the word while the game runs: "mask" has the found letters and "_" for the others; "word" is sent only when the game is over.
// "st": 0 = no game / running, 1 = won, 2 = lost (11 mistakes). "on": a word is set.
static char hgWord[17] = "";
static uint32_t hgUsed = 0;   // bit 0 = A ... bit 25 = Z
static uint8_t hgErr = 0;
#define HG_MAX_ERR 11

static bool hgHas(char c) { return strchr(hgWord, c) != nullptr; }
static uint8_t hgStatus() {
  if (!hgWord[0]) return 0;
  if (hgErr >= HG_MAX_ERR) return 2;
  for (const char* p = hgWord; *p; p++) if (!(hgUsed & (1UL << (*p - 'A')))) return 0;
  return 1;
}

void handleApiHang() {
  if (server.method() == HTTP_POST) {
    JsonDocument doc;
    if (deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
    String cmd = doc["cmd"] | "";
    if (cmd == "new") {
      String w = doc["word"] | "";
      char b[17];
      int n = 0;
      for (unsigned int i = 0; i < w.length() && n < 16; i++) {
        char c = w[i];
        if (c >= 'a' && c <= 'z') c -= 32;
        if (c >= 'A' && c <= 'Z') b[n++] = c;
      }
      if (n == 0) return sendError(400, "word");
      b[n] = 0;
      memcpy(hgWord, b, n + 1);
      hgUsed = 0;
      hgErr = 0;
    } else if (cmd == "let") {
      String c = doc["c"] | "";
      char ch = c.length() ? c[0] : 0;
      if (ch >= 'a' && ch <= 'z') ch -= 32;
      if (ch < 'A' || ch > 'Z') return sendError(400, "letter");
      if (hgWord[0] && hgStatus() == 0 && !(hgUsed & (1UL << (ch - 'A')))) {
        hgUsed |= 1UL << (ch - 'A');
        if (!hgHas(ch)) hgErr++;
      }
    } else if (cmd == "clear") {
      hgWord[0] = 0;
      hgUsed = 0;
      hgErr = 0;
    } else {
      return sendError(400, "cmd");
    }
  }
  JsonDocument res;
  const uint8_t st = hgStatus();
  char mask[17], used[27];
  int n = 0;
  for (const char* p = hgWord; *p; p++) mask[n++] = (hgUsed & (1UL << (*p - 'A'))) ? *p : '_';
  mask[n] = 0;
  int u = 0;
  for (int i = 0; i < 26; i++) if (hgUsed & (1UL << i)) used[u++] = 'A' + i;
  used[u] = 0;
  res["on"] = hgWord[0] != 0;
  res["len"] = n;
  res["mask"] = (const char*)mask;
  res["used"] = (const char*)used;
  res["err"] = hgErr;
  res["st"] = st;
  if (st != 0) res["word"] = (const char*)hgWord;
  sendJson(200, res);
}

// [FORK] SHARED CONNECT 4 (two phones). The game lives in the RAM of the clock: POST /api/c4 {"cmd":"join"|"drop"|"new"|"leave","id":"<phone id>","c":<column>}.
// "join" also polls: it takes a free seat (1 = red, 2 = yellow) and answers {b:"42 chars (0 empty, 1, 2; row 0 = top)", t:turn, w:winner (0 none, 1, 2, 3 = draw), me:seat of the caller (0 = spectator)}.
// A seat that is not seen for 15 s is free again.
static char c4B[43] = "000000000000000000000000000000000000000000";
static uint8_t c4T = 1, c4W = 0;
static char c4Id[2][9] = { "", "" };
static unsigned long c4Seen[2] = { 0, 0 };

static bool c4Four(char p) {
  static const int8_t d[4][2] = { { 0, 1 }, { 1, 0 }, { 1, 1 }, { 1, -1 } };
  for (int r = 0; r < 6; r++)
    for (int c = 0; c < 7; c++)
      for (int k = 0; k < 4; k++) {
        int n = 0;
        for (int i = 0; i < 4; i++) {
          const int rr = r + d[k][0] * i, cc = c + d[k][1] * i;
          if (rr >= 0 && rr < 6 && cc >= 0 && cc < 7 && c4B[rr * 7 + cc] == p) n++;
        }
        if (n == 4) return true;
      }
  return false;
}

void handleApiC4() {
  const unsigned long now = millis();
  for (int i = 0; i < 2; i++) if (c4Id[i][0] && now - c4Seen[i] > 15000UL) c4Id[i][0] = 0;
  JsonDocument doc;
  if (server.method() == HTTP_POST && deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  String cmd = doc["cmd"] | "join";
  String id = doc["id"] | server.arg("id");
  if (id.length() == 0 || id.length() > 8) return sendError(400, "id");
  int me = 0;
  for (int i = 0; i < 2; i++) if (id == c4Id[i]) me = i + 1;
  if (!me && cmd == "join") for (int i = 0; i < 2; i++) if (!c4Id[i][0]) { strcpy(c4Id[i], id.c_str()); me = i + 1; break; }
  if (me) c4Seen[me - 1] = now;
  if (cmd == "leave" && me) {
    c4Id[me - 1][0] = 0;
    me = 0;
  } else if (cmd == "drop" && me && me == c4T && !c4W) {
    const int c = doc["c"] | -1;
    for (int r = 5; c >= 0 && c < 7 && r >= 0; r--) {
      if (c4B[r * 7 + c] != '0') continue;
      c4B[r * 7 + c] = '0' + me;
      if (c4Four('0' + me)) c4W = me;
      else if (!strchr(c4B, '0')) c4W = 3;
      else c4T = 3 - me;
      break;
    }
  } else if (cmd == "new" && me) {
    memset(c4B, '0', 42);
    c4W = 0;
    c4T = 1;
  }
  JsonDocument res;
  res["b"] = (const char*)c4B;
  res["t"] = c4T;
  res["w"] = c4W;
  res["me"] = me;
  sendJson(200, res);
}

// [FORK] SHARED PONG (two phones). The clock only relays: POST /api/pong {"cmd":"join"|"state"|"pad"|"leave","id":"<phone id>","s":"<state of the game>","y":<paddle of seat 2>}.
// Seat 1 (host) runs the game and publishes its state with "state"; seat 2 sends its paddle with "pad". Every answer: {me, n (seats taken), s (state of the host), y (paddle of seat 2)}.
static char pgId[2][9] = { "", "" };
static unsigned long pgSeen[2] = { 0, 0 };
static char pgS[48] = "";
static int pgY2 = 4;

void handleApiPong() {
  const unsigned long now = millis();
  for (int i = 0; i < 2; i++) if (pgId[i][0] && now - pgSeen[i] > 15000UL) pgId[i][0] = 0;
  if (!pgId[0][0]) pgS[0] = 0;
  JsonDocument doc;
  if (server.method() == HTTP_POST && deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  String cmd = doc["cmd"] | "join";
  String id = doc["id"] | server.arg("id");
  if (id.length() == 0 || id.length() > 8) return sendError(400, "id");
  int me = 0;
  for (int i = 0; i < 2; i++) if (id == pgId[i]) me = i + 1;
  if (!me) for (int i = 0; i < 2; i++) if (!pgId[i][0]) { strcpy(pgId[i], id.c_str()); me = i + 1; if (i == 0) pgS[0] = 0; break; }
  if (me) pgSeen[me - 1] = now;
  if (cmd == "leave" && me) {
    pgId[me - 1][0] = 0;
    me = 0;
  } else if (cmd == "state" && me == 1) {
    const char* s = doc["s"] | "";
    snprintf(pgS, sizeof(pgS), "%s", s);
  } else if (cmd == "pad" && me == 2) {
    pgY2 = constrain((int)(doc["y"] | 0), 0, 20);
  }
  JsonDocument res;
  res["me"] = me;
  res["n"] = (pgId[0][0] ? 1 : 0) + (pgId[1][0] ? 1 : 0);
  res["s"] = (const char*)pgS;
  res["y"] = pgY2;
  sendJson(200, res);
}

// [FORK] SCORES IN RAM (+ saved in LittleFS /scores.bin). GET /api/scores?g=<game> = top 5 of a game, POST {"g":"snake","s":123,"n":"ABC"} = adds a score with 3 initials; answer {"top":[{"s":score,"n":"ABC"}...]} (best first). Shared by all the phones, lost at a restart of the clock.
static ScSlot scT[16];
static ScSlot* scFind(const char* id, bool make) {
  for (auto& s : scT) if (s.id[0] && !strcmp(s.id, id)) return &s;
  if (!make) return nullptr;
  for (auto& s : scT) if (!s.id[0]) { snprintf(s.id, sizeof(s.id), "%s", id); memset(s.top, 0, sizeof(s.top)); memset(s.ini, 0, sizeof(s.ini)); return &s; }
  return nullptr;
}
// [FORK] The scores are saved in LittleFS (/scores.bin, 641 bytes) so they survive a restart. Mounted at the first use; without a file system partition they stay in RAM only.
#define SC_FILE "/scores.bin"
static bool scFsTried = false;
static bool scFsMount() {
  if (scFsTried) return wcFsOk;
  scFsTried = true;
  if (!wcFsMount()) return false;
  File f = LittleFS.open(SC_FILE, "r");
  if (f) {
    if (f.size() == 1 + sizeof(scT) && f.read() == 1) {
      f.read((uint8_t*)scT, sizeof(scT));
      for (auto& sl : scT) { sl.id[sizeof(sl.id) - 1] = 0; for (auto& n : sl.ini) n[3] = 0; }   // never trust a file: strings always end
    }
    f.close();
  }
  return true;
}
static void scSave() {
  if (!scFsMount()) return;
  File f = LittleFS.open(SC_FILE, "w");
  if (!f) return;
  f.write((uint8_t)1);   // format version
  f.write((const uint8_t*)scT, sizeof(scT));
  f.close();
}
void handleApiScores() {
  scFsMount();   // loads the saved scores the first time
  bool chg = false;
  const bool post = server.method() == HTTP_POST;
  JsonDocument doc;
  if (post && deserializeJson(doc, server.arg("plain"))) return sendError(400, "invalid JSON");
  String g = post ? String((const char*)(doc["g"] | "")) : server.arg("g");
  if (g.length() == 0 || g.length() > 8) return sendError(400, "game");
  if (post && (int)(doc["reset"] | 0)) {   // [V210] RESET: {"g":"snake","reset":1} = one game, {"g":"all","reset":1} = all the games
    if (g == "all") memset(scT, 0, sizeof(scT));
    else { ScSlot* z = scFind(g.c_str(), false); if (z) memset(z, 0, sizeof(*z)); }
    scSave();
    JsonDocument rr;
    rr["top"].to<JsonArray>();
    sendJson(200, rr);
    return;
  }
  ScSlot* s = scFind(g.c_str(), post);
  const int sc = constrain((int)(doc["s"] | 0), 0, 65535);
  if (s && post && sc > 0)
    for (int i = 0; i < 5; i++)
      if (sc >= s->top[i]) {
        for (int j = 4; j > i; j--) { s->top[j] = s->top[j - 1]; memcpy(s->ini[j], s->ini[j - 1], 4); }
        s->top[i] = (uint16_t)sc;
        { const char* nm = doc["n"] | "---"; int k = 0; for (; *nm && k < 3; nm++) { char c = *nm; if (c >= 'a' && c <= 'z') c -= 32; if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')) s->ini[i][k++] = c; } while (k < 3) s->ini[i][k++] = '-'; s->ini[i][3] = 0; }
        chg = true;
        break;
      }
  if (chg) scSave();   // only when a score really entered the top 5
  JsonDocument res;
  JsonArray a = res["top"].to<JsonArray>();
  for (int i = 0; s && i < 5; i++) if (s->top[i]) { JsonObject o = a.add<JsonObject>(); o["s"] = s->top[i]; o["n"] = (const char*)s->ini[i]; }
  sendJson(200, res);
}

// [V205] GAME TONES (SIMON). /api/tone?f=<Hz>&ms=<duration> plays ONE short note on the buzzer declared on the web page (Extras > Alarms: switched on + a pin).
// PASSIVE buzzer: the note f; ACTIVE buzzer: it only beeps (no pitch). f=0 = silence. Answer {"buz":true|false,"passive":true|false}: buz=false = no buzzer switched on, nothing played.
// Nothing is played while an alarm / a reminder / a notification uses the buzzer. The end of the note is checked by gmToneTick() (loop() and serviceDelay()).
static unsigned long gmToneEnd = 0;
static int gmMel = -1;                 // [V207] sound of the alarms that plays in a loop as game music (Tetris), -1 = none
static unsigned long gmMelT0 = 0;
static bool gmMelOnce = false;          // [V208] play the sound ONCE (Tetris: only at the start), then stop
static uint16_t gmMelLastF = 0;
static uint8_t gmVbLeft = 0;           // [V211] game vibration: pulses still to finish (0 = none)
static bool gmVbHigh = false;          // [V211] true = motor running, false = pause between two pulses
static uint16_t gmVbMs = 0;            // [V211] length of one pulse
static uint8_t gmVbPow = 100;          // [V211] strength in %
static unsigned long gmVbNext = 0;     // [V211] end of the current pulse / pause
static void gmVbTick() {  // [V211]
  if (!gmVbLeft) return;
  if (alBzIdx >= 0) { gmVbLeft = 0; return; }  // an alarm / notification took the vibrator: leave it alone
  if ((long)(millis() - gmVbNext) < 0) return;
  if (gmVbHigh) {
    gmVbHigh = false;
    vbDrive(0);
    if (--gmVbLeft) gmVbNext = millis() + 80UL;
  } else {
    gmVbHigh = true;
    vbDrive(gmVbPow);
    gmVbNext = millis() + gmVbMs;
  }
}
void gmToneTick() {
  gmVbTick();  // [V211]
  if (gmMel >= 0) {  // [V207] game music: the notes of an alarm sound, again and again; it stops by itself when the game picture is no longer sent, an alarm rings or the buzzer is switched off
    const int len = alSndLen(gmMel);
    if (!playActive || alBzIdx >= 0 || alBzPin < 0 || !al2.bzOn || len <= 0) {
      gmMel = -1;
      gmToneOn = false;
      gmVol = 0;
      if (alBzIdx < 0) alBzNote(0);
      return;
    }
    if (gmMelOnce && millis() - gmMelT0 >= (unsigned long)len * alSndUnit(gmMel)) {  // [V208] one cycle played
      gmMel = -1;
      gmToneOn = false;
      gmVol = 0;
      alBzNote(0);
      return;
    }
    const int st = (int)(((millis() - gmMelT0) / alSndUnit(gmMel)) % (unsigned long)len);
    const uint16_t f = alSndNote(gmMel, st);
    if (f != gmMelLastF) { gmMelLastF = f; alBzNote(f); }
    return;
  }
  if (gmToneOn && (long)(millis() - gmToneEnd) >= 0) {
    gmToneOn = false;
    gmVol = 0;
    if (alBzIdx < 0) alBzNote(0);
  }
}
void handleApiTone() {
  const bool ok = al2.bzOn && alBzPin >= 0;
  unsigned long dur = 0;  // [V208] length of the music that was just started (ms), the page needs it to know when the music is over
  const bool vbOk = vbCfg.on && vbCfg.pin >= 0 && vbPinOk(vbCfg.pin);  // [V211] vibrator switched on and usable
  if (server.hasArg("vib")) {  // [V211] game vibration only: the buzzer and the music are not touched
    const long ms = server.arg("vib").toInt();
    if (vbOk && alBzIdx < 0 && ms > 0) {
      vbInit();
      const long n = server.arg("n").toInt();
      const long p = server.arg("vpow").toInt();
      gmVbMs = (uint16_t)constrain(ms, 20L, 1000L);
      gmVbLeft = (uint8_t)constrain(n, 1L, 5L);
      gmVbPow = (p >= 10 && p <= 100) ? (uint8_t)p : vbCfg.pow;
      gmVbHigh = true;
      vbDrive(gmVbPow);
      gmVbNext = millis() + gmVbMs;
    }
  } else if (ok && alBzIdx < 0) {
    const long v = server.arg("vol").toInt();  // [V206] 5..100 %, missing = the volume of the alarms (a passive buzzer only)
    const uint8_t vol = (v >= 5 && v <= 100) ? (uint8_t)v : 0;
    if (server.hasArg("mel")) {  // [V207] /api/tone?mel=73&vol=60 = game music (loop); /api/tone?f=0 stops it
      const long m = server.arg("mel").toInt();
      if (m >= 0 && m <= AL_SND_MAX && m != 4 && alSndLen((int)m) > 0) {
        gmMel = (int)m;
        gmMelT0 = millis();
        gmMelLastF = 0xFFFF;
        gmMelOnce = (server.arg("once") == "1");
        gmVol = vol;
        gmToneOn = true;
        if (gmMelOnce) dur = (unsigned long)alSndLen((int)m) * alSndUnit((int)m);
      }
    } else {
      long f = server.arg("f").toInt();
      long ms = server.arg("ms").toInt();
      if (ms < 20) ms = 20;
      if (ms > 2000) ms = 2000;
      gmMel = -1;
      if (f <= 0) {
        gmToneOn = false;
        gmVol = 0;
        alBzNote(0);
      } else {
        if (f < 80) f = 80;
        if (f > 5000) f = 5000;
        gmVol = vol;
        gmToneOn = true;
        gmToneEnd = millis() + (unsigned long)ms;
        alBzNote((unsigned)f);
      }
    }
  }
  JsonDocument res;
  res["buz"] = ok;
  res["passive"] = (al2.bzType == 1);
  res["vib"] = vbOk;  // [V211]
  if (dur) res["dur"] = dur;
  sendJson(200, res);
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
  // [V216] order of the test = the choice on screen {"minMode":0..2,"minOrder":"3,1,4,2"}; without it, the saved order
  int order[4];
  for (int k = 0; k < 4; k++) order[k] = minuteLedOrder[k];
  JsonDocument d;
  if (server.arg("plain").length() && !deserializeJson(d, server.arg("plain"))) {
    const int mode = d["minMode"] | -1;
    int tmp[4];
    if (mode == 0 || mode == 1) {
      for (int k = 0; k < 4; k++) order[k] = minLed(mode == 0 ? k : 3 - k);
    } else if (mode == 2 && parseMinuteOrder(String(d["minOrder"] | ""), tmp)) {
      for (int k = 0; k < 4; k++) order[k] = tmp[k];
    }
  }
  sendOk();
  animAbortReq = false;  // [V94] a stale stop request would end the test at once
  for (int k = 0; k < 4; k++) {
    dunkel();
    setPx(order[k], pixels.Color(255, 255, 255));
    showLimited();
    if (!fxWait(1000)) break;  // [V94] was delay(1000): the STOP button of the web page (shownow / stop) ends the corner test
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
  histSaveNow();  // [V224] history of the graph saved before the download (the library restarts the clock by itself when it succeeds)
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
  histSaveNow();          // [V224]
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