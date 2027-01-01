#include <stdint.h>

#include "esp_lvgl_port.h"
#include "lcd_board.h"

static lv_obj_t* uptime_label;

static void update_uptime(lv_timer_t* timer) {
    (void)timer;
    lv_label_set_text_fmt(uptime_label, "uptime: %lu s",
                          (unsigned long)(lv_tick_get() / 1000));
}

static void show_touch_point(lv_event_t* event) {
    lv_obj_t* label = lv_event_get_user_data(event);
    lv_point_t point;
    lv_indev_get_point(lv_indev_active(), &point);
    lv_label_set_text_fmt(label, "[%d;%d]", (int)point.x, (int)point.y);
}

static void select_color(lv_event_t* event) {
    lv_obj_t* swatch = lv_event_get_target(event);
    lv_color_t color = lv_obj_get_style_bg_color(swatch, LV_PART_MAIN);
    lv_obj_set_style_border_color(lv_screen_active(), color, 0);
}

static void open_screen(lv_event_t* event) {
    lv_screen_load(lv_event_get_user_data(event));
}

static lv_obj_t* navigation_button(lv_obj_t* parent, const char* text,
                                   lv_obj_t* destination) {
    lv_obj_t* button = lv_button_create(parent);
    lv_obj_add_event_cb(button, open_screen, LV_EVENT_CLICKED, destination);
    lv_obj_t* label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    return button;
}

static void create_test_screen(lv_obj_t* screen, lv_obj_t* menu,
                               lv_indev_t* touch) {
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x18202B), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(screen, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_border_width(screen, 3, 0);
    lv_obj_set_style_border_side(screen, LV_BORDER_SIDE_FULL, 0);

    lv_obj_t* coordinates = lv_label_create(screen);
    lv_label_set_text(coordinates, "[-;-]");
    lv_obj_set_style_text_color(coordinates, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(coordinates, LV_ALIGN_BOTTOM_RIGHT, -8, -8);
    lv_obj_add_event_cb(screen, show_touch_point, LV_EVENT_PRESSED,
                        coordinates);
    lv_obj_add_event_cb(screen, show_touch_point, LV_EVENT_PRESSING,
                        coordinates);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, "test screen");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);

    lv_obj_t* back = navigation_button(screen, "Back", menu);
    lv_obj_set_size(back, 72, 40);
    lv_obj_align(back, LV_ALIGN_BOTTOM_LEFT, 8, -8);
    lv_obj_set_event_bubble(back, true);

    const uint32_t colors[] = {0xFF0000, 0x00FF00, 0x0000FF};
    for (unsigned int i = 0; i < 3; ++i) {
        lv_obj_t* swatch = lv_obj_create(screen);
        lv_obj_remove_style_all(swatch);
        lv_obj_set_size(swatch, 60, 65);
        lv_obj_set_style_bg_color(swatch, lv_color_hex(colors[i]), 0);
        lv_obj_set_style_bg_opa(swatch, LV_OPA_COVER, 0);
        lv_obj_set_clickable(swatch, true);
        lv_obj_set_event_bubble(swatch, true);
        lv_obj_add_event_cb(swatch, select_color, LV_EVENT_CLICKED, NULL);
        lv_obj_align(swatch, LV_ALIGN_CENTER, ((int)i - 1) * 70, 0);
    }

    uptime_label = lv_label_create(screen);
    lv_obj_set_style_text_color(uptime_label, lv_color_hex(0xFFFFFF), 0);
    lv_obj_align(uptime_label, LV_ALIGN_BOTTOM_MID, 0, -20);
    update_uptime(NULL);
    lv_timer_create(update_uptime, 1000, NULL);

    lv_obj_t* cursor = lv_obj_create(screen);
    lv_obj_remove_style_all(cursor);
    lv_obj_set_size(cursor, 12, 12);
    lv_obj_set_style_radius(cursor, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(cursor, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_bg_opa(cursor, LV_OPA_COVER, 0);
    lv_obj_set_style_border_color(cursor, lv_color_hex(0x18202B), 0);
    lv_obj_set_style_border_width(cursor, 2, 0);
    lv_indev_set_cursor(touch, cursor);
}

void app_main(void) {
    lv_indev_t* touch = lcd_board_init();
    if (lvgl_port_lock(0)) {
        lv_obj_t* menu = lv_screen_active();
        lv_obj_set_style_bg_color(menu, lv_color_hex(0x18202B), 0);
        lv_obj_set_style_bg_opa(menu, LV_OPA_COVER, 0);
        lv_obj_t* test = lv_obj_create(NULL);
        create_test_screen(test, menu, touch);

        lv_obj_t* button = navigation_button(menu, "Test screen", test);
        lv_obj_set_size(button, 180, 56);
        lv_obj_center(button);
        lvgl_port_unlock();
    }
}
