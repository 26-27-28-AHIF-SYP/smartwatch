#ifndef SMARTWATCH_UI_NAV_H
#define SMARTWATCH_UI_NAV_H

// Navigation and gesture map. The map is a table in ui_nav.cpp (GESTURE_MAP)
// and is the only place that decides which gesture leads where.

#include "ui_compat.h"

enum ScreenId : uint8_t {
  UI_SCR_WATCHFACE = 0,
  UI_SCR_MENU,
  UI_SCR_TIMER,
  UI_SCR_MESSAGES,
  UI_SCR_SETTINGS,
  UI_SCR_COUNT
};

#define UI_NAV_NONE (-1)    // gesture is handled by the screen itself or ignored
#define UI_NAV_BACK (-2)    // one level back

struct UiScreenDef {
  ScreenId id;
  const char *name;                 // name for logs and handoff
  lv_obj_t *(*create)(void);        // builds the screen once at startup
  void (*onEnter)(void);            // before showing: refresh data
  void (*onLeave)(void);            // optional
  void (*tick)(void);               // optional, once per second, only for the active screen
};

void ui_nav_init(const UiScreenDef *const *defs, uint8_t count);
void ui_nav_go(ScreenId id, UiAnim anim);
void ui_nav_back(void);
void ui_nav_home(void);
ScreenId ui_nav_current(void);
void ui_nav_tick(void);

#endif
