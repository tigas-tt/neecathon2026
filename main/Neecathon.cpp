#include <esp_err.h>
#include <esp_log.h>
#include <driver/gpio.h>
#include <hd44780.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "rfid_block.hpp"
#include "lcd_block.hpp"

extern "C" void app_main(void)
{
    Lcd lcd_block;
    lcd_block.lcd_init();
    lcd_block.lcd_clear();
    lcd_block.lcd_write("Starting RFID search");

    Rfid rfid_block;
    rfid_block.rfid_init();
    rfid_block.set_gain(RC522_PCD_48_DB_RX_GAIN);
    rfid_block.start_rfid();
    ESP_LOGI("main", "System ready. Tap an RFID tag.");

    auto tags = rfid_block.query();

    for (const auto& tag : tags) {
        lcd_block.lcd_clear();
        lcd_block.lcd_write("UID:");
        lcd_block.lcd_line(1);
        lcd_block.lcd_write(tag);
        vTaskDelay(pdMS_TO_TICKS(2000)); 
    }

    lcd_block.lcd_clear();
    lcd_block.lcd_write("No more UIDs");

    while (true) {
        vTaskDelay(pdMS_TO_TICKS(500)); 
    }
}
