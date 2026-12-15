#ifndef SMARTWATCH_UI_THEME_H
#define SMARTWATCH_UI_THEME_H

// Design tokens and shared styles. Source for colours and style: docs/Mockups (Deep Violet).
// Dark is the default (issue 75). Light must be equally readable.
// Screens use only these names, no own colour or size values.

#include "lvgl/lvgl.h"
#include <stdint.h>

// Grid and spacing (pixels)
#define UI_SCREEN_SIZE   240
#define UI_SAFE_RADIUS   104     // content stays inside this radius around the centre
#define UI_TOUCH_MIN     44      // smallest touch target in pixels
#define UI_SP_XS         4
#define UI_SP_S          8
#define UI_SP_M          12
#define UI_SP_L          16
#define UI_SP_XL         24

// Type scale (Montserrat, ASCII only)
enum UiFontSize : uint8_t {
  UI_FONT_CAPTION = 0,   // 12, secondary info
  UI_FONT_SMALL,         // 14, titles, subtitles
  UI_FONT_BODY,          // 16, body text, buttons
  UI_FONT_HEADING,       // 20, headings
  UI_FONT_VALUE,         // 32, values
  UI_FONT_DISPLAY        // 48, time and timer
};
const lv_font_t *ui_font(UiFontSize size);

// State colours
// A state is never shown by colour alone. Every state has an icon and text.
enum UiState : uint8_t {
  UI_STATE_OK = 0,
  UI_STATE_INFO,
  UI_STATE_WARN,
  UI_STATE_ERROR
};

struct UiPalette {
  uint32_t bg, surface, surfaceHi, border;
  uint32_t text, textMuted;
  uint32_t accent, accentOn;
  uint32_t stateOk, stateInfo, stateWarn, stateError;
};

// Shared styles
enum UiStyle : uint8_t {
  UI_STYLE_SCREEN = 0,
  UI_STYLE_TEXT,
  UI_STYLE_TEXT_MUTED,
  UI_STYLE_TITLE,
  UI_STYLE_DISPLAY,        // large number (time)
  UI_STYLE_CARD,
  UI_STYLE_ROW,
  UI_STYLE_BADGE,
  UI_STYLE_BTN_PRIMARY,
  UI_STYLE_BTN_SECONDARY,
  UI_STYLE_PRESSED,
  UI_STYLE_RING_TRACK,
  UI_STYLE_RING_ACTIVE,
  UI_STYLE_SWITCH_TRACK,
  UI_STYLE_SWITCH_ON,
  UI_STYLE_SWITCH_KNOB,
  UI_STYLE_COUNT
};

void ui_theme_init(bool dark);
void ui_theme_set_dark(bool dark);     // applies all styles live
bool ui_theme_is_dark(void);
const UiPalette &ui_palette(void);
lv_style_t *ui_style(UiStyle style);
lv_color_t ui_state_color(UiState state);
const char *ui_state_symbol(UiState state);   // default icon, callers may choose a better fitting one

#endif
