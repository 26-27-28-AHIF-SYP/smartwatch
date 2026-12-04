// Smartwatch-UI fuer die PC-Simulation (LVGL 9 + SDL).
// Portiert aus der Uhr-Firmware (main.cpp, LVGL 8.3). Gleiche Oberflaeche und Bedienung:
//   - Display lange druecken -> Theme-Auswahl
//   - nach links/rechts wischen (Maus ziehen) -> Uhr, Bewegung, Touch, Display, System, Tic Tac Toe, Simon
// Hardware, die es am PC nicht gibt (Akku, IMU, RTC, Heap), wird nachgebildet.

#include "watch_ui.h"

#include "lvgl/lvgl.h"
#include "tictactoe.h"
#include "simon.h"

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ---------------------------------------------------------------- LVGL-Versionen
// Neuere LVGL-Versionen haben lv_obj_add_flag/lv_obj_remove_flag durch einzelne Setter
// (lv_obj_set_clickable, ...) ersetzt. setFlag() findet beim Kompilieren selbst heraus,
// welche Variante es gibt (ueber die Templates wird nur die vorhandene Funktion verwendet).
template <class T>
static auto setFlagImpl(T o, lv_obj_flag_t f, bool en, int) -> decltype(lv_obj_set_clickable(o, en), void()) {
  switch (f) {   // neue API: ein Setter pro Flag
    case LV_OBJ_FLAG_HIDDEN:         lv_obj_set_hidden(o, en); break;
    case LV_OBJ_FLAG_CLICKABLE:      lv_obj_set_clickable(o, en); break;
    case LV_OBJ_FLAG_SCROLLABLE:     lv_obj_set_scrollable(o, en); break;
    case LV_OBJ_FLAG_GESTURE_BUBBLE: lv_obj_set_gesture_bubble(o, en); break;
    default: break;
  }
}

template <class T>
static void setFlagImpl(T o, lv_obj_flag_t f, bool en, long) {   // alte API (LVGL 9.x)
  if (en) lv_obj_add_flag(o, f); else lv_obj_remove_flag(o, f);
}

static void setFlag(lv_obj_t *o, lv_obj_flag_t f, bool en) { setFlagImpl(o, f, en, 0); }

// ---------------------------------------------------------------- Ersatz fuer Hardware
static int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static uint32_t millis_() { return lv_tick_get(); }

// Akku: leicht schwankender Fantasiewert
static float readBatteryVolts() { return 3.95f + 0.02f * sinf(millis_() / 5000.0f); }
static int batteryPercent(float v) {
  return clampi((int)((v - 3.3f) / (4.2f - 3.3f) * 100.0f), 0, 100);
}

// Einstellungen (Uhr: NVS im Flash) -> hier eine kleine Datei neben dem Programm
struct Prefs { uint8_t theme; uint8_t simonBest; };
static Prefs prefs = {0, 0};
static const char *PREFS_FILE = "watch_prefs.bin";

static void prefsLoad() {
  FILE *f = fopen(PREFS_FILE, "rb");
  if (!f) return;
  if (fread(&prefs, sizeof(prefs), 1, f) != 1) prefs = {0, 0};
  fclose(f);
}

static void prefsSave() {
  FILE *f = fopen(PREFS_FILE, "wb");
  if (!f) return;
  fwrite(&prefs, sizeof(prefs), 1, f);
  fclose(f);
}

// IMU: simulierte Neigung, damit die Wasserwaage sich bewegt
struct ImuData { float ax, ay, az, gx, gy, gz, tempC; bool ok; };
static ImuData imu = {};
static uint32_t testSteps = 0;

static void imuUpdate(lv_timer_t *) {
  float t = millis_() / 1000.0f;
  imu.ax = 0.35f * sinf(t * 0.8f);
  imu.ay = 0.35f * cosf(t * 0.6f);
  imu.az = 0.9f;
  imu.gx = imu.gy = imu.gz = 0;
  imu.tempC = 24.5f;
  imu.ok = true;
  static uint32_t lastStep = 0;
  if (millis_() - lastStep > 1500) { testSteps++; lastStep = millis_(); }   // ein "Schritt" alle 1,5 s
}

// ---------------------------------------------------------------- Themes
struct Theme { const char *name; uint32_t accent; uint32_t bg; };

static const Theme THEMES[] = {
  {"Lila",   0xA855F7, 0x14091F},   // Standard
  {"Blau",   0x3B82F6, 0x08111F},
  {"Cyan",   0x06B6D4, 0x061719},
  {"Gruen",  0x22C55E, 0x07160D},
  {"Orange", 0xF97316, 0x1C0F06},
  {"Pink",   0xEC4899, 0x1D0814},
};
static const uint8_t THEME_COUNT = sizeof(THEMES) / sizeof(THEMES[0]);
static uint8_t themeIdx = 0;

// ---------------------------------------------------------------- UI: Uhr
static lv_obj_t *scrClock, *scrPick;
static lv_obj_t *ring, *lblTime, *lblDate, *lblBat;
static lv_obj_t *themeBtns[THEME_COUNT];

static const char *WOCHENTAG[] = {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
static const char *MONAT[] = {"Jan", "Feb", "Mrz", "Apr", "Mai", "Jun",
                              "Jul", "Aug", "Sep", "Okt", "Nov", "Dez"};

static void updateClock(lv_timer_t *) {
  time_t now = time(NULL);                 // PC-Uhr statt DS1307
  struct tm *t = localtime(&now);
  lv_label_set_text_fmt(lblTime, "%02d:%02d", t->tm_hour, t->tm_min);
  lv_label_set_text_fmt(lblDate, "%s, %d. %s %d",
                        WOCHENTAG[t->tm_wday], t->tm_mday, MONAT[t->tm_mon], t->tm_year + 1900);

  float v = readBatteryVolts();
  int mv = (int)(v * 1000.0f + 0.5f);
  lv_label_set_text_fmt(lblBat, "Akku %d,%02d V  %d %%", mv / 1000, (mv % 1000) / 10, batteryPercent(v));
}

static void applyTheme(uint8_t idx) {
  if (idx >= THEME_COUNT) idx = 0;
  themeIdx = idx;
  lv_color_t accent = lv_color_hex(THEMES[idx].accent);
  lv_obj_set_style_bg_color(scrClock, lv_color_hex(THEMES[idx].bg), 0);
  lv_obj_set_style_border_color(ring, accent, 0);
  lv_obj_set_style_text_color(lblTime, accent, 0);
  lv_obj_set_style_text_color(lblDate, lv_color_mix(accent, lv_color_white(), 70), 0);
  lv_obj_set_style_text_color(lblBat, lv_color_mix(accent, lv_color_white(), 70), 0);
  for (uint8_t i = 0; i < THEME_COUNT; i++) {
    lv_obj_set_style_border_width(themeBtns[i], i == idx ? 4 : 0, 0);
  }
}

static void openPicker(lv_event_t *) {
  lv_screen_load_anim(scrPick, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
}

static void themeClicked(lv_event_t *e) {
  uint8_t idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
  applyTheme(idx);
  prefs.theme = idx;
  prefsSave();
  lv_screen_load_anim(scrClock, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
}

static void buildClockScreen() {
  scrClock = lv_obj_create(nullptr);
  setFlag(scrClock, LV_OBJ_FLAG_SCROLLABLE, false);
  setFlag(scrClock, LV_OBJ_FLAG_CLICKABLE, true);
  lv_obj_add_event_cb(scrClock, openPicker, LV_EVENT_LONG_PRESSED, nullptr);

  // Dezenter Farbring am Displayrand
  ring = lv_obj_create(scrClock);
  lv_obj_remove_style_all(ring);
  lv_obj_set_size(ring, 228, 228);
  lv_obj_center(ring);
  lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_border_width(ring, 4, 0);
  lv_obj_set_style_border_opa(ring, LV_OPA_COVER, 0);
  setFlag(ring, LV_OBJ_FLAG_CLICKABLE, false);

  lblTime = lv_label_create(scrClock);
  lv_obj_set_style_text_font(lblTime, &lv_font_montserrat_48, 0);
  lv_obj_align(lblTime, LV_ALIGN_CENTER, 0, -10);

  lblDate = lv_label_create(scrClock);
  lv_obj_set_style_text_font(lblDate, &lv_font_montserrat_20, 0);
  lv_obj_align(lblDate, LV_ALIGN_CENTER, 0, 40);

  lblBat = lv_label_create(scrClock);
  lv_obj_set_style_text_font(lblBat, &lv_font_montserrat_14, 0);
  lv_obj_align(lblBat, LV_ALIGN_CENTER, 0, 75);
}

static void buildPickerScreen() {
  scrPick = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(scrPick, lv_color_black(), 0);
  setFlag(scrPick, LV_OBJ_FLAG_SCROLLABLE, false);

  lv_obj_t *title = lv_label_create(scrPick);
  lv_label_set_text(title, "Theme");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(title, lv_color_white(), 0);
  lv_obj_align(title, LV_ALIGN_CENTER, 0, -88);

  for (uint8_t i = 0; i < THEME_COUNT; i++) {          // 3 x 2 Raster aus Farbkreisen
    lv_obj_t *b = lv_button_create(scrPick);
    lv_obj_set_size(b, 52, 52);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(b, lv_color_hex(THEMES[i].accent), 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_border_color(b, lv_color_white(), 0);
    lv_obj_align(b, LV_ALIGN_CENTER, ((int)(i % 3) - 1) * 62, (i / 3) * 62 - 21);
    lv_obj_add_event_cb(b, themeClicked, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
    themeBtns[i] = b;
  }
}

// ---------------------------------------------------------------- Wischseiten
static const uint8_t PAGE_COUNT = 7;
static lv_obj_t *pages[PAGE_COUNT];
static uint8_t pageIdx = 0;
static lv_obj_t *lblMotion, *lblSteps, *bubble, *lblTouch, *touchDot, *lblColor, *lblSys, *lblI2c;
static uint32_t touchCount = 0;

static void showPage(uint8_t idx, bool toLeft) {
  pageIdx = idx;
  lv_screen_load_anim(pages[idx], toLeft ? LV_SCR_LOAD_ANIM_MOVE_LEFT : LV_SCR_LOAD_ANIM_MOVE_RIGHT,
                      200, 0, false);
}

static void gestureCb(lv_event_t *) {
  lv_dir_t d = lv_indev_get_gesture_dir(lv_indev_active());
  if (d == LV_DIR_LEFT)  showPage((pageIdx + 1) % PAGE_COUNT, true);
  if (d == LV_DIR_RIGHT) showPage((pageIdx + PAGE_COUNT - 1) % PAGE_COUNT, false);
}

static lv_obj_t *makePage(const char *title, uint8_t nr) {
  lv_obj_t *s = lv_obj_create(nullptr);
  setFlag(s, LV_OBJ_FLAG_SCROLLABLE, false);
  lv_obj_set_style_bg_color(s, lv_color_hex(0x0B0B10), 0);
  lv_obj_add_event_cb(s, gestureCb, LV_EVENT_GESTURE, nullptr);
  lv_obj_t *t = lv_label_create(s);
  lv_label_set_text_fmt(t, "%s  %d/%d", title, nr, PAGE_COUNT);
  lv_obj_set_style_text_font(t, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(t, lv_color_hex(THEMES[themeIdx].accent), 0);
  lv_obj_align(t, LV_ALIGN_TOP_MID, 0, 26);
  return s;
}

static lv_obj_t *makeText(lv_obj_t *parent, int y) {
  lv_obj_t *l = lv_label_create(parent);
  lv_obj_set_style_text_color(l, lv_color_white(), 0);
  lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
  lv_obj_align(l, LV_ALIGN_CENTER, 0, y);
  lv_label_set_text(l, "");
  return l;
}

// Seite 2: Bewegungssensor (hier simuliert)
static void buildMotionPage() {
  lv_obj_t *s = pages[1] = makePage("Bewegung", 2);
  lv_obj_t *ringObj = lv_obj_create(s);
  lv_obj_remove_style_all(ringObj);
  lv_obj_set_size(ringObj, 90, 90);
  lv_obj_align(ringObj, LV_ALIGN_CENTER, 0, -20);
  lv_obj_set_style_radius(ringObj, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_border_width(ringObj, 2, 0);
  lv_obj_set_style_border_color(ringObj, lv_color_hex(0x555566), 0);
  setFlag(ringObj, LV_OBJ_FLAG_CLICKABLE, false);
  bubble = lv_obj_create(s);
  lv_obj_remove_style_all(bubble);
  lv_obj_set_size(bubble, 16, 16);
  lv_obj_set_style_radius(bubble, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(bubble, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(bubble, lv_color_hex(THEMES[themeIdx].accent), 0);
  setFlag(bubble, LV_OBJ_FLAG_CLICKABLE, false);
  lblMotion = makeText(s, 52);
  lblSteps = makeText(s, 88);
}

static void updateMotionPage(lv_timer_t *) {
  if (lv_screen_active() != pages[1]) return;
  if (!imu.ok) { lv_label_set_text(lblMotion, "IMU nicht gefunden"); return; }
  lv_label_set_text_fmt(lblMotion, "x %.2f  y %.2f  z %.2f g\nTemp %.1f C (simuliert)",
                        (double)imu.ax, (double)imu.ay, (double)imu.az, (double)imu.tempC);
  lv_label_set_text_fmt(lblSteps, "Testschritte: %lu", (unsigned long)testSteps);
  int dx = clampi((int)(-imu.ax * 40), -37, 37);
  int dy = clampi((int)(imu.ay * 40), -37, 37);
  lv_obj_align(bubble, LV_ALIGN_CENTER, dx, -20 + dy);
}

// Seite 3: Touch (hier Maus), zeigt Punkt und Koordinaten
static void touchCb(lv_event_t *e) {
  lv_point_t p;
  lv_indev_get_point(lv_indev_active(), &p);
  setFlag(touchDot, LV_OBJ_FLAG_HIDDEN, false);
  lv_obj_set_pos(touchDot, p.x - 10, p.y - 10);
  if (lv_event_get_code(e) == LV_EVENT_PRESSED) touchCount++;
  lv_label_set_text_fmt(lblTouch, "x %d  y %d\nBeruehrungen: %lu", (int)p.x, (int)p.y, (unsigned long)touchCount);
}

static void buildTouchPage() {
  lv_obj_t *s = pages[2] = makePage("Touch", 3);
  lblTouch = makeText(s, 70);
  lv_label_set_text(lblTouch, "Irgendwo antippen");
  touchDot = lv_obj_create(s);
  lv_obj_remove_style_all(touchDot);
  lv_obj_set_size(touchDot, 20, 20);
  lv_obj_set_style_radius(touchDot, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(touchDot, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(touchDot, lv_color_hex(THEMES[themeIdx].accent), 0);
  setFlag(touchDot, LV_OBJ_FLAG_HIDDEN, true);
  setFlag(touchDot, LV_OBJ_FLAG_CLICKABLE, false);
  lv_obj_add_event_cb(s, touchCb, LV_EVENT_PRESSED, nullptr);
  lv_obj_add_event_cb(s, touchCb, LV_EVENT_PRESSING, nullptr);
}

// Seite 4: Display, Helligkeit (simuliert durch ein schwarzes Overlay) und Farbtest
static const uint32_t TEST_COLORS[] = {0x0B0B10, 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF};
static const char *TEST_COLOR_NAMES[] = {"Normal", "Rot", "Gruen", "Blau", "Weiss"};
static uint8_t colorIdx = 0;

static void setBrightness(int v) {
  lv_obj_set_style_bg_color(lv_layer_top(), lv_color_black(), 0);
  lv_obj_set_style_bg_opa(lv_layer_top(), (lv_opa_t)(255 - clampi(v, 0, 255)), 0);
}

static void brightnessCb(lv_event_t *e) {
  setBrightness((int)lv_slider_get_value(lv_event_get_target_obj(e)));
}

static void colorCb(lv_event_t *) {
  colorIdx = (colorIdx + 1) % 5;
  lv_obj_set_style_bg_color(pages[3], lv_color_hex(TEST_COLORS[colorIdx]), 0);
  lv_label_set_text_fmt(lblColor, "Farbe: %s", TEST_COLOR_NAMES[colorIdx]);
}

static void buildDisplayPage() {
  lv_obj_t *s = pages[3] = makePage("Display", 4);
  lv_obj_t *t = makeText(s, -40);
  lv_label_set_text(t, "Helligkeit");
  lv_obj_t *sl = lv_slider_create(s);
  lv_obj_set_width(sl, 150);
  lv_obj_align(sl, LV_ALIGN_CENTER, 0, -10);
  lv_slider_set_range(sl, 10, 255);
  lv_slider_set_value(sl, 180, LV_ANIM_OFF);
  setFlag(sl, LV_OBJ_FLAG_GESTURE_BUBBLE, false);   // Schieben am Regler wechselt nicht die Seite
  lv_obj_add_event_cb(sl, brightnessCb, LV_EVENT_VALUE_CHANGED, nullptr);
  lv_obj_t *b = lv_button_create(s);
  lv_obj_set_size(b, 120, 44);
  lv_obj_align(b, LV_ALIGN_CENTER, 0, 45);
  lv_obj_add_event_cb(b, colorCb, LV_EVENT_CLICKED, nullptr);
  lv_obj_t *bl = lv_label_create(b);
  lv_label_set_text(bl, "Farbtest");
  lv_obj_center(bl);
  lblColor = makeText(s, 85);
  lv_label_set_text(lblColor, "Farbe: Normal");
}

// Seite 5: System (Werte am PC nachgebildet)
static void rescanCb(lv_event_t *) {
  lv_label_set_text(lblI2c, "0x15 Touch CST816S\n0x68 RTC\n0x6B IMU QMI8658\n(simuliert)");
}

static void buildSystemPage() {
  lv_obj_t *s = pages[4] = makePage("System", 5);
  lblSys = makeText(s, -30);
  lblI2c = makeText(s, 40);
  setFlag(lblI2c, LV_OBJ_FLAG_CLICKABLE, true);
  lv_obj_add_event_cb(lblI2c, rescanCb, LV_EVENT_CLICKED, nullptr);
  rescanCb(nullptr);
}

static void updateSystemPage(lv_timer_t *) {
  if (lv_screen_active() != pages[4]) return;
  float v = readBatteryVolts();
  uint32_t sec = millis_() / 1000;
  lv_label_set_text_fmt(lblSys, "Akku %.2f V (%d %%)\nLaufzeit %lu:%02lu min\nRAM frei %d KB  PSRAM %d KB\nChip %d C",
                        (double)v, batteryPercent(v), (unsigned long)(sec / 60), (unsigned long)(sec % 60),
                        312, 8192, 38);
}

// Seite 6: Tic Tac Toe gegen die Uhr (Logik in tictactoe.cpp)
static TttGame game;
static lv_obj_t *tttBtns[9];
static lv_obj_t *lblTtt;
static bool tttLocked = false;   // waehrend die Uhr "nachdenkt" oder das Spiel vorbei ist

static void tttRender() {
  for (int i = 0; i < 9; i++) {
    lv_obj_t *l = lv_obj_get_child(tttBtns[i], 0);
    uint8_t c = game.cells[i];
    lv_label_set_text(l, c == TTT_PLAYER ? "X" : c == TTT_AI ? "O" : "");
    lv_obj_set_style_text_color(l, c == TTT_PLAYER ? lv_color_hex(THEMES[themeIdx].accent) : lv_color_white(), 0);
  }
}

static bool tttShowResult() {
  TttResult r = tttResult(game);
  if (r == TTT_RUNNING) return false;
  tttLocked = true;
  lv_label_set_text(lblTtt, r == TTT_PLAYER_WINS ? "Gewonnen! Neu?" : r == TTT_AI_WINS ? "Verloren. Neu?" : "Remis. Neu?");
  return true;
}

static void tttAiTurn(lv_timer_t *) {
  tttPlay(game, tttAiMove(game), TTT_AI);
  tttRender();
  if (!tttShowResult()) {
    tttLocked = false;
    lv_label_set_text(lblTtt, "Du bist X");
  }
}

static void tttCellCb(lv_event_t *e) {
  if (tttLocked) return;
  int idx = (int)(uintptr_t)lv_event_get_user_data(e);
  if (!tttPlay(game, idx, TTT_PLAYER)) return;
  tttRender();
  if (tttShowResult()) return;
  tttLocked = true;
  lv_label_set_text(lblTtt, "Uhr denkt...");
  lv_timer_t *tm = lv_timer_create(tttAiTurn, 400, nullptr);
  lv_timer_set_repeat_count(tm, 1);
}

static void tttNewGame(lv_event_t *) {
  if (!tttLocked || tttResult(game) == TTT_RUNNING) return;   // nur nach Spielende
  tttReset(game);
  tttLocked = false;
  tttRender();
  lv_label_set_text(lblTtt, "Du bist X");
}

static void buildGamePage() {
  lv_obj_t *s = pages[5] = makePage("Tic Tac Toe", 6);
  const int SIZE = 44, GAP = 4;   // Raster bleibt im runden Sichtbereich
  for (int i = 0; i < 9; i++) {
    lv_obj_t *b = lv_button_create(s);
    lv_obj_set_size(b, SIZE, SIZE);
    lv_obj_align(b, LV_ALIGN_CENTER, (i % 3 - 1) * (SIZE + GAP), (i / 3 - 1) * (SIZE + GAP) + 2);
    lv_obj_set_style_bg_color(b, lv_color_hex(0x22222C), 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_add_event_cb(b, tttCellCb, LV_EVENT_CLICKED, (void *)(uintptr_t)i);
    lv_obj_t *l = lv_label_create(b);
    lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0);
    lv_obj_center(l);
    tttBtns[i] = b;
  }
  lblTtt = makeText(s, 88);
  setFlag(lblTtt, LV_OBJ_FLAG_CLICKABLE, true);
  lv_obj_add_event_cb(lblTtt, tttNewGame, LV_EVENT_CLICKED, nullptr);
  tttReset(game);
  tttRender();
  lv_label_set_text(lblTtt, "Du bist X");
}

// Seite 7: Simon, Farbfolge merken und nachtippen (Logik in simon.cpp)
enum SimonState : uint8_t { SIM_IDLE, SIM_SHOWING, SIM_INPUT, SIM_OVER };
static const uint32_t SIM_DIM[4]    = {0x0B5A2A, 0x5A0B0B, 0x5A520B, 0x0B2A5A};   // gruen, rot, gelb, blau
static const uint32_t SIM_BRIGHT[4] = {0x22FF66, 0xFF3333, 0xFFE933, 0x3388FF};
static SimonGame simon;
static SimonState simState = SIM_IDLE;
static lv_obj_t *simBtns[4];
static lv_obj_t *lblSim;
static uint8_t simBest = 0;
static uint16_t simStep = 0;

static void simLight(int idx, bool on) {
  lv_color_t c = lv_color_hex(on ? SIM_BRIGHT[idx] : SIM_DIM[idx]);
  lv_obj_set_style_bg_color(simBtns[idx], c, 0);
  lv_obj_set_style_bg_color(simBtns[idx], c, LV_STATE_PRESSED);
}

static void simShowTick(lv_timer_t *tm) {
  // Gerade Schritte: Farbe an, ungerade Schritte: alles aus
  for (int i = 0; i < 4; i++) simLight(i, false);
  uint8_t n = simStep / 2;
  if (n >= simon.len) {
    lv_timer_delete(tm);
    simState = SIM_INPUT;
    lv_label_set_text_fmt(lblSim, "Du bist dran (%d)", simon.len);
    return;
  }
  if (simStep % 2 == 0) simLight(simon.seq[n], true);
  simStep++;
}

static void simStartShowing() {
  simState = SIM_SHOWING;
  simStep = 0;
  lv_label_set_text_fmt(lblSim, "Runde %d  Rekord %d", simon.len, simBest);
  lv_timer_create(simShowTick, simon.len > 8 ? 250 : 350, nullptr);   // ab Runde 9 schneller
}

static void simNextRound(lv_timer_t *) {
  simonNextRound(simon, (uint32_t)rand());
  simStartShowing();
}

static void simBtnCb(lv_event_t *e) {
  int idx = (int)(uintptr_t)lv_event_get_user_data(e);
  lv_event_code_t code = lv_event_get_code(e);
  if (simState != SIM_INPUT) return;
  if (code == LV_EVENT_PRESSED)  { simLight(idx, true); return; }
  if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) simLight(idx, false);
  if (code != LV_EVENT_CLICKED) return;
  SimonInput r = simonInput(simon, idx);
  if (r == SIMON_WRONG) {
    simState = SIM_OVER;
    uint8_t reached = simon.len - 1;
    if (reached > simBest) { simBest = reached; prefs.simonBest = simBest; prefsSave(); }
    lv_label_set_text_fmt(lblSim, "Falsch! %d  Neu?", reached);
    for (int i = 0; i < 4; i++) simLight(i, i == simon.seq[simon.inputPos]);   // richtige Farbe zeigen
  } else if (r == SIMON_ROUND_DONE) {
    simState = SIM_SHOWING;
    lv_label_set_text(lblSim, "Richtig!");
    lv_timer_t *tm = lv_timer_create(simNextRound, 700, nullptr);
    lv_timer_set_repeat_count(tm, 1);
  }
}

static void simStartCb(lv_event_t *) {
  if (simState != SIM_IDLE && simState != SIM_OVER) return;
  for (int i = 0; i < 4; i++) simLight(i, false);
  simonReset(simon);
  simNextRound(nullptr);
}

static void buildSimonPage() {
  lv_obj_t *s = pages[6] = makePage("Simon", 7);
  const int SIZE = 70, GAP = 6;
  for (int i = 0; i < 4; i++) {
    lv_obj_t *b = lv_button_create(s);
    lv_obj_set_size(b, SIZE, SIZE);
    lv_obj_align(b, LV_ALIGN_CENTER, (i % 2 ? 1 : -1) * (SIZE + GAP) / 2, (i / 2 ? 1 : -1) * (SIZE + GAP) / 2 + 4);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_radius(b, 14, 0);
#if defined(LV_USE_COLOR_FILTER) && LV_USE_COLOR_FILTER
    lv_obj_set_style_color_filter_opa(b, LV_OPA_TRANSP, LV_STATE_PRESSED);   // kein Abdunkeln durch das Theme
#endif
    lv_obj_add_event_cb(b, simBtnCb, LV_EVENT_ALL, (void *)(uintptr_t)i);
    simBtns[i] = b;
    simLight(i, false);
  }
  simBest = prefs.simonBest;
  lblSim = makeText(s, 92);
  lv_label_set_text_fmt(lblSim, "Start? Rekord %d", simBest);
  setFlag(lblSim, LV_OBJ_FLAG_CLICKABLE, true);
  lv_obj_add_event_cb(lblSim, simStartCb, LV_EVENT_CLICKED, nullptr);
}

static void buildTestPages() {
  pages[0] = scrClock;
  lv_obj_add_event_cb(scrClock, gestureCb, LV_EVENT_GESTURE, nullptr);
  buildMotionPage();
  buildTouchPage();
  buildDisplayPage();
  buildSystemPage();
  buildGamePage();
  buildSimonPage();
  lv_timer_create(imuUpdate, 50, nullptr);
  lv_timer_create(updateMotionPage, 100, nullptr);
  lv_timer_create(updateSystemPage, 1000, nullptr);
}

// ---------------------------------------------------------------- Einstiegspunkt
extern "C" void watch_ui_init(void) {
  srand((unsigned)time(NULL));
  prefsLoad();
  themeIdx = prefs.theme < THEME_COUNT ? prefs.theme : 0;

  buildClockScreen();
  buildPickerScreen();
  applyTheme(themeIdx);
  buildTestPages();
  setBrightness(180);                 // wie auf der Uhr
  imuUpdate(nullptr);
  updateClock(nullptr);
  lv_timer_create(updateClock, 1000, nullptr);
  lv_screen_load(scrClock);
}
