// Watch face: digital and analog in one screen, switchable through WatchSettings.face.
// Shows time, date, battery and connection status. Reads only ui_services.h.
// Gestures: tap or swipe left or right = menu, swipe up = messages, long press = settings.

#include "ui_screens.h"
#include "ui_services.h"
#include "ui_widgets.h"

#include <math.h>
#include <stdio.h>

static const char *WEEKDAY[7] = {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"};
static const char *WEEKDAY_UP[7] = {"SU", "MO", "TU", "WE", "TH", "FR", "SA"};
static const char *MONTH[12] = {"Jan", "Feb", "Mrc", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

#define LOW_BATTERY_PCT 20

static lv_obj_t *scr;
static lv_obj_t *digital, *analog;
static lv_obj_t *dBle, *dTime, *dDate, *dWeather, *dBat;
static lv_obj_t *aDate, *aBle, *aBat;
static lv_obj_t *hourHand, *minHand, *secHand, *ticks[12];
static lv_point_precise_t hourPts[2], minPts[2], secPts[2], tickPts[12][2];

// Text helpers. A state is always shown as icon plus text, never colour alone
static void batteryText(char *buf, size_t n, const UiBattery &b, bool &low) {
  low = (!b.charging && b.percent < LOW_BATTERY_PCT);
  const char *sym = b.charging ? LV_SYMBOL_CHARGE
                  : low ? LV_SYMBOL_WARNING
                  : b.percent > 80 ? LV_SYMBOL_BATTERY_FULL
                  : b.percent > 60 ? LV_SYMBOL_BATTERY_3
                  : b.percent > 40 ? LV_SYMBOL_BATTERY_2 : LV_SYMBOL_BATTERY_1;
  if (low) snprintf(buf, n, "%s Low Battery %d %%", sym, b.percent);
  else snprintf(buf, n, "%s %d %%", sym, b.percent);
}

static void setLabelState(lv_obj_t *l, bool warn) {
  const UiPalette &p = ui_palette();
  lv_obj_set_style_text_color(l, lv_color_hex(warn ? p.stateWarn : p.textMuted), 0);
}

static void handEnd(lv_point_precise_t *pts, float deg, float len) {
  float a = deg * 3.14159265f / 180.0f;
  pts[0].x = 120; pts[0].y = 120;
  pts[1].x = (lv_value_precise_t)(120.0f + len * sinf(a));
  pts[1].y = (lv_value_precise_t)(120.0f - len * cosf(a));
}

static void refresh(void) {
  WatchSettings set = ui_svc_settings_get();
  UiTime t = ui_svc_time();
  UiBattery bat = ui_svc_battery();
  const BLEPayload &ble = ui_svc_ble();
  const UiPalette &p = ui_palette();
  bool isDigital = (set.face == UI_FACE_DIGITAL);
  ui_set_hidden(digital, !isDigital);
  ui_set_hidden(analog, isDigital);

  char buf[48];
  bool low;
  batteryText(buf, sizeof(buf), bat, low);

  const char *bleText = ble.connected ? LV_SYMBOL_BLUETOOTH " Connected" : LV_SYMBOL_WARNING " Disconnected";
  const char *bleSym = ble.connected ? LV_SYMBOL_BLUETOOTH : LV_SYMBOL_WARNING;

  if (isDigital) {
    lv_label_set_text(dBle, bleText);
    lv_obj_set_style_text_color(dBle, lv_color_hex(ble.connected ? p.accent : p.stateWarn), 0);
    lv_label_set_text_fmt(dTime, "%02d:%02d", t.hour, t.minute);
    lv_label_set_text_fmt(dDate, "%s, %d. %s", WEEKDAY[t.weekday], t.day, MONTH[t.month - 1]);
    if (ble.weatherValid) {
      int deg = (ble.tempC10 >= 0 ? ble.tempC10 + 5 : ble.tempC10 - 5) / 10;
      lv_label_set_text_fmt(dWeather, "%s  %d C", ble.city, deg);
    } else {
      lv_label_set_text(dWeather, "Weather n/a");        // defined fallback when nothing was synced
    }
    lv_label_set_text(dBat, buf);
    setLabelState(dBat, low);
  } else {
    lv_label_set_text_fmt(aDate, "%s %d", WEEKDAY_UP[t.weekday], t.day);
    lv_label_set_text(aBle, bleSym);
    lv_obj_set_style_text_color(aBle, lv_color_hex(ble.connected ? p.accent : p.stateWarn), 0);
    lv_label_set_text(aBat, buf);
    setLabelState(aBat, low);
    handEnd(hourPts, ((t.hour % 12) + t.minute / 60.0f) * 30.0f, 50);
    handEnd(minPts, (t.minute + t.second / 60.0f) * 6.0f, 76);
    handEnd(secPts, t.second * 6.0f, 86);
    lv_line_set_points(hourHand, hourPts, 2);
    lv_line_set_points(minHand, minPts, 2);
    lv_line_set_points(secHand, secPts, 2);
    for (int i = 0; i < 12; i++) {
      lv_obj_set_style_line_color(ticks[i], lv_color_hex(i % 3 == 0 ? p.accent : p.textMuted), 0);
    }
    lv_obj_set_style_line_color(hourHand, lv_color_hex(p.text), 0);
    lv_obj_set_style_line_color(minHand, lv_color_hex(p.text), 0);
    lv_obj_set_style_line_color(secHand, lv_color_hex(p.accent), 0);
  }
}

static lv_obj_t *layer(lv_obj_t *parent) {
  lv_obj_t *o = lv_obj_create(parent);
  lv_obj_remove_style_all(o);
  lv_obj_set_size(o, UI_SCREEN_SIZE, UI_SCREEN_SIZE);
  ui_set_clickable(o, false);
  ui_set_scrollable(o, false);
  return o;
}

static lv_obj_t *makeLine(lv_obj_t *parent, lv_point_precise_t *pts, int width) {
  lv_obj_t *l = lv_line_create(parent);
  lv_line_set_points(l, pts, 2);
  lv_obj_set_style_line_width(l, width, 0);
  lv_obj_set_style_line_rounded(l, true, 0);
  ui_set_clickable(l, false);
  return l;
}

static void buildDigital(void) {
  digital = layer(scr);
  dBle = ui_label(digital, UI_STYLE_TEXT_MUTED, "", 0, -84);
  dTime = ui_label(digital, UI_STYLE_DISPLAY, "00:00", 0, -22);
  dDate = ui_label(digital, UI_STYLE_TEXT_MUTED, "", 0, 26);
  lv_obj_set_style_text_font(dDate, ui_font(UI_FONT_BODY), 0);
  dWeather = ui_label(digital, UI_STYLE_TEXT_MUTED, "", 0, 60);
  dBat = ui_label(digital, UI_STYLE_TEXT_MUTED, "", 0, 86);
  lv_obj_set_style_text_font(dBat, ui_font(UI_FONT_CAPTION), 0);
}

static void buildAnalog(void) {
  analog = layer(scr);
  for (int i = 0; i < 12; i++) {                       // 12 ticks, the four main ticks are longer
    float a = i * 30.0f * 3.14159265f / 180.0f;
    float r1 = (i % 3 == 0) ? 88.0f : 94.0f, r2 = 104.0f;
    tickPts[i][0].x = (lv_value_precise_t)(120.0f + r1 * sinf(a));
    tickPts[i][0].y = (lv_value_precise_t)(120.0f - r1 * cosf(a));
    tickPts[i][1].x = (lv_value_precise_t)(120.0f + r2 * sinf(a));
    tickPts[i][1].y = (lv_value_precise_t)(120.0f - r2 * cosf(a));
    ticks[i] = makeLine(analog, tickPts[i], (i % 3 == 0) ? 4 : 3);
  }
  aBle = ui_label(analog, UI_STYLE_TEXT_MUTED, "", 0, -70);
  aDate = ui_label(analog, UI_STYLE_TEXT_MUTED, "", 0, -40);
  aBat = ui_label(analog, UI_STYLE_TEXT_MUTED, "", 0, 56);
  lv_obj_set_style_text_font(aBat, ui_font(UI_FONT_CAPTION), 0);
  hourHand = makeLine(analog, hourPts, 5);
  minHand = makeLine(analog, minPts, 4);
  secHand = makeLine(analog, secPts, 2);
}

static lv_obj_t *create(void) {
  scr = ui_screen_create();
  buildDigital();
  buildAnalog();
  return scr;
}

static void onEnter(void) { refresh(); }
static void tick(void) { refresh(); }

const UiScreenDef ui_def_watchface = { UI_SCR_WATCHFACE, "watchface", create, onEnter, nullptr, tick };
