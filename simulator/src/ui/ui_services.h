#ifndef SMARTWATCH_UI_SERVICES_H
#define SMARTWATCH_UI_SERVICES_H

// Interface between UI and hardware. The UI only calls these functions.
// Simulator: implemented in ui_mock.cpp (all values are mock values).
// Firmware: own implementation with RTC, ADC, BLE stack and vibration motor.
// No function blocks. Call only from the UI thread.

#include <stdint.h>
#include "ui_model.h"

struct UiTime {
  uint32_t unix;            // seconds since 1970 (UTC)
  uint8_t hour;             // 0 to 23, local time
  uint8_t minute;           // 0 to 59
  uint8_t second;           // 0 to 59
  uint8_t weekday;          // 0 = Sunday to 6 = Saturday
  uint8_t day;              // 1 to 31
  uint8_t month;            // 1 to 12
  uint16_t year;
};

struct UiBattery {
  uint8_t percent;          // 0 to 100, rough estimate
  bool charging;
};

enum UiHaptic : uint8_t {
  UI_HAPTIC_TAP = 0,        // short pulse as confirmation
  UI_HAPTIC_TIMER_DONE,     // timer expired
  UI_HAPTIC_MESSAGE         // new message
};

UiTime ui_svc_time(void);                       // wall clock time (RTC or phone)
uint32_t ui_svc_millis(void);                   // monotonic time in ms, wrap after 49 days allowed
UiBattery ui_svc_battery(void);
const BLEPayload &ui_svc_ble(void);             // last received data
WatchSettings ui_svc_settings_get(void);
void ui_svc_settings_set(const WatchSettings &s);   // stores and applies brightness
void ui_svc_haptic(UiHaptic pattern);           // honours WatchSettings.vibration itself
void ui_svc_message_reply_request(uint8_t index);   // request from the UI, the firmware opens the reply path

#endif
