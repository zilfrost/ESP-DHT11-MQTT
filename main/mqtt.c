#include "mqtt.h"
#include "esp_log.h"
#include "string.h"

static const char *TAG = "MQTT";
static esp_mqtt_client_handle_t client = NULL;

// Xử lý các sự kiện MQTT
static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    switch ((esp_mqtt_event_id_t)event_id) {
        case MQTT_EVENT_CONNECTED:
            ESP_LOGI(TAG, "Connected to Adafruit IO");
            // Đăng ký feed LED để nhận điều khiển từ Dashboard
            esp_mqtt_client_subscribe(client, AIO_FEED_LED, 0);
            break;

        case MQTT_EVENT_DISCONNECTED:
            ESP_LOGW(TAG, "Disconnected from Adafruit IO");
            break;

        case MQTT_EVENT_PUBLISHED:
            ESP_LOGI(TAG, "Data published successfully");
            break;

        case MQTT_EVENT_DATA:
            ESP_LOGI(TAG, "Data received:");
            printf("Topic: %.*s\n", event->topic_len, event->topic);
            printf("Data : %.*s\n", event->data_len, event->data);

            // Nếu nhận feed điều khiển LED
            if (strncmp(event->topic, AIO_FEED_LED, event->topic_len) == 0) {
                if (strncmp(event->data, "1", event->data_len) == 0) {
                    ESP_LOGI(TAG, "LED ON command received");
                    // TODO: bật LED thật (GPIO)
                } else {
                    ESP_LOGI(TAG, "LED OFF command received");
                    // TODO: tắt LED thật (GPIO)
                }
            }
            break;

        default:
            break;
    }
}

// Hàm khởi tạo và kết nối MQTT
void mqtt_app_start(void)
{
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = MQTT_BROKER_URI,
        .credentials.username = AIO_USERNAME,
        .credentials.authentication.password = AIO_KEY,
    };

    client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(client);

    ESP_LOGI(TAG, "MQTT client started");
}

// Hàm gửi dữ liệu cảm biến
void mqtt_publish_data(float temperature, float humidity)
{
    if (client == NULL) {
        ESP_LOGE(TAG, "MQTT client not started yet!");
        return;
    }

    char temp_str[16];
    char hum_str[16];
    sprintf(temp_str, "%.2f", temperature);
    sprintf(hum_str, "%.2f", humidity);

    esp_mqtt_client_publish(client, AIO_FEED_TEMP, temp_str, 0, 1, 0);
    esp_mqtt_client_publish(client, AIO_FEED_HUMID, hum_str, 0, 1, 0);

    ESP_LOGI(TAG, "Sent temp: %s°C | hum: %s%%", temp_str, hum_str);
}
