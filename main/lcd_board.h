#pragma once

#include "lvgl.h"

// Initialize the LCD, LVGL port and touchscreen. Return the touch input device.
lv_indev_t* lcd_board_init(void);
