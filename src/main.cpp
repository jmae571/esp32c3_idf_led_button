#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#include "AppLed.hpp"
#include "AppButton.hpp"

extern "C" void app_main()
{
    app::AppLed led(GPIO_NUM_2);

    auto fn = [&led](bool state)
    { led.set(state); };
    app::AppButton button(GPIO_NUM_10, fn);

    led.init();
    button.init();

    vTaskSuspend(nullptr);
}