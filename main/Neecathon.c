#include <stdio.h>
#include <string.h>
#include <esp_log.h>
#include <driver/gpio.h>
#include <hd44780.h>
#include "rc522.h"
#include "driver/rc522_spi.h"
#include "rc522_picc.h"
#include "rc522_pcd.h"

static const char *TAG = "rfid_lcd";

// 16x2 LCD (4-bit parallel)
static hd44780_t lcd = {
    .write_cb = NULL,
    .font = HD44780_FONT_5X8,
    .lines = 2,
    .pins = {
        .rs = GPIO_NUM_13,
        .e  = GPIO_NUM_32,
        .d4 = GPIO_NUM_33,
        .d5 = GPIO_NUM_25,
        .d6 = GPIO_NUM_26,
        .d7 = GPIO_NUM_27,
        .bl = HD44780_NOT_USED
    }
};

// MFRC522 on VSPI (SPI3_HOST)
static rc522_spi_config_t driver_config = {
    .host_id = SPI3_HOST,
    .bus_config = &(spi_bus_config_t){
        .miso_io_num = GPIO_NUM_19,
        .mosi_io_num = GPIO_NUM_23,
        .sclk_io_num = GPIO_NUM_18,
    },
    .dev_config = {
        .spics_io_num = GPIO_NUM_5,
    },
    .rst_io_num = GPIO_NUM_4,
};

static rc522_driver_handle_t driver;
static rc522_handle_t scanner;

static void lcd_show_idle(void)
{
    hd44780_clear(&lcd);
    hd44780_gotoxy(&lcd, 0, 0);
    hd44780_puts(&lcd, "Scan RFID Tag...");
}

static void on_picc_state_changed(void *arg, esp_event_base_t base, int32_t event_id, void *data)
{
    rc522_picc_state_changed_event_t *event = (rc522_picc_state_changed_event_t *)data;
    rc522_picc_t *picc = event->picc;

    if (picc->state == RC522_PICC_STATE_ACTIVE) {
        char uid_str[RC522_PICC_UID_STR_BUFFER_SIZE_MAX];
        rc522_picc_uid_to_str(&picc->uid, uid_str, sizeof(uid_str));

        ESP_LOGI(TAG, "Tag UID: %s", uid_str);

        hd44780_clear(&lcd);
        hd44780_gotoxy(&lcd, 0, 0);
        hd44780_puts(&lcd, "Card UID:");
        hd44780_gotoxy(&lcd, 0, 1);
        hd44780_puts(&lcd, uid_str);
    } else if (picc->state == RC522_PICC_STATE_IDLE && event->old_state >= RC522_PICC_STATE_ACTIVE) {
        ESP_LOGI(TAG, "Tag removed");
        lcd_show_idle();
    }
}

void app_main(void)
{
    // Initialize LCD
    ESP_ERROR_CHECK(hd44780_init(&lcd));
    lcd_show_idle();

    // Initialize MFRC522
    ESP_ERROR_CHECK(rc522_spi_create(&driver_config, &driver));
    ESP_ERROR_CHECK(rc522_driver_install(driver));

    rc522_config_t scanner_config = {
        .driver = driver,
    };

    ESP_ERROR_CHECK(rc522_create(&scanner_config, &scanner));
    ESP_ERROR_CHECK(rc522_pcd_set_rx_gain(scanner, RC522_PCD_48_DB_RX_GAIN));
    ESP_ERROR_CHECK(rc522_register_events(scanner, RC522_EVENT_PICC_STATE_CHANGED, on_picc_state_changed, NULL));
    ESP_ERROR_CHECK(rc522_start(scanner));

    ESP_LOGI(TAG, "System ready. Tap an RFID tag.");
}
