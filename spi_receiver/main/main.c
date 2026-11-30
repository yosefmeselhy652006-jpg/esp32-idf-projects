// SPI بين بوردين — Receiver (بورد 2 = Slave)
// التوصيل: MOSI = GPIO23 ↔ MOSI ، SCK = GPIO18 ↔ SCK ، CS = GPIO5 ↔ CS ، وسلك GND مشترك
// بيستقبل البايت من البورد التانية (Master) وينوّر الـ LED على GPIO2 لو البت الأول = 1
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_slave.h"
#include "driver/gpio.h"
#include "esp_attr.h"

#define PIN_MOSI 23
#define PIN_SCK  18
#define PIN_CS   5
#define LED_GPIO GPIO_NUM_2

WORD_ALIGNED_ATTR static uint8_t rx_buf[4];

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, 0);

    spi_bus_config_t bus_cfg = {
        .mosi_io_num = PIN_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_SCK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 32,
    };
    spi_slave_interface_config_t slv_cfg = {
        .spics_io_num = PIN_CS,
        .flags = 0,
        .queue_size = 3,
        .mode = 0,
    };
    ESP_ERROR_CHECK(spi_slave_initialize(SPI2_HOST, &bus_cfg, &slv_cfg, SPI_DMA_DISABLED));

    printf("SPI receiver ready: MOSI GPIO%d, SCK GPIO%d, CS GPIO%d\n",
           PIN_MOSI, PIN_SCK, PIN_CS);

    while (1) {
        memset(rx_buf, 0, sizeof(rx_buf));
        spi_slave_transaction_t t;
        memset(&t, 0, sizeof(t));
        t.length = 8;            // 8 bits
        t.rx_buffer = rx_buf;

        esp_err_t r = spi_slave_transmit(SPI2_HOST, &t, pdMS_TO_TICKS(2000));
        if (r == ESP_OK && t.trans_len >= 8) {
            int bit = (rx_buf[0] & 0x01) ? 1 : 0;
            gpio_set_level(LED_GPIO, bit);
            printf("received over SPI: 0x%02X -> LED %s\n", rx_buf[0], bit ? "ON" : "OFF");
        } else {
            printf("nothing received (check MOSI/SCK/CS wires and the GND wire)\n");
        }
    }
}
