idf_component_register(SRCS "lcd_block.cpp"
                    INCLUDE_DIRS "include"
                    REQUIRES esp_event esp_timer esp_driver_gpio esp-idf-lib__hd44780)
