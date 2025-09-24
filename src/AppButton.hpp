#pragma once
#include <functional>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

namespace
{
    void button_handler(void *arg);
}

namespace app
{
    class AppButton
    {
    private:
        gpio_num_t pin_;
        bool state;
        std::function<void(bool)> pressedHandler;

    public:
        AppButton(gpio_num_t pin, std::function<void(bool)> h)
            : pin_(pin), state(false), pressedHandler(h) {}

        void init(void)
        {
            gpio_config_t cfg{};
            cfg.intr_type = GPIO_INTR_POSEDGE;
            cfg.mode = GPIO_MODE_INPUT;
            cfg.pin_bit_mask = (1ULL << pin_);
            cfg.pull_up_en = GPIO_PULLUP_ENABLE;
            cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
            gpio_config(&cfg);

            gpio_install_isr_service(0);
            gpio_isr_handler_add(pin_, button_handler, this);
        }

        void toggle(void)
        {
            state = !state;
            if (pressedHandler)
                pressedHandler(state);
        }
    };
}

namespace
{
    IRAM_ATTR void button_handler(void *arg)
    {
        static volatile TickType_t next = 0;
        TickType_t now = xTaskGetTickCountFromISR();
        if (now >= next)
        {
            auto btn = reinterpret_cast<app::AppButton *>(arg);
            btn->toggle();
            next = now + pdMS_TO_TICKS(500);
        }
    }
}