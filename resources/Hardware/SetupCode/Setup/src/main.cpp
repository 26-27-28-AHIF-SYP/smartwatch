// Smartwatch – Phase 2: shows current time (HH:MM) + date (LVGL 8.3, LovyanGFX, DS1307 RTC)
// Board: Waveshare ESP32-S3-Touch-LCD-1.28 (GC9A01 240x240)

#include <Arduino.h>
#include <Wire.h>
#include <lvgl.h>
#include <LovyanGFX.hpp>
#include <RTClib.h>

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
      c.invert = true;       // flip to false if colours look inverted
      c.rgb_order = false;   // flip to true if red/blue are swapped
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

// ---------------------------------------------------------------- Time
static RTC_DS1307 rtc;
static bool rtcOk = false;

static DateTime getNow() {
  if (rtcOk) return rtc.now();
  // Fallback without RTC: compile time + uptime
  return DateTime(F(__DATE__), F(__TIME__)) + TimeSpan(millis() / 1000);
}

static void initRtc() {
  Wire.begin(6, 7);                 // SDA=6, SCL=7 (shared with touch/IMU)
  rtcOk = rtc.begin(&Wire);
  if (rtcOk && !rtc.isrunning()) {  // first start / battery empty
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));  // later: sync via Bluetooth
  }
}

// ---------------------------------------------------------------- UI
static lv_obj_t *lblTime, *lblDate;
static const char *WOCHENTAG[] = {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
static const char *MONAT[] = {"Jan", "Feb", "Mär", "Apr", "Mai", "Jun",
                              "Jul", "Aug", "Sep", "Okt", "Nov", "Dez"};

static void updateClock(lv_timer_t *) {
  DateTime n = getNow();
  lv_label_set_text_fmt(lblTime, "%02d:%02d", n.hour(), n.minute());
  lv_label_set_text_fmt(lblDate, "%s, %d. %s %d",
                        WOCHENTAG[n.dayOfTheWeek()], n.day(), MONAT[n.month() - 1], n.year());
}

static void buildUi() {
  lv_obj_t *scr = lv_scr_act();
  lv_obj_set_style_bg_color(scr, lv_color_black(), 0);   // dark mode

  lblTime = lv_label_create(scr);
  lv_obj_set_style_text_font(lblTime, &lv_font_montserrat_48, 0);
  lv_obj_set_style_text_color(lblTime, lv_color_white(), 0);
  lv_obj_align(lblTime, LV_ALIGN_CENTER, 0, -10);

  lblDate = lv_label_create(scr);
  lv_obj_set_style_text_font(lblDate, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(lblDate, lv_palette_main(LV_PALETTE_GREY), 0);
  lv_obj_align(lblDate, LV_ALIGN_CENTER, 0, 40);

  updateClock(nullptr);
  lv_timer_create(updateClock, 1000, nullptr);
}

// ---------------------------------------------------------------- Arduino
void setup() {
  Serial.begin(115200);
  initRtc();
  Serial.println(rtcOk ? "RTC ok" : "RTC NOT found -> using compile time");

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

  buildUi();
}

void loop() {
  lv_timer_handler();
  delay(5);
}