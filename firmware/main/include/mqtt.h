/******************************************************************************
 * @file        mqtt.h
 * @brief       MQTT client interface for LoLWB OKTA-T platform (ESP-IDF)
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Dec 12, 2024
 * @version     v2.0
 *
 * @details
 * Provides functions to initialize, configure, start, stop, and publish/subscribe
 * via MQTT broker. Supports event callbacks for connection, data reception,
 * unsubscription, and disconnection.
 ******************************************************************************/

#ifndef MQTT_H
#define MQTT_H

/* MQTT client handle and general event handle */
extern esp_mqtt_client_handle_t client;
extern esp_mqtt_event_handle_t General_event;

/**
 * @brief Set the callback function for MQTT connection established event
 * @param Callback Function pointer to be called on connection
 */
void mqtt_connect_callback(void (*Callback)(void));

/**
 * @brief Set the callback function for MQTT data reception event
 * @param Callback Function pointer to be called when data is received
 */
void mqtt_data_action_callback(void (*Callback)(void));

/**
 * @brief Set the callback function for MQTT topic unsubscription event
 * @param callback Function pointer to be called when unsubscribed
 */
void mqtt_unsubscribed_callback(void (*callback)(void));

/**
 * @brief Set the callback function for MQTT disconnection event
 * @param callback Function pointer to be called on disconnection
 */
void mqtt_disconnected_callback(void (*callback)(void));

/**
 * @brief Initialize MQTT client and configure broker, port, credentials, and client ID
 * @param MQTT_Saved_Broker Broker URI (e.g., "mqtt://example.com")
 * @param MQTT_Saved_Port Pointer to the broker port
 * @param MQTT_Username MQTT username for authentication
 * @param MQTT_Saved_Password MQTT password for authentication
 * @param MQTT_Client_ID MQTT client identifier
 */
void mqtt_init(char *MQTT_Saved_Broker, uint16_t *MQTT_Saved_Port, char *MQTT_Username, char *MQTT_Saved_Password, char *MQTT_Client_ID);

/**
 * @brief Start the MQTT client
 */
void mqtt_start(void);

/**
 * @brief Stop and restart the MQTT client
 */
void mqtt_restart(void);

/**
 * @brief Stop and destroy the MQTT client
 */
void mqtt_stop(void);

/**
 * @brief Update MQTT client credentials and reconnect
 * @param MQTT_Saved_Broker Broker URI
 * @param MQTT_Saved_Port Pointer to broker port
 * @param MQTT_Username Username
 * @param MQTT_Saved_Password Password
 * @param MQTT_Client_ID Client ID
 * @return esp_err_t ESP-IDF error code
 */
esp_err_t mqtt_update_credentials(char *MQTT_Saved_Broker, uint16_t *MQTT_Saved_Port, char *MQTT_Username, char *MQTT_Saved_Password, char *MQTT_Client_ID);

/**
 * @brief Publish a float message to a specific MQTT topic
 * @param topic_Name Name of the topic
 * @param msg Float value to publish
 */
void mqtt_publish_float_Msg(char *topic_Name, float msg);

/**
 * @brief Publish a string message to a specific MQTT topic
 * @param topic_Name Name of the topic
 * @param msg String message to publish
 */
void mqtt_publish_string_Msg(char *topic_Name, char *msg);

/**
 * @brief Subscribe to an MQTT topic
 * @param topic_Name Name of the topic to subscribe
 */
void mqtt_subscribe(char *topic_Name);

#endif // MQTT_H
