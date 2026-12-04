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
#include "watch_ui.h"

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(240, 240);

  /* Komplette Uhr-UI wie auf der echten Uhr */
  watch_ui_init();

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
