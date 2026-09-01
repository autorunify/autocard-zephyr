#ifndef __ARGUI_LVGL_MONO_H__
#define __ARGUI_LVGL_MONO_H__

#include <lvgl.h>
#include <lvgl_input_device.h>
#include <zephyr/kernel.h>

#if !defined(LV_USE_OBJ_NAME)
#error "LV_USE_OBJ_NAME must be enabled to use argui mono widgets"
#endif

lv_obj_t* ar_mono_screen_create();
void ar_mono_screen_event(lv_obj_t* screen, bool enable);

void ar_mono_statusbar_create(lv_obj_t* screen);
void ar_mono_statusbar_label_create(lv_obj_t* screen, lv_text_align_t align,
                                    const char* name);
void ar_mono_statusbar_label_text(lv_obj_t* screen, const char* name,
                                  const char* text, bool staticed);
lv_obj_t* ar_mono_statusbar_label_obj(lv_obj_t* screen, const char* name);

void ar_mono_slidemenu_create(lv_obj_t* screen);
void ar_mono_slideitem_create(lv_obj_t* screen, const char* name);

void ar_mono_slidelist_from(lv_obj_t* screen, const char* slideitem);
void ar_mono_slidelist_label_create(lv_obj_t* screen, const char* slideitem,
                                    const char* text);
void ar_mono_slidelist_button_create(lv_obj_t* screen, const char* slideitem,
                                     const char* text);


#endif  // __ARGUI_LVGL_MONO_H__