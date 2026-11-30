// UART بين بوردين — Receiver (بورد 2)
// التوصيل: GPIO16 (RX) في البورد دي  ←  من GPIO17 (TX) في البورد التانية، وسلك GND مشترك
// لما يوصله '1' بينوّر الـ LED على GPIO2، ولما يوصله '0' بيطفيه
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"

#define UART_PORT UART_NUM_2
#define RX_PIN    16
#define BUF_SIZE  256
#define LED_GPIO  GPIO_NUM_2

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, 0);

    const uart_config_t cfg = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, BUF_SIZE, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, UART_PIN_NO_CHANGE, RX_PIN,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    printf("UART receiver ready: RX = GPIO%d\n", RX_PIN);

    while (1) {
        uint8_t rx = 0;
        int n = uart_read_bytes(UART_PORT, &rx, 1, pdMS_TO_TICKS(1500));
        if (n == 1) {
            int level = (rx == '1') ? 1 : 0;
            gpio_set_level(LED_GPIO, level);
            printf("received: %c -> LED %s\n", rx, level ? "ON" : "OFF");
        } else {
            printf("nothing received (check TX GPIO17 -> RX GPIO16 and the GND wire)\n");
        }
    }
}
