#include <driver/gpio.h>
#include "esp_err.h"
#include "esp_log.h"

#include "lcd_block.hpp"

Lcd::Lcd() {
    this->lcd = {
        .write_cb = NULL,
        .pins = {
            .rs = GPIO_NUM_13,
            .e  = GPIO_NUM_32,
            .d4 = GPIO_NUM_33,
            .d5 = GPIO_NUM_25,
            .d6 = GPIO_NUM_26,
            .d7 = GPIO_NUM_27,
            .bl = HD44780_NOT_USED
        },
        .font = HD44780_FONT_5X8,
        .lines = 2,
        .backlight = false
    };
}

void Lcd::lcd_init() {
    ESP_ERROR_CHECK(hd44780_init(&this->lcd));
}

void Lcd::lcd_clear() {
    hd44780_clear(&this->lcd);
    vTaskDelay(pdMS_TO_TICKS(500));
    hd44780_gotoxy(&this->lcd, 0, 0);
}

void Lcd::lcd_write(const std::string& text) {
    hd44780_puts(&this->lcd, text.c_str());
    if (text.size() > 16) {
        vTaskDelay(pdMS_TO_TICKS(1000));
        for (std::size_t i = 0; i < text.size() - 16; ++i) {
            hd44780_scroll_left(&this->lcd);
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

void Lcd::lcd_line(const uint8_t line) {
    hd44780_gotoxy(&this->lcd, 0, line);
}
