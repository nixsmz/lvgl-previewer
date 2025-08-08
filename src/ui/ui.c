#include "./ui.h"

void ui_init(void) {
    // LVGL UI example
    lv_obj_t* lv_label;
    lv_obj_t* lv_btn = lv_button_create(lv_screen_active());
    lv_obj_align(lv_btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_remove_flag(lv_btn, LV_OBJ_FLAG_PRESS_LOCK);
    lv_label = lv_label_create(lv_btn);
    lv_label_set_text(lv_label, "Button");
    lv_obj_center(lv_label);
}
