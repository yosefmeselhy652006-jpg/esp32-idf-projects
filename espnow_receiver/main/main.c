// ESP-NOW بين بوردين — Receiver (بورد 2)
// بيطبع عنوان MAC بتاعه في الـ Serial — خد العنوان ده وحطه في peer_mac في espnow_sender
// لما يوصله 1 بينوّر الـ LED على GPIO2، ولما يوصله 0 بيطفيه
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_now.h"
#include "driver/gpio.h"

#define LED_GPIO GPIO_NUM_2

static volatile int      s_bit = -1;
static volatile uint32_t s_count = 0;

static void on_espnow_recv(const esp_now_recv_info_t *info, const uint8_t *data, int len)
{
    if (data && len >= 1) {
        s_bit = (data[0] != 0) ? 1 : 0;
        s_count++;
    }
}

void app_main(void)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_level(LED_GPIO, 0);

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE));

    ESP_ERROR_CHECK(esp_now_init());
    ESP_ERROR_CHECK(esp_now_register_recv_cb(on_espnow_recv));

    uint8_t mac[6] = {0};
    ESP_ERROR_CHECK(esp_wifi_get_mac(WIFI_IF_STA, mac));
    printf("\n=== ESP-NOW receiver ready ===\n");
    printf("My MAC address: %02X:%02X:%02X:%02X:%02X:%02X\n",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    printf("Put this MAC in peer_mac inside espnow_sender/main/main.c\n\n");

    uint32_t shown = 0;
    while (1) {
        if (s_count != shown) {
            shown = s_count;
            int bit = s_bit;
            gpio_set_level(LED_GPIO, bit);
            printf("received over ESP-NOW: %d -> LED %s\n", bit, bit ? "ON" : "OFF");
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
