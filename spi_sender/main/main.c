// SPI بين بوردين — Sender (بورد 1 = Master)
// التوصيل: MOSI = GPIO23 ↔ MOSI ، SCK = GPIO18 ↔ SCK ، CS = GPIO5 ↔ CS ، وسلك GND مشترك
// بيبعت البايت 0x01 ثم 0x00 كل ثانية
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"

#define PIN_MOSI 23
#define PIN_SCK  18
#define PIN_CS   5

void app_main(void)
{
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = PIN_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = PIN_SCK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_DISABLED));

    spi_device_interface_config_t dev_cfg = {
        .clock_speed_hz = 1000000,
        .mode = 0,
        .spics_io_num = PIN_CS,
        .queue_size = 1,
    };
    spi_device_handle_t dev;
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &dev_cfg, &dev));

    printf("SPI sender ready: MOSI GPIO%d, SCK GPIO%d, CS GPIO%d\n",
           PIN_MOSI, PIN_SCK, PIN_CS);

    uint8_t value = 0x01;
    while (1) {
        spi_transaction_t t;
        memset(&t, 0, sizeof(t));
        t.length = 8;            // 8 bits
        t.tx_buffer = &value;
        ESP_ERROR_CHECK(spi_device_transmit(dev, &t));
        printf("sent over SPI: 0x%02X\n", value);
        value = value ? 0x00 : 0x01;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
