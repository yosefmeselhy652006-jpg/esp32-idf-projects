// UART: UART2 يبعت '1' و '0' على TX=GPIO17 ويستقبلها على RX=GPIO16
// لازم سلك بين GPIO17 و GPIO16 (loopback)
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#define UART_PORT UART_NUM_2
#define TX_PIN 17
#define RX_PIN 16
#define BUF_SIZE 256

void app_main(void)
{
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
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, TX_PIN, RX_PIN,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    printf("UART loopback ready\n");

    char bit = '1';
    while (1) {
        uart_write_bytes(UART_PORT, &bit, 1);

        uint8_t rx = 0;
        int n = uart_read_bytes(UART_PORT, &rx, 1, pdMS_TO_TICKS(100));
        if (n == 1) {
            printf("sent over UART, received back: %c\n", rx);
        } else {
            printf("nothing received (check the wire 17 -> 16)\n");
        }
        bit = (bit == '1') ? '0' : '1';
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
