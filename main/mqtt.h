#ifndef MQTT_H
#define MQTT_H

#include "mqtt_client.h"

// Cấu hình tài khoản Adafruit IO
#define MQTT_BROKER_URI   "mqtt://io.adafruit.com"
#define AIO_USERNAME      "YOUR_AIO_USERNAME"  // Thay YOUR_AIO_USERNAME bằng tên người dùng Adafruit IO thực tế của bạn
#define AIO_KEY           "YOUR_AIO_KEY_HERE"  // Thay YOUR_AIO_KEY_HERE bằng AIO Key thực tế của bạn

// Tên các feed
#define AIO_FEED_TEMP     AIO_USERNAME "/feeds/temperature"
#define AIO_FEED_HUMID    AIO_USERNAME "/feeds/humidity"
#define AIO_FEED_LED      AIO_USERNAME "/feeds/led-control"

// Prototype các hàm
void mqtt_app_start(void);
void mqtt_publish_data(float temperature, float humidity);

#endif
