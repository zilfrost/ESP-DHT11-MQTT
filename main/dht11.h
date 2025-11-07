#ifndef __DHT11_TASK_H__
#define __DHT11_TASK_H__

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "esp_log.h"
#include <stdio.h>
#include <string.h>

#define DHT_LOG_TAG "DHT11"
#define DHT11_GPIO GPIO_NUM_4
#define DHT_START_SIGNAL_DURATION 18000
#define DHT_RESPONSE_WAIT_TIME 80
#define DHT_BIT_HIGH_THRESHOLD 40
#define DHT_TIMEOUT_US 60
#define DHT_DATA_BITS 40
#define DHT_BYTES 5
#define DHT11_READ_DELAY 2000 

extern float temperature;
extern float humidity;

void dht11_task(void *pvParameters);

#endif 