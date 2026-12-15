// Test of the timer logic without LVGL.
// Build and run (from the simulator folder):
//   g++ -std=c++17 -Wall -Wextra -Isrc/ui tests/test_timer_logic.cpp src/ui/timer_logic.cpp -o test_timer && ./test_timer

#include <assert.h>
#include <stdio.h>
#include "timer_logic.h"

int main() {
  TimerLogic t;
  timerInit(t, 5 * 60000u);
  assert(t.state == TIMER_IDLE && t.remainingMs == 300000u);

  timerAdjustMinutes(t, 3);                       // 8 minutes
  assert(t.durationMs == 480000u);
  timerAdjustMinutes(t, -100);                    // lower limit 1 minute
  assert(t.durationMs == 60000u);
  timerAdjustMinutes(t, 500);                     // upper limit 99 minutes
  assert(t.durationMs == 99u * 60000u);
  timerAdjustMinutes(t, -98);
  assert(t.durationMs == 60000u);

  assert(timerStart(t, 1000));
  assert(!timerStart(t, 1000));                   // second start has no effect
  timerAdjustMinutes(t, 5);                       // while running: no change
  assert(t.durationMs == 60000u);

  assert(!timerUpdate(t, 21000));                 // 20 s elapsed
  assert(t.remainingMs == 40000u);
  assert(timerProgressPermille(t) == 666);

  timerPause(t, 31000);                           // 10 s later, then pause
  assert(t.state == TIMER_PAUSED && t.remainingMs == 30000u);
  assert(!timerUpdate(t, 99000));                 // paused: time stands still
  assert(t.remainingMs == 30000u);

  assert(timerStart(t, 100000));
  assert(!timerUpdate(t, 129999));
  assert(timerUpdate(t, 130000));                 // true exactly once at expiry
  assert(t.state == TIMER_FINISHED && t.remainingMs == 0);
  assert(!timerUpdate(t, 131000));

  timerReset(t);
  assert(t.state == TIMER_IDLE && t.remainingMs == 60000u);

  // wrap of the 32 bit millisecond counter
  timerStart(t, 0xFFFFFF00u);
  assert(!timerUpdate(t, 0x00000100u));           // 512 ms elapsed
  assert(t.remainingMs == 60000u - 512u);

  printf("timer logic ok\n");
  return 0;
}
