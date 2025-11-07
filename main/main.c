#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "dht11.h"
#include "wifi.h"
#include "mqtt.h"

static const char *TAG = "MAIN_APP";

void app_main(void)
{
    // --- Khởi tạo NVS ---
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);
    ESP_LOGI(TAG, "NVS initialized");

    // --- Khởi tạo Wi-Fi ---
    wifi_init_sta();
    ESP_LOGI(TAG, "Wi-Fi initialized");

    // --- Khởi tạo MQTT ---
    mqtt_app_start();
    ESP_LOGI(TAG, "MQTT initialized");

    // --- Tạo task đọc DHT11 ---
    xTaskCreate(dht11_task, "dht11_task", 2048, NULL, 5, NULL);

    // --- Task chính chỉ in ra log hệ thống ---
    while (1) {
        ESP_LOGI(TAG, "Main loop running... (Temperature = %.1f°C | Humidity = %.1f%%)", temperature, humidity);
        mqtt_publish_data(temperature, humidity);
        vTaskDelay(pdMS_TO_TICKS(10000)); // Gửi dữ liệu mỗi 10 giây
    }
}
