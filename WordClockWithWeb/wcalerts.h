// Alerts (outside sensor battery, silent sensor, failed sensors, RTC, NTP, firmware update available): web tile + optional scrolling text (with sound / vibration). ESP32 only.
#pragma once
#include <Preferences.h>

#define WA_N 7  // bits: 0 battery, 1 outside sensor silent, 2 sensor of the clock, 3 light sensor, 4 RTC, 5 NTP, 6 update available

struct WaCfg {
  uint8_t tile = 0x3F, txt = 0x43;  // tile: unused (the web page shows every alert); txt: alerts that scroll on the clock
  uint8_t bat = 0;                  // 0 = Li-ion / LiPo, 1 = 2 x AAA / AA NiMH, 2 = 2 x AAA / AA alkaline
  uint8_t from = 7, to = 22;        // hours of the scrolling text (from == to: all day)
  uint16_t every = 60;              // minutes between two texts
  int16_t off = 0;                  // correction of the battery voltage, mV
};
static WaCfg waCfg;
static bool waHadExt = false, waBatLow = false;
// settings stored under their own keys, so that the saved "cfg" record does not move
static bool waTxtOn = true;       // switch of the scrolling text
static uint16_t waSpeed = 80;     // ms per column
static uint8_t waWords = 0;       // words of the 16 x 16 plate: 1 INFO, 2 MESSAGE, 4 ALARME
static bool waBlink = false;      // ALARME blinks instead of staying lit
static bool waNow = false;        // "Show now" button
static int8_t waNowSel = -1;      // test of one alert chosen in the preview, -1 = the current ones
static uint8_t waSnd = 4;         // sound of the alert text, 4 = silent
static uint8_t waVib = VB_NPAT;   // vibration pattern, VB_NPAT = none
static uint8_t waVol = 100, waPow = 100;  // volume (passive buzzer) / vibration strength, %

static void waLoad() {
  static bool done = false;
  if (done) return;
  done = true;
  Preferences p;
  if (!p.begin("wcalerts", true)) return;  // nothing saved yet
  if (p.getBytesLength("cfg") == sizeof(waCfg)) p.getBytes("cfg", &waCfg, sizeof(waCfg));
  waHadExt = p.getBool("ext", false);
  waTxtOn = p.getBool("ton", waCfg.txt != 0);
  waSpeed = p.getUShort("spd", 80);
  waWords = p.getUChar("words", 0);
  waBlink = p.getBool("blink", false);
  if (!p.isKey("updb")) waCfg.txt |= 0x40;  // settings saved before the update alert: ticked
  extTOff = p.getShort("toff", 0);
  waSnd = p.getUChar("snd", 4);
  waVib = p.getUChar("vib", VB_NPAT);
  waVol = p.getUChar("vol", 100);
  waPow = p.getUChar("pow", 100);
  p.end();
}

static void waSave() {
  Preferences p;
  if (!p.begin("wcalerts", false)) return;
  p.putBytes("cfg", &waCfg, sizeof(waCfg));
  p.putBool("ext", waHadExt);
  p.putBool("updb", true);
  p.putBool("ton", waTxtOn);
  p.putUShort("spd", waSpeed);
  p.putUChar("words", waWords);
  p.putBool("blink", waBlink);
  p.putShort("toff", extTOff);
  p.putUChar("snd", waSnd);
  p.putUChar("vib", waVib);
  p.putUChar("vol", waVol);
  p.putUChar("pow", waPow);
  p.end();
}

// "Remove" on the web page: the outside sensor is forgotten (it comes back by itself if it still sends).
static void waForgetExt() {
  waLoad();
  waHadExt = false;
  waBatLow = false;
  portENTER_CRITICAL(&extMux);
  extData = {};
  portEXIT_CRITICAL(&extMux);
  waSave();
}

// Factory reset.
static void waClear() {
  Preferences p;
  if (!p.begin("wcalerts", false)) return;
  p.clear();
  p.end();
}

// Battery voltage of the outside sensor in mV, 0 = not measured (or not plausible).
static int waVbat(const ExtData& d) {
  if (!d.heard || d.pk.vbat == 0) return 0;
  const int v = (int)d.pk.vbat + waCfg.off;
  const int lo = waCfg.bat ? 500 : 1500;  // AA / AAA behind a boost converter still send when nearly empty
  return v >= lo && v <= 5000 ? v : 0;  // outside this range: the web page asks to check the sensor
}

static bool waBatBad = false;  // bit 0 is set because the battery reading is implausible, not because it is low

// Anomalies detected now (bit mask), whatever the user wants to see.
static uint8_t waActive() {
  waLoad();
  uint8_t m = 0;
  ExtData d;
  const bool live = extGet(d);
  if (d.heard && !waHadExt) { waHadExt = true; waSave(); }  // remembered: a dead sensor is still reported after a restart
  const int v = waVbat(d);
  const int low = waCfg.bat == 2 ? 2300 : waCfg.bat == 1 ? 2200 : 3500;
  if (!v) waBatLow = false;
  else if (v < low) waBatLow = true;
  else if (v > low + 100) waBatLow = false;  // hysteresis
  waBatBad = d.heard && d.pk.vbat != 0 && !v;  // 0 = not measured: no alert
  if (waBatLow || waBatBad) m |= 1;
  if (!live && (d.heard || (waHadExt && millis() > EXT_TIMEOUT_MS))) m |= 2;
  const uint8_t seen = tempCfg.on ? snCfg.seen : (snCfg.seen & ~SN_DHT);
  if (seen & ~snsOkMask) m |= 4;
  if (lum.on && (lumRaw < 0 || lumRaw >= 1022)) m |= 8;
  if (rtcStarted != 0 && (!rtcTimeValid || rtcStartRead == 2 || rtcStartRead == 3)) m |= 16;  // 2 lost power, 3 invalid
  if (lastNtpSync ? millis() - lastNtpSync >= 3UL * 3600UL * 1000UL : millis() > 600000UL) m |= 32;
  if (UpdateAvailable) m |= 64;
  return m;
}

// Scrolling text: every waCfg.every minutes, the ticked anomalies one after the other.
static void waTick() {
  static unsigned long last = 0;
  waLoad();
  const bool now = waNow;
  waNow = false;
  const int8_t sel = waNowSel;
  waNowSel = -1;
  static bool updShown = false;  // update available: announced once about 1 min after the start, without waiting for the interval
  if (!now) {
    const bool first = !updShown && UpdateAvailable && (waCfg.txt & 64) && millis() > 60000UL;
    if (!waTxtOn || (!first && millis() - last < (unsigned long)waCfg.every * 60000UL)) return;
    if (!hourInWin(waCfg.from, waCfg.to)) return;
  }
  uint8_t m = waActive() & waCfg.txt;
  animAbortReq = false;  // a former stop request must not end this text
  if (now) {
    if (sel >= 0 && sel < WA_N) m = 1 << sel;
  }
  if (!m) return;
  last = millis();
  if (m & 64) updShown = true;
  static const char* const txt[3][WA_N] = {
    { "Aussensensor: Batterie schwach", "Aussensensor stumm", "Sensorfehler", "Lichtsensorfehler", "RTC-Batterie pruefen", "NTP-Fehler", "Update" },
    { "Outside sensor: low battery", "Outside sensor silent", "Sensor failure", "Light sensor failure", "Check RTC battery", "NTP failure", "Update" },
    { "Capteur ext. : batterie faible", "Capteur ext. muet", "Capteur en panne", "Capteur de lumière en panne", "Vérifier la pile RTC", "Échec NTP", "MAJ" } };
  static const char* const bad[3] = { "Aussensensor pruefen: Batteriemessung", "Check outside sensor: battery reading", "Vérifier capteur ext. : mesure batterie" };
  const int l = switchLangWeb == 0 ? 0 : switchLangWeb == 3 ? 2 : 1;
  String upd = l == 2 ? "MAJ" : "Update";
  if (UpdateAvailable) upd += " " + AvailableVersion;
  upd += l == 2 ? " dispo" : l == 1 ? " available" : " verfügbar";
  scrMsgWords = waWords | (waBlink ? 8 : 0);
  // one cycle of the sound / vibration when the texts start (sigStart() stays silent at night and while an alarm rings)
  const bool sig = waSnd != 4 || waVib < VB_NPAT;
  if (sig) {
    sigVolOvr = waVol;
    sigPowOvr = waPow;
    sigStart(waSnd == AL_SND_FWC ? (uint8_t)4 : waSnd, waVib);
  }
  for (int i = 0; i < WA_N && !animAbortReq; i++)
    if (m & (1 << i)) scrollMsg(i == 6 ? upd.c_str() : i == 0 && waBatBad && sel < 0 ? bad[l] : txt[l][i], false, pixels.Color(255, 110, 0), waSpeed);
  scrMsgWords = 0;
  if (sig) sigStop();
}
