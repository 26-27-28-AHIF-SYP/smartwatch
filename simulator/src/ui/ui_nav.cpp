#include "ui_nav.h"
#include <stdint.h>

// Gesture map. Rows are screens, columns are gestures.
// Swipe right means back everywhere, except on the watch face (there it opens the menu).
struct GestureMap {
  int8_t tap, left, right, up, down, longPress;
};

static const GestureMap GESTURE_MAP[UI_SCR_COUNT] = {
  /* WATCHFACE */ { UI_SCR_MENU,  UI_SCR_MENU,  UI_SCR_MENU,  UI_SCR_MESSAGES, UI_NAV_NONE, UI_SCR_SETTINGS },
  /* MENU      */ { UI_NAV_NONE,  UI_NAV_NONE,  UI_NAV_BACK,  UI_NAV_NONE,     UI_NAV_NONE, UI_NAV_NONE },
  /* TIMER     */ { UI_NAV_NONE,  UI_NAV_NONE,  UI_NAV_BACK,  UI_NAV_NONE,     UI_NAV_NONE, UI_NAV_NONE },
  /* MESSAGES  */ { UI_NAV_NONE,  UI_NAV_NONE,  UI_NAV_BACK,  UI_NAV_NONE,     UI_NAV_NONE, UI_NAV_NONE },
  /* SETTINGS  */ { UI_NAV_NONE,  UI_NAV_NONE,  UI_NAV_BACK,  UI_NAV_NONE,     UI_NAV_NONE, UI_NAV_NONE }
};
// Note: on MESSAGES the screen handles swipe up and down itself (next and previous message).
// On MENU and SETTINGS the lists scroll vertically, so up and down are intentionally free.

#define STACK_MAX 6

static const UiScreenDef *const *defTable = nullptr;
static lv_obj_t *screens[UI_SCR_COUNT];
static ScreenId stack[STACK_MAX];
static uint8_t sp = 0;
static ScreenId current = UI_SCR_WATCHFACE;

ScreenId ui_nav_current(void) { return current; }

static void show(ScreenId id, UiAnim anim) {
  const UiScreenDef *from = defTable[current];
  if (from->onLeave) from->onLeave();
  current = id;
  const UiScreenDef *to = defTable[id];
  if (to->onEnter) to->onEnter();
  ui_load_screen(screens[id], anim);
}

static void apply(int8_t target, UiAnim anim) {
  if (target == UI_NAV_NONE) return;
  if (target == UI_NAV_BACK) { ui_nav_back(); return; }
  ui_nav_go((ScreenId)target, anim);
}

static void gestureCb(lv_event_t *e) {
  ScreenId id = (ScreenId)(uintptr_t)lv_event_get_user_data(e);
  const GestureMap &m = GESTURE_MAP[id];
  switch (lv_event_get_code(e)) {
    case LV_EVENT_CLICKED:      apply(m.tap, UI_ANIM_FADE); break;
    case LV_EVENT_LONG_PRESSED: apply(m.longPress, UI_ANIM_FADE); break;
    case LV_EVENT_GESTURE:
      switch (ui_gesture_dir()) {
        case LV_DIR_LEFT:   apply(m.left, UI_ANIM_MOVE_LEFT); break;
        case LV_DIR_RIGHT:  apply(m.right, UI_ANIM_MOVE_RIGHT); break;
        case LV_DIR_TOP:    apply(m.up, UI_ANIM_MOVE_TOP); break;
        case LV_DIR_BOTTOM: apply(m.down, UI_ANIM_MOVE_BOTTOM); break;
        default: break;
      }
      break;
    default: break;
  }
}

void ui_nav_init(const UiScreenDef *const *defs, uint8_t count) {
  defTable = defs;
  for (uint8_t i = 0; i < count && i < UI_SCR_COUNT; i++) {
    screens[i] = defs[i]->create();
    lv_obj_add_event_cb(screens[i], gestureCb, LV_EVENT_ALL, (void *)(uintptr_t)defs[i]->id);
  }
  current = UI_SCR_WATCHFACE;
  sp = 0;
  if (defs[current]->onEnter) defs[current]->onEnter();
  lv_screen_load(screens[current]);
}

void ui_nav_go(ScreenId id, UiAnim anim) {
  if (id == current) return;
  if (sp < STACK_MAX) stack[sp++] = current;
  show(id, anim);
}

void ui_nav_back(void) {
  ScreenId target = sp > 0 ? stack[--sp] : UI_SCR_WATCHFACE;
  if (target == current) return;
  show(target, UI_ANIM_MOVE_RIGHT);
}

void ui_nav_home(void) {
  sp = 0;
  if (current != UI_SCR_WATCHFACE) show(UI_SCR_WATCHFACE, UI_ANIM_MOVE_RIGHT);
}

void ui_nav_tick(void) {
  const UiScreenDef *d = defTable[current];
  if (d->tick) d->tick();
}
