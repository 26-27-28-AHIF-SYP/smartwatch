// Timer: ring with remaining time, time as MM:SS, start, pause, reset.
// The logic lives in timer_logic.cpp. This screen only draws and forwards input.
// The timer keeps running when the screen is left. Expiry triggers haptics through ui_svc_haptic.

#include "ui_screens.h"
#include "ui_services.h"
#include "ui_widgets.h"
#include "timer_logic.h"

static TimerLogic timer;
static lv_timer_t *runTimer = nullptr;
static lv_obj_t *ring, *lblTime, *chip, *btnMain, *btnReset, *btnMinus, *btnPlus;

static void render(void) {
  uint32_t sec = (timer.remainingMs + 999) / 1000;           // round up, shows 00:00 only at expiry
  lv_label_set_text_fmt(lblTime, "%02u:%02u", (unsigned)(sec / 60), (unsigned)(sec % 60));
  lv_arc_set_value(ring, timerProgressPermille(timer));

  bool idle = (timer.state == TIMER_IDLE);
  ui_set_hidden(btnMinus, !idle);
  ui_set_hidden(btnPlus, !idle);
  ui_set_hidden(chip, idle);
  bool showReset = (timer.state == TIMER_RUNNING || timer.state == TIMER_PAUSED);
  ui_set_hidden(btnReset, !showReset);
  lv_obj_align(btnMain, LV_ALIGN_CENTER, showReset ? -26 : 0, 56);

  switch (timer.state) {
    case TIMER_RUNNING:
      ui_state_chip_set(chip, UI_STATE_INFO, LV_SYMBOL_PLAY, "Running");
      ui_button_set_text(btnMain, LV_SYMBOL_PAUSE "  PAUSE");
      break;
    case TIMER_PAUSED:
      ui_state_chip_set(chip, UI_STATE_WARN, LV_SYMBOL_PAUSE, "Paused");
      ui_button_set_text(btnMain, LV_SYMBOL_PLAY "  WEITER");
      break;
    case TIMER_FINISHED:
      ui_state_chip_set(chip, UI_STATE_OK, LV_SYMBOL_BELL, "Done");
      ui_button_set_text(btnMain, LV_SYMBOL_OK "  OK");
      break;
    default:
      ui_button_set_text(btnMain, LV_SYMBOL_PLAY "  START");
      break;
  }
}

static void runCb(lv_timer_t *) {
  if (timerUpdate(timer, ui_svc_millis())) {
    ui_svc_haptic(UI_HAPTIC_TIMER_DONE);
    ui_timer_delete(runTimer);
    runTimer = nullptr;
  }
  if (ui_nav_current() == UI_SCR_TIMER) render();
}

static void stopRunTimer(void) {
  if (runTimer) { ui_timer_delete(runTimer); runTimer = nullptr; }
}

static void mainCb(lv_event_t *) {
  uint32_t now = ui_svc_millis();
  switch (timer.state) {
    case TIMER_RUNNING: timerPause(timer, now); stopRunTimer(); break;
    case TIMER_FINISHED: timerReset(timer); break;
    default:
      if (timerStart(timer, now) && !runTimer) runTimer = lv_timer_create(runCb, 100, nullptr);
      break;
  }
  ui_svc_haptic(UI_HAPTIC_TAP);
  render();
}

static void resetCb(lv_event_t *) {
  stopRunTimer();
  timerReset(timer);
  render();
}

static void adjustCb(lv_event_t *e) {
  timerAdjustMinutes(timer, (int)(intptr_t)lv_event_get_user_data(e));
  render();
}

static lv_obj_t *create(void) {
  lv_obj_t *scr = ui_screen_create();
  timerInit(timer, 5 * 60000u);

  ring = lv_arc_create(scr);
  lv_obj_remove_style_all(ring);
  lv_obj_set_size(ring, 232, 232);
  lv_obj_center(ring);
  lv_arc_set_range(ring, 0, 1000);
  lv_arc_set_rotation(ring, 270);                       // start at the top
  lv_arc_set_bg_angles(ring, 0, 360);
  lv_obj_add_style(ring, ui_style(UI_STYLE_RING_TRACK), LV_PART_MAIN);
  lv_obj_add_style(ring, ui_style(UI_STYLE_RING_ACTIVE), LV_PART_INDICATOR);
  ui_set_clickable(ring, false);

  lblTime = ui_label(scr, UI_STYLE_DISPLAY, "05:00", 0, -40);
  chip = ui_state_chip(scr, UI_STATE_INFO, nullptr, "");
  lv_obj_align(chip, LV_ALIGN_CENTER, 0, 8);

  btnMinus = ui_round_button(scr, LV_SYMBOL_MINUS, 44, false);
  lv_obj_align(btnMinus, LV_ALIGN_CENTER, -34, 8);
  lv_obj_add_event_cb(btnMinus, adjustCb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
  btnPlus = ui_round_button(scr, LV_SYMBOL_PLUS, 44, false);
  lv_obj_align(btnPlus, LV_ALIGN_CENTER, 34, 8);
  lv_obj_add_event_cb(btnPlus, adjustCb, LV_EVENT_CLICKED, (void *)(intptr_t)1);

  btnMain = ui_pill_button(scr, "START", 92, 44, true);
  lv_obj_add_event_cb(btnMain, mainCb, LV_EVENT_CLICKED, nullptr);
  btnReset = ui_round_button(scr, LV_SYMBOL_STOP, 44, false);
  lv_obj_align(btnReset, LV_ALIGN_CENTER, 50, 56);
  lv_obj_add_event_cb(btnReset, resetCb, LV_EVENT_CLICKED, nullptr);

  render();
  return scr;
}

static void onEnter(void) { render(); }

const UiScreenDef ui_def_timer = { UI_SCR_TIMER, "timer", create, onEnter, nullptr, nullptr };
