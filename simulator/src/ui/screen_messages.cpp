// Messages: sender, text, reply (layout follows the message mockup).
// Data comes from BLEPayload. Swipe up = next message, swipe down = previous message.
// Reply is only a request to the firmware (ui_svc_message_reply_request).
// Empty states: "Nicht verbunden" (warning) and "Keine Nachrichten" (info), each with icon and text.

#include "ui_screens.h"
#include "ui_services.h"
#include "ui_widgets.h"

#include <stdio.h>
#include <string.h>

static lv_obj_t *scr, *badge, *lblTitle, *lblAge, *card, *lblSender, *lblText, *btnReply, *dots, *emptyChip;
static uint8_t index_ = 0;

static void ageText(char *buf, size_t n, uint32_t received) {
  uint32_t now = ui_svc_time().unixTimestamp;
  uint32_t s = now > received ? now - received : 0;
  if (s < 60) snprintf(buf, n, "NOW");
  else if (s < 3600) snprintf(buf, n, "%u MIN AGO", (unsigned)(s / 60));
  else snprintf(buf, n, "%u STD AGO", (unsigned)(s / 3600));
}

static void render(void) {
  const BLEPayload &b = ui_svc_ble();
  bool has = b.messageCount > 0;
  if (index_ >= b.messageCount) index_ = b.messageCount ? b.messageCount - 1 : 0;

  ui_set_hidden(card, !has);
  ui_set_hidden(btnReply, !has);
  ui_set_hidden(dots, !has || b.messageCount < 2);
  ui_set_hidden(emptyChip, has);
  ui_set_hidden(badge, !has);
  ui_set_hidden(lblAge, !has);

  if (!has) {
    if (b.connected) ui_state_chip_set(emptyChip, UI_STATE_INFO, LV_SYMBOL_ENVELOPE, "No messages");
    else ui_state_chip_set(emptyChip, UI_STATE_WARN, LV_SYMBOL_WARNING, "Not connected");
    return;
  }

  const UiMessage &m = b.messages[index_];
  char buf[24];
  buf[0] = m.sender[0] ? m.sender[0] : '?';
  buf[1] = 0;
  lv_label_set_text(lv_obj_get_child(badge, 0), buf);
  ageText(buf, sizeof(buf), m.receivedUnix);
  lv_label_set_text(lblAge, buf);
  lv_label_set_text(lblSender, m.sender);
  lv_label_set_text(lblText, m.text);
  ui_button_set_text(btnReply, "ANSWER");

  // Page dots: one dot per message, only rebuilt when the message count changes
  if (lv_obj_get_child_count(dots) != b.messageCount) {
    lv_obj_t *parent = lv_obj_get_parent(dots);
    lv_obj_delete(dots);
    dots = ui_page_dots(parent, b.messageCount);
    lv_obj_align(dots, LV_ALIGN_CENTER, 0, 94);
  }
  ui_page_dots_set(dots, index_);
}

static void swipeCb(lv_event_t *) {
  const BLEPayload &b = ui_svc_ble();
  lv_dir_t d = ui_gesture_dir();
  if (d == LV_DIR_TOP && index_ + 1 < b.messageCount) { index_++; render(); }
  if (d == LV_DIR_BOTTOM && index_ > 0) { index_--; render(); }
}

static void replyCb(lv_event_t *) {
  ui_svc_message_reply_request(index_);
  ui_svc_haptic(UI_HAPTIC_TAP);
  ui_button_set_text(btnReply, LV_SYMBOL_OK "  REQUESTED");   // icon plus text as feedback
}

static lv_obj_t *create(void) {
  scr = ui_screen_create();
  badge = ui_icon_badge(scr, "M", 44);
  lv_obj_align(badge, LV_ALIGN_CENTER, -56, -78);
  lblTitle = ui_label(scr, UI_STYLE_TEXT, "MESSAGES", 22, -84);
  lv_obj_set_style_text_font(lblTitle, ui_font(UI_FONT_SMALL), 0);
  lv_obj_set_style_text_letter_space(lblTitle, 1, 0);
  lblAge = ui_label(scr, UI_STYLE_TEXT_MUTED, "NOW", 22, -64);
  lv_obj_set_style_text_font(lblAge, ui_font(UI_FONT_CAPTION), 0);
  lv_obj_align_to(lblAge, lblTitle, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 0);

  card = ui_card(scr, 176, 86);
  lv_obj_align(card, LV_ALIGN_CENTER, 0, -8);
  lblSender = lv_label_create(card);
  lv_obj_add_style(lblSender, ui_style(UI_STYLE_TITLE), 0);
  lv_obj_set_style_text_letter_space(lblSender, 0, 0);
  lv_obj_set_style_text_font(lblSender, ui_font(UI_FONT_BODY), 0);
  lv_obj_align(lblSender, LV_ALIGN_TOP_LEFT, UI_SP_XS, 0);
  lblText = lv_label_create(card);
  lv_obj_add_style(lblText, ui_style(UI_STYLE_TEXT), 0);
  lv_obj_set_style_text_font(lblText, ui_font(UI_FONT_SMALL), 0);
  lv_obj_set_width(lblText, 148);
  lv_obj_set_height(lblText, 44);                          // fixed height, overflow is shortened with dots
  lv_label_set_long_mode(lblText, LV_LABEL_LONG_MODE_DOTS);
  lv_obj_align(lblText, LV_ALIGN_TOP_LEFT, UI_SP_XS, 24);

  btnReply = ui_pill_button(scr, "ANTWORTEN", 124, 44, true);
  lv_obj_align(btnReply, LV_ALIGN_CENTER, 0, 62);
  lv_obj_add_event_cb(btnReply, replyCb, LV_EVENT_CLICKED, nullptr);

  dots = ui_page_dots(scr, 3);
  lv_obj_align(dots, LV_ALIGN_CENTER, 0, 94);

  emptyChip = ui_state_chip(scr, UI_STATE_INFO, nullptr, "");
  lv_obj_align(emptyChip, LV_ALIGN_CENTER, 0, 0);

  lv_obj_add_event_cb(scr, swipeCb, LV_EVENT_GESTURE, nullptr);
  return scr;
}

static void onEnter(void) { index_ = 0; render(); }
static void tick(void) { render(); }

const UiScreenDef ui_def_messages = { UI_SCR_MESSAGES, "messages", create, onEnter, nullptr, tick };
