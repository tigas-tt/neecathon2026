#ifndef LCD_BLOCK_HPP
#define LCD_BLOCK_HPP

#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

#include "esp_event.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include <driver/gpio.h>
#include <hd44780.h>

class Lcd {
public:
    Lcd();
    void lcd_init();
    void lcd_clear();
    void lcd_write(const std::string& text);
    void lcd_line(const uint8_t line);
private:
    hd44780_t lcd = {};
};

#endif
