// WordClock - outside sensor (V229, step 1): I2C sensor(s) -> ESP-NOW broadcast on every Wi-Fi channel.
// Sensors (detected automatically): BMP280 (temperature + pressure), BME280 (+ humidity), AHT20 (temperature + humidity).
// Boards: ESP8266 (D1 mini), ESP32-C3, ESP32-S3. NO external library: the sensors are read with Wire, like in the clock.
// The sensor needs no Wi-Fi password and no pairing: the clock listens on the channel of its own Wi-Fi.

#include <Wire.h>

// version of this firmware, sent to the clock and shown on its web page: raise it at every change
#define FW_MAJOR 1
#define FW_MINOR 0
#define FW_PATCH 2

#if defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <espnow.h>
  extern "C" {
    #include <user_interface.h>
  }
  #define PIN_SDA 4   // D2
  #define PIN_SCL 5   // D1
#else
  #include <WiFi.h>
  #include <esp_now.h>
  #include <esp_wifi.h>
  #include <esp_sleep.h>
  #if CONFIG_IDF_TARGET_ESP32C3
    #define PIN_SDA 6   // XIAO C3: D4
    #define PIN_SCL 7   // XIAO C3: D5
  #else
    #define PIN_SDA 8   // S3: check the pinout of your board
    #define PIN_SCL 9
  #endif
#endif

#ifndef TEST_MODE        // the released binaries are built with 0
#define TEST_MODE 1      // 1 = a measure every 10 s, no deep sleep (serial monitor); 0 = battery
#endif
#define SLEEP_S   300    // battery: a measure every 5 minutes

// Battery measurement. -1 = none (no alert on the clock). Change it ONLY once the resistors are soldered:
//   ESP8266 D1 mini: BAT+ -> 100 k -> A0                        => BAT_PIN A0
//   ESP32-C3 / S3:   BAT+ -> R -> pin -> R -> GND (R = 200 k, or 1 M with 100 nF between pin and GND)
//                    XIAO C3: A0 (= GPIO2); other C3: GPIO0..4; S3: a free pin of GPIO1..10
#ifndef BAT_PIN          // the released binaries set it: -1, or A0 for the files ".BAT"
#define BAT_PIN     -1
#endif
#define BAT_RATIO   2.0f   // ESP32: divider with two equal resistors
#define BAT_FULL_MV 4200   // ESP8266: battery voltage when A0 reads 1023

#define HUM_NONE 0xFFFF
#define AHT_ADDR 0x38

struct __attribute__((packed)) ExtPacket {   // the clock will use the same structure
  uint32_t magic;       // "WCXS"
  uint8_t  version;     // 1
  int16_t  temp;        // 0.01 degC
  uint16_t hum;         // 0.01 %, HUM_NONE = no humidity sensor
  uint16_t press;       // 0.1 hPa, measured pressure (not reduced to sea level), 0 = no pressure sensor
  uint16_t vbat;        // mV, 0 = not measured
  uint8_t  fw[3];       // version of the sensor firmware: major, minor, patch
  uint8_t  chip;        // 1 = ESP8266, 2 = ESP32-C3, 3 = ESP32-S3, 4 = other ESP32
  uint16_t rev;         // chip revision (ESP32), 0 = unknown
};
#if defined(ESP8266)
  #define CHIP_ID 1
  #define CHIP_REV 0
#else
  #if CONFIG_IDF_TARGET_ESP32C3
    #define CHIP_ID 2
  #elif CONFIG_IDF_TARGET_ESP32S3
    #define CHIP_ID 3
  #else
    #define CHIP_ID 4
  #endif
  #define CHIP_REV ((uint16_t)ESP.getChipRevision())
#endif

uint8_t BROADCAST[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

// ---------------------------------------------------------------- I2C helpers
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

// ---------------------------------------------------------------- BMP280 / BME280
static uint8_t bmpAddr = 0;      // 0 = not found
static bool bmeHum = false;      // true = BME280 (has humidity)
static uint16_t bmpT1, P1;
static int16_t bmpT2, bmpT3, P2, P3, P4, P5, P6, P7, P8, P9;
static uint8_t H1, H3;
static int16_t H2, H4, H5;
static int8_t H6;

static void bmpBegin() {
  for (uint8_t a = 0x76; a <= 0x77 && !bmpAddr; a++) {
    uint8_t id = 0, c[24];
    if (!i2cReadRegs(a, 0xD0, &id, 1)) continue;
    if (id != 0x58 && id != 0x60 && id != 0x56 && id != 0x57) continue;
    if (!i2cReadRegs(a, 0x88, c, 24)) continue;
    bmpT1 = (uint16_t)(c[0] | (c[1] << 8));
    bmpT2 = (int16_t)(c[2] | (c[3] << 8));
    bmpT3 = (int16_t)(c[4] | (c[5] << 8));
    P1 = (uint16_t)(c[6] | (c[7] << 8));
    P2 = (int16_t)(c[8] | (c[9] << 8));
    P3 = (int16_t)(c[10] | (c[11] << 8));
    P4 = (int16_t)(c[12] | (c[13] << 8));
    P5 = (int16_t)(c[14] | (c[15] << 8));
    P6 = (int16_t)(c[16] | (c[17] << 8));
    P7 = (int16_t)(c[18] | (c[19] << 8));
    P8 = (int16_t)(c[20] | (c[21] << 8));
    P9 = (int16_t)(c[22] | (c[23] << 8));
    bmpAddr = a;
    if (id == 0x60) {
      uint8_t h[7];
      if (i2cReadRegs(a, 0xA1, &H1, 1) && i2cReadRegs(a, 0xE1, h, 7)) {
        H2 = (int16_t)(h[0] | (h[1] << 8));
        H3 = h[2];
        H4 = (int16_t)(((int8_t)h[3] * 16) | (h[4] & 0x0F));
        H5 = (int16_t)(((int8_t)h[5] * 16) | (h[4] >> 4));
        H6 = (int8_t)h[6];
        bmeHum = true;
      }
    }
  }
}

// t in degC, p in hPa, h in % (NAN without BME280)
static bool bmpRead(float& t, float& p, float& h) {
  if (!bmpAddr) return false;
  if (bmeHum) i2cWrite8(bmpAddr, 0xF2, 0x01);        // humidity x1 (before ctrl_meas)
  i2cWrite8(bmpAddr, 0xF5, 0x00);                    // no filter
  if (!i2cWrite8(bmpAddr, 0xF4, 0x55)) return false; // temperature x2, pressure x16, forced mode
  delay(60);
  uint8_t st = 0;
  for (int i = 0; i < 10; i++) {                     // bit 3 = measuring
    if (i2cReadRegs(bmpAddr, 0xF3, &st, 1) && !(st & 0x08)) break;
    delay(5);
  }
  uint8_t d[8];
  if (!i2cReadRegs(bmpAddr, 0xF7, d, bmeHum ? 8 : 6)) return false;
  const int32_t adcP = ((int32_t)d[0] << 12) | ((int32_t)d[1] << 4) | (d[2] >> 4);
  const int32_t adcT = ((int32_t)d[3] << 12) | ((int32_t)d[4] << 4) | (d[5] >> 4);
  if (adcP == 0x80000 || adcT == 0x80000) return false;
  double v1 = (((double)adcT) / 16384.0 - ((double)bmpT1) / 1024.0) * (double)bmpT2;
  double v2 = (((double)adcT) / 131072.0 - ((double)bmpT1) / 8192.0);
  v2 = v2 * v2 * (double)bmpT3;
  const double tFine = v1 + v2;
  t = (float)(tFine / 5120.0);
  v1 = tFine / 2.0 - 64000.0;
  v2 = v1 * v1 * (double)P6 / 32768.0;
  v2 = v2 + v1 * (double)P5 * 2.0;
  v2 = v2 / 4.0 + (double)P4 * 65536.0;
  v1 = ((double)P3 * v1 * v1 / 524288.0 + (double)P2 * v1) / 524288.0;
  v1 = (1.0 + v1 / 32768.0) * (double)P1;
  if (v1 == 0.0) return false;
  double pa = 1048576.0 - (double)adcP;
  pa = (pa - v2 / 4096.0) * 6250.0 / v1;
  v1 = (double)P9 * pa * pa / 2147483648.0;
  v2 = pa * (double)P8 / 32768.0;
  pa = pa + (v1 + v2 + (double)P7) / 16.0;
  p = (float)(pa / 100.0);
  h = NAN;
  if (bmeHum) {
    const int32_t adcH = ((int32_t)d[6] << 8) | d[7];
    double x = tFine - 76800.0;
    x = (adcH - ((double)H4 * 64.0 + (double)H5 / 16384.0 * x)) *
        ((double)H2 / 65536.0 * (1.0 + (double)H6 / 67108864.0 * x * (1.0 + (double)H3 / 67108864.0 * x)));
    x = x * (1.0 - (double)H1 * x / 524288.0);
    if (x < 0) x = 0;
    if (x > 100) x = 100;
    h = (float)x;
  }
  return p >= 300.0f && p <= 1100.0f;
}

// ---------------------------------------------------------------- AHT20
static bool ahtFound = false;

static void ahtBegin() {
  Wire.beginTransmission(AHT_ADDR);
  if (Wire.endTransmission() != 0) return;
  uint8_t st = 0;
  if (Wire.requestFrom(AHT_ADDR, 1) == 1) st = Wire.read();
  if ((st & 0x08) == 0) {   // not calibrated yet
    Wire.beginTransmission(AHT_ADDR);
    Wire.write(0xBE);
    Wire.write(0x08);
    Wire.write(0x00);
    Wire.endTransmission();
    delay(10);
  }
  ahtFound = true;
}

static bool ahtRead(float& t, float& h) {
  if (!ahtFound) return false;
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
    if (!(b[0] & 0x80)) ok = true;
    else delay(10);
  }
  if (!ok) return false;
  uint8_t crc = 0xFF;
  for (int i = 0; i < 6; i++) {
    crc ^= b[i];
    for (int k = 0; k < 8; k++) crc = (crc & 0x80) ? (uint8_t)((crc << 1) ^ 0x31) : (uint8_t)(crc << 1);
  }
  if (crc != b[6]) return false;
  const uint32_t rh = ((uint32_t)b[1] << 12) | ((uint32_t)b[2] << 4) | (b[3] >> 4);
  const uint32_t rt = ((uint32_t)(b[3] & 0x0F) << 16) | ((uint32_t)b[4] << 8) | b[5];
  h = rh * 100.0f / 1048576.0f;
  t = rt * 200.0f / 1048576.0f - 50.0f;
  if (h > 100.0f) h = 100.0f;
  return t > -41.0f && t < 86.0f;
}

// ---------------------------------------------------------------- diagnostic (when no sensor answers)
static void i2cStart(int sda, int scl) {
#if !defined(ESP8266)
  Wire.end();
#endif
  Wire.begin(sda, scl);
}

static int i2cScan(int sda, int scl) {
  i2cStart(sda, scl);
  int found = 0;
  Serial.printf("  I2C scan SDA=GPIO%d SCL=GPIO%d:", sda, scl);
  for (uint8_t a = 8; a < 0x78; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) { Serial.printf(" 0x%02X", a); found++; }
  }
  Serial.println(found ? "" : " nothing");
  return found;
}

static void diagnose() {
#if !defined(ESP8266)
  Wire.end();
#endif
  pinMode(PIN_SDA, INPUT_PULLUP);
  pinMode(PIN_SCL, INPUT_PULLUP);
  delay(2);
  Serial.printf("  Lines at rest: SDA=%d SCL=%d (both must be 1)\n", digitalRead(PIN_SDA), digitalRead(PIN_SCL));
  if (!i2cScan(PIN_SDA, PIN_SCL) && i2cScan(PIN_SCL, PIN_SDA)) Serial.println("  => SDA and SCL are SWAPPED");
  i2cStart(PIN_SDA, PIN_SCL);
  bmpBegin();   // try again, the wiring may have been fixed
  if (!ahtFound) ahtBegin();
}

// ---------------------------------------------------------------- battery
static uint16_t batRead() {   // mV, 0 = not measured
  if (BAT_PIN < 0) return 0;
  uint32_t sum = 0;
#if defined(ESP8266)
  for (int i = 0; i < 16; i++) { sum += analogRead(A0); delay(2); }
  return (uint16_t)(sum * BAT_FULL_MV / (16UL * 1023UL));
#else
  for (int i = 0; i < 16; i++) { sum += analogReadMilliVolts(BAT_PIN); delay(2); }
  return (uint16_t)(sum / 16.0f * BAT_RATIO);
#endif
}

// ---------------------------------------------------------------- radio
void radioBegin() {
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
#if defined(ESP8266)
  if (esp_now_init() != 0) return;
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_add_peer(BROADCAST, ESP_NOW_ROLE_SLAVE, 0, NULL, 0);
#else
  esp_wifi_set_country_code("FR", false);   // channels 1..13
  if (esp_now_init() != ESP_OK) return;
  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, BROADCAST, 6);
  peer.ifidx = WIFI_IF_STA;
  esp_now_add_peer(&peer);
#endif
}

void measureAndSend() {
  float t = NAN, h = NAN, p = NAN;
  float bt, bp, bh, at, ah;
  if (bmpRead(bt, bp, bh)) { t = bt; p = bp; h = bh; }
  if (ahtRead(at, ah)) { t = at; h = ah; }   // AHT20 first for temperature / humidity
  if (isnan(t)) {
    Serial.println("No sensor found / no measure (check SDA, SCL, VCC, GND)");
    diagnose();
    return;
  }
  ExtPacket pk = { 0x53584357UL, 1, (int16_t)lroundf(t * 100),
                   isnan(h) ? (uint16_t)HUM_NONE : (uint16_t)lroundf(h * 100),
                   isnan(p) ? (uint16_t)0 : (uint16_t)lroundf(p * 10), batRead(),
                   { FW_MAJOR, FW_MINOR, FW_PATCH }, CHIP_ID, CHIP_REV };
  Serial.printf("T = %.2f C", t);
  if (!isnan(h)) Serial.printf("   H = %.1f %%", h);
  if (!isnan(p)) Serial.printf("   P = %.1f hPa", p);
  if (pk.vbat) Serial.printf("   Bat = %u mV", pk.vbat);
  Serial.println();
  for (uint8_t ch = 1; ch <= 13; ch++) {
#if defined(ESP8266)
    wifi_set_channel(ch);
#else
    esp_wifi_set_channel(ch, WIFI_SECOND_CHAN_NONE);
#endif
    esp_now_send(BROADCAST, (uint8_t*)&pk, sizeof(pk));
    delay(5);
  }
}

void setup() {
  Serial.begin(115200);
#if TEST_MODE
  delay(2000);   // time to open the serial monitor
#endif
  Serial.printf("\nCapteurExt v%d.%d.%d", FW_MAJOR, FW_MINOR, FW_PATCH);
  Wire.begin(PIN_SDA, PIN_SCL);
  delay(40);     // power-up time of the AHT20
  bmpBegin();
  ahtBegin();
  Serial.printf("\nSensors: %s%s\n", bmpAddr ? (bmeHum ? "BME280 " : "BMP280 ") : "", ahtFound ? "AHT20" : "");
  radioBegin();
}

void loop() {
  measureAndSend();
#if TEST_MODE
  delay(10000);
#elif defined(ESP8266)
  ESP.deepSleep(SLEEP_S * 1000000ULL);   // needs a wire D0 -> RST
  delay(100);
#else
  esp_sleep_enable_timer_wakeup(SLEEP_S * 1000000ULL);
  esp_deep_sleep_start();
#endif
}
