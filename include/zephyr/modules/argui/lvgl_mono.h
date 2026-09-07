#ifndef __ARGUI_LVGL_MONO_H__
#define __ARGUI_LVGL_MONO_H__

#include <lvgl.h>
#include <lvgl_input_device.h>
#include <zephyr/kernel.h>

#if !defined(LV_USE_OBJ_NAME)
#error "LV_USE_OBJ_NAME must be enabled to use argui mono widgets"
#endif

extern const char* STRING_EMPTY;

lv_obj_t* ar_mono_screen_create();
lv_obj_t* ar_mono_screen_create_statusbar(lv_obj_t* screen);
lv_obj_t* ar_mono_screen_create_slidemenu(lv_obj_t* screen);

lv_obj_t* ar_mono_statusbar_label_create(lv_obj_t* statusbar, const char* name,
                                         lv_text_align_t align);

lv_obj_t* ar_mono_slideitem_create(lv_obj_t* slidemenu, const char* name);

lv_obj_t* ar_mono_slidelist_from(lv_obj_t* slideitem);
lv_obj_t* ar_mono_slidelist_label_create(lv_obj_t* slidelist, const char* name);
lv_obj_t* ar_mono_slidelist_label_from(lv_obj_t* slidelist, const char* name);
lv_obj_t* ar_mono_slidelist_button_create(lv_obj_t* slidelist,
                                          const char* name);
lv_obj_t* ar_mono_slidelist_button_from(lv_obj_t* slidelist, const char* name);

#define AR_MONO_SCREEN_DEFINE(var) lv_obj_t* var = ar_mono_screen_create()
#define AR_MONO_SCREEN_STATUSBAR_LABEL_DECLARE(var, screen)        \
  lv_obj_t* sbr_##var = lv_obj_find_by_name(screen, "#statusbar"); \
  lv_obj_t* var = lv_obj_find_by_name(sbr_##var, "#statusbar_" #var);
#define AR_MONO_SCREEN_SLIDEMENU_ITEM_DECLARE(var, screen)         \
  lv_obj_t* smn_##var = lv_obj_find_by_name(screen, "#slidemenu"); \
  lv_obj_t* var = lv_obj_find_by_name(smn_##var, #var);

#define AR_MONO_SCREEN_STATUSBAR_SET_TEXT(var, screen, text) \
  AR_MONO_SCREEN_STATUSBAR_LABEL_DECLARE(var, screen);       \
  if (var) lv_label_set_text(var, text)
#define AR_MONO_SCREEN_STATUSBAR_SET_TEXT_STATIC(var, screen, text) \
  AR_MONO_SCREEN_STATUSBAR_LABEL_DECLARE(var, screen);              \
  if (var) lv_label_set_text_static(var, text)

#define AR_MONO_STATUSBAR_DEFINE(var, screen) \
  lv_obj_t* var = ar_mono_screen_create_statusbar(screen)
#define AR_MONO_SLIDEMENU_DEFINE(var, screen) \
  lv_obj_t* var = ar_mono_screen_create_slidemenu(screen)

#define AR_MONO_STATUSBAR_LABEL_DEFINE(var, statusbar, align, text)       \
  lv_obj_t* var = ar_mono_statusbar_label_create(statusbar, #var, align); \
  lv_label_set_text_static(var, text);

#define AR_MONO_SLIDEITEM_DEFINE(var, slidemenu) \
  lv_obj_t* var = ar_mono_slideitem_create(slidemenu, #var);

#define AR_MONO_SLIDELIST_DEFINE(var, slidemenu)                         \
  lv_obj_t* slideitem_##var = ar_mono_slideitem_create(slidemenu, #var); \
  lv_obj_t* var = ar_mono_slidelist_from(slideitem_##var);
#define AR_MONO_SLIDELIST_FROM_SLIDEITEM(var, slideitem) \
  lv_obj_t* var = lv_obj_get_child(slideitem, 0);

#define AR_MONO_SLIDELIST_LABEL_DEFINE(var, slidelist, text)       \
  lv_obj_t* var = ar_mono_slidelist_label_create(slidelist, #var); \
  lv_label_set_text_static(var, text);
#define AR_MONO_SLIDELIST_LABEL_UPDATE(var, slidelist, text)     \
  lv_obj_t* var = ar_mono_slidelist_label_from(slidelist, #var); \
  if (var) lv_label_set_text(var, text);

#define AR_MONO_SLIDELIST_BUTTON_DEFINE(var, slidelist, text, onclicked) \
  lv_obj_t* var = ar_mono_slidelist_button_create(slidelist, #var);      \
  lv_obj_t* btn_##var = lv_obj_get_parent(var);                          \
  lv_label_set_text_static(var, text);                                   \
  lv_obj_add_event_cb(btn_##var, onclicked, LV_EVENT_SHORT_CLICKED, NULL)

#endif  // __ARGUI_LVGL_MONO_H__