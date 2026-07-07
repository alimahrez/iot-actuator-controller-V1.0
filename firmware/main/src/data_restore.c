/******************************************************************************
 * @file        data_restore.c
 * @brief       Functions to restore sensor and actuator topic configuration
 *              from NVS persistent storage for LoLWB OKTA-T platform.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 *
 * @details
 * This module handles restoration of topics for sensors and actuators from
 * non-volatile storage (NVS). These topics are used for MQTT communication
 * to ensure the device can publish sensor data and subscribe to actuator commands.
 ******************************************************************************/

#include "commen.h"
#include "config_soc.h"
#include "nvs_data.h"
#include "data_restore.h"

void actuators_topics_ret(act_topic *topic)
{
    nvs_err_t err;

    err = nvs_restore_string(NVS_NAME_SPACE, RELAYS_TOPIC_KEY, topic->relay_topic, sizeof(topic->relay_topic));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore temp topic , error code: %d ", err);
        return;
    }
}

void sensors_topics_ret(sensor_topic *topic)
{
    nvs_err_t err;

    err = nvs_restore_string(NVS_NAME_SPACE, TEMP_TOPIC_KEY, topic->temp_topic, sizeof(topic->temp_topic));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore temp topic , error code: %d ", err);
        return;
    }
    ESP_LOGW("******************", "%s ", topic->temp_topic);

    err = nvs_restore_string(NVS_NAME_SPACE, HUMIDITY_TOPIC_KEY, topic->humidity_topic, sizeof(topic->humidity_topic));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore humidity topic , error code: %d ", err);
        return;
    }
    ESP_LOGW("******************", "%s ", topic->temp_topic);
}

