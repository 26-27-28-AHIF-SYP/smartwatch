// Menu as a list with icon, title and subtitle (same style as the settings mockup).
// New features are added as another row in ENTRIES (alarm, stopwatch, fitness, compass, game).
// Icons are placeholders from the built in LVGL symbols until a custom icon font exists.

#include "ui_screens.h"
#include "ui_widgets.h"

struct MenuEntry {
  const char *symbol;
  const char *title;
  const char *subtitle;
  ScreenId target;
};

static const MenuEntry ENTRIES[] = {
  { LV_SYMBOL_BELL,     "Timer",         "Countdown", UI_SCR_TIMER },
  { LV_SYMBOL_ENVELOPE, "Messages",      "From Phone",            UI_SCR_MESSAGES },
  { LV_SYMBOL_SETTINGS, "Settings",      "Display and Haptic",   UI_SCR_SETTINGS },
};
#define ENTRY_COUNT (sizeof(ENTRIES) / sizeof(ENTRIES[0]))

static void rowCb(lv_event_t *e) {
  ScreenId id = (ScreenId)(uintptr_t)lv_event_get_user_data(e);
  ui_nav_go(id, UI_ANIM_MOVE_LEFT);
}

static lv_obj_t *create(void) {
  lv_obj_t *scr = ui_screen_create();
  ui_title(scr, "MENU", -86);
  lv_obj_t *list = ui_list_create(scr, 34, 160);          // top edge at y = 54, bottom is cut by the round display on purpose
  for (unsigned i = 0; i < ENTRY_COUNT; i++) {
    lv_obj_t *row = ui_list_row(list, ENTRIES[i].symbol, ENTRIES[i].title, ENTRIES[i].subtitle, UI_ROW_CHEVRON);
    lv_obj_add_event_cb(row, rowCb, LV_EVENT_CLICKED, (void *)(uintptr_t)ENTRIES[i].target);
  }
  return scr;
}

const UiScreenDef ui_def_menu = { UI_SCR_MENU, "menu", create, nullptr, nullptr, nullptr };
