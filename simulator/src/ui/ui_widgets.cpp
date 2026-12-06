#include "ui_widgets.h"
#include "ui_compat.h"

lv_obj_t *ui_screen_create(void) {
  lv_obj_t *s = lv_obj_create(nullptr);
  lv_obj_remove_style_all(s);
  lv_obj_add_style(s, ui_style(UI_STYLE_SCREEN), 0);
  lv_obj_set_size(s, UI_SCREEN_SIZE, UI_SCREEN_SIZE);
  ui_set_scrollable(s, false);
  return s;
}

lv_obj_t *ui_label(lv_obj_t *parent, UiStyle style, const char *text, int x, int y) {
  lv_obj_t *l = lv_label_create(parent);
  lv_obj_add_style(l, ui_style(style), 0);
  lv_label_set_text(l, text);
  lv_obj_align(l, LV_ALIGN_CENTER, x, y);
  return l;
}

lv_obj_t *ui_title(lv_obj_t *parent, const char *textUpper, int y) {
  return ui_label(parent, UI_STYLE_TITLE, textUpper, 0, y);
}

lv_obj_t *ui_card(lv_obj_t *parent, int w, int h) {
  lv_obj_t *c = lv_obj_create(parent);
  lv_obj_remove_style_all(c);
  lv_obj_add_style(c, ui_style(UI_STYLE_CARD), 0);
  lv_obj_set_size(c, w, h);
  ui_set_scrollable(c, false);
  return c;
}

lv_obj_t *ui_icon_badge(lv_obj_t *parent, const char *symbol, int d) {
  lv_obj_t *b = lv_obj_create(parent);
  lv_obj_remove_style_all(b);
  lv_obj_add_style(b, ui_style(UI_STYLE_BADGE), 0);
  lv_obj_set_size(b, d, d);
  ui_set_scrollable(b, false);
  ui_set_clickable(b, false);
  lv_obj_t *l = lv_label_create(b);
  lv_label_set_text(l, symbol);
  lv_obj_center(l);
  return b;
}

static lv_obj_t *makeButton(lv_obj_t *parent, int w, int h, bool primary) {
  lv_obj_t *b = lv_button_create(parent);
  lv_obj_remove_style_all(b);
  lv_obj_add_style(b, ui_style(primary ? UI_STYLE_BTN_PRIMARY : UI_STYLE_BTN_SECONDARY), 0);
  lv_obj_add_style(b, ui_style(UI_STYLE_PRESSED), LV_STATE_PRESSED);
  lv_obj_set_size(b, w, h < UI_TOUCH_MIN ? UI_TOUCH_MIN : h);   // touch target never smaller than 44
  return b;
}

lv_obj_t *ui_pill_button(lv_obj_t *parent, const char *text, int w, int h, bool primary) {
  lv_obj_t *b = makeButton(parent, w, h, primary);
  lv_obj_t *l = lv_label_create(b);
  lv_label_set_text(l, text);
  lv_obj_center(l);
  return b;
}

lv_obj_t *ui_round_button(lv_obj_t *parent, const char *symbol, int d, bool primary) {
  int size = d < UI_TOUCH_MIN ? UI_TOUCH_MIN : d;
  lv_obj_t *b = makeButton(parent, size, size, primary);
  lv_obj_t *l = lv_label_create(b);
  lv_label_set_text(l, symbol);
  lv_obj_center(l);
  return b;
}

void ui_button_set_text(lv_obj_t *btn, const char *text) {
  lv_label_set_text(lv_obj_get_child(btn, 0), text);
}

// Chip: child 0 = icon, child 1 = text. Border and icon carry the state colour, the text stays neutral.
lv_obj_t *ui_state_chip(lv_obj_t *parent, UiState state, const char *symbol, const char *text) {
  lv_obj_t *c = lv_obj_create(parent);
  lv_obj_remove_style_all(c);
  lv_obj_set_size(c, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(c, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(c, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_hor(c, UI_SP_M, 0);
  lv_obj_set_style_pad_ver(c, UI_SP_XS, 0);
  lv_obj_set_style_pad_column(c, UI_SP_S, 0);
  lv_obj_set_style_radius(c, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_border_width(c, 1, 0);
  ui_set_clickable(c, false);
  ui_set_scrollable(c, false);
  lv_obj_t *icon = lv_label_create(c);
  lv_obj_t *txt = lv_label_create(c);
  lv_obj_add_style(txt, ui_style(UI_STYLE_TEXT), 0);
  lv_obj_set_style_text_font(txt, ui_font(UI_FONT_SMALL), 0);
  (void)icon;
  ui_state_chip_set(c, state, symbol, text);
  return c;
}

void ui_state_chip_set(lv_obj_t *chip, UiState state, const char *symbol, const char *text) {
  lv_color_t col = ui_state_color(state);
  lv_obj_t *icon = lv_obj_get_child(chip, 0);
  lv_obj_t *txt = lv_obj_get_child(chip, 1);
  lv_obj_set_style_border_color(chip, col, 0);
  lv_obj_set_style_text_color(icon, col, 0);
  lv_label_set_text(icon, symbol ? symbol : ui_state_symbol(state));
  lv_label_set_text(txt, text);
}

lv_obj_t *ui_page_dots(lv_obj_t *parent, uint8_t count) {
  lv_obj_t *row = lv_obj_create(parent);
  lv_obj_remove_style_all(row);
  lv_obj_set_size(row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_column(row, UI_SP_S, 0);
  ui_set_clickable(row, false);
  for (uint8_t i = 0; i < count; i++) {
    lv_obj_t *d = lv_obj_create(row);
    lv_obj_remove_style_all(d);
    lv_obj_set_size(d, 6, 6);
    lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
    ui_set_clickable(d, false);
  }
  ui_page_dots_set(row, 0);
  return row;
}

// The active dot is brighter and larger (shape and brightness, not colour alone).
void ui_page_dots_set(lv_obj_t *dots, uint8_t active) {
  const UiPalette &p = ui_palette();
  uint32_t n = lv_obj_get_child_count(dots);
  for (uint32_t i = 0; i < n; i++) {
    lv_obj_t *d = lv_obj_get_child(dots, (int32_t)i);
    bool on = (i == active);
    lv_obj_set_size(d, on ? 10 : 6, on ? 10 : 6);
    lv_obj_set_style_bg_color(d, lv_color_hex(on ? p.accent : p.textMuted), 0);
  }
}

lv_obj_t *ui_list_create(lv_obj_t *parent, int y, int h) {
  lv_obj_t *list = lv_obj_create(parent);
  lv_obj_remove_style_all(list);
  lv_obj_set_size(list, 200, h);
  lv_obj_align(list, LV_ALIGN_CENTER, 0, y);
  lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_scroll_dir(list, LV_DIR_VER);
  lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
  return list;
}

lv_obj_t *ui_list_row(lv_obj_t *parent, const char *symbol, const char *title, const char *subtitle, UiRowAccessory acc) {
  lv_obj_t *row = lv_obj_create(parent);
  lv_obj_remove_style_all(row);
  lv_obj_add_style(row, ui_style(UI_STYLE_ROW), 0);
  lv_obj_add_style(row, ui_style(UI_STYLE_PRESSED), LV_STATE_PRESSED);
  lv_obj_set_size(row, lv_pct(100), 64);                                  // taller than 44, easy to tap
  lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  ui_set_scrollable(row, false);

  ui_icon_badge(row, symbol, 40);

  lv_obj_t *col = lv_obj_create(row);
  lv_obj_remove_style_all(col);
  lv_obj_set_height(col, LV_SIZE_CONTENT);
  lv_obj_set_flex_grow(col, 1);
  lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN);
  ui_set_clickable(col, false);
  lv_obj_t *t = lv_label_create(col);
  lv_obj_add_style(t, ui_style(UI_STYLE_TEXT), 0);
  lv_label_set_text(t, title);
  lv_obj_t *s = lv_label_create(col);
  lv_obj_add_style(s, ui_style(UI_STYLE_TEXT_MUTED), 0);
  lv_obj_set_style_text_font(s, ui_font(UI_FONT_CAPTION), 0);
  lv_label_set_text(s, subtitle);

  if (acc == UI_ROW_CHEVRON) {
    lv_obj_t *c = lv_label_create(row);
    lv_obj_add_style(c, ui_style(UI_STYLE_TEXT_MUTED), 0);
    lv_label_set_text(c, LV_SYMBOL_RIGHT);
  } else if (acc == UI_ROW_SWITCH) {
    lv_obj_t *sw = lv_switch_create(row);
    lv_obj_set_size(sw, 40, 22);
    lv_obj_add_style(sw, ui_style(UI_STYLE_SWITCH_TRACK), LV_PART_MAIN);
    lv_obj_add_style(sw, ui_style(UI_STYLE_SWITCH_ON), LV_PART_INDICATOR | LV_STATE_CHECKED);
    lv_obj_add_style(sw, ui_style(UI_STYLE_SWITCH_KNOB), LV_PART_KNOB);
    ui_set_clickable(sw, false);          // the whole row is the touch target
  }
  return row;
}

void ui_list_row_set_subtitle(lv_obj_t *row, const char *text) {
  lv_obj_t *col = lv_obj_get_child(row, 1);
  lv_label_set_text(lv_obj_get_child(col, 1), text);
}

lv_obj_t *ui_list_row_switch(lv_obj_t *row) {
  if (lv_obj_get_child_count(row) < 3) return nullptr;
  lv_obj_t *c = lv_obj_get_child(row, 2);
  return lv_obj_check_type(c, &lv_switch_class) ? c : nullptr;
}
