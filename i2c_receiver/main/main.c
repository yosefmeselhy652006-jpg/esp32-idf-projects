// I2C بين بوردين — Receiver (بورد 2 = Slave) عنوان 0x08
// التوصيل: SDA = GPIO21 ↔ SDA في البورد التانية ، SCL = GPIO22 ↔ SCL ، وسلك GND مشترك
// بيستقبل 0x01 / 0x00 من البورد التانية (Master) وينوّر الـ LED على GPIO2
#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_slave.h"
#include "driver/gpio.h"
#include "esp_idf_version.h"

#define SDA_PIN    21
#define SCL_PIN    22
#define SLAVE_ADDR 0x08
#define LED_GPIO   GPIO_NUM_2

static volatile int      s_bit = -1;
static volatile uint32_t s_count = 0;

static bool IRAM_ATTR on_i2c_receive(i2c_slave_dev_handle_t slave,
                                     const i2c_slave_rx_done_event_data_t *evt,
                                     void *arg)
{
    if (evt && evt->buffer) {
        s_bit = (evt->buffer[0] != 0) ? 1 : 0;
        s_count++;
    }
    return false;
}

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, 0);

    i2c_slave_config_t cfg = { 0 };
    cfg.i2c_port = I2C_NUM_0;
    cfg.sda_io_num = SDA_PIN;
    cfg.scl_io_num = SCL_PIN;
    cfg.clk_source = I2C_CLK_SRC_DEFAULT;
    cfg.send_buf_depth = 128;
    cfg.slave_addr = SLAVE_ADDR;
    cfg.addr_bit_len = I2C_ADDR_BIT_LEN_7;
    cfg.intr_priority = 0;
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 5, 0)
    cfg.receive_buf_depth = 128;
    cfg.flags.enable_internal_pullup = true;
#endif

    i2c_slave_dev_handle_t slave;
    ESP_ERROR_CHECK(i2c_new_slave_device(&cfg, &slave));

    i2c_slave_event_callbacks_t cbs = { 0 };
    // أسماء الـ callback اتغيرت في ESP-IDF 6، والـ #if دي تخلي الكود يبني على النسختين
#if ESP_IDF_VERSION < ESP_IDF_VERSION_VAL(6, 0, 0) && !CONFIG_I2C_ENABLE_SLAVE_DRIVER_VERSION_2
    cbs.on_recv_done = on_i2c_receive;
#else
    cbs.on_receive = on_i2c_receive;
#endif
    ESP_ERROR_CHECK(i2c_slave_register_event_callbacks(slave, &cbs, NULL));

    printf("I2C receiver ready: slave 0x%02X, SDA GPIO%d, SCL GPIO%d\n",
           SLAVE_ADDR, SDA_PIN, SCL_PIN);

    uint32_t shown = 0;
    while (1) {
        if (s_count != shown) {
            shown = s_count;
            int bit = s_bit;
            gpio_set_level(LED_GPIO, bit);
            printf("received over I2C: %d -> LED %s\n", bit, bit ? "ON" : "OFF");
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
