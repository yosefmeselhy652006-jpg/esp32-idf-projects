// GPIO: ESP32 بيطلّع 1 و 0 على الـ LED (GPIO2) كل ثانية
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_GPIO GPIO_NUM_2

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    int level = 0;
    while (1) {
        level = !level;
        gpio_set_level(LED_GPIO, level);
        printf("sent: %d\n", level);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
