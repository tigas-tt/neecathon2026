#include "rfid_block.hpp"

#include <algorithm>
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h"
#include "rc522_picc.h"

void Rfid::on_scan_timeout(void *arg) {
    auto *self = static_cast<Rfid *>(arg);
    ESP_LOGI("rfid_module", "No new tags found. Pausing scanner.");
    rc522_pause(self->scanner);
    self->is_scanning = false;
    xSemaphoreGive(self->scan_done_sem);
}

Rfid::Rfid() {
    this->bus_config = {
        .mosi_io_num = GPIO_NUM_23,
        .miso_io_num = GPIO_NUM_19,
        .sclk_io_num = GPIO_NUM_18,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
    };

    this->driver_config = {
        .host_id = SPI3_HOST,
        .bus_config = &this->bus_config,
        .dev_config = {
            .spics_io_num = GPIO_NUM_5,
        },
        .rst_io_num = GPIO_NUM_22,
    };

    this->scanner_config = {};
}

void Rfid::handle_event(void *arg, esp_event_base_t base, int32_t event_id, void *data) {
    auto *self = static_cast<Rfid *>(arg);
    rc522_picc_state_changed_event_t *event = (rc522_picc_state_changed_event_t *)data;
    rc522_picc_t *picc = event->picc;

    if (picc->state == RC522_PICC_STATE_ACTIVE) {
        char uid_str[RC522_PICC_UID_STR_BUFFER_SIZE_MAX];
        rc522_picc_uid_to_str(&picc->uid, uid_str, sizeof(uid_str));

        std::string uid(uid_str);

        if (std::find(self->scanned_tags.begin(), self->scanned_tags.end(), uid) == self->scanned_tags.end()) {
            self->scanned_tags.push_back(uid);
            esp_timer_stop(self->timer);
            ESP_ERROR_CHECK(esp_timer_start_once(self->timer, 5 * 1000000));
            ESP_LOGI("rfid_module", "Added tag: %s (Total: %d)", uid.c_str(), (int)self->scanned_tags.size());
        } else {
            ESP_LOGI("rfid_module", "Tag already scanned: %s", uid.c_str());
        }
    } else if (picc->state == RC522_PICC_STATE_IDLE && event->old_state >= RC522_PICC_STATE_ACTIVE) {
        ESP_LOGI("rfid_module", "Tag removed");
    }
}

void Rfid::rfid_init() {
    rfid_init(this->driver_config, this->scanner_config);
}

void Rfid::rfid_init(const rc522_spi_config_t& driver_config, const rc522_config_t& scanner_config) {
    this->driver_config = driver_config;
    this->scanner_config = scanner_config;

    ESP_ERROR_CHECK(rc522_spi_create(&this->driver_config, &this->driver));
    ESP_ERROR_CHECK(rc522_driver_install(this->driver));

    // Attach the newly created driver handle
    this->scanner_config.driver = this->driver;

    const esp_timer_create_args_t timer_args = {
        .callback = &Rfid::on_scan_timeout,
        .arg = this,
        .name = "rfid_timeout"
    };

    this->scan_done_sem = xSemaphoreCreateBinary();
    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &this->timer));
    ESP_ERROR_CHECK(rc522_create(&this->scanner_config, &this->scanner));
    set_register(RC522_EVENT_PICC_STATE_CHANGED, &Rfid::handle_event, this);
}

void Rfid::set_gain(const rc522_pcd_rx_gain_t gain) {
    ESP_ERROR_CHECK(rc522_pcd_set_rx_gain(this->scanner, gain));
}

void Rfid::set_register(const rc522_event_t event, const esp_event_handler_t handler, void *arg) {
    ESP_ERROR_CHECK(rc522_register_events(this->scanner, event, handler, arg));
}

void Rfid::start_rfid() {
    this->scanned_tags.clear(); // uncomment if you want a fresh list on every scan
    this->is_scanning = true;
    xSemaphoreTake(this->scan_done_sem, 0); // clear any leftover signal
    esp_timer_stop(this->timer); // ignore ESP_ERR_INVALID_STATE if not running
    ESP_ERROR_CHECK(esp_timer_start_once(this->timer, 5 * 1000000));
    ESP_ERROR_CHECK(rc522_start(this->scanner));
}

void Rfid::wait_for_scan() {
    xSemaphoreTake(this->scan_done_sem, portMAX_DELAY);
}

std::vector<std::string> Rfid::query() {
    if (this->is_scanning) {
        this->wait_for_scan();
    }
    return this->scanned_tags;
}


