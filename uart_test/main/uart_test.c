#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#define IS_SENDER 1   // 1 = board A (sends)  |  0 = board B (replies)

#define LINK_UART UART_NUM_2
#define TX_PIN    17
#define RX_PIN    16
#define BUF_SIZE  128

void app_main(void)
{
    uart_config_t cfg = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    uart_driver_install(LINK_UART, BUF_SIZE * 2, 0, 0, NULL, 0);
    uart_param_config(LINK_UART, &cfg);
    uart_set_pin(LINK_UART, TX_PIN, RX_PIN,
                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    uint8_t data[BUF_SIZE];

    while (1) {
#if IS_SENDER
        const char *msg = "PING\n";
        uart_write_bytes(LINK_UART, msg, strlen(msg));
        printf("Sent: PING\n");

        int len = uart_read_bytes(LINK_UART, data, BUF_SIZE - 1,
                                  pdMS_TO_TICKS(1000));
        if (len > 0) {
            data[len] = 0;
            printf("Received: %s", (char *)data);
        } else {
            printf("No reply\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
#else
        int len = uart_read_bytes(LINK_UART, data, BUF_SIZE - 1,
                                  pdMS_TO_TICKS(1000));
        if (len > 0) {
            data[len] = 0;
            printf("Received: %s", (char *)data);
            const char *reply = "PONG\n";
            uart_write_bytes(LINK_UART, reply, strlen(reply));
            printf("Sent: PONG\n");
        }
#endif
    }
}
