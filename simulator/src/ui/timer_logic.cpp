#include "timer_logic.h"

static uint32_t clampDuration(uint32_t ms) {
  const uint32_t lo = TIMER_MIN_MINUTES * 60000u;
  const uint32_t hi = TIMER_MAX_MINUTES * 60000u;
  return ms < lo ? lo : (ms > hi ? hi : ms);
}

void timerInit(TimerLogic &t, uint32_t durationMs) {
  t.durationMs = clampDuration(durationMs);
  t.remainingMs = t.durationMs;
  t.lastTickMs = 0;
  t.state = TIMER_IDLE;
}

void timerAdjustMinutes(TimerLogic &t, int deltaMinutes) {
  if (t.state != TIMER_IDLE) return;
  int64_t ms = (int64_t)t.durationMs + (int64_t)deltaMinutes * 60000;
  if (ms < 0) ms = 0;
  t.durationMs = clampDuration((uint32_t)ms);
  t.remainingMs = t.durationMs;
}

bool timerStart(TimerLogic &t, uint32_t nowMs) {
  if (t.state != TIMER_IDLE && t.state != TIMER_PAUSED) return false;
  t.lastTickMs = nowMs;
  t.state = TIMER_RUNNING;
  return true;
}

void timerPause(TimerLogic &t, uint32_t nowMs) {
  if (t.state != TIMER_RUNNING) return;
  timerUpdate(t, nowMs);                      // subtract the time elapsed until now
  if (t.state == TIMER_RUNNING) t.state = TIMER_PAUSED;
}

void timerReset(TimerLogic &t) {
  t.remainingMs = t.durationMs;
  t.state = TIMER_IDLE;
}

bool timerUpdate(TimerLogic &t, uint32_t nowMs) {
  if (t.state != TIMER_RUNNING) return false;
  uint32_t elapsed = nowMs - t.lastTickMs;    // unsigned: safe against counter wrap
  t.lastTickMs = nowMs;
  if (elapsed >= t.remainingMs) {
    t.remainingMs = 0;
    t.state = TIMER_FINISHED;
    return true;
  }
  t.remainingMs -= elapsed;
  return false;
}

uint16_t timerProgressPermille(const TimerLogic &t) {
  if (t.durationMs == 0) return 0;
  return (uint16_t)(((uint64_t)t.remainingMs * 1000u) / t.durationMs);
}
