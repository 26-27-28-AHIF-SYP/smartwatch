/**
 * @file main.c
 *
 * PC-Simulation der Smartwatch (LVGL 9 + SDL). Die gesamte UI liegt in watch_ui.cpp.
 */

#include <stdlib.h>
#include <stdio.h>

#include "lvgl/lvgl.h"

#include "hal/hal.h"
#include "os_sleep.h"
#include "hal/sim_bezel.h"
#include "watch_ui.h"
#ifdef UI_CONCEPT
#include "ui/ui_concept.h"
#endif

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(240, 240);

#ifdef UI_CONCEPT
  /* UI concept from issue 75 */
  ui_concept_init();
#else
  /* Previous full watch UI (build with -DUI_CONCEPT=OFF) */
  watch_ui_init();
#endif

  /* Simulator only: marks the physical edge of the round display */
  sim_bezel_init();

  while (1)
  {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    uint32_t sleep_time_ms = lv_timer_handler();
    if (sleep_time_ms == LV_NO_TIMER_READY)
    {
      sleep_time_ms = LV_DEF_REFR_PERIOD;
    }
    os_sleep_ms(sleep_time_ms);
  }

  return 0;
}

#endif
