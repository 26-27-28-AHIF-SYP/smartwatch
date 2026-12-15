#ifndef SMARTWATCH_UI_COMPAT_H
#define SMARTWATCH_UI_COMPAT_H

// All LVGL calls that differ between LVGL versions live only here.
// Written for the LVGL version pinned in the simulator (scripts/bootstrap.ps1).
// The firmware still uses LVGL 8.3. Porting only needs changes in this file:
// lv_obj_add_flag instead of single setters, lv_scr_load_anim, lv_indev_get_act, lv_timer_del, lv_obj_clear_state.

#include "lvgl/lvgl.h"

enum UiAnim : uint8_t {
  UI_ANIM_NONE = 0,
  UI_ANIM_FADE,
  UI_ANIM_MOVE_LEFT,     // new screen enters from the right
  UI_ANIM_MOVE_RIGHT,    // new screen enters from the left
  UI_ANIM_MOVE_TOP,      // new screen enters from the bottom
  UI_ANIM_MOVE_BOTTOM    // new screen enters from the top
};

static inline void ui_set_hidden(lv_obj_t *o, bool en) { lv_obj_set_hidden(o, en); }
static inline void ui_set_clickable(lv_obj_t *o, bool en) { lv_obj_set_clickable(o, en); }
static inline void ui_set_scrollable(lv_obj_t *o, bool en) { lv_obj_set_scrollable(o, en); }
static inline void ui_state_set(lv_obj_t *o, lv_state_t st, bool on) {
  if (on) lv_obj_add_state(o, st); else lv_obj_remove_state(o, st);
}
static inline bool ui_state_has(lv_obj_t *o, lv_state_t st) { return lv_obj_has_state(o, st); }
static inline lv_dir_t ui_gesture_dir(void) { return lv_indev_get_gesture_dir(lv_indev_active()); }
static inline void ui_timer_delete(lv_timer_t *t) { lv_timer_delete(t); }

static inline void ui_load_screen(lv_obj_t *scr, UiAnim anim) {
  const uint32_t ms = 200;     // short and calm
  switch (anim) {
    case UI_ANIM_FADE:        lv_screen_load_anim(scr, LV_SCREEN_LOAD_ANIM_FADE_ON, ms, 0, false); break;
    case UI_ANIM_MOVE_LEFT:   lv_screen_load_anim(scr, LV_SCREEN_LOAD_ANIM_MOVE_LEFT, ms, 0, false); break;
    case UI_ANIM_MOVE_RIGHT:  lv_screen_load_anim(scr, LV_SCREEN_LOAD_ANIM_MOVE_RIGHT, ms, 0, false); break;
    case UI_ANIM_MOVE_TOP:    lv_screen_load_anim(scr, LV_SCREEN_LOAD_ANIM_MOVE_TOP, ms, 0, false); break;
    case UI_ANIM_MOVE_BOTTOM: lv_screen_load_anim(scr, LV_SCREEN_LOAD_ANIM_MOVE_BOTTOM, ms, 0, false); break;
    default:                  lv_screen_load(scr); break;
  }
}

#endif
