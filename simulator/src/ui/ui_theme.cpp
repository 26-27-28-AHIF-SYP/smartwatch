#include "ui_theme.h"

// Colours from the mockups: near black background, deep violet, light violet as accent.
static const UiPalette PALETTE_DARK = {
  0x070509, 0x1B1522, 0x2A2133, 0x2E2538,   // bg, surface, surfaceHi, border
  0xFFFFFF, 0x8B8296,                       // text, textMuted
  0xCE9CFF, 0x3B0764,                       // accent, accentOn
  0x5EEAD4, 0xCE9CFF, 0xFBBF24, 0xFB7185    // ok (teal), info (violet), warn (yellow), error (rose)
};

static const UiPalette PALETTE_LIGHT = {
  0xFAF8FC, 0xFFFFFF, 0xEDE5F5, 0xD9CEE6,
  0x1A1024, 0x6B6178,
  0x7E22CE, 0xFFFFFF,
  0x0F766E, 0x7E22CE, 0xB45309, 0xBE123C
};

static bool darkMode = true;
static bool inited = false;
static lv_style_t styles[UI_STYLE_COUNT];

const lv_font_t *ui_font(UiFontSize size) {
  switch (size) {
    case UI_FONT_CAPTION: return &lv_font_montserrat_12;
    case UI_FONT_SMALL:   return &lv_font_montserrat_14;
    case UI_FONT_BODY:    return &lv_font_montserrat_16;
    case UI_FONT_HEADING: return &lv_font_montserrat_20;
    case UI_FONT_VALUE:   return &lv_font_montserrat_32;
    default:              return &lv_font_montserrat_48;
  }
}

const UiPalette &ui_palette(void) { return darkMode ? PALETTE_DARK : PALETTE_LIGHT; }
bool ui_theme_is_dark(void) { return darkMode; }
lv_style_t *ui_style(UiStyle s) { return &styles[s]; }

lv_color_t ui_state_color(UiState state) {
  const UiPalette &p = ui_palette();
  switch (state) {
    case UI_STATE_OK:    return lv_color_hex(p.stateOk);
    case UI_STATE_WARN:  return lv_color_hex(p.stateWarn);
    case UI_STATE_ERROR: return lv_color_hex(p.stateError);
    default:             return lv_color_hex(p.stateInfo);
  }
}

const char *ui_state_symbol(UiState state) {
  switch (state) {
    case UI_STATE_OK:    return LV_SYMBOL_OK;
    case UI_STATE_WARN:  return LV_SYMBOL_WARNING;
    case UI_STATE_ERROR: return LV_SYMBOL_CLOSE;
    default:             return LV_SYMBOL_BELL;
  }
}

// Sets all properties of the shared styles from the current palette.
static void applyPalette(void) {
  const UiPalette &p = ui_palette();
  lv_color_t bg = lv_color_hex(p.bg), surface = lv_color_hex(p.surface), surfaceHi = lv_color_hex(p.surfaceHi);
  lv_color_t border = lv_color_hex(p.border), text = lv_color_hex(p.text), muted = lv_color_hex(p.textMuted);
  lv_color_t accent = lv_color_hex(p.accent), accentOn = lv_color_hex(p.accentOn);

  lv_style_t *s;

  s = &styles[UI_STYLE_SCREEN];
  lv_style_set_bg_color(s, bg);
  lv_style_set_bg_opa(s, LV_OPA_COVER);
  lv_style_set_text_color(s, text);
  lv_style_set_text_font(s, ui_font(UI_FONT_BODY));
  lv_style_set_border_width(s, 0);
  lv_style_set_pad_all(s, 0);

  s = &styles[UI_STYLE_TEXT];
  lv_style_set_text_color(s, text);
  lv_style_set_text_font(s, ui_font(UI_FONT_BODY));

  s = &styles[UI_STYLE_TEXT_MUTED];
  lv_style_set_text_color(s, muted);
  lv_style_set_text_font(s, ui_font(UI_FONT_SMALL));

  s = &styles[UI_STYLE_TITLE];                     // uppercase text, wide letter spacing
  lv_style_set_text_color(s, accent);
  lv_style_set_text_font(s, ui_font(UI_FONT_SMALL));
  lv_style_set_text_letter_space(s, 2);

  s = &styles[UI_STYLE_DISPLAY];
  lv_style_set_text_color(s, text);
  lv_style_set_text_font(s, ui_font(UI_FONT_DISPLAY));

  s = &styles[UI_STYLE_CARD];
  lv_style_set_bg_color(s, surface);
  lv_style_set_bg_opa(s, LV_OPA_COVER);
  lv_style_set_border_color(s, border);
  lv_style_set_border_width(s, 1);
  lv_style_set_radius(s, 20);
  lv_style_set_pad_all(s, UI_SP_M);

  s = &styles[UI_STYLE_ROW];                       // list row as in the settings mockup
  lv_style_set_bg_opa(s, LV_OPA_TRANSP);
  lv_style_set_border_color(s, border);
  lv_style_set_border_width(s, 1);
  lv_style_set_border_side(s, LV_BORDER_SIDE_BOTTOM);
  lv_style_set_radius(s, 0);
  lv_style_set_pad_all(s, UI_SP_S);
  lv_style_set_pad_column(s, UI_SP_M);

  s = &styles[UI_STYLE_BADGE];                     // round icon background
  lv_style_set_bg_color(s, surfaceHi);
  lv_style_set_bg_opa(s, LV_OPA_COVER);
  lv_style_set_radius(s, LV_RADIUS_CIRCLE);
  lv_style_set_text_color(s, accent);
  lv_style_set_text_font(s, ui_font(UI_FONT_BODY));

  s = &styles[UI_STYLE_BTN_PRIMARY];
  lv_style_set_bg_color(s, accent);
  lv_style_set_bg_opa(s, LV_OPA_COVER);
  lv_style_set_radius(s, LV_RADIUS_CIRCLE);
  lv_style_set_text_color(s, accentOn);
  lv_style_set_text_font(s, ui_font(UI_FONT_SMALL));
  lv_style_set_border_width(s, 0);
  lv_style_set_shadow_width(s, 0);

  s = &styles[UI_STYLE_BTN_SECONDARY];
  lv_style_set_bg_color(s, surfaceHi);
  lv_style_set_bg_opa(s, LV_OPA_COVER);
  lv_style_set_radius(s, LV_RADIUS_CIRCLE);
  lv_style_set_text_color(s, text);
  lv_style_set_text_font(s, ui_font(UI_FONT_SMALL));
  lv_style_set_border_color(s, border);
  lv_style_set_border_width(s, 1);
  lv_style_set_shadow_width(s, 0);

  s = &styles[UI_STYLE_PRESSED];                   // subtle feedback without movement
  lv_style_set_opa(s, LV_OPA_70);

  s = &styles[UI_STYLE_RING_TRACK];
  lv_style_set_arc_color(s, border);
  lv_style_set_arc_width(s, 8);
  lv_style_set_arc_rounded(s, true);

  s = &styles[UI_STYLE_RING_ACTIVE];
  lv_style_set_arc_color(s, accent);
  lv_style_set_arc_width(s, 8);
  lv_style_set_arc_rounded(s, true);

  s = &styles[UI_STYLE_SWITCH_TRACK];
  lv_style_set_bg_color(s, surfaceHi);
  lv_style_set_bg_opa(s, LV_OPA_COVER);

  s = &styles[UI_STYLE_SWITCH_ON];
  lv_style_set_bg_color(s, accent);
  lv_style_set_bg_opa(s, LV_OPA_COVER);

  s = &styles[UI_STYLE_SWITCH_KNOB];
  lv_style_set_bg_color(s, text);
  lv_style_set_bg_opa(s, LV_OPA_COVER);
}

void ui_theme_init(bool dark) {
  darkMode = dark;
  if (!inited) {
    for (int i = 0; i < UI_STYLE_COUNT; i++) lv_style_init(&styles[i]);
    inited = true;
  }
  applyPalette();
}

void ui_theme_set_dark(bool dark) {
  if (!inited) { ui_theme_init(dark); return; }
  if (darkMode == dark) return;
  darkMode = dark;
  applyPalette();
  lv_obj_report_style_change(nullptr);             // redraw all objects
}
