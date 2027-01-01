# ESP32 LVGL template for the Cheap Yellow Display

This template initializes the ILI9341 display and XPT2046 resistive touchscreen on the ESP32-2432S028R (CYD). The demo uses LVGL 9.

## Build and flash

Use ESP-IDF 5.2 or newer. The default configuration builds with ESP-IDF 6.1.1. The ESP-IDF Component Manager downloads the dependencies listed in `dependencies.lock` on the first build.

Connect the board over USB and run these commands from the project root in an ESP-IDF terminal. Replace `COM3` with your board's serial port, such as `/dev/ttyUSB0` on Linux.

```sh
idf.py set-target esp32
idf.py build
idf.py -p COM3 flash monitor
```

Press Ctrl+] to exit the serial monitor.

Tap **Test screen** to see the uptime and touch coordinates. Tap a color swatch to change the screen border, then tap **Back** to return to the menu.

## Configure the board

Run `idf.py menuconfig` before building. Under **CYD LCD**, you can change the display orientation, SPI clock, draw buffer size, and GPIO pins. The defaults are landscape orientation and a 10 MHz SPI clock.

Under **CYD touchscreen**, you can adjust the pins, axis mapping, and landscape calibration. The calibration values are edge readings in pixels after axis swapping and mirroring.

## Create your own UI

Replace the demo in `main/main.c` with your application. Call `lcd_board_init()` once from `app_main()` to start the display, LVGL port, and touchscreen. It returns the LVGL touch input device. Hold the LVGL port lock while creating or updating widgets from your application task.

```c
#include "esp_lvgl_port.h"
#include "lcd_board.h"

void app_main(void) {
    lcd_board_init();
    if (lvgl_port_lock(0)) {
        lv_obj_t* label = lv_label_create(lv_screen_active());
        lv_label_set_text(label, "Hello, CYD!");
        lv_obj_center(label);
        lvgl_port_unlock();
    }
}
```
