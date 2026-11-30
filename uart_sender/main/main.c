// UART بين بوردين — Sender (بورد 1)
// التوصيل: GPIO17 (TX) في البورد دي  →  GPIO16 (RX) في البورد التانية، وسلك GND مشترك بين البوردين
// بيبعت الحرف '1' ثم '0' كل ثانية
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#define UART_PORT UART_NUM_2
#define TX_PIN    17
#define BUF_SIZE  256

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
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, TX_PIN, UART_PIN_NO_CHANGE,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
    printf("UART sender ready: TX = GPIO%d\n", TX_PIN);

    char bit = '1';
    while (1) {
        uart_write_bytes(UART_PORT, &bit, 1);
        printf("sent: %c\n", bit);
        bit = (bit == '1') ? '0' : '1';
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
