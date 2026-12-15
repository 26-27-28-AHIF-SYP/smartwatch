#ifndef SMARTWATCH_UI_MOCK_H
#define SMARTWATCH_UI_MOCK_H

// Simulator only. Helpers to create specific states during review.
// All values are mock values, not measurements.

#include <stdint.h>

void mock_set_battery_percent(uint8_t percent);   // e.g. 12 shows the "low battery" state
void mock_set_ble_connected(bool connected);      // false shows the fallback without a phone

#endif
