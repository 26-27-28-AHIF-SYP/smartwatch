#ifndef SMARTWATCH_UI_MODEL_H
#define SMARTWATCH_UI_MODEL_H

// Shared data structures between UI and hardware (Pflichtenheft 6.2).
// Status: PROPOSAL for issue 75. Coordinate changes with the firmware lane first.
// This header contains no LVGL and no hardware access.
// AlarmConfig and FitnessData follow with their features (not part of issue 75).

#include <stdint.h>

enum UiFace : uint8_t {
  UI_FACE_DIGITAL = 0,
  UI_FACE_ANALOG = 1
};

// Wearer settings. The firmware stores them permanently.
struct WatchSettings {
  bool darkMode;            // true = dark. The UI concept default is dark.
  UiFace face;              // active watch face
  uint8_t brightnessPct;    // 10 to 100 percent
  bool vibration;           // false = no haptics
};

static inline WatchSettings watch_settings_default(void) {
  WatchSettings s;
  s.darkMode = true;
  s.face = UI_FACE_DIGITAL;
  s.brightnessPct = 75;
  s.vibration = true;
  return s;
}

enum UiWeather : uint8_t {
  UI_WEATHER_UNKNOWN = 0,
  UI_WEATHER_CLEAR,
  UI_WEATHER_PARTLY_CLOUDY,
  UI_WEATHER_CLOUDY,
  UI_WEATHER_RAIN,
  UI_WEATHER_SNOW
};

#define UI_MAX_MESSAGES 5

// One message from the phone. Text is ASCII and zero terminated (umlauts: see docs/UI).
struct UiMessage {
  char sender[24];
  char text[96];
  uint32_t receivedUnix;    // seconds since 1970 (UTC)
  bool unread;
};

// Data from the phone. The UI never parses raw BLE packets, it only reads this struct.
struct BLEPayload {
  bool connected;           // BLE link is up
  bool timeValid;           // unixTime is valid
  uint32_t unixTime;        // seconds since 1970 (UTC), only valid with timeValid
  bool weatherValid;        // tempC10 and weather are valid (fallback: display "n/a")
  int16_t tempC10;          // tenths of a degree Celsius, 185 = 18.5 degrees
  UiWeather weather;
  char city[16];
  uint8_t messageCount;     // 0 to UI_MAX_MESSAGES, newest first
  UiMessage messages[UI_MAX_MESSAGES];
};

#endif
