#ifndef RFID_BLOCK_HPP
#define  RFID_BLOCK_HPP

#include <cstdint>
#include <iostream>
#include <map>
#include <vector>
#include <optional>
#include <cstdlib>

#include "rc522.h"
#include "driver/rc522_spi.h"
#include <driver/gpio.h>


class Rfid {
public:
    void query(void *arg, esp_event_base_t base, int32_t event_id, void *data);
    std::vector<std::string> get_uids(void);
private:
    std::vector<std::string> scanned_tags;
    rc522_spi_config_t driver_config = {
        .host_id = SPI3_HOST,
        .bus_config = &(spi_bus_config_t){
            .mosi_io_num = GPIO_NUM_23,
            .miso_io_num = GPIO_NUM_19,
            .sclk_io_num = GPIO_NUM_18,
        },
        .dev_config = {
            .spics_io_num = GPIO_NUM_5,
        },
        .rst_io_num = GPIO_NUM_4,
    };
    rc522_driver_handle_t driver;
    rc522_config_t scanner_config = {
        .driver = driver,
    };
    rc522_handle_t scanner;
};

#endif
