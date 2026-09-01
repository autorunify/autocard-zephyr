#include <zephyr/argui/lvgl_mono.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(argui_lvgl_mono);

static const struct device* const encoder =
    DEVICE_DT_GET(DT_COMPAT_GET_ANY_STATUS_OKAY(zephyr_lvgl_encoder_input));

static const char* STRING_EMPTY = "";

static void lv_indev_group(lv_group_t* group) {
  lv_indev_set_group(lvgl_input_get_indev(encoder), group);
}

static void lv_index_focus(lv_group_t* group) {
  lv_obj_t* obj = lv_group_get_focused(group);
  if (obj) {
    lv_obj_send_event(obj, LV_EVENT_FOCUSED, lvgl_input_get_indev(encoder));
  }
}

static void lv_index_defocus(lv_group_t* group) {
  lv_obj_t* obj = lv_group_get_focused(group);
  if (obj) {
    lv_obj_send_event(obj, LV_EVENT_DEFOCUSED, lvgl_input_get_indev(encoder));
  }
}

static void on_screen_event(lv_event_t* e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t* screen = lv_event_get_current_target_obj(e);
  lv_obj_t* slideitem = lv_event_get_target_obj(e);

  if (code == LV_EVENT_SCREEN_LOADED) {
    lv_obj_t* slidemenu = lv_obj_find_by_name(screen, "#slidemenu");
    lv_group_t* group = lv_obj_get_user_data(slidemenu);

    lv_group_focus_obj(lv_group_get_obj_by_index(group, 0));
    lv_indev_group(group);
  }

  if (code == LV_EVENT_FOCUSED) {
    lv_obj_t* slide = ar_mono_statusbar_label_obj(screen, "slide");
    lv_obj_set_style_bg_color(slide, lv_color_black(), LV_PART_MAIN);
    lv_obj_set_style_text_color(slide, lv_color_white(), LV_PART_MAIN);

    ar_mono_statusbar_label_text(screen, "slide", lv_obj_get_name(slideitem),
                                 true);
  }

  if (code == LV_EVENT_SHORT_CLICKED) {
    lv_obj_t* slide = ar_mono_statusbar_label_obj(screen, "slide");
    lv_obj_set_style_bg_color(slide, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_style_text_color(slide, lv_color_black(), LV_PART_MAIN);

    lv_group_t* group = lv_obj_get_user_data(slideitem);
    if (group) {
      lv_index_focus(group);
      lv_indev_group(group);
    }
  }
}

static void on_slideitem_event(lv_event_t* e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_obj_t* container = lv_event_get_target_obj(e);
  lv_obj_t* target = lv_event_get_current_target_obj(e);

  if (code == LV_EVENT_FOCUSED) {
    lv_obj_set_style_border_color(container, lv_color_black(), LV_PART_MAIN);
  }

  if (code == LV_EVENT_DEFOCUSED) {
    lv_obj_set_style_border_color(container, lv_color_white(), LV_PART_MAIN);
  }

  if (code == LV_EVENT_LONG_PRESSED) {
    lv_obj_t* slideitem = lv_obj_get_parent(target);

    lv_group_t* group = lv_obj_get_user_data(slideitem);
    if (group) {
      lv_index_defocus(group);
    }

    lv_obj_t* slidemenu = lv_obj_get_parent(slideitem);
    group = lv_obj_get_user_data(slidemenu);

    lv_index_focus(group);
    lv_indev_group(group);
  }
}

lv_obj_t* ar_mono_screen_create() {
  lv_obj_t* screen = lv_obj_create(NULL);
  lv_obj_set_width(screen, lv_pct(100));
  lv_obj_set_height(screen, lv_pct(100));
  lv_obj_set_name_static(screen, "#screen");
  lv_obj_set_style_pad_all(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_column(screen, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_row(screen, 0, LV_PART_MAIN);
  lv_obj_set_flex_flow(screen, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(screen, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START,
                        LV_FLEX_ALIGN_START);
  return screen;
}

void ar_mono_statusbar_create(lv_obj_t* screen) {
  lv_obj_t* statusbar = lv_obj_create(screen);
  lv_obj_remove_style_all(statusbar);
  lv_obj_remove_flag(statusbar, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_width(statusbar, lv_pct(100));
  lv_obj_set_height(statusbar, LV_SIZE_CONTENT);
  lv_obj_set_name_static(statusbar, "#statusbar");
  lv_obj_set_style_pad_column(statusbar, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_row(statusbar, 0, LV_PART_MAIN);
  lv_obj_set_flex_flow(statusbar, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(statusbar, LV_FLEX_ALIGN_SPACE_BETWEEN,
                        LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

  ar_mono_statusbar_label_create(screen, LV_TEXT_ALIGN_LEFT, "slide");

  lv_obj_t* slide = ar_mono_statusbar_label_obj(screen, "slide");
  lv_obj_set_style_bg_opa(slide, LV_OPA_COVER, LV_PART_MAIN);
}

void ar_mono_screen_event(lv_obj_t* screen, bool enable) {
  if (enable) {
    lv_obj_add_event_cb(screen, on_screen_event, LV_EVENT_SCREEN_LOADED, NULL);
    lv_obj_add_event_cb(screen, on_screen_event, LV_EVENT_FOCUSED, NULL);
    lv_obj_add_event_cb(screen, on_screen_event, LV_EVENT_DEFOCUSED, NULL);
    lv_obj_add_event_cb(screen, on_screen_event, LV_EVENT_SHORT_CLICKED, NULL);
  }
}

void ar_mono_statusbar_label_create(lv_obj_t* screen, lv_text_align_t align,
                                    const char* name) {
  lv_obj_t* statusbar = lv_obj_find_by_name(screen, "#statusbar");
  if (!statusbar) return;

  char lbname[64];
  snprintf(lbname, sizeof(lbname), "#statusbar_%s", name);

  lv_obj_t* label = lv_label_create(statusbar);
  lv_obj_remove_flag(label, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_height(label, LV_SIZE_CONTENT);
  lv_obj_set_width(label, LV_SIZE_CONTENT);
  lv_obj_set_name(label, lbname);
  lv_obj_set_style_pad_ver(label, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_hor(label, 0, LV_PART_MAIN);
  lv_obj_set_style_text_align(label, align, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(label, LV_OPA_COVER, LV_PART_MAIN);
  if (align == LV_TEXT_ALIGN_CENTER) {
    lv_obj_set_flex_grow(label, 1);
  }
  lv_label_set_text_static(label, STRING_EMPTY);
}

void ar_mono_statusbar_label_text(lv_obj_t* screen, const char* name,
                                  const char* text, bool staticed) {
  lv_obj_t* statusbar = lv_obj_find_by_name(screen, "#statusbar");
  if (!statusbar) return;

  char lbname[64];
  snprintf(lbname, sizeof(lbname), "#statusbar_%s", name);

  lv_obj_t* label = lv_obj_find_by_name(statusbar, lbname);
  if (!label) return;

  if (staticed) {
    lv_label_set_text_static(label, text);
  } else {
    lv_label_set_text(label, text);
  }
}

lv_obj_t* ar_mono_statusbar_label_obj(lv_obj_t* screen, const char* name) {
  lv_obj_t* statusbar = lv_obj_find_by_name(screen, "#statusbar");
  if (!statusbar) return NULL;

  char lbname[64];
  snprintf(lbname, sizeof(lbname), "#statusbar_%s", name);

  return lv_obj_find_by_name(statusbar, lbname);
}

void ar_mono_slidemenu_create(lv_obj_t* screen) {
  lv_obj_t* slidemenu = lv_obj_create(screen);
  lv_obj_remove_style_all(slidemenu);
  lv_obj_set_width(slidemenu, lv_pct(100));
  lv_obj_set_height(slidemenu, lv_pct(100));
  lv_obj_set_name_static(slidemenu, "#slidemenu");
  lv_obj_set_flag(slidemenu, LV_OBJ_FLAG_EVENT_BUBBLE, true);
  lv_obj_set_scrollbar_mode(slidemenu, LV_SCROLLBAR_MODE_OFF);
  lv_obj_set_scroll_snap_x(slidemenu, LV_SCROLL_SNAP_CENTER);

  lv_obj_set_flex_grow(slidemenu, 1);
  lv_obj_set_flex_flow(slidemenu, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(slidemenu, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);

  lv_obj_set_user_data(slidemenu, lv_group_create());
}

void ar_mono_slideitem_create(lv_obj_t* screen, const char* name) {
  lv_obj_t* slidemenu = lv_obj_find_by_name(screen, "#slidemenu");
  if (!slidemenu) return;

  lv_group_t* group = lv_obj_get_user_data(slidemenu);
  lv_obj_t* slideitem = lv_obj_create(slidemenu);
  lv_obj_remove_style_all(slideitem);
  lv_obj_set_width(slideitem, lv_pct(100));
  lv_obj_set_height(slideitem, lv_pct(100));
  lv_obj_set_name_static(slideitem, name);
  lv_obj_set_flag(slideitem, LV_OBJ_FLAG_SCROLL_ON_FOCUS, true);
  lv_obj_set_flag(slideitem, LV_OBJ_FLAG_EVENT_BUBBLE, true);
  lv_obj_set_flag(slideitem, LV_OBJ_FLAG_SCROLLABLE, false);
  lv_group_add_obj(group, slideitem);
}

void ar_mono_slidelist_from(lv_obj_t* screen, const char* name) {
  lv_obj_t* slidemenu = lv_obj_find_by_name(screen, "#slidemenu");
  if (!slidemenu) return;

  lv_obj_t* slideitem = lv_obj_find_by_name(slidemenu, name);
  if (!slideitem) return;

  lv_obj_set_user_data(slideitem, lv_group_create());

  lv_obj_t* slidelist = lv_obj_create(slideitem);
  lv_obj_remove_style_all(slidelist);
  lv_obj_set_width(slidelist, lv_pct(100));
  lv_obj_set_height(slidelist, lv_pct(100));
  lv_obj_set_scroll_dir(slidelist, LV_DIR_VER);
//   lv_obj_set_scrollbar_mode(slidelist, LV_SCROLLBAR_MODE_ON);
//   lv_obj_set_scroll_snap_y(slidelist, LV_SCROLL_SNAP_NONE);
  lv_obj_set_flex_flow(slidelist, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(slidelist, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START,
                        LV_FLEX_ALIGN_CENTER);

  lv_obj_add_event_cb(slidelist, on_slideitem_event, LV_EVENT_FOCUSED, NULL);
  lv_obj_add_event_cb(slidelist, on_slideitem_event, LV_EVENT_DEFOCUSED, NULL);
  lv_obj_add_event_cb(slidelist, on_slideitem_event, LV_EVENT_LONG_PRESSED,
                      NULL);
}

void ar_mono_slidelist_label_create(lv_obj_t* screen, const char* name,
                                    const char* text) {
  lv_obj_t* slidemenu = lv_obj_find_by_name(screen, "#slidemenu");
  if (!slidemenu) return;

  lv_obj_t* slideitem = lv_obj_find_by_name(slidemenu, name);
  if (!slideitem) return;

  lv_obj_t* slidelist = lv_obj_get_child(slideitem, 0);
  if (!slidelist) return;

  lv_group_t* group = lv_obj_get_user_data(slideitem);
  if (!group) return;

  lv_obj_t* container = lv_obj_create(slidelist);
  lv_obj_remove_style_all(container);
  lv_obj_set_flag(container, LV_OBJ_FLAG_SCROLL_ON_FOCUS, true);
  lv_obj_set_flag(container, LV_OBJ_FLAG_EVENT_BUBBLE, true);
  lv_obj_set_flag(container, LV_OBJ_FLAG_SCROLLABLE, false);
  lv_obj_set_width(container, lv_pct(100));
  lv_obj_set_height(container, LV_SIZE_CONTENT);

  lv_obj_set_flex_flow(container, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(container, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);

  lv_obj_set_style_pad_ver(container, 1, LV_PART_MAIN);
  lv_obj_set_style_pad_hor(container, 1, LV_PART_MAIN);
  lv_obj_set_style_border_width(container, 1, LV_PART_MAIN);
  lv_obj_set_style_border_side(container, LV_BORDER_SIDE_LEFT, LV_PART_MAIN);
  lv_obj_set_style_border_color(container, lv_color_white(), LV_PART_MAIN);

  lv_group_add_obj(group, container);
  lv_index_defocus(group);

  lv_obj_t* label = lv_label_create(container);
  lv_label_set_text(label, text);
}

void ar_mono_slidelist_button_create(lv_obj_t* screen, const char* name,
                                     const char* text) {
  lv_obj_t* slidemenu = lv_obj_find_by_name(screen, "#slidemenu");
  if (!slidemenu) return;

  lv_obj_t* slideitem = lv_obj_find_by_name(slidemenu, name);
  if (!slideitem) return;

  lv_obj_t* slidelist = lv_obj_get_child(slideitem, 0);
  if (!slidelist) return;

  lv_group_t* group = lv_obj_get_user_data(slideitem);
  if (!group) return;

  lv_obj_t* container = lv_obj_create(slidelist);
  lv_obj_remove_style_all(container);
  lv_obj_set_flag(container, LV_OBJ_FLAG_SCROLL_ON_FOCUS, true);
  lv_obj_set_flag(container, LV_OBJ_FLAG_EVENT_BUBBLE, true);
  lv_obj_set_flag(container, LV_OBJ_FLAG_SCROLLABLE, false);
  lv_obj_set_width(container, lv_pct(100));
  lv_obj_set_height(container, LV_SIZE_CONTENT);

  lv_obj_set_flex_flow(container, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER,
                        LV_FLEX_ALIGN_CENTER);

  lv_obj_set_style_pad_ver(container, 1, LV_PART_MAIN);
  lv_obj_set_style_pad_hor(container, 1, LV_PART_MAIN);
  lv_obj_set_style_border_width(container, 1, LV_PART_MAIN);
  lv_obj_set_style_border_side(container, LV_BORDER_SIDE_FULL, LV_PART_MAIN);
  lv_obj_set_style_border_color(container, lv_color_white(), LV_PART_MAIN);

  lv_group_add_obj(group, container);
  lv_index_defocus(group);

  lv_obj_t* label = lv_label_create(container);
  lv_label_set_text(label, text);
}