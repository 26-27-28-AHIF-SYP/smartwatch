#include "ui_concept.h"
#include "ui_screens.h"
#include "ui_services.h"
#include "ui_theme.h"

static void tickCb(lv_timer_t *) { ui_nav_tick(); }

void ui_concept_init(void) {
  static const UiScreenDef *const defs[UI_SCR_COUNT] = {
    &ui_def_watchface, &ui_def_menu, &ui_def_timer, &ui_def_messages, &ui_def_settings
  };
  ui_theme_init(ui_svc_settings_get().darkMode);
  ui_nav_init(defs, UI_SCR_COUNT);
  lv_timer_create(tickCb, 1000, nullptr);        // one calm tick, no constant polling
}
