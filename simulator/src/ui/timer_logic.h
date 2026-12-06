#ifndef SMARTWATCH_TIMER_LOGIC_H
#define SMARTWATCH_TIMER_LOGIC_H

// Timer logic without LVGL and without hardware (testable on the PC).
// Time base: monotonic milliseconds (ui_svc_millis). Differences are safe against counter wrap.
// Units: all times in milliseconds.

#include <stdint.h>

enum TimerState : uint8_t {
  TIMER_IDLE = 0,       // configured, not started
  TIMER_RUNNING,
  TIMER_PAUSED,
  TIMER_FINISHED        // expired, waits for reset
};

struct TimerLogic {
  uint32_t durationMs;      // configured duration
  uint32_t remainingMs;     // remaining time
  uint32_t lastTickMs;      // time of the last update
  TimerState state;
};

#define TIMER_MIN_MINUTES 1
#define TIMER_MAX_MINUTES 99

void timerInit(TimerLogic &t, uint32_t durationMs);
void timerAdjustMinutes(TimerLogic &t, int deltaMinutes);   // only in state IDLE, limited to 1 to 99
bool timerStart(TimerLogic &t, uint32_t nowMs);             // IDLE or PAUSED to RUNNING
void timerPause(TimerLogic &t, uint32_t nowMs);             // RUNNING to PAUSED
void timerReset(TimerLogic &t);                             // any state to IDLE with full duration
bool timerUpdate(TimerLogic &t, uint32_t nowMs);            // true exactly once at expiry
uint16_t timerProgressPermille(const TimerLogic &t);        // remaining share, 0 to 1000

#endif
