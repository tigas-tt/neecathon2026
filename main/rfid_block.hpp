#ifndef RFID_BLOCK_HPP
#define  RFID_BLOCK_HPP

#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

#include "esp_event.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "driver/spi_common.h"
#include "driver/rc522_spi.h"
#include "rc522.h"
#include "rc522_pcd.h"


class Rfid {
public:
    Rfid();
    void rfid_init(void);
    void rfid_init(const rc522_spi_config_t& driver_config, const rc522_config_t& scanner_config);

    void set_gain(const rc522_pcd_rx_gain_t gain);
    void set_register(const rc522_event_t event, const esp_event_handler_t handler, void *arg);
    void start_rfid();

    void wait_for_scan();
    std::vector<std::string> query(void);

private:
    static void on_scan_timeout(void *arg);
    static void handle_event(void *arg, esp_event_base_t base, int32_t event_id, void *data);

    std::vector<std::string> scanned_tags;
    spi_bus_config_t bus_config;
    rc522_spi_config_t driver_config;
    rc522_driver_handle_t driver;
    rc522_config_t scanner_config;
    rc522_handle_t scanner;

    esp_timer_handle_t timer;
    SemaphoreHandle_t scan_done_sem = nullptr;
    std::atomic<bool> is_scanning{false};
};

#endif
