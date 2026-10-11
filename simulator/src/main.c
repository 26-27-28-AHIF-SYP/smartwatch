/**
 * @file main.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE /* needed for usleep() */
#endif

#include <stdlib.h>
#include <stdio.h>
#include <time.h> /* Added for PC clock mocking */
#ifdef _MSC_VER
#include <Windows.h>
#else
#include <unistd.h>
#include <pthread.h>
#endif
#include "lvgl/lvgl.h"
#include "lvgl/examples/lv_examples.h"
#include "lvgl/demos/lv_demos.h"
#include <SDL.h>

#include "hal/hal.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/* Global variables to hold our UI elements so we can update them later */
lv_obj_t * time_label;
lv_obj_t * date_label;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

/* This function runs every 1 second to update the time */
void time_update_timer_cb(lv_timer_t * timer) {
    (void)timer; /* Unused */

    /* 1. Get current time from PC (Mocking the DS1307 RTC) */
    time_t now = time(NULL);
    struct tm * t = localtime(&now);

    /* 2. Format and update Time (e.g., "14:30") */
    char time_buf[16];
    strftime(time_buf, sizeof(time_buf), "%H:%M", t);
    lv_label_set_text(time_label, time_buf);

    /* 3. Format and update Date (e.g., "Mon, 15 Oct") */
    char date_buf[32];
    strftime(date_buf, sizeof(date_buf), "%a, %d %b", t);
    lv_label_set_text(date_label, date_buf);
}

/* This function draws the UI once when the app starts */
void create_digital_watchface(void) {
    lv_obj_t * scr = lv_screen_active(); /* Get the current screen (LVGL v9 syntax) */

    /* --- 1. TIME LABEL --- */
    time_label = lv_label_create(scr);
    lv_label_set_text(time_label, "00:00");
    /* Use a larger built-in font for the time */
    lv_obj_set_style_text_font(time_label, &lv_font_montserrat_28, 0); 
    /* Center it, but shift it slightly up (-20 pixels) to leave room for date */
    lv_obj_align(time_label, LV_ALIGN_CENTER, 0, -20); 

    /* --- 2. DATE LABEL --- */
    date_label = lv_label_create(scr);
    lv_label_set_text(date_label, "Loading...");
    lv_obj_set_style_text_font(date_label, &lv_font_montserrat_14, 0);
    /* Center it, shift it down (+30 pixels) */
    lv_obj_align(date_label, LV_ALIGN_CENTER, 0, 30);

    /* --- 3. BATTERY LABEL (Mocked) --- */
    lv_obj_t * batt_label = lv_label_create(scr);
    lv_label_set_text(batt_label, "85%");
    /* TOP_MID keeps it in the safe zone of the round screen! */
    lv_obj_align(batt_label, LV_ALIGN_TOP_MID, 0, 10); 

    /* --- 4. START THE TIMER --- */
    /* Call the update function every 1000 milliseconds (1 second) */
    lv_timer_create(time_update_timer_cb, 1000, NULL);
}

#if LV_USE_OS != LV_OS_FREERTOS

int main(int argc, char **argv)
{
  (void)argc; /*Unused*/
  (void)argv; /*Unused*/

  /*Initialize LVGL*/
  lv_init();

  /*Initialize the HAL (display, input devices, tick) for LVGL*/
  sdl_hal_init(240, 240);

  /* Run our custom Digital Watchface */
  create_digital_watchface();

  while (1)
  {
    /* Periodically call the lv_task handler.
     * It could be done in a timer interrupt or an OS task too.*/
    uint32_t sleep_time_ms = lv_timer_handler();
    if (sleep_time_ms == LV_NO_TIMER_READY)
    {
      sleep_time_ms = LV_DEF_REFR_PERIOD;
    }
#ifdef _MSC_VER
    Sleep(sleep_time_ms);
#else
    usleep(sleep_time_ms * 1000);
#endif
  }

  return 0;
}

#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/