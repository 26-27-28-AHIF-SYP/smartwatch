#include "vibration.h"
#if __has_include(<esp_arduino_version.h>)
#include <esp_arduino_version.h>
#endif

#ifndef ESP_ARDUINO_VERSION_MAJOR
#define ESP_ARDUINO_VERSION_MAJOR 2
#endif

static const uint32_t VIB_FREQ    = 20000;   // 20 kHz: kein hoerbares Pfeifen
static const uint8_t  VIB_RES     = 8;       // 8 Bit -> 0-255
static const uint8_t  VIB_CHANNEL = 6;       // nur Core 2.x; Kanal 7 nutzt die Hintergrundbeleuchtung

static int      vibPin = -1;
static uint8_t  vibDuty = 180;
static uint16_t vibSteps[8];
static uint8_t  vibCount = 0, vibPos = 0;
static uint32_t vibStepStart = 0;
static bool     vibActive = false;

static void vibWrite(uint8_t duty) {
  if (vibPin < 0) return;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(vibPin, duty);
#else
  ledcWrite(VIB_CHANNEL, duty);
#endif
}

void vibInit(int pin, uint8_t strength) {
  vibPin = pin;
  vibDuty = strength;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(pin, VIB_FREQ, VIB_RES);
#else
  ledcSetup(VIB_CHANNEL, VIB_FREQ, VIB_RES);
  ledcAttachPin(pin, VIB_CHANNEL);
#endif
  vibWrite(0);
}

void vibSetStrength(uint8_t strength) { vibDuty = strength; }

void vibPattern(const uint16_t *steps, uint8_t count) {
  if (vibPin < 0 || count == 0) return;
  if (count > sizeof(vibSteps) / sizeof(vibSteps[0])) count = sizeof(vibSteps) / sizeof(vibSteps[0]);
  memcpy(vibSteps, steps, count * sizeof(uint16_t));
  vibCount = count;
  vibPos = 0;
  vibStepStart = millis();
  vibActive = true;
  vibWrite(vibDuty);   // gerade Schritte = Motor an
}

void vibPulse(uint16_t ms) { vibPattern(&ms, 1); }

void vibStop() {
  vibActive = false;
  vibWrite(0);
}

void vibUpdate() {
  if (!vibActive) return;
  if (millis() - vibStepStart < vibSteps[vibPos]) return;
  vibPos++;
  if (vibPos >= vibCount) { vibStop(); return; }
  vibStepStart = millis();
  vibWrite(vibPos % 2 == 0 ? vibDuty : 0);
}

void vibTick()   { vibPulse(25); }   // kuerzer spuert man kaum, der Motor braucht ca. 20-30 ms zum Anlaufen
void vibClick()  { vibPulse(40); }
void vibDouble() { static const uint16_t p[] = {60, 80, 60}; vibPattern(p, 3); }
void vibError()  { vibPulse(400); }
