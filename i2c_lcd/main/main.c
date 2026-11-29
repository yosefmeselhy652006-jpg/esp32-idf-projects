// I2C: ESP32 (master) يكتب Bit: 1 / Bit: 0 على شاشة LCD1602 بمحوّل I2C (PCF8574) عنوان 0x27
// SDA = GPIO21 ، SCL = GPIO22
#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"

#define SDA_PIN 21
#define SCL_PIN 22
#define LCD_ADDR 0x27

// أرجل الـ PCF8574: P0=RS  P1=RW  P2=E  P3=Backlight  P4..P7=D4..D7
#define LCD_RS 0x01
#define LCD_EN 0x04
#define LCD_BL 0x08

static i2c_master_dev_handle_t lcd;

static void pcf_write(uint8_t v)
{
    ESP_ERROR_CHECK(i2c_master_transmit(lcd, &v, 1, 100));
}

static void lcd_nibble(uint8_t nib, uint8_t rs)
{
    uint8_t d = (uint8_t)((nib << 4) | LCD_BL | rs);
    pcf_write(d | LCD_EN);
    vTaskDelay(pdMS_TO_TICKS(1));
    pcf_write(d);
    vTaskDelay(pdMS_TO_TICKS(1));
}

static void lcd_byte(uint8_t b, uint8_t rs)
{
    lcd_nibble(b >> 4, rs);
    lcd_nibble(b & 0x0F, rs);
}

static void lcd_init(void)
{
    vTaskDelay(pdMS_TO_TICKS(50));
    lcd_nibble(0x3, 0); vTaskDelay(pdMS_TO_TICKS(5));
    lcd_nibble(0x3, 0); vTaskDelay(pdMS_TO_TICKS(5));
    lcd_nibble(0x3, 0); vTaskDelay(pdMS_TO_TICKS(5));
    lcd_nibble(0x2, 0);              // 4-bit mode
    lcd_byte(0x28, 0);               // 2 lines, 5x8
    lcd_byte(0x0C, 0);               // display on
    lcd_byte(0x06, 0);               // entry mode
    lcd_byte(0x01, 0);               // clear
    vTaskDelay(pdMS_TO_TICKS(5));
}

static void lcd_print(const char *s)
{
    while (*s) lcd_byte((uint8_t)*s++, LCD_RS);
}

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
        .device_address = LCD_ADDR,
        .scl_speed_hz = 100000,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_cfg, &lcd));

    lcd_init();
    printf("I2C ready, LCD at 0x%02X\n", LCD_ADDR);

    int bit = 1;
    while (1) {
        lcd_byte(0x01, 0);                 // clear
        vTaskDelay(pdMS_TO_TICKS(5));
        lcd_print(bit ? "Bit: 1" : "Bit: 0");
        printf("sent over I2C: %d\n", bit);
        bit = !bit;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
