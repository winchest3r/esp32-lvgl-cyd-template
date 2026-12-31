idf_component_register(
    SRCS "lcd_board.c" "main.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_gpio esp_driver_spi
)
