// I2C بين بوردين — Sender (بورد 1 = Master)
// التوصيل: SDA = GPIO21 ↔ SDA في البورد التانية ، SCL = GPIO22 ↔ SCL ، وسلك GND مشترك
// بيبعت البايت 0x01 ثم 0x00 كل ثانية للـ slave اللي عنوانه 0x08
#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"

#define SDA_PIN    21
#define SCL_PIN    22
#define SLAVE_ADDR 0x08

void app_main(void)
{
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = SDA_PIN,
        .scl_io_num = SCL_PIN,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SLAVE_ADDR,
        .scl_speed_hz = 100000,
    };
    i2c_master_dev_handle_t dev;
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_cfg, &dev));

    printf("I2C sender ready: master, slave 0x%02X, SDA GPIO%d, SCL GPIO%d\n",
           SLAVE_ADDR, SDA_PIN, SCL_PIN);

    uint8_t value = 0x01;
    while (1) {
        esp_err_t r = i2c_master_transmit(dev, &value, 1, 100);
        if (r == ESP_OK) {
            printf("sent over I2C: %d\n", value);
        } else {
            printf("send failed (%s) - check SDA GPIO21 / SCL GPIO22 and the GND wire\n",
                   esp_err_to_name(r));
        }
        value = value ? 0x00 : 0x01;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
