#pragma once

#define CONFIG_CYD_LCD_SPI2 1
// #define CONFIG_CYD_LCD_SPI3 1

// #define CONFIG_CYD_LCD_PORTRAIT 1
// #define CONFIG_CYD_LCD_PORTRAIT_INVERTED 1
#define CONFIG_CYD_LCD_LANDSCAPE 1
// #define CONFIG_CYD_LCD_LANDSCAPE_INVERTED 1

#define CONFIG_CYD_LCD_NATIVE_LANDSCAPE

#define CONFIG_CYD_LCD_SPI_MHZ 10

#define CONFIG_CYD_LCD_BL 21
#define CONFIG_CYD_LCD_SCLK 14
#define CONFIG_CYD_LCD_MOSI 13
#define CONFIG_CYD_LCD_MISO -1 // -1 if unused
#define CONFIG_CYD_LCD_CS 15
#define CONFIG_CYD_LCD_DC 2
#define CONFIG_CYD_LCD_RST 4 // -1 for software reset

// Initialize the LCD and LVGL port.
void lcd_board_init(void);
