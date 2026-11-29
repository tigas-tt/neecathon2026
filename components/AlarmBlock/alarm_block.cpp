#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "alarm_block.hpp"

void Alarm::alarm_init() {
    alarm_init(this->led_pin, this->buzzer_pin);
}

void Alarm::alarm_init(const gpio_num_t led_pin, const gpio_num_t buzzer_pin) {
    const esp_timer_create_args_t timer_args = {
        .callback = &Alarm::stop_alarm,
        .arg = this,
        .name = "alarm_stop"
    };

    ESP_ERROR_CHECK(esp_timer_create(&timer_args, &this->timer));

    gpio_config_t io_config = {};
    io_config.mode = GPIO_MODE_OUTPUT;
    io_config.pin_bit_mask = (1ULL) << led_pin | (1ULL) << buzzer_pin;
    gpio_config(&io_config);

    this->led_pin = led_pin, this->buzzer_pin = buzzer_pin;
}

void Alarm::set_duration(const int time) {
    this->duration = time;
}

void Alarm::blink_led() {
    gpio_set_level(this->led_pin, !(this->led_status));

    this->led_status = !(this->led_status);
}

void Alarm::sound_buzzer() {
    gpio_set_level(this->buzzer_pin, !(this->buzzer_status));

    this->buzzer_status = !(this->buzzer_status);
}

void Alarm::start_alarm() {
    ESP_LOGI("alarm_block", "Alarm Starting");
    this->alarm_status = true;
    esp_timer_stop(this->timer);
    ESP_ERROR_CHECK(esp_timer_start_once(this->timer, this->duration * 1000000));
    while (alarm_status) {
        blink_led();
        sound_buzzer();
        vTaskDelay(pdMS_TO_TICKS((this->frequency) / 2));
    }
}

void Alarm::stop_alarm(void *arg) {
    auto *self = static_cast<Alarm *>(arg);
    self->alarm_status = false;
    ESP_LOGI("alarm_block", "Alarm Stopped");
}
