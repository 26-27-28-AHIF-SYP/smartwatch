// Smartwatch – Uhrzeit (HH:MM) + Datum, Farb-Themes per Touch (LVGL 8.3, LovyanGFX, DS1307, CST816S)
// Board: Waveshare ESP32-S3-Touch-LCD-1.28 (GC9A01 240x240)
//
// Bedienung: Display lange gedrückt halten -> Theme-Auswahl -> Farbkreis antippen.
// Das gewählte Theme wird im Flash (NVS) gespeichert.

#include <Arduino.h>
#include <Wire.h>
#include <Preferences.h>
#include <lvgl.h>
#include <LovyanGFX.hpp>
#include <RTClib.h>

// ---------------------------------------------------------------- Pins
#define PIN_SDA     6
#define PIN_SCL     7
#define PIN_TP_RST  13
#define TOUCH_ADDR  0x15   // CST816S

// ---------------------------------------------------------------- Display
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_GC9A01 _panel;
  lgfx::Bus_SPI      _bus;
  lgfx::Light_PWM    _light;
public:
  LGFX() {
    { auto c = _bus.config();
      c.spi_host = SPI2_HOST;  c.spi_mode = 0;
      c.freq_write = 40000000; c.freq_read = 16000000;
      c.spi_3wire = false;     c.use_lock = true;
      c.dma_channel = SPI_DMA_CH_AUTO;
      c.pin_sclk = 10; c.pin_mosi = 11; c.pin_miso = 12; c.pin_dc = 8;
      _bus.config(c); _panel.setBus(&_bus); }
    { auto c = _panel.config();
      c.pin_cs = 9; c.pin_rst = 14; c.pin_busy = -1;
      c.memory_width = 240; c.memory_height = 240;
      c.panel_width  = 240; c.panel_height  = 240;
      c.offset_x = 0; c.offset_y = 0;
      c.invert = true;       // auf false setzen, falls Farben invertiert sind
      c.rgb_order = false;   // auf true setzen, falls Rot/Blau vertauscht sind
      _panel.config(c); }
    { auto c = _light.config();
      c.pin_bl = 2; c.invert = false; c.freq = 44100; c.pwm_channel = 7;
      _light.config(c); _panel.setLight(&_light); }
    setPanel(&_panel);
  }
};
static LGFX tft;

static const uint16_t SCR = 240;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf1[SCR * 40];
static lv_color_t buf2[SCR * 40];

static void flush_cb(lv_disp_drv_t *drv, const lv_area_t *a, lv_color_t *px) {
  uint32_t w = a->x2 - a->x1 + 1, h = a->y2 - a->y1 + 1;
  tft.startWrite();
  tft.pushImageDMA(a->x1, a->y1, w, h, (lgfx::rgb565_t *)&px->full);
  tft.endWrite();
  lv_disp_flush_ready(drv);
}

// ---------------------------------------------------------------- Touch (CST816S, ohne Fremdbibliothek)
static void touchInit() {
  pinMode(PIN_TP_RST, OUTPUT);
  digitalWrite(PIN_TP_RST, LOW);  delay(10);
  digitalWrite(PIN_TP_RST, HIGH); delay(50);
  // Auto-Sleep des Touch-Controllers abschalten (sonst NACKs nach einigen Sekunden)
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0xFE); Wire.write(0x01);
  Wire.endTransmission();
}

static void touch_read_cb(lv_indev_drv_t *, lv_indev_data_t *data) {
  static int16_t lastX = 0, lastY = 0;
  Wire.beginTransmission(TOUCH_ADDR);
  Wire.write(0x02);                                  // Reg 0x02: Fingeranzahl, danach X/Y
  bool ok = (Wire.endTransmission(false) == 0) && (Wire.requestFrom((uint8_t)TOUCH_ADDR, (uint8_t)5) == 5);
  if (ok) {
    uint8_t fingers = Wire.read();
    uint8_t xh = Wire.read(), xl = Wire.read(), yh = Wire.read(), yl = Wire.read();
    if (fingers > 0) {
      lastX = ((xh & 0x0F) << 8) | xl;
      lastY = ((yh & 0x0F) << 8) | yl;
      data->state = LV_INDEV_STATE_PR;
    } else {
      data->state = LV_INDEV_STATE_REL;
    }
  } else {
    data->state = LV_INDEV_STATE_REL;
  }
  data->point.x = lastX;
  data->point.y = lastY;
}

// ---------------------------------------------------------------- Zeit
static RTC_DS1307 rtc;
static bool rtcOk = false;

static DateTime getNow() {
  if (rtcOk) return rtc.now();
  return DateTime(F(__DATE__), F(__TIME__)) + TimeSpan(millis() / 1000);   // Fallback ohne RTC
}

static void initRtc() {
  rtcOk = rtc.begin(&Wire);
  if (rtcOk && !rtc.isrunning()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));  // später: per Bluetooth synchronisieren
  }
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

static Preferences prefs;
static uint8_t themeIdx = 0;

// ---------------------------------------------------------------- UI
static lv_obj_t *scrClock, *scrPick;
static lv_obj_t *ring, *lblTime, *lblDate;
static lv_obj_t *themeBtns[THEME_COUNT];

static const char *WOCHENTAG[] = {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
static const char *MONAT[] = {"Jan", "Feb", "Mrz", "Apr", "Mai", "Jun",
                              "Jul", "Aug", "Sep", "Okt", "Nov", "Dez"};

static void updateClock(lv_timer_t *) {
  DateTime n = getNow();
  lv_label_set_text_fmt(lblTime, "%02d:%02d", n.hour(), n.minute());
  lv_label_set_text_fmt(lblDate, "%s, %d. %s %d",
                        WOCHENTAG[n.dayOfTheWeek()], n.day(), MONAT[n.month() - 1], n.year());
}

static void applyTheme(uint8_t idx) {
  if (idx >= THEME_COUNT) idx = 0;
  themeIdx = idx;
  lv_color_t accent = lv_color_hex(THEMES[idx].accent);
  lv_obj_set_style_bg_color(scrClock, lv_color_hex(THEMES[idx].bg), 0);
  lv_obj_set_style_border_color(ring, accent, 0);
  lv_obj_set_style_text_color(lblTime, accent, 0);
  lv_obj_set_style_text_color(lblDate, lv_color_mix(accent, lv_color_white(), 70), 0);  // helle Tönung
  for (uint8_t i = 0; i < THEME_COUNT; i++) {                                            // Auswahl markieren
    lv_obj_set_style_border_width(themeBtns[i], i == idx ? 4 : 0, 0);
  }
}

static void openPicker(lv_event_t *) {
  lv_scr_load_anim(scrPick, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
}

static void themeClicked(lv_event_t *e) {
  uint8_t idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
  applyTheme(idx);
  prefs.putUChar("theme", idx);
  lv_scr_load_anim(scrClock, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
}

static void buildClockScreen() {
  scrClock = lv_obj_create(nullptr);
  lv_obj_clear_flag(scrClock, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(scrClock, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(scrClock, openPicker, LV_EVENT_LONG_PRESSED, nullptr);

  // Dezenter Farbring am Displayrand
  ring = lv_obj_create(scrClock);
  lv_obj_remove_style_all(ring);
  lv_obj_set_size(ring, 228, 228);
  lv_obj_center(ring);
  lv_obj_set_style_radius(ring, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_border_width(ring, 4, 0);
  lv_obj_set_style_border_opa(ring, LV_OPA_COVER, 0);
  lv_obj_clear_flag(ring, LV_OBJ_FLAG_CLICKABLE);

  lblTime = lv_label_create(scrClock);
  lv_obj_set_style_text_font(lblTime, &lv_font_montserrat_48, 0);
  lv_obj_align(lblTime, LV_ALIGN_CENTER, 0, -10);

  lblDate = lv_label_create(scrClock);
  lv_obj_set_style_text_font(lblDate, &lv_font_montserrat_20, 0);
  lv_obj_align(lblDate, LV_ALIGN_CENTER, 0, 40);
}

static void buildPickerScreen() {
  scrPick = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(scrPick, lv_color_black(), 0);
  lv_obj_clear_flag(scrPick, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t *title = lv_label_create(scrPick);
  lv_label_set_text(title, "Theme");
  lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(title, lv_color_white(), 0);
  lv_obj_align(title, LV_ALIGN_CENTER, 0, -88);

  for (uint8_t i = 0; i < THEME_COUNT; i++) {          // 3 x 2 Raster aus Farbkreisen
    lv_obj_t *b = lv_btn_create(scrPick);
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

// ---------------------------------------------------------------- Arduino
void setup() {
  Serial.begin(115200);
  Wire.begin(PIN_SDA, PIN_SCL);       // Standard 100 kHz (passt für den DS1307)
  initRtc();
  Serial.println(rtcOk ? "RTC ok" : "RTC NOT found -> using compile time");
  touchInit();

  prefs.begin("watch", false);
  themeIdx = prefs.getUChar("theme", 0);

  tft.init();
  tft.setBrightness(180);

  lv_init();
  lv_disp_draw_buf_init(&draw_buf, buf1, buf2, SCR * 40);
  static lv_disp_drv_t drv;
  lv_disp_drv_init(&drv);
  drv.hor_res = SCR; drv.ver_res = SCR;
  drv.flush_cb = flush_cb;
  drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&drv);

  static lv_indev_drv_t idrv;
  lv_indev_drv_init(&idrv);
  idrv.type = LV_INDEV_TYPE_POINTER;
  idrv.read_cb = touch_read_cb;
  lv_indev_drv_register(&idrv);

  buildClockScreen();
  buildPickerScreen();
  applyTheme(themeIdx);
  updateClock(nullptr);
  lv_timer_create(updateClock, 1000, nullptr);
  lv_scr_load(scrClock);
}

void loop() {
  lv_timer_handler();
  delay(5);
}