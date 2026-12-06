#ifndef SMARTWATCH_UI_WIDGETS_H
#define SMARTWATCH_UI_WIDGETS_H

// Reusable building blocks. All use only ui_theme.h. No hardware access.

#include "ui_theme.h"

enum UiRowAccessory : uint8_t {
  UI_ROW_NONE = 0,
  UI_ROW_CHEVRON,
  UI_ROW_SWITCH
};

lv_obj_t *ui_screen_create(void);                                   // empty round screen with base style
lv_obj_t *ui_title(lv_obj_t *parent, const char *textUpper, int y); // title at the top, y relative to the centre
lv_obj_t *ui_label(lv_obj_t *parent, UiStyle style, const char *text, int x, int y);
lv_obj_t *ui_card(lv_obj_t *parent, int w, int h);
lv_obj_t *ui_icon_badge(lv_obj_t *parent, const char *symbol, int diameter);
lv_obj_t *ui_pill_button(lv_obj_t *parent, const char *text, int w, int h, bool primary);
lv_obj_t *ui_round_button(lv_obj_t *parent, const char *symbol, int diameter, bool primary);
void ui_button_set_text(lv_obj_t *btn, const char *text);

// State chip with icon and text. Colour is only an addition.
lv_obj_t *ui_state_chip(lv_obj_t *parent, UiState state, const char *symbol, const char *text);
void ui_state_chip_set(lv_obj_t *chip, UiState state, const char *symbol, const char *text);

lv_obj_t *ui_page_dots(lv_obj_t *parent, uint8_t count);
void ui_page_dots_set(lv_obj_t *dots, uint8_t active);

// List row: child 0 = badge, child 1 = text column (child 0 title, child 1 subtitle), child 2 = accessory
lv_obj_t *ui_list_row(lv_obj_t *parent, const char *symbol, const char *title, const char *subtitle, UiRowAccessory acc);
void ui_list_row_set_subtitle(lv_obj_t *row, const char *text);
lv_obj_t *ui_list_row_switch(lv_obj_t *row);                        // nullptr without a switch
lv_obj_t *ui_list_create(lv_obj_t *parent, int y, int h);           // scrollable column for rows

#endif
