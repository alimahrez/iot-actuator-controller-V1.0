/******************************************************************************
 * @file        data_restore.h
 * @brief       Header for restoring sensor and actuator topics from NVS storage
 *              on LoLWB OKTA-T platform.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 *
 * @details
 * This header declares structures and functions used to restore MQTT topics
 * for sensors (temperature, humidity) and actuators (relays) from persistent
 * NVS storage. Restored topics are used for publishing sensor data and
 * subscribing to actuator commands.
 ******************************************************************************/

#ifndef DATA_RESTORE_H
#define DATA_RESTORE_H

/**
 * @struct sensor_topic
 * @brief Stores MQTT topics for sensor data.
 *
 * @details Contains the temperature and humidity topics used for publishing
 *          sensor readings.
 */
typedef struct topics
{
    char temp_topic[32];
    char humidity_topic[32];
} sensor_topic;

/**
 * @struct act_topic
 * @brief Stores MQTT topic for actuators.
 *
 * @details Contains the relay topic used for subscribing to actuator commands.
 */
typedef struct actuaors_topics
{
    char relay_topic[32];
} act_topic;

/**
 * @brief Restore actuator topics from NVS storage.
 *
 * @param[out] topic Pointer to act_topic structure where the relay topic will be stored.
 *
 * @note Logs an error if the topic cannot be restored from NVS.
 */
void actuators_topics_ret(act_topic *topic);

/**
 * @brief Restore sensor topics (temperature and humidity) from NVS storage.
 *
 * @param[out] topic Pointer to sensor_topic structure where topics will be stored.
 *
 * @note Logs an error if any topic cannot be restored from NVS.
 */
void sensors_topics_ret(sensor_topic *topic);

#endif // DATA_RESTORE_H
