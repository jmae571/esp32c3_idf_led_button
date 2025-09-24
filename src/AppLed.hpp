#pragma once
#include "driver/gpio.h"

namespace app
{
    class AppLed
    {
    public:
        explicit AppLed(gpio_num_t pin) : pin_(pin) {}

        void init(void)
        {
            gpio_config_t cfg = {};
            cfg.intr_type = GPIO_INTR_DISABLE;
            cfg.mode = GPIO_MODE_OUTPUT;
            cfg.pin_bit_mask = (1ULL << pin_);
            cfg.pull_up_en = GPIO_PULLUP_DISABLE;
            cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            gpio_config(&cfg);
        }
        void set(bool val)
        {
            gpio_set_level(pin_, val ? 1 : 0);
        }

    private:
        gpio_num_t pin_;
    };
}