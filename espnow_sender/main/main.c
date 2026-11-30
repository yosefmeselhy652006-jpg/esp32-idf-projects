// ESP-NOW بين بوردين — Sender (بورد 1)
// 1) شغّل espnow_receiver على البورد التانية، وهيطبع عنوان MAC بتاعه
// 2) اكتب العنوان ده في peer_mac تحت (6 بايت)
// البورد دي بتبعت 1 ثم 0 كل ثانية
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "esp_now.h"

// ← غيّر الأرقام دي بعنوان MAC بتاع البورد التانية
static uint8_t peer_mac[6] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

void app_main(void)
{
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

    esp_now_peer_info_t peer;
    memset(&peer, 0, sizeof(peer));
    memcpy(peer.peer_addr, peer_mac, 6);
    peer.channel = 1;
    peer.ifidx = WIFI_IF_STA;
    peer.encrypt = false;
    esp_err_t add = esp_now_add_peer(&peer);
    printf("ESP-NOW sender ready (add peer: %s)\n", esp_err_to_name(add));
    if (add != ESP_OK) {
        printf("check peer_mac - it must be the MAC printed by the receiver board\n");
    }

    uint8_t value = 1;
    while (1) {
        esp_err_t r = esp_now_send(peer_mac, &value, sizeof(value));
        printf("sent: %d (%s)\n", value, esp_err_to_name(r));
        value = value ? 0 : 1;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
