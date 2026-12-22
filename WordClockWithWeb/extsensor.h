// [V229] Outside sensor (CapteurExt.ino) received by ESP-NOW, ESP32 only. The clock listens on the channel of its own Wi-Fi.
#pragma once
#include <esp_now.h>
#include <esp_idf_version.h>
#include <esp_wifi.h>

#define EXT_TIMEOUT_MS (16UL * 60UL * 1000UL)  // silent longer (3 missed measures on battery): back to Open-Meteo
#define EXT_HUM_NONE 0xFFFF

struct __attribute__((packed)) ExtPacket {  // same structure as in CapteurExt.ino
  uint32_t magic;    // "WCXS"
  uint8_t  version;  // 1
  int16_t  temp;     // 0.01 degC
  uint16_t hum;      // 0.01 %, EXT_HUM_NONE = no humidity sensor
  uint16_t press;    // 0.1 hPa, measured pressure, 0 = no pressure sensor
  uint16_t vbat;     // mV, 0 = not measured
  uint8_t  fw[3];    // sensor firmware: major, minor, patch (0.0.0 = older sensor, not sent)
  uint8_t  chip;     // 1 = ESP8266, 2 = ESP32-C3, 3 = ESP32-S3, 4 = other ESP32, 0 = not sent
  uint16_t rev;      // chip revision (ESP32), 0 = unknown
};
#define EXT_LEN_FW  (sizeof(ExtPacket) - 3)  // packet of the sensors without chip
#define EXT_LEN_OLD (sizeof(ExtPacket) - 6)  // packet of the sensors without version

struct ExtData {
  bool heard;          // at least one packet since the start
  ExtPacket pk;        // last packet
  uint8_t mac[6];      // sender
  unsigned long at;    // millis() of the last packet
  int8_t rssi;         // [V231] signal of the last measure, dBm (0 = unknown)
};

static ExtData extData = {};
static int16_t extTOff = 0;  // temperature correction of the outside sensor, 0.01 degC (saved by wcalerts.h)
static portMUX_TYPE extMux = portMUX_INITIALIZER_UNLOCKED;

// Runs in the Wi-Fi task: only check and copy.
static void extStore(const uint8_t* mac, const uint8_t* buf, int len, int8_t rssi) {
  if (len != (int)sizeof(ExtPacket) && len != (int)EXT_LEN_FW && len != (int)EXT_LEN_OLD) return;
  ExtPacket p = {};
  memcpy(&p, buf, len);
  if (p.magic != 0x53584357UL || p.version != 1) return;
  if (p.temp < -4000 || p.temp > 8500 || (p.hum > 10000 && p.hum != EXT_HUM_NONE)) return;
  const unsigned long now = millis();
  portENTER_CRITICAL(&extMux);
  // the first sensor heard is kept; another one only takes over once it is silent
  if (!extData.heard || !memcmp(mac, extData.mac, 6) || now - extData.at >= EXT_TIMEOUT_MS) {
    // [V231] a measure is sent on every channel: keep the strongest packet of the burst (neighbour channels are weaker)
    const bool burst = extData.heard && !memcmp(mac, extData.mac, 6) && now - extData.at < 2000UL;
    if (!burst || extData.rssi == 0 || (rssi != 0 && rssi > extData.rssi)) extData.rssi = rssi;
    extData.heard = true;
    extData.pk = p;
    memcpy(extData.mac, mac, 6);
    extData.at = now;
  }
  portEXIT_CRITICAL(&extMux);
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)  // ESP32 core 3.x
static void extOnRecv(const esp_now_recv_info_t* info, const uint8_t* buf, int len) { extStore(info->src_addr, buf, len, info->rx_ctrl->rssi); }
#else                                                // ESP32 core 2.x
// [V231] the ESP-NOW callback of core 2.x gives no RSSI: it is read from the received frame (promiscuous mode).
static uint8_t extSniffMac[6];
static int8_t extSniffRssi = 0;

static void extSniff(void* buf, wifi_promiscuous_pkt_type_t type) {
  if (type != WIFI_PKT_MGMT) return;
  const wifi_promiscuous_pkt_t* p = (const wifi_promiscuous_pkt_t*)buf;
  const uint8_t* f = p->payload;
  if (p->rx_ctrl.sig_len < 28 || f[0] != 0xD0 || f[24] != 127 || f[25] != 0x18 || f[26] != 0xFE || f[27] != 0x34) return;  // ESP-NOW frame only
  memcpy(extSniffMac, f + 10, 6);
  extSniffRssi = p->rx_ctrl.rssi;
}

static void extOnRecv(const uint8_t* mac, const uint8_t* buf, int len) {
  extStore(mac, buf, len, memcmp(mac, extSniffMac, 6) ? 0 : extSniffRssi);
}
#endif

// At every (re)connection of the Wi-Fi.
static void extBegin() {
  esp_now_deinit();
  if (esp_now_init() != ESP_OK) { Serial.println(F("Outside sensor: ESP-NOW start failed")); return; }
  esp_now_register_recv_cb(extOnRecv);
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(5, 0, 0)
  wifi_promiscuous_filter_t flt = {};
  flt.filter_mask = WIFI_PROMIS_FILTER_MASK_MGMT;
  esp_wifi_set_promiscuous_filter(&flt);
  esp_wifi_set_promiscuous_rx_cb(extSniff);
  esp_wifi_set_promiscuous(true);
#endif
}

// Copy of the last data. true = recent enough to be shown.
static bool extGet(ExtData& d) {
  portENTER_CRITICAL(&extMux);
  d = extData;
  portEXIT_CRITICAL(&extMux);
  if (d.heard) d.pk.temp += extTOff;  // corrected once here: clock, web page and history
  return d.heard && millis() - d.at < EXT_TIMEOUT_MS;
}

// Serial monitor: one line per measure received.
static void extLog() {
  static unsigned long last = 0;
  ExtData d;
  if (!extGet(d) || (last != 0 && d.at - last < 2000UL)) return;
  last = d.at | 1;
  Serial.printf("Outside sensor: %.2f C", d.pk.temp / 100.0f);
  if (d.pk.hum != EXT_HUM_NONE) Serial.printf(", %.1f %%", d.pk.hum / 100.0f);
  if (d.pk.press) Serial.printf(", %.1f hPa", d.pk.press / 10.0f);
  if (d.rssi) Serial.printf(", RSSI %d dBm", d.rssi);
  Serial.println();
}
