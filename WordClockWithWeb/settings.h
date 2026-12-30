// ###########################################################################################################################################
// #
// # WordClock code for the thingiverse WordClock project: https://www.thingiverse.com/thing:4693081 - settings file:
// #
// # Code by https://github.com/N1cls and https://github.com/AWSW-de
// # Fork: merge of the fork of https://github.com/jffbbb2011 (V6.2.0.8) and N1cls V6.4.1, with the French 11 x 11 and 16 x 16 plates
// # and further improvements (1-wire temperature sensor, buzzer, light sensor ...): https://github.com/KM3L0TT/Wordclock
// #
// # Released under license: GNU General Public License v3.0 https://github.com/N1cls/Wordclock/blob/master/LICENSE.md
// #
// # Please set the default settings here only:
// #
// # Compatible with WordClock version: V6.4.1.161 (merge of the fork V6.2.0.8 and N1cls V6.4.1, French 11 x 11 and 16 x 16 plates, own improvements)
// #
// # [V65] ESP32-WROVER (PSRAM): GPIO16 and GPIO17 are used by the PSRAM and must not be used as outputs (crash at the first LED transmission).
// #       With PSRAM (BOARD_HAS_PSRAM / CONFIG_SPIRAM / CONFIG_SPIRAM_SUPPORT / ARDUINO_ESP32_WROVER_KIT): LED data PIN = 18 (was 16), DHT22 TEMP_PIN_DEFAULT = 25 (was 17).
// #       The release file ESP32PSRAM is built with the PSRAM disabled, only the tag WC_PSRAM_BOARD (build.yml) marks the WROVER board.
// #       Without PSRAM nothing changes. Alternative without rewiring: Arduino IDE Tools > PSRAM > Disabled.
// #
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


#include <stdint.h>

struct FrWord {
  uint8_t row;
  uint8_t c0;
  uint8_t c1;
};

// State sent to Home Assistant via MQTT. Defined before everything else: the Arduino IDE puts the function prototypes
// in front of the first function, and on the ESP32 that is SET_LOOP_TASK_STACK_SIZE below.
struct mqttStateRec { int on, bri, r, g, b, lamp, cmode, nmode, nbri, dbri; };

// [V82] Sound + vibration of the birthdays / special dates. Defined here, like the types above: sgActive() returns this type and the
// Arduino IDE puts the function prototypes in front of the first function, so the type must be known before.
struct sgRec {
  uint32_t magic;
  uint8_t bd;   // message of the day, BIRTHDAY: sound (default 14 = Happy Birthday)
  uint8_t sd;   // message of the day, SPECIAL DATE: sound (default 4 = silent)
  uint8_t dv;   // message of the day, BIRTHDAY: vibration ([V83] special dates have their own, sv)
  uint8_t cs;   // countdown: sound
  uint8_t cv;   // countdown: vibration
  uint8_t sOff; // [V83] 1 = SOUND of all these notifications switched OFF (stored inverted: 0 = on). Was dOff (message of the day)
  uint8_t vOff; // [V83] 1 = VIBRATION of all these notifications switched OFF (stored inverted: 0 = on). Was cOff (countdown)
  uint8_t ext;  // SG_EXT = the fields below are valid (record of the first V82 build, 12 bytes: they are set to the defaults at the start)
  uint8_t vol;  // own volume of a PASSIVE buzzer for these notifications, percent 5..100 (independent of the alarms)
  uint8_t pow;  // own strength of the vibrator for these notifications, percent 10..100 (independent of the alarms)
  uint16_t offMask; // bit i = the entry i (card of the web page) plays NO SOUND (stored inverted: 0 = all entries play)
  uint16_t vOffMask; // [V83] bit i = the entry i plays NO VIBRATION (stored inverted: 0 = all entries vibrate)
  uint8_t sv;   // [V83] message of the day, SPECIAL DATE: vibration (own choice, like the sound)
};

// [V85] Sound + vibration of the Christmas / New Year / Halloween greetings (+ option of the New Year countdown). Own record, independent of the alarms AND of the
// birthdays / special dates (sgRec). Defined here, like sgRec, so the type is known before the Arduino IDE prototypes.
struct fgRec {
  uint32_t magic;
  uint8_t snd[3];  // sound: [0] Christmas, [1] New Year, [2] Halloween (4 = silent, same list as the alarms)
  uint8_t vib[3];  // vibration pattern: [0] Christmas, [1] New Year, [2] Halloween (VB_NPAT = none)
  uint8_t vol;     // own volume of a PASSIVE buzzer for the greetings, percent 5..100
  uint8_t pow;     // own strength of the vibrator for the greetings, percent 10..100
  uint8_t sOn;     // 1 = SOUND of the greetings on
  uint8_t vOn;     // 1 = VIBRATION of the greetings on
  uint8_t mid;     // 1 = sound / vibration ONLY at midnight (first greeting of the day, 00:00), not at the repetitions (every 2 min, then every 30 min)
  uint8_t cd;      // 1 = New Year countdown on the matrix (31.12., from 23:59:01: 59 ... 1, midnight)
  uint8_t pad[2];
  // [V89] sound / vibration of the NEW YEAR COUNTDOWN (31.12.). fgRec is the LAST record, so it may grow: ext = FG_EXT tells that these 4 bytes are valid (older record: defaults are set at start)
  uint8_t ext;     // FG_EXT = the 4 values below are valid
  uint8_t cdSnd;   // sound of the countdown (default 74 = The Final Countdown, 4 = silent, same list as the alarms)
  uint8_t cdVib;   // vibration pattern of the countdown (VB_NPAT = none, default)
  uint8_t cdSv;    // 1 = SOUND / VIBRATION of the countdown on (default on)
};

// [V114] Barometer trend. Defined here, like sgRec / fgRec: baroTrend() returns this type and the Arduino IDE puts the function prototypes
// in front of the first function of the main file, so the type must be known before.
struct BaroTrend {
  bool ok;      // a trend can be given (>= 1 h of history)
  bool full;    // the whole 3 h window is filled
  int8_t lvl;   // -2 rapid fall, -1 moderate fall, 0 stable, +1 moderate rise, +2 rapid rise
  float d3;     // difference in hPa per 3 h (signed)
  uint8_t n;    // samples
};

// [V161] Parts of the chained strip of txtShowStops() ("scroll with stops": temperature, humidity, barometer, date). Defined here for the same reason
// (txtShowStops() takes a txtSeg pointer: "'txtSeg' does not name a type" when it is defined further down in the main file).
#define TXT_STOP_GAP 3   // minimum empty columns between two parts
#define TXT_STOP_MAX 6   // maximum parts on one strip
#define TXT_SEG_STOP 0   // digits that stop in the middle (hold time)
#define TXT_SEG_THRU 1   // digits that scroll through without a stop (style "scroll")
#define TXT_SEG_TEXT 2   // text of the scrolling font (unit, weather word, comfort word), scrolls through
struct txtSeg {
  const char* s;
  int base;  // colour unit base of the part (per word / per letter colours)
  int kind;  // TXT_SEG_*
  int cut;   // TXT_SEG_STOP wider than the panel: number of characters of the FIRST stop (the rest is the second stop), 0 = no second stop
};

// ###########################################################################################################################################
// # Hardware settings:
// ###########################################################################################################################################
#define AP_TIMEOUT 240       // Timeout in seconds for AP / WLAN config
#define NUMPIXELS 256        // Maximum number of NeoPixels: 16 x 16 matrix = 256 LEDs. The real number is set at runtime: French big plate 11 x 11 = 121 + 4 minute LEDs = 125 LEDs, small plate 16 x 16 = 256 LEDs
#define MINUTE_LED_BASE 121  // French BIG plate (11 x 11): first of the 4 minute LEDs (= LED number after the last LED of the matrix)
#define PLATE16_X0 1         // French SMALL plate (16 x 16): the texts / emojis / games use the inner 14 x 14 LEDs, their left edge is this many LEDs from the left edge of the matrix
#define PLATE16_Y0 2         // ... and the 11-line text window starts this many LEDs below the top edge ([V31] 2 = lines L03-L13, centred between the top and the INFO MESSAGE line L14)
#define EMO16_X0 2          // [V20] French SMALL plate (16 x 16): the built-in emojis keep their original 11 x 10 size and are centred: first LED column of the picture (2 = 2 LEDs free on the left, 3 on the right; use 3 to shift it right)
#define EMO16_Y0 3          // [V20] ... and first LED row of the picture (3 = 3 rows free above and below the 10 rows)

// Pins: PIN = NeoPixel data, SDA_PIN / SCL_PIN = RTC DS3231 (f.e. on a ZS-042 board) connected via I2C.
// These are the defaults. They can be changed on the configuration page (System -> Hardware) and are kept during updates.
#if defined(CONFIG_IDF_TARGET_ESP32S3)
#define CHIP_NAME "ESP32-S3"
#if defined(BOARD_HAS_PSRAM) && defined(CONFIG_SPIRAM_MODE_OCT)
#define CHIP_FILE_ID "ESP32S3N16R8"  // S3 with octal PSRAM: own update file, so that the PSRAM stays used after an update
#else
#define CHIP_FILE_ID "ESP32S3"
#endif
#define PIN 2
#define SDA_PIN 8
#define SCL_PIN 9
#define BUTTON_PIN 4  // [FORK] WiFi reset button, see BUTTON_HOLD_MS below
#define LUM_PIN_DEFAULT -1  // Light sensor: none by default, choose it in System > Hardware
#define TEMP_PIN_DEFAULT 5  // AM2302 / DHT22 temperature sensor (data pin)
#elif defined(CONFIG_IDF_TARGET_ESP32C3)
#define CHIP_NAME "ESP32-C3"
#define CHIP_FILE_ID "ESP32C3"
#define PIN 10
#define SDA_PIN 8
#define SCL_PIN 9
#define BUTTON_PIN 4  // [FORK] WiFi reset button, see BUTTON_HOLD_MS below
#define LUM_PIN_DEFAULT -1  // Light sensor: none by default, choose it in System > Hardware
#define TEMP_PIN_DEFAULT 3  // AM2302 / DHT22 temperature sensor (data pin)
#elif defined(CONFIG_IDF_TARGET_ESP32)
#define CHIP_NAME "ESP32"
#if defined(WC_PSRAM_BOARD) || defined(BOARD_HAS_PSRAM) || defined(CONFIG_SPIRAM) || defined(CONFIG_SPIRAM_SUPPORT) || defined(ARDUINO_ESP32_WROVER_KIT)
// ESP32-WROVER (PSRAM): GPIO16 and GPIO17 are used by the PSRAM (CS / CLK) and must NOT be used as outputs -> heap corruption / crash at the first show().
#define CHIP_FILE_ID "ESP32PSRAM"  // [V221] own update file for the PSRAM build (built by build.yml): WordClockWithWeb.ino.ESP32PSRAM.bin
#define PIN 18              // NeoPixel data (WROVER)
#define TEMP_PIN_DEFAULT 25 // AM2302 / DHT22 temperature sensor (data pin) (WROVER)
#else
#define CHIP_FILE_ID "ESP32"
#define PIN 16
#define TEMP_PIN_DEFAULT 17 // AM2302 / DHT22 temperature sensor (data pin)
#endif
#define SDA_PIN 21
#define SCL_PIN 22
#define BUTTON_PIN 4  // [FORK] WiFi reset button, see BUTTON_HOLD_MS below
#define LUM_PIN_DEFAULT -1  // Light sensor: none by default, choose it in System > Hardware
#elif defined(ESP32)  // Other ESP32 variants: no ready-made update file in the releases
#define CHIP_NAME CONFIG_IDF_TARGET
#define CHIP_FILE_ID CONFIG_IDF_TARGET
#define PIN 2
#define SDA_PIN SDA
#define SCL_PIN SCL
#define BUTTON_PIN 4  // [FORK] WiFi reset button, see BUTTON_HOLD_MS below
#define LUM_PIN_DEFAULT -1
#define TEMP_PIN_DEFAULT 17
#else  // ESP8266: NodeMCU or D1 mini
#define CHIP_NAME "ESP8266"
#define CHIP_FILE_ID "ESP8266"
#define PIN D6               // Arduino-Pin connected to the NeoPixels
#define SDA_PIN D2
#define SCL_PIN D1
#define BUTTON_PIN D5  // [FORK] WiFi reset button, see BUTTON_HOLD_MS below
#define LUM_PIN_DEFAULT 0   // ESP8266: the light sensor is always on A0
#define TEMP_PIN_DEFAULT D7 // AM2302 / DHT22 temperature sensor (data pin)
#endif

// [V236] Status LED: on-board LED of the board (or any LED for a visual debug). These are only the DEFAULTS: switch, GPIO and type are set
// on the web page (System > Hardware) and are kept during updates. ESP32-S3: GPIO48 (some boards, f.e. DevKitC-1 v1.1: GPIO38). -1 = none.
#if defined(CONFIG_IDF_TARGET_ESP32S3)
#define ONBOARD_LED_PIN 48
#else
#define ONBOARD_LED_PIN -1
#endif
#define ONBOARD_LED_BRI 12  // brightness of an RGB status LED (0..255)

// [FORK] WiFi reset button (new in V6.1.0.2): connect a (SMD) push button between BUTTON_PIN and GND. No resistor is needed, the internal
// [FORK] pull-up is used. Nothing is reset while the button is held, only on release.
// [FORK] With H = BUTTON_HOLD_MS: release between H and 2H = WiFi reset (the clock opens the hotspot "WordClock"), between 4H and 5H = factory reset,
// [FORK] any other moment = cancelled. The corner LEDs show the zone (orange, green, red).
// [V36] BUTTON_PIN is only the DEFAULT: the pin can be changed on the web page (System > Hardware, -1 = no button) and is kept during updates.
// [FORK] BUTTON_PIN = -1 switches the button off. ESP8266: D5 (GPIO14). ESP32 / S3 / C3: GPIO 4. Avoid the boot pins (GPIO0, GPIO2, GPIO15 ...).
#define BUTTON_HOLD_MS 3000  // [FORK] length of one hold step in milliseconds (WiFi reset 3..6 s, factory reset 12..15 s)

// [V34] Optional buzzer for the alarms: + to this pin, - to GND. -1 = no buzzer (the alarm is only visual).
// This is only the DEFAULT: the buzzer is switched on, its type (classic ACTIVE buzzer = own oscillator, or PASSIVE buzzer = melodies) and its GPIO are set on the
// web page (Extras > Alarms / System > Hardware) and are kept during updates. A passive buzzer is driven by the tone generator of the chip (LEDC / tone()).
// While an alarm rings, the button on BUTTON_PIN snoozes it (short press) or stops it (hold 1 s) and does NOT start the WiFi reset.
#define BUZZER_PIN -1


// ###########################################################################################################################################
// # LED defaults:
// ###########################################################################################################################################
int redVal = 0;           // Default color RED
int greenVal = 255;       // Default color GREEN
int blueVal = 0;          // Default color BLUE
int intensity = 42;       // LED intensity (0..255) in day mode   - Important note: Check power consumption and used power supply capabilities!
int intensityNight = 21;  // LED intensity (0..255) in night mode - Important note: Check power consumption and used power supply capabilities!


// ###########################################################################################################################################
// # Various default settings:
// ###########################################################################################################################################
int switchLangWeb = 3;    // Language default setting (0 = german, 1 = english, 2 = spanish, 3 = french)
int wifireset = 0;        // WiFi Reset switch (not stored in EEPROM)
int clockreset = 0;       // WordClock Reset switch (not stored in EEPROM)
int useupdate = 1;        // Use the internal web update server
int useledtest = 1;       // Show start animation and display test at boot
int usesetwlan = 1;       // Show start animation and display test at boot
int useshowip = 1;        // Show the current ip at boot
int switchRainBow = 0;    // Show the display in rainbow mode (default color is then ignored)
int switchLEDOrder = 1;   // Show the minute LEDs in the 4 corners in clockwise order if set to 1
int showDate = 0;          // Show date as scrolling text ? - Note: Any value <> 0 enables it
int showDateIntervalSec = 60;  // Show date every X seconds (minimum 30)
int useBootText = 1;      // Show the two configurable scrolling boot texts (default value - can be changed on the web page)
int blinkTime = 0;        // Flag for blinking hour time name every hour
int dcwFlag = 0;          // Flag for highlighting DCW every Hour
int useresturl = 1;       // Use the REST function web server
int server1port = 55555;  // REST function web server port
int powersupply = 0;      // Flag for the power supply note text and to raise the limit for the intensity from 128 to 255
int useRTC = 1;           // RTC found at startup (set automatically, kept for compatibility of the settings record)
int DEspecial1 = 0;       // DE special function only: Change between "VIERTEL VOR" = "0" and "DREIVIERTEL" = "1"

// ###########################################################################################################################################
// # GY-21 / HTU21D temperature & humidity sensor defaults:
// # Hardware note: the HTU21D is an I2C sensor (fixed address 0x40) and shares the SAME I2C bus (SDA/SCL) already used for the DS3231 RTC.
// # No additional pins are required - just wire it in parallel to the RTC board.
// ###########################################################################################################################################
int useHTU21 = 1;                 // Flag to enable/disable the HTU21D sensor (auto-detected, disabled automatically if not found)
int showTemp = 0;                 // Show temperature as scrolling text ? - Note: Any value <> 0 enables it
int showTempIntervalSec = 300;    // Show temperature every X seconds (minimum 30)
int showHumidity = 0;             // Show humidity as scrolling text ? - Note: Any value <> 0 enables it
int showHumidityIntervalSec = 300;  // Show humidity every X seconds (minimum 30)

// ###########################################################################################################################################
// # Boot texts (default values - can be changed later on the web configuration page, up to 20 characters each, letters A-Z and spaces only):
// ###########################################################################################################################################
#define DEFAULT_BOOTTEXT1 "COMPANY"
#define DEFAULT_BOOTTEXT2 "NAME"



// ###########################################################################################################################################
// # Night mode option defaults:
// ###########################################################################################################################################
int displayoff = 0;       // Use the night mode function to set the LEDs to off
int useNightLEDs = 0;     // Show LEDs in night mode with reduced intensity
int displayonmaxMO = 22;  // Display off from 22:00 o'clock Monday
int displayonminMO = 6;   // Display on after 06:59 o'clock Monday
int displayonmaxTU = 22;  // Display off from 22:00 o'clock Tuesday
int displayonminTU = 6;   // Display on after 06:59 o'clock Tuesday
int displayonmaxWE = 22;  // Display off from 22:00 o'clock Wednesday
int displayonminWE = 6;   // Display on after 06:59 o'clock Wednesday
int displayonmaxTH = 22;  // Display off from 22:00 o'clock Thursday
int displayonminTH = 6;   // Display on after 06:59 o'clock Thursday
int displayonmaxFR = 23;  // Display off from 23:00 o'clock Friday
int displayonminFR = 6;   // Display on after 06:59 o'clock Friday
int displayonmaxSA = 23;  // Display off from 23:00 o'clock Saturday
int displayonminSA = 7;   // Display on after 06:59 o'clock Saturday
int displayonmaxSU = 22;  // Display off from 22:00 o'clock Sunday
int displayonminSU = 6;   // Display on after 06:59 o'clock Sunday


// ###########################################################################################################################################
// # Variables declaration:
// ###########################################################################################################################################
#define DEFAULT_AP_NAME "WordClock"  // WiFi access point name of the ESP
String wchostname = "WordClock";     // Hostname to be set in your router
int wchostnamenum = 0;               // Hostname + Number used as suffix to the host name
ESP8266WebServer httpServer(2022);   // Update server port


// ###########################################################################################################################################
// # Turn off the LED by presence status of an IP-address (of your smart phone) monitored by a PING request 2 times perminute:
// #
// # Notes:
// # - You might need to set the IP-address of the to monitor device to static in your router configuration
// # - If the IP-address is set to 0.0.0.0 it will be ignored and skipped during the PING requests
// ###########################################################################################################################################
int PING_IP_ADDR1_O1 = 192;  // 1st IP-address of the to monitor device - ip octet 1
int PING_IP_ADDR1_O2 = 168;  // 1st IP-address of the to monitor device - ip octet 2
int PING_IP_ADDR1_O3 = 178;  // 1st IP-address of the to monitor device - ip octet 3
int PING_IP_ADDR1_O4 = 56;   // 1st IP-address of the to monitor device - ip octet 4
int PING_IP_ADDR2_O1 = 0;    // 2nd IP-address of the to monitor device - ip octet 1
int PING_IP_ADDR2_O2 = 0;    // 2nd IP-address of the to monitor device - ip octet 2
int PING_IP_ADDR2_O3 = 0;    // 2nd IP-address of the to monitor device - ip octet 3
int PING_IP_ADDR2_O4 = 0;    // 2nd IP-address of the to monitor device - ip octet 4
int PING_IP_ADDR3_O1 = 0;    // 3rd IP-address of the to monitor device - ip octet 1
int PING_IP_ADDR3_O2 = 0;    // 3rd IP-address of the to monitor device - ip octet 2
int PING_IP_ADDR3_O3 = 0;    // 3rd IP-address of the to monitor device - ip octet 3
int PING_IP_ADDR3_O4 = 0;    // 3rd IP-address of the to monitor device - ip octet 4
int PING_TIMEOUTNUM = 10;    // After which amount of timed out PING request should the LED be turned off? Value 10 = 5 minutes
int PING_DEBUG_MODE = 0;     // Use the serial output monitor of Arduino IDE to see the current online status
int PING_USEMONITOR = 0;     // Switch flag to turn the PING function on (1) or off (0)


// ###########################################################################################################################################
// # NTP time server settings:
// ###########################################################################################################################################
#define DEFAULT_NTP_SERVER "de.pool.ntp.org"
#define DEFAULT_TIMEZONE "CET-1CEST,M3.5.0/02,M10.5.0/03"


// ###########################################################################################################################################
// # Internal web server settings:
// ###########################################################################################################################################
ESP8266WebServer server(80);  // Set web server port number to 80 (configuration page)


// ###########################################################################################################################################
// # Automatic update from GitHub releases:
// # The clock looks up the newest release of UPDATE_REPO and installs the file UPDATE_BIN_NAME attached to it.
// ###########################################################################################################################################
// [FORK] Was "N1cls/Wordclock" (the original). The clock now looks for new releases in this fork (KM3L0TT/Wordclock: merge of the fork of
// [FORK] jffbbb2011 and N1cls V6.4.1, plus the French 11 x 11 / 16 x 16 plates and further improvements), so updates of the original no
// [FORK] longer overwrite the changes of this fork. Releases of the fork must contain UPDATE_BIN_NAME (built by build.yml).
#define UPDATE_REPO "KM3L0TT/Wordclock"
#define UPDATE_BIN_NAME "WordClockWithWeb.ino." CHIP_FILE_ID ".bin"  // f.e. WordClockWithWeb.ino.ESP8266.bin


// ###########################################################################################################################################
// # EOF - You have successfully reached the end of the code - well done ;-)
// ###########################################################################################################################################
