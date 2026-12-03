// Smartwatch – Uhrzeit (HH:MM) + Datum, Farb-Themes per Touch (LVGL 8.3, LovyanGFX, DS3231, CST816S)
// Board: Waveshare ESP32-S3-Touch-LCD-1.28 (GC9A01 240x240)
//
// Bedienung: Display lange gedrückt halten -> Theme-Auswahl -> Farbkreis antippen.
// Das gewählte Theme wird im Flash (NVS) gespeichert.
// Ausschaltknopf oben auf der Uhr: Sparmodus mit kleinem Einschaltknopf.
// Testseiten: nach links oder rechts wischen (Uhr, Bewegung, Touch, Display, System, Tic Tac Toe, Simon).
// Vibrationsmotor an GPIO16 (NPN-Transistor am SH1.0-Stecker): kurzes Feedback bei Bedienung.

#include <Arduino.h>
#include <Wire.h>
#include <Preferences.h>
#include <lvgl.h>
#include <LovyanGFX.hpp>
#include <RTClib.h>
#include "tictactoe.h"
#include "simon.h"
#include "vibration.h"
#if __has_include("avatar.h")       // Profilbild nur lokal (steht in .gitignore), ohne Datei baut es trotzdem
#include "avatar.h"
#define HAS_AVATAR 1
#endif



// ---------------------------------------------------------------- Pins
#define PIN_SDA     6
#define PIN_SCL     7
#define PIN_TP_RST  13
#define TOUCH_ADDR  0x15   // CST816S
#define PIN_BAT_ADC 1      // Akkuspannung (Spannungsteiler 200k/100k, also Faktor 3)
#define PIN_RTC_SDA 17     // DS3231 am SH1.0-Kabel: Ader 9  (eigener I2C-Bus Wire1)
#define PIN_RTC_SCL 18     // DS3231 am SH1.0-Kabel: Ader 10
#define PIN_VIB     16     // Vibrationsmotor ueber Transistor am SH1.0-Stecker (Pin 8 = GPIO16)
#define VIB_STRENGTH 255   // 0-255; Motor haengt an 3V3, volle Staerke ist ok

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
  tft.waitDMA();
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
static RTC_DS3231 rtc;
static bool rtcOk = false;

static DateTime getNow() {
  if (rtcOk) return rtc.now();
  return DateTime(F(__DATE__), F(__TIME__)) + TimeSpan(millis() / 1000);   // Fallback ohne RTC
}

static void initRtc() {
  Wire1.begin(PIN_RTC_SDA, PIN_RTC_SCL, 100000);   // eigener Bus, interne Pins 6/7 sind nicht herausgefuehrt
  rtcOk = rtc.begin(&Wire1);
  if (rtcOk) {
    DateTime build(F(__DATE__), F(__TIME__));        // Zeitpunkt des Kompilierens
    // Stellen, wenn die Knopfzelle leer war ODER die RTC eine Zeit vor dem Build hat
    // (neues Modul mit falscher Werkszeit). Später: per Bluetooth synchronisieren.
    if (rtc.lostPower() || rtc.now() < build) {
      rtc.adjust(build);
      Serial.println("RTC gestellt auf Build-Zeit");
    }
    DateTime n = rtc.now();
    Serial.printf("RTC Zeit: %02d.%02d.%04d %02d:%02d:%02d\n", n.day(), n.month(), n.year(), n.hour(), n.minute(), n.second());
  }
}

// ---------------------------------------------------------------- Akku
// Prozentwert ist eine grobe lineare Schaetzung (3,3 V = 0 %, 4,2 V = 100 %), nicht kalibriert.
static float readBatteryVolts() {
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) sum += analogReadMilliVolts(PIN_BAT_ADC);  // Mittelwert gegen Rauschen
  return (sum / 16.0f) * 3.0f / 1000.0f;
}

static int batteryPercent(float v) {
  int p = (int)((v - 3.3f) / (4.2f - 3.3f) * 100.0f);
  return constrain(p, 0, 100);
}

static const char *batteryState(float v) {
  if (v < 0.5f)  return "kein Akku erkannt";
  if (v < 3.0f)  return "Akku fast leer oder tiefentladen";
  if (v > 4.3f)  return "Spannung zu hoch, Messung pruefen";
  return "ok";
}

// ---------------------------------------------------------------- IMU QMI8658 (nur Hardwaretest)
// Registerwerte laut QMI8658 Datenblatt. Wird spaeter durch einen echten Sensortreiber ersetzt.
struct ImuData { float ax, ay, az, gx, gy, gz, tempC; bool ok; };
static ImuData imu = {};
static uint8_t imuAddr = 0;
static uint32_t testSteps = 0;   // sehr einfache Schritterkennung, nur zum Testen

static bool imuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(imuAddr);
  Wire.write(reg); Wire.write(val);
  return Wire.endTransmission() == 0;
}

static bool imuRead(uint8_t reg, uint8_t *buf, uint8_t len) {
  Wire.beginTransmission(imuAddr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(imuAddr, len) != len) return false;
  for (uint8_t i = 0; i < len; i++) buf[i] = Wire.read();
  return true;
}

static void imuInit() {
  const uint8_t candidates[] = {0x6B, 0x6A};
  for (uint8_t a : candidates) {
    imuAddr = a;
    uint8_t id = 0;
    if (imuRead(0x00, &id, 1) && id == 0x05) {   // WHO_AM_I
      imuWrite(0x02, 0x40);   // CTRL1: Registeradresse automatisch erhoehen, Little Endian
      imuWrite(0x03, 0x15);   // CTRL2: Beschleunigung +/- 4 g
      imuWrite(0x04, 0x55);   // CTRL3: Gyroskop +/- 512 Grad/s
      imuWrite(0x08, 0x03);   // CTRL7: Beschleunigung und Gyroskop einschalten
      Serial.printf("IMU QMI8658 gefunden auf 0x%02X\n", a);
      return;
    }
  }
  imuAddr = 0;
  Serial.println("IMU QMI8658 NICHT gefunden");
}

static void imuUpdate(lv_timer_t *) {
  if (!imuAddr) { imu.ok = false; return; }
  uint8_t b[14];                                   // TEMP_L (0x33) bis GZ_H (0x40)
  if (!imuRead(0x33, b, 14)) { imu.ok = false; return; }
  auto s16 = [&](int i) { return (int16_t)(b[i] | (b[i + 1] << 8)); };
  imu.tempC = (int8_t)b[1] + b[0] / 256.0f;
  imu.ax = s16(2) / 8192.0f;  imu.ay = s16(4) / 8192.0f;  imu.az = s16(6) / 8192.0f;   // 8192 LSB pro g
  imu.gx = s16(8) / 64.0f;    imu.gy = s16(10) / 64.0f;   imu.gz = s16(12) / 64.0f;   // 64 LSB pro Grad/s
  imu.ok = true;

  // Schritt = Beschleunigungsspitze ueber 1,25 g, danach wieder unter 1,05 g, mindestens 300 ms Abstand
  static bool high = false;
  static uint32_t lastStep = 0;
  float m = sqrtf(imu.ax * imu.ax + imu.ay * imu.ay + imu.az * imu.az);
  if (!high && m > 1.25f && millis() - lastStep > 300) { high = true; testSteps++; lastStep = millis(); }
  if (high && m < 1.05f) high = false;
}

// ---------------------------------------------------------------- I2C Scan
static String i2cScanBus(TwoWire &bus) {
  String out;
  for (uint8_t a = 1; a < 127; a++) {
    bus.beginTransmission(a);
    if (bus.endTransmission() != 0) continue;
    const char *name = "unbekannt";
    switch (a) {
      case 0x15: name = "Touch CST816S"; break;
      case 0x6A: case 0x6B: name = "IMU QMI8658"; break;
      case 0x68: name = "RTC DS3231"; break;
      case 0x57: name = "RTC EEPROM"; break;
      case 0x0D: name = "Kompass QMC5883L"; break;
    }
    char line[40];
    snprintf(line, sizeof(line), "0x%02X %s\n", a, name);
    out += line;
  }
  return out;
}

static String i2cScan() {          // intern (Touch, IMU) + Kabel-Bus (RTC)
  String out = i2cScanBus(Wire) + i2cScanBus(Wire1);
  if (out.length() == 0) out = "keine Geraete\n";
  return out;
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
static lv_obj_t *ring, *lblTime, *lblDate, *lblBat, *lblPwr;
static uint8_t brightness = 180;           // zuletzt gewaehlte Helligkeit, wird nach dem Sparmodus wiederhergestellt
static void powerOffCb(lv_event_t *);      // definiert im Abschnitt Sparmodus
static lv_obj_t *themeBtns[THEME_COUNT];

static const char *WOCHENTAG[] = {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
static const char *MONAT[] = {"Jan", "Feb", "Mrz", "Apr", "Mai", "Jun",
                              "Jul", "Aug", "Sep", "Okt", "Nov", "Dez"};

static void updateClock(lv_timer_t *) {
  DateTime n = getNow();
  lv_label_set_text_fmt(lblTime, "%02d:%02d", n.hour(), n.minute());
  lv_label_set_text_fmt(lblDate, "%s, %d. %s %d",
                        WOCHENTAG[n.dayOfTheWeek()], n.day(), MONAT[n.month() - 1], n.year());

  float v = readBatteryVolts();
  int mv = (int)(v * 1000.0f + 0.5f);
  lv_label_set_text_fmt(lblBat, "Akku %d,%02d V  %d %%", mv / 1000, (mv % 1000) / 10, batteryPercent(v));
  Serial.printf("Akku: %.2f V, ca. %d %%, Status: %s\n", v, batteryPercent(v), batteryState(v));
}

static void applyTheme(uint8_t idx) {
  if (idx >= THEME_COUNT) idx = 0;
  themeIdx = idx;
  lv_color_t accent = lv_color_hex(THEMES[idx].accent);
  lv_obj_set_style_bg_color(scrClock, lv_color_hex(THEMES[idx].bg), 0);
  lv_obj_set_style_border_color(ring, accent, 0);
  lv_obj_set_style_text_color(lblTime, accent, 0);
  lv_obj_set_style_text_color(lblDate, lv_color_mix(accent, lv_color_white(), 70), 0);  // helle Tönung
  lv_obj_set_style_text_color(lblBat, lv_color_mix(accent, lv_color_white(), 70), 0);
  lv_obj_set_style_text_color(lblPwr, lv_color_mix(accent, lv_color_white(), 70), 0);
  for (uint8_t i = 0; i < THEME_COUNT; i++) {                                            // Auswahl markieren
    lv_obj_set_style_border_width(themeBtns[i], i == idx ? 4 : 0, 0);
  }
}

static void openPicker(lv_event_t *) {
  vibClick();
  lv_scr_load_anim(scrPick, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
}

static void themeClicked(lv_event_t *e) {
  uint8_t idx = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
  applyTheme(idx);
  vibClick();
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

  lblBat = lv_label_create(scrClock);
  lv_obj_set_style_text_font(lblBat, &lv_font_montserrat_14, 0);
  lv_obj_align(lblBat, LV_ALIGN_CENTER, 0, 75);

#ifdef HAS_AVATAR
  // Profilbild oben in der Mitte ist der Ausschaltknopf
  lv_obj_t *av = lv_img_create(scrClock);
  lv_img_set_src(av, &avatar_img);
  lv_obj_align(av, LV_ALIGN_CENTER, 0, -76);
  lv_obj_add_flag(av, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(av, powerOffCb, LV_EVENT_CLICKED, nullptr);

  // Kleines Ein/Aus Symbol unten rechts am Bild, damit man sieht, dass es ein Knopf ist
  lv_obj_t *pwr = lv_btn_create(scrClock);
  lv_obj_set_size(pwr, 22, 22);
  lv_obj_align_to(pwr, av, LV_ALIGN_BOTTOM_RIGHT, 4, 4);
  lv_obj_set_style_radius(pwr, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(pwr, lv_color_black(), 0);
  lv_obj_set_style_bg_opa(pwr, LV_OPA_80, 0);
  lv_obj_set_style_shadow_width(pwr, 0, 0);
  lv_obj_set_style_pad_all(pwr, 0, 0);
  lv_obj_add_event_cb(pwr, powerOffCb, LV_EVENT_CLICKED, nullptr);
  lblPwr = lv_label_create(pwr);
  lv_label_set_text(lblPwr, LV_SYMBOL_POWER);
  lv_obj_set_style_text_font(lblPwr, &lv_font_montserrat_14, 0);
  lv_obj_center(lblPwr);
#else
  // Ausschaltknopf oben (ohne Profilbild)
  lv_obj_t *pwr = lv_btn_create(scrClock);
  lv_obj_set_size(pwr, 40, 40);
  lv_obj_align(pwr, LV_ALIGN_CENTER, 0, -78);
  lv_obj_set_style_radius(pwr, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(pwr, LV_OPA_TRANSP, 0);
  lv_obj_set_style_shadow_width(pwr, 0, 0);
  lv_obj_add_event_cb(pwr, powerOffCb, LV_EVENT_CLICKED, nullptr);
  lblPwr = lv_label_create(pwr);
  lv_label_set_text(lblPwr, LV_SYMBOL_POWER);
  lv_obj_set_style_text_font(lblPwr, &lv_font_montserrat_20, 0);
  lv_obj_center(lblPwr);
#endif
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

// ---------------------------------------------------------------- Testseiten
static const uint8_t PAGE_COUNT = 7;
static lv_obj_t *pages[PAGE_COUNT];
static uint8_t pageIdx = 0;
static lv_obj_t *lblMotion, *lblSteps, *bubble, *lblTouch, *touchDot, *lblColor, *lblSys, *lblI2c;
static uint32_t touchCount = 0;

static void showPage(uint8_t idx, bool toLeft) {
  pageIdx = idx;
  vibTick();
  lv_scr_load_anim(pages[idx], toLeft ? LV_SCR_LOAD_ANIM_MOVE_LEFT : LV_SCR_LOAD_ANIM_MOVE_RIGHT, 200, 0, false);
}

static void gestureCb(lv_event_t *) {
  lv_dir_t d = lv_indev_get_gesture_dir(lv_indev_get_act());
  if (d == LV_DIR_LEFT)  showPage((pageIdx + 1) % PAGE_COUNT, true);
  if (d == LV_DIR_RIGHT) showPage((pageIdx + PAGE_COUNT - 1) % PAGE_COUNT, false);
}

static lv_obj_t *makePage(const char *title, uint8_t nr) {
  lv_obj_t *s = lv_obj_create(nullptr);
  lv_obj_clear_flag(s, LV_OBJ_FLAG_SCROLLABLE);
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

// Seite 2: Bewegungssensor mit Wasserwaage und Testschritten
static void buildMotionPage() {
  lv_obj_t *s = pages[1] = makePage("Bewegung", 2);
  lv_obj_t *ringObj = lv_obj_create(s);
  lv_obj_remove_style_all(ringObj);
  lv_obj_set_size(ringObj, 90, 90);
  lv_obj_align(ringObj, LV_ALIGN_CENTER, 0, -20);
  lv_obj_set_style_radius(ringObj, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_border_width(ringObj, 2, 0);
  lv_obj_set_style_border_color(ringObj, lv_color_hex(0x555566), 0);
  lv_obj_clear_flag(ringObj, LV_OBJ_FLAG_CLICKABLE);
  bubble = lv_obj_create(s);
  lv_obj_remove_style_all(bubble);
  lv_obj_set_size(bubble, 16, 16);
  lv_obj_set_style_radius(bubble, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(bubble, LV_OPA_COVER, 0);
  lv_obj_set_style_bg_color(bubble, lv_color_hex(THEMES[themeIdx].accent), 0);
  lv_obj_clear_flag(bubble, LV_OBJ_FLAG_CLICKABLE);
  lblMotion = makeText(s, 52);
  lblSteps = makeText(s, 88);
}

static void updateMotionPage(lv_timer_t *) {
  if (lv_scr_act() != pages[1]) return;
  if (!imu.ok) { lv_label_set_text(lblMotion, "IMU nicht gefunden"); return; }
  char buf[80];
  snprintf(buf, sizeof(buf), "x %.2f  y %.2f  z %.2f g\nTemp %.1f C", imu.ax, imu.ay, imu.az, imu.tempC);
  lv_label_set_text(lblMotion, buf);
  lv_label_set_text_fmt(lblSteps, "Testschritte: %lu", (unsigned long)testSteps);
  int dx = constrain((int)(-imu.ax * 40), -37, 37);
  int dy = constrain((int)(imu.ay * 40), -37, 37);
  lv_obj_align(bubble, LV_ALIGN_CENTER, dx, -20 + dy);
}

// Seite 3: Touch, zeigt Punkt und Koordinaten
static void touchCb(lv_event_t *e) {
  lv_point_t p;
  lv_indev_get_point(lv_indev_get_act(), &p);
  lv_obj_clear_flag(touchDot, LV_OBJ_FLAG_HIDDEN);
  lv_obj_set_pos(touchDot, p.x - 10, p.y - 10);
  if (lv_event_get_code(e) == LV_EVENT_PRESSED) { touchCount++; vibTick(); }   // Touchseite = Vibrationstest
  lv_label_set_text_fmt(lblTouch, "x %d  y %d\nBeruehrungen: %lu", p.x, p.y, (unsigned long)touchCount);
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
  lv_obj_add_flag(touchDot, LV_OBJ_FLAG_HIDDEN);
  lv_obj_clear_flag(touchDot, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(s, touchCb, LV_EVENT_PRESSED, nullptr);
  lv_obj_add_event_cb(s, touchCb, LV_EVENT_PRESSING, nullptr);
}

// Seite 4: Display, Helligkeit und Farbtest
static const uint32_t TEST_COLORS[] = {0x0B0B10, 0xFF0000, 0x00FF00, 0x0000FF, 0xFFFFFF};
static const char *TEST_COLOR_NAMES[] = {"Normal", "Rot", "Gruen", "Blau", "Weiss"};
static uint8_t colorIdx = 0;

static void brightnessCb(lv_event_t *e) {
  brightness = (uint8_t)lv_slider_get_value(lv_event_get_target(e));
  tft.setBrightness(brightness);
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
  lv_obj_clear_flag(sl, LV_OBJ_FLAG_GESTURE_BUBBLE);   // Schieben am Regler wechselt nicht die Seite
  lv_obj_add_event_cb(sl, brightnessCb, LV_EVENT_VALUE_CHANGED, nullptr);
  lv_obj_t *b = lv_btn_create(s);
  lv_obj_set_size(b, 120, 44);
  lv_obj_align(b, LV_ALIGN_CENTER, 0, 45);
  lv_obj_add_event_cb(b, colorCb, LV_EVENT_CLICKED, nullptr);
  lv_obj_t *bl = lv_label_create(b);
  lv_label_set_text(bl, "Farbtest");
  lv_obj_center(bl);
  lblColor = makeText(s, 85);
  lv_label_set_text(lblColor, "Farbe: Normal");
}

// Seite 5: System, Akku, Speicher, Temperatur und I2C Geraete
static void rescanCb(lv_event_t *) {
  String r = i2cScan();
  lv_label_set_text(lblI2c, r.c_str());
  Serial.print("I2C Scan:\n" + r);
}

static void buildSystemPage() {
  lv_obj_t *s = pages[4] = makePage("System", 5);
  lblSys = makeText(s, -30);
  lblI2c = makeText(s, 40);
  lv_obj_add_flag(lblI2c, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(lblI2c, rescanCb, LV_EVENT_CLICKED, nullptr);   // antippen = neu scannen
  rescanCb(nullptr);
}

static void updateSystemPage(lv_timer_t *) {
  if (lv_scr_act() != pages[4]) return;
  float v = readBatteryVolts();
  uint32_t sec = millis() / 1000;
  char buf[120];
  snprintf(buf, sizeof(buf), "Akku %.2f V (%d %%)\nLaufzeit %lu:%02lu min\nRAM frei %lu KB  PSRAM %lu KB\nChip %.0f C",
           v, batteryPercent(v), (unsigned long)(sec / 60), (unsigned long)(sec % 60),
           (unsigned long)(ESP.getFreeHeap() / 1024), (unsigned long)(ESP.getPsramSize() / 1024), temperatureRead());
  lv_label_set_text(lblSys, buf);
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
  if (r == TTT_PLAYER_WINS) vibDouble();
  else if (r == TTT_AI_WINS) vibError();
  else vibClick();
  // Text kurz halten: am unteren Rand ist das runde Display schmal. Antippen startet neu.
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
    lv_obj_t *b = lv_btn_create(s);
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
  lv_obj_add_flag(lblTtt, LV_OBJ_FLAG_CLICKABLE);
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
  lv_obj_set_style_bg_color(simBtns[idx], c, LV_STATE_PRESSED);   // Theme soll die Farbe beim Druecken nicht ueberschreiben
}

static void simShowTick(lv_timer_t *tm) {
  // Gerade Schritte: Farbe an, ungerade Schritte: alles aus
  for (int i = 0; i < 4; i++) simLight(i, false);
  uint8_t n = simStep / 2;
  if (n >= simon.len) {
    lv_timer_del(tm);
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
  simonNextRound(simon, esp_random());
  simStartShowing();
}

static void simBtnCb(lv_event_t *e) {
  int idx = (int)(uintptr_t)lv_event_get_user_data(e);
  lv_event_code_t code = lv_event_get_code(e);
  if (simState != SIM_INPUT) return;
  if (code == LV_EVENT_PRESSED)  { simLight(idx, true); vibTick(); return; }
  if (code == LV_EVENT_RELEASED || code == LV_EVENT_PRESS_LOST) simLight(idx, false);
  if (code != LV_EVENT_CLICKED) return;
  SimonInput r = simonInput(simon, idx);
  if (r == SIMON_WRONG) {
    simState = SIM_OVER;
    vibError();
    uint8_t reached = simon.len - 1;
    if (reached > simBest) { simBest = reached; prefs.putUChar("simonBest", simBest); }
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
    lv_obj_t *b = lv_btn_create(s);
    lv_obj_set_size(b, SIZE, SIZE);
    lv_obj_align(b, LV_ALIGN_CENTER, (i % 2 ? 1 : -1) * (SIZE + GAP) / 2, (i / 2 ? 1 : -1) * (SIZE + GAP) / 2 + 4);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_radius(b, 14, 0);
    lv_obj_set_style_color_filter_opa(b, LV_OPA_TRANSP, LV_STATE_PRESSED);   // kein Abdunkeln durch das Theme
    lv_obj_add_event_cb(b, simBtnCb, LV_EVENT_ALL, (void *)(uintptr_t)i);
    simBtns[i] = b;
    simLight(i, false);
  }
  simBest = prefs.getUChar("simonBest", 0);
  lblSim = makeText(s, 92);
  lv_label_set_text_fmt(lblSim, "Start? Rekord %d", simBest);
  lv_obj_add_flag(lblSim, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_add_event_cb(lblSim, simStartCb, LV_EVENT_CLICKED, nullptr);
}

static lv_timer_t *imuTimer, *clockTimer;

static void buildTestPages() {
  pages[0] = scrClock;
  lv_obj_add_event_cb(scrClock, gestureCb, LV_EVENT_GESTURE, nullptr);
  buildMotionPage();
  buildTouchPage();
  buildDisplayPage();
  buildSystemPage();
  buildGamePage();
  buildSimonPage();
  imuTimer = lv_timer_create(imuUpdate, 50, nullptr);
  lv_timer_create(updateMotionPage, 100, nullptr);
  lv_timer_create(updateSystemPage, 1000, nullptr);
}

// ---------------------------------------------------------------- Sparmodus
// Display bleibt sehr dunkel an, damit der Einschaltknopf sichtbar ist. Sensoren aus, CPU langsamer.
// Echter Tiefschlaf (Display ganz aus, Aufwachen per Touch Interrupt) spart mehr und kommt spaeter.
static lv_obj_t *scrSleep;
static bool sleeping = false;
static const uint8_t SLEEP_BRIGHTNESS = 25;

static void powerOffCb(lv_event_t *) {
  if (sleeping) return;
  sleeping = true;
  Serial.println("Sparmodus an");
  vibDouble();
  lv_timer_pause(imuTimer);
  lv_timer_pause(clockTimer);
  if (imuAddr) imuWrite(0x08, 0x00);   // CTRL7: Beschleunigung und Gyroskop aus
  lv_scr_load(scrSleep);
  tft.setBrightness(SLEEP_BRIGHTNESS);
  setCpuFrequencyMhz(80);
}

static void powerOnCb(lv_event_t *) {
  if (!sleeping) return;
  sleeping = false;
  setCpuFrequencyMhz(240);
  vibClick();
  if (imuAddr) imuWrite(0x08, 0x03);   // Sensoren wieder an
  lv_timer_resume(imuTimer);
  lv_timer_resume(clockTimer);
  updateClock(nullptr);
  tft.setBrightness(brightness);
  pageIdx = 0;
  lv_scr_load_anim(scrClock, LV_SCR_LOAD_ANIM_FADE_ON, 200, 0, false);
  Serial.println("Sparmodus aus");
}

static void buildSleepScreen() {
  scrSleep = lv_obj_create(nullptr);
  lv_obj_clear_flag(scrSleep, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_style_bg_color(scrSleep, lv_color_black(), 0);
  lv_color_t accent = lv_color_hex(THEMES[themeIdx].accent);

  lv_obj_t *b = lv_btn_create(scrSleep);
  lv_obj_set_size(b, 60, 60);
  lv_obj_center(b);
  lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_color(b, lv_color_hex(0x15151C), 0);
  lv_obj_set_style_border_width(b, 2, 0);
  lv_obj_set_style_border_color(b, accent, 0);
  lv_obj_set_style_shadow_width(b, 0, 0);
  lv_obj_add_event_cb(b, powerOnCb, LV_EVENT_CLICKED, nullptr);
  lv_obj_t *l = lv_label_create(b);
  lv_label_set_text(l, LV_SYMBOL_POWER);
  lv_obj_set_style_text_font(l, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(l, accent, 0);
  lv_obj_center(l);

  lv_obj_t *hint = lv_label_create(scrSleep);
  lv_label_set_text(hint, "Einschalten");
  lv_obj_set_style_text_color(hint, lv_color_hex(0x666670), 0);
  lv_obj_align(hint, LV_ALIGN_CENTER, 0, 48);
}

// ---------------------------------------------------------------- Arduino
void setup() {
  Serial.begin(115200);
  analogSetPinAttenuation(PIN_BAT_ADC, ADC_11db);  // Messbereich bis ca. 3,1 V am Pin
  Wire.begin(PIN_SDA, PIN_SCL);       // Standard 100 kHz (interner Bus: Touch + IMU)
  initRtc();
  Serial.println(rtcOk ? "RTC ok" : "RTC NOT found -> using compile time");
  touchInit();
  imuInit();
  vibInit(PIN_VIB, VIB_STRENGTH);

  prefs.begin("watch", false);
  themeIdx = prefs.getUChar("theme", 0);

  tft.init();
  tft.setBrightness(brightness);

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
  buildTestPages();
  buildSleepScreen();
  updateClock(nullptr);
  clockTimer = lv_timer_create(updateClock, 1000, nullptr);
  lv_scr_load(scrClock);
}

void loop() {
  lv_timer_handler();
  vibUpdate();                // schaltet den Motor nach Ablauf des Musters wieder aus
  delay(sleeping ? 30 : 5);   // im Sparmodus seltener abfragen
}