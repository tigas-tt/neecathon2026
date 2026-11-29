#ifndef ALARM_BLOCK_H
#define ALARM_BLOCK_H

#include "esp_timer.h"
#include <driver/gpio.h>

class Alarm {
public:
    void alarm_init();
    void alarm_init(const gpio_num_t led_pin, const gpio_num_t buzzer_pin);
    void set_duration(const int time);
    void blink_led();
    void sound_buzzer();
    void start_alarm();
private:
    static void stop_alarm(void *arg);

    bool alarm_status = false;
    bool led_status = false;
    bool buzzer_status = false;
    gpio_num_t led_pin = GPIO_NUM_21;
    gpio_num_t buzzer_pin = GPIO_NUM_16;
    int frequency = 500;
    int duration;

    esp_timer_handle_t timer;
};

#endif
