// MOCK implementation of ui_services.h for the PC simulator.
// To be replaced later by: RTC (DS1307) or phone time, battery ADC, BLE stack, vibration motor, flash storage.
// All values here are invented mock values, not hardware measurements.

#include "ui_services.h"
#include "ui_mock.h"

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "lvgl/lvgl.h"

static WatchSettings mock_settings = watch_settings_default();
static UiBattery mock_battery = {82, false};     // fixed so reviews stay comparable
static BLEPayload stub_ble_payload;
static bool mock_ready = false;

static void put_message(uint8_t i, const char *sender, const char *text, uint32_t ageSeconds, uint32_t now) {
  UiMessage &m = stub_ble_payload.messages[i];
  snprintf(m.sender, sizeof(m.sender), "%s", sender);
  snprintf(m.text, sizeof(m.text), "%s", text);
  m.receivedUnix = now - ageSeconds;
  m.unread = (i == 0);
}

static void mock_init(void) {
  if (mock_ready) return;
  mock_ready = true;
  uint32_t now = (uint32_t)time(NULL);
  memset(&stub_ble_payload, 0, sizeof(stub_ble_payload));
  stub_ble_payload.connected = true;
  stub_ble_payload.timeValid = true;
  stub_ble_payload.unixTime = now;
  stub_ble_payload.weatherValid = true;
  stub_ble_payload.tempC10 = 180;
  stub_ble_payload.weather = UI_WEATHER_PARTLY_CLOUDY;
  snprintf(stub_ble_payload.city, sizeof(stub_ble_payload.city), "Berlin");
  stub_ble_payload.messageCount = 3;
  put_message(0, "Jonas", "Bin in 5 Minuten da. Treffen wir uns vorne?", 20, now);
  put_message(1, "Lena", "Das Meeting startet um 14 Uhr im Raum 3.", 12 * 60, now);
  put_message(2, "Mama", "Denk an den Einkauf heute Abend.", 3 * 3600, now);
}

UiTime ui_svc_time(void) {
  time_t now = time(NULL);                 // PC clock instead of RTC
  struct tm *t = localtime(&now);
  UiTime r;
  r.unixTimestamp = (uint32_t)now;
  r.hour = (uint8_t)t->tm_hour;
  r.minute = (uint8_t)t->tm_min;
  r.second = (uint8_t)t->tm_sec;
  r.weekday = (uint8_t)t->tm_wday;
  r.day = (uint8_t)t->tm_mday;
  r.month = (uint8_t)(t->tm_mon + 1);
  r.year = (uint16_t)(t->tm_year + 1900);
  return r;
}

uint32_t ui_svc_millis(void) { return lv_tick_get(); }

UiBattery ui_svc_battery(void) { return mock_battery; }

const BLEPayload &ui_svc_ble(void) {
  mock_init();
  return stub_ble_payload;
}

WatchSettings ui_svc_settings_get(void) { return mock_settings; }

void ui_svc_settings_set(const WatchSettings &s) {
  mock_settings = s;                       // firmware: store in NVS and apply brightness
}

void ui_svc_haptic(UiHaptic pattern) {
  if (!mock_settings.vibration) return;
  printf("[mock haptic] pattern %d\n", (int)pattern);   // firmware: drive the motor through the PWM driver
}

void ui_svc_message_reply_request(uint8_t index) {
  printf("[mock reply] request for message %d\n", (int)index);
}

void mock_set_battery_percent(uint8_t percent) { mock_battery.percent = percent > 100 ? 100 : percent; }

void mock_set_ble_connected(bool connected) {
  mock_init();
  stub_ble_payload.connected = connected;
}
