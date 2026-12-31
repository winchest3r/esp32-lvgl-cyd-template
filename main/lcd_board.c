#include "lcd_board.h"
#include <stdint.h>

#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "esp_err.h"
#include "esp_lcd_ili9341.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#ifdef CONFIG_CYD_LCD_SPI2
#define LCD_HOST SPI2_HOST
#else
#define LCD_HOST SPI3_HOST
#endif

#define DRAW_ROWS 30

// Initialization values from DEMO's LVGL ILI9341 driver.
#define LCD_INIT_DATA(command, ...)                                            \
    {.cmd = command,                                                           \
     .data = (const uint8_t[]){__VA_ARGS__},                                   \
     .data_bytes = sizeof((const uint8_t[]){__VA_ARGS__}),                     \
     .delay_ms = 0}

static const ili9341_lcd_init_cmd_t board_init_commands[] = {
    LCD_INIT_DATA(0xCF, 0x00, 0xC1, 0x30),
    LCD_INIT_DATA(0xED, 0x64, 0x03, 0x12, 0x81),
    LCD_INIT_DATA(0xE8, 0x85, 0x10, 0x7A),
    LCD_INIT_DATA(0xCB, 0x39, 0x2C, 0x00, 0x34, 0x02),
    LCD_INIT_DATA(0xEA, 0x00, 0x00),
    LCD_INIT_DATA(0xC0, 0x1B),
    LCD_INIT_DATA(0xC1, 0x00),
    LCD_INIT_DATA(0xC2, 0x11),
    LCD_INIT_DATA(0xC5, 0x30, 0x30),
    LCD_INIT_DATA(0xC7, 0xB7),
    LCD_INIT_DATA(0xB1, 0x00, 0x1A),
    LCD_INIT_DATA(0xB6, 0x0A, 0xE6, 0x27, 0x02),
    LCD_INIT_DATA(0xF2, 0x00),
    LCD_INIT_DATA(0xF7, 0x20),
    LCD_INIT_DATA(0xF1, 0x01, 0x31),
    LCD_INIT_DATA(0x26, 0x01),
    LCD_INIT_DATA(0xE0, 0x0F, 0x2A, 0x28, 0x08, 0x0E, 0x08, 0x54, 0xA9, 0x43,
                  0x0A, 0x0F, 0x00, 0x00, 0x00, 0x00),
    LCD_INIT_DATA(0xE1, 0x00, 0x15, 0x17, 0x07, 0x11, 0x06, 0x2B, 0x56, 0x3C,
                  0x05, 0x10, 0x0F, 0x3F, 0x3F, 0x0F),
    {.cmd = 0x11, .delay_ms = 120},
    {.cmd = 0x29, .delay_ms = 100},
};

static const ili9341_vendor_config_t board_panel_config = {
    .init_cmds = board_init_commands,
    .init_cmds_size =
        sizeof(board_init_commands) / sizeof(board_init_commands[0]),
};

void lcd_board_init(void) {
    const gpio_config_t backlight = {
        .pin_bit_mask = 1ULL << CONFIG_CYD_LCD_BL,
        .mode = GPIO_MODE_OUTPUT,
    };
    ESP_ERROR_CHECK(gpio_config(&backlight));
    ESP_ERROR_CHECK(gpio_set_level(CONFIG_CYD_LCD_BL, 0));

    const spi_bus_config_t bus = {
        .sclk_io_num = CONFIG_CYD_LCD_SCLK,
        .mosi_io_num = CONFIG_CYD_LCD_MOSI,
        .miso_io_num = CONFIG_CYD_LCD_MISO,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 320 * DRAW_ROWS * sizeof(uint16_t),
    };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &bus, SPI_DMA_CH_AUTO));

    esp_lcd_panel_io_handle_t io = NULL;
    const esp_lcd_panel_io_spi_config_t io_config = {
        .cs_gpio_num = CONFIG_CYD_LCD_CS,
        .dc_gpio_num = CONFIG_CYD_LCD_DC,
        .spi_mode = 0,
        .pclk_hz = CONFIG_CYD_LCD_SPI_MHZ * 1000000,
        .trans_queue_depth = 10,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(LCD_HOST, &io_config, &io));

    esp_lcd_panel_handle_t panel = NULL;
    const esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = CONFIG_CYD_LCD_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_BGR,
        .bits_per_pixel = 16,
        .vendor_config = (void*)&board_panel_config,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_ili9341(io, &panel_config, &panel));
#if CONFIG_CYD_LCD_RST >= 0
    // Match the vendor's 100 ms hardware reset pulse and settling time.
    ESP_ERROR_CHECK(gpio_set_level(CONFIG_CYD_LCD_RST, 0));
    vTaskDelay(pdMS_TO_TICKS(100));
    ESP_ERROR_CHECK(gpio_set_level(CONFIG_CYD_LCD_RST, 1));
    vTaskDelay(pdMS_TO_TICKS(100));
#else
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
#endif
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel, false));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel, true));

    const lvgl_port_cfg_t port_config = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_ERROR_CHECK(lvgl_port_init(&port_config));

    lvgl_port_display_cfg_t display_config = {
        .io_handle = io,
        .panel_handle = panel,
        .buffer_size = 320 * DRAW_ROWS,
        .double_buffer = false,
#if defined(CONFIG_CYD_LCD_PORTRAIT) ||                                        \
    defined(CONFIG_CYD_LCD_PORTRAIT_INVERTED)
        .hres = 240,
        .vres = 320,
#else
        .hres = 320,
        .vres = 240,
#endif
        .color_format = LV_COLOR_FORMAT_RGB565,
        // DEMO with predefined display NONE uses MADCTL values
        // 0x48, 0x88, 0x28 and 0xE8 (including the BGR bit).
        .rotation =
            {
#if defined(CONFIG_CYD_LCD_PORTRAIT)
                .mirror_x = true,
#elif defined(CONFIG_CYD_LCD_PORTRAIT_INVERTED)
                .mirror_y = true,
#elif defined(CONFIG_CYD_LCD_LANDSCAPE)
                .swap_xy = true,
#elif defined(CONFIG_CYD_LCD_LANDSCAPE_INVERTED)
                .swap_xy = true,
                .mirror_x = true,
                .mirror_y = true,
#endif
            },
        .flags =
            {
                .buff_dma = true,
                .swap_bytes = true,
            },
    };
#ifdef CONFIG_CYD_LCD_NATIVE_LANDSCAPE
    // Keep LVGL's logical dimensions. Only change the panel's address order.
    display_config.rotation.swap_xy = !display_config.rotation.swap_xy;
#endif
    ESP_LOGI("lcd", "%u x %u, swap_xy=%d mirror_x=%d mirror_y=%d",
             (unsigned)display_config.hres, (unsigned)display_config.vres,
             display_config.rotation.swap_xy, display_config.rotation.mirror_x,
             display_config.rotation.mirror_y);
    lv_display_t* display = lvgl_port_add_disp(&display_config);
    ESP_ERROR_CHECK(display ? ESP_OK : ESP_ERR_NO_MEM);
    ESP_ERROR_CHECK(gpio_set_level(CONFIG_CYD_LCD_BL, 1));
}
