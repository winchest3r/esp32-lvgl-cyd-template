# esp32 lvgl cyd template

Template for ESP32 Cheap Yellow Display (ESP32-2432S028R).

Has Kconfig for sdkconfig setup and touchscreen support.

## usage

Initialize using `lcd_board_init`.

```c
#include "lcd_board.h"

int main(void) {
    lv_indev_t* touch = lcd_board_init();
    ...
}
```

Returns touchscreen input device.
