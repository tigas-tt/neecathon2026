#include <esp_err.h>
#include <esp_log.h>
#include <driver/gpio.h>
#include <hd44780.h>

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "rfid_block.hpp"

static const char *TAG = "rfid_lcd";

// 16x2 LCD (4-bit parallel)
static hd44780_t lcd = {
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

static void lcd_show_idle(void)
{
    hd44780_clear(&lcd);
    hd44780_gotoxy(&lcd, 0, 0);
    hd44780_puts(&lcd, "Scan RFID Tag...");
}

extern "C" void app_main(void)
{
    // Initialize LCD
    ESP_ERROR_CHECK(hd44780_init(&lcd));
    lcd_show_idle();

    Rfid rfid_block;
    rfid_block.rfid_init();
    rfid_block.set_gain(RC522_PCD_48_DB_RX_GAIN);
    rfid_block.start_rfid();
    ESP_LOGI(TAG, "System ready. Tap an RFID tag.");

    while (true) {
        auto tags = rfid_block.query();

        vTaskDelay(pdMS_TO_TICKS(100)); 
    }
}
