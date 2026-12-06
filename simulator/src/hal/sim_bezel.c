/**
 * @file sim_bezel.c
 *
 * Simulator only overlay that mimics the physical end of the round watch display.
 * Lives on lv_layer_sys, so it stays on top of every screen and every screen transition.
 */

#include <stdlib.h>
#include <string.h>

#include "lvgl/lvgl.h"
#include "sim_bezel.h"

#define DISPLAY_D 240      /* diameter of the round panel in pixels */
#define MASK_W    120      /* border width of the mask, large enough to cover all four corners */

static lv_obj_t *make_ring(lv_obj_t *parent, int diameter, int border_w, lv_color_t color, lv_opa_t opa)
{
  lv_obj_t *o = lv_obj_create(parent);
  lv_obj_remove_style_all(o);
  lv_obj_set_size(o, diameter, diameter);
  lv_obj_set_style_radius(o, LV_RADIUS_CIRCLE, 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(o, border_w, 0);
  lv_obj_set_style_border_color(o, color, 0);
  lv_obj_set_style_border_opa(o, opa, 0);
  lv_obj_set_clickable(o, false);        /* never steals touch input from the UI */
  lv_obj_set_scrollable(o, false);
  return o;
}

void sim_bezel_init(void)
{
  const char *env = getenv("SIM_BEZEL");
  if (env != NULL && strcmp(env, "0") == 0) return;

  lv_obj_t *layer = lv_layer_sys();
  const lv_color_t tint = lv_color_hex(0xFF1493);

  /* A circle with a very wide border: the hole in the middle is exactly the round display. */
  lv_obj_t *mask = make_ring(layer, DISPLAY_D + 2 * MASK_W, MASK_W, tint, LV_OPA_50);
  lv_obj_set_pos(mask, -MASK_W, -MASK_W);

  /* Thin ring exactly on the display edge. */
  lv_obj_t *edge = make_ring(layer, DISPLAY_D, 2, tint, LV_OPA_COVER);
  lv_obj_set_pos(edge, 0, 0);
}
