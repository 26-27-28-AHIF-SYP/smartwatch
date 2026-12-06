// Settings: display, watch face, dark mode, vibration (layout follows the settings mockup).
// Every row is one large touch target. Changes go to ui_svc_settings_set immediately.
// The background colour picker from the mockup is not part of issue 75.

#include "ui_screens.h"
#include "ui_services.h"
#include "ui_widgets.h"

#include <stdio.h>

enum Row { ROW_DISPLAY = 0, ROW_FACE, ROW_DARK, ROW_VIBRATION, ROW_COUNT };
static lv_obj_t *rows[ROW_COUNT];

static const uint8_t BRIGHTNESS_STEPS[] = {25, 50, 75, 100};
#define STEP_COUNT (sizeof(BRIGHTNESS_STEPS) / sizeof(BRIGHTNESS_STEPS[0]))

static void refresh(void) {
  WatchSettings s = ui_svc_settings_get();
  char buf[32];
  snprintf(buf, sizeof(buf), "Helligkeit %d %%", s.brightnessPct);
  ui_list_row_set_subtitle(rows[ROW_DISPLAY], buf);
  ui_list_row_set_subtitle(rows[ROW_FACE], s.face == UI_FACE_DIGITAL ? "Digital" : "Analog");
  ui_list_row_set_subtitle(rows[ROW_DARK], s.darkMode ? "On" : "Off");
  ui_list_row_set_subtitle(rows[ROW_VIBRATION], s.vibration ? "On" : "Off");
  ui_state_set(ui_list_row_switch(rows[ROW_DARK]), LV_STATE_CHECKED, s.darkMode);
  ui_state_set(ui_list_row_switch(rows[ROW_VIBRATION]), LV_STATE_CHECKED, s.vibration);
}

static void rowCb(lv_event_t *e) {
  WatchSettings s = ui_svc_settings_get();
  switch ((Row)(uintptr_t)lv_event_get_user_data(e)) {
    case ROW_DISPLAY: {
      unsigned next = 0;                                   // next higher step, wraps from 100 back to 25
      for (unsigned i = 0; i < STEP_COUNT; i++) {
        if (BRIGHTNESS_STEPS[i] > s.brightnessPct) { next = i; break; }
      }
      s.brightnessPct = BRIGHTNESS_STEPS[next];
      break;
    }
    case ROW_FACE: s.face = (s.face == UI_FACE_DIGITAL) ? UI_FACE_ANALOG : UI_FACE_DIGITAL; break;
    case ROW_DARK: s.darkMode = !s.darkMode; break;
    case ROW_VIBRATION: s.vibration = !s.vibration; break;
    default: break;
  }
  ui_svc_settings_set(s);
  ui_theme_set_dark(s.darkMode);
  ui_svc_haptic(UI_HAPTIC_TAP);
  refresh();
}

static lv_obj_t *create(void) {
  lv_obj_t *scr = ui_screen_create();
  ui_title(scr, "EINSTELLUNGEN", -86);
  lv_obj_t *list = ui_list_create(scr, 34, 160);
  rows[ROW_DISPLAY] = ui_list_row(list, LV_SYMBOL_EYE_OPEN, "Display", "", UI_ROW_CHEVRON);
  rows[ROW_FACE] = ui_list_row(list, LV_SYMBOL_REFRESH, "clock face", "", UI_ROW_CHEVRON);
  rows[ROW_DARK] = ui_list_row(list, LV_SYMBOL_EYE_CLOSE, "Dark", "", UI_ROW_SWITCH);
  rows[ROW_VIBRATION] = ui_list_row(list, LV_SYMBOL_CALL, "Vibration", "", UI_ROW_SWITCH);
  for (int i = 0; i < ROW_COUNT; i++) {
    lv_obj_add_event_cb(rows[i], rowCb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
  }
  refresh();
  return scr;
}

static void onEnter(void) { refresh(); }

const UiScreenDef ui_def_settings = { UI_SCR_SETTINGS, "settings", create, onEnter, nullptr, nullptr };
