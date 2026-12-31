#include <stdint.h>

#include "esp_lvgl_port.h"
#include "lcd_board.h"

static lv_obj_t* uptime_label;

static void update_uptime(lv_timer_t* timer) {
    (void)timer;
    lv_label_set_text_fmt(uptime_label, "uptime: %lu s",
                          (unsigned long)(lv_tick_get() / 1000));
}

static void create_test_screen(void) {
    lv_obj_t* screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x18202B), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(screen, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_border_width(screen, 3, 0);
    lv_obj_set_style_border_side(screen, LV_BORDER_SIDE_FULL, 0);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, "esp32-lvgl-cyd-template");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);

    const uint32_t colors[] = {0xFF0000, 0x00FF00, 0x0000FF};
    for (unsigned int i = 0; i < 3; ++i) {
        lv_obj_t* swatch = lv_obj_create(screen);
        lv_obj_remove_style_all(swatch);
        lv_obj_set_size(swatch, 60, 65);
        lv_obj_set_style_bg_color(swatch, lv_color_hex(colors[i]), 0);
        lv_obj_set_style_bg_opa(swatch, LV_OPA_COVER, 0);
        lv_obj_align(swatch, LV_ALIGN_CENTER, ((int)i - 1) * 70, 0);
    }

    uptime_label = lv_label_create(screen);
    lv_obj_set_style_text_color(uptime_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(uptime_label, LV_ALIGN_BOTTOM_MID, 0, -20);
    update_uptime(NULL);
    lv_timer_create(update_uptime, 1000, NULL);
}

void app_main(void) {
    lcd_board_init();
    if (lvgl_port_lock(0)) {
        create_test_screen();
        lvgl_port_unlock();
    }
}