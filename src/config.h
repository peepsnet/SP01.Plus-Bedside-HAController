#pragma once
#include <Arduino.h>
#include <vector>

// Device settings (Wi-Fi + Home Assistant). Stored in /config.json on LittleFS.
// That file holds secrets: it is gitignored and written by the on-device /settings page.
struct Config {
  String haHost;      // e.g. "homeassistant.local" or "192.168.1.10"
  uint16_t haPort = 8123;
  bool haTls = false;  // use wss:// instead of ws://
  // Optional external URL, used when the local one is unreachable (e.g. Nabu Casa or a reverse proxy).
  String haExtHost;
  uint16_t haExtPort = 443;
  bool haExtTls = true;
  String haToken;      // long-lived access token
  String hostname = "bedside";
  // Screen brightness in percent. The quick-panel slider only offers min..max, so the screen can never go fully dark.
  int brightMinPct = 10;
  int brightMaxPct = 100;
  int brightnessPct = 80;  // last chosen value
  // Optional ambient light sensor (see ambient.h): brightness = ambient level + offset, between the limits above.
  bool ambientOn = false;
  int ambientPin = 10;       // GPIO of the sensor (ADC1: GPIO 1 to 10 work with Wi-Fi; the free header pin IO10 is one of them)
  int ambientOffset = 20;    // percentage points above the ambient level (-50..100)
  int ambientDark = 0;       // raw ADC reading in the dark (0..4095)
  int ambientBright = 4095;  // raw ADC reading in bright light; dark > bright is fine for photoresistors
  // Screen rotation in 90 degree steps clockwise from the default landscape: 0, 1 (90 cw), 2 (180), 3 (90 ccw).
  int rotation = 0;
  String adminPass;    // HTTP basic-auth password for the web UI (user: admin). Generated on first boot.
};

extern Config cfg;
inline bool cfgPortrait() { return cfg.rotation & 1; }

// Saved Wi-Fi networks, highest priority first (index 0). Passwords stay on the device and are never sent to a browser.
struct WifiNet {
  String ssid;
  String pass;
};
extern std::vector<WifiNet> wifiNets;
int wifiIndexOf(const String& ssid);
// Add a network, or update the password of an existing one (an empty pass keeps the old password when keepOldPass).
// first=true also moves it to the top priority. Saves to flash.
void wifiSave(const String& ssid, const String& pass, bool first, bool keepOldPass = false);
bool wifiRemove(const String& ssid);
bool wifiMove(const String& ssid, int delta);  // -1 = higher priority, +1 = lower


// Keeps brightness limits sane: min 5..90 %, max at least min+10 and at most 100 %, current value inside them.
void configClampBrightness();
bool configLoad();
bool configSave();
extern const char* DEFAULT_LAYOUT;  // used when /layout.json is missing
// Portrait has its own layout file. Until one is saved, the landscape layout is used with x and width squeezed to fit.
String layoutRead(bool portrait);
bool layoutWrite(const String& json, bool portrait);
