/******************************************************************************
 * @file        commen.h
 * @brief       Common Core Definitions & System Utilities Header
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Dec 12, 2024
 * @version     LoLwb v1.0
 *
 * @details
 * This header file provides the core includes, system utilities, and common
 * dependencies required across the LoLwb ESP32 firmware project. It integrates
 * standard C libraries, ESP-IDF system components, FreeRTOS services, BLE
 * NimBLE stack, JSON handling, Wi-Fi / HTTP services, MQTT communication
 * support, UART interfaces, GPIO drivers, ADC services, and LED control APIs.
 *
 * The file acts as a centralized include hub to ensure consistent access to
 * system functions, hardware abstraction layers, networking, storage, security
 * utilities, and device management modules used throughout the firmware.
 *
 ******************************************************************************/
#ifndef COMMON_H
#define COMMON_H



/* STD APIs */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

/* ESP APIs */
#include "esp_log.h"
#include "esp_random.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "sdkconfig.h"
#include "esp_err.h"
#include "esp_chip_info.h"
#include "esp_efuse.h"
#include "esp_mac.h"
#include "esp_spiffs.h"
#include "mbedtls/aes.h"
#include "mbedtls/base64.h"

/* FreeRTOS APIs */
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include "freertos/event_groups.h"

/* NimBLE stack APIs */
#include "host/ble_hs.h"
#include "host/ble_uuid.h"
#include "host/util/util.h"
#include "nimble/ble.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"

/* Json APIs */
#include "cJSON.h"

/*WIFI APIs*/
#include "esp_wifi.h"
#include "esp_http_client.h"
#include "esp_http_server.h"

/* MQTT APIs */
#include "mqtt_client.h" // MQTT client API for ESP-IDF

/* UART APIs */
#include "esp_system.h"
#include "driver/uart.h"
#include "string.h"

/* GPIO APIs */
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_log.h"
#include "rom/ets_sys.h"
#include "driver/ledc.h"

#endif // COMMON_H
