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

#include "commen.h"
#include "config_soc.h"
#include "mqtt.h"

esp_mqtt_client_handle_t client;       // MQTT client handle
esp_mqtt_event_handle_t General_event; // General MQTT event handle

/// Callback function pointers for MQTT events
void static (*Connected_CallBack)(void);    // Called when MQTT connection is established
void static (*Data_Callback)(void);         // Called when MQTT data is received
void static (*Unsubscribe_callback)(void);  // Called when unsubscribed from a topic
void static (*Disconnected_callback)(void); // Called when MQTT connection is disconnected



/**
 * @brief Set the callback for MQTT connection established event
 * @param Callback Function pointer for the event
 */
void mqtt_connect_callback(void (*Callback)(void))
{
    Connected_CallBack = Callback;
}

/**
 * @brief Set the callback for MQTT data reception event
 * @param Callback Function pointer for the event
 */
void mqtt_data_action_callback(void (*Callback)(void))
{
    Data_Callback = Callback;
}

/**
 * @brief Set the callback for MQTT topic unsubscription event
 * @param callback Function pointer for the event
 */
void mqtt_unsubscribed_callback(void (*callback)(void))
{
    Unsubscribe_callback = callback;
}

/**
 * @brief Set the callback for MQTT disconnection event
 * @param callback Function pointer for the event
 */
void mqtt_disconnected_callback(void (*callback)(void))
{
    Disconnected_callback = callback;
}

/**
 * @brief MQTT event handler to process events and invoke appropriate callbacks
 * @param handler_args Arguments for the handler
 * @param base Event base
 * @param event_id ID of the event
 * @param event_data Data related to the event
 */
static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;
    General_event = event_data; // Store the general event for potential use
    switch (event_id)
    {
    case MQTT_EVENT_CONNECTED: // MQTT connection established
        Connected_CallBack();  // Invoke the connection callback
        break;

    case MQTT_EVENT_DATA: // MQTT data received
        Data_Callback();  // Invoke the data callback
        break;

    case MQTT_EVENT_UNSUBSCRIBED: // MQTT topic unsubscription
        Unsubscribe_callback();   // Invoke the unsubscription callback
        break;

    case MQTT_EVENT_DISCONNECTED: // MQTT connection disconnected
        Disconnected_callback();  // Invoke the disconnection callback
        break;

    default: // Any other MQTT event
        break;
    }
}

/**
 * @brief Connect to an MQTT broker with specified parameters
 * @param MQTT_Saved_Broker Broker URI (e.g., "mqtt://example.com")
 * @param MQTT_Saved_Port Pointer to the port number
 * @param MQTT_Username Username for authentication
 * @param MQTT_Saved_Password Password for authentication
 */
void mqtt_init(char *MQTT_Saved_Broker, uint16_t *MQTT_Saved_Port, char *MQTT_Username, char *MQTT_Saved_Password, char *MQTT_Client_ID)
{
    // MQTT configuration struct with broker URI, port, and credentials
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker = {
            .address = {
                .uri = MQTT_Saved_Broker ? MQTT_Saved_Broker : NULL,    // MQTT broker URI
                .port = *(MQTT_Saved_Port) ? *(MQTT_Saved_Port) : 1883, // MQTT broker port
            }},
        .credentials = {.client_id = MQTT_Client_ID ? MQTT_Client_ID : NULL,
                        .username = MQTT_Username ? MQTT_Username : NULL, // MQTT username
                        .authentication = {
                            .password = MQTT_Saved_Password ? MQTT_Saved_Password : NULL, // MQTT password
                        }},
        .session = {.keepalive = 30},
    };
    client = esp_mqtt_client_init(&mqtt_cfg); // Initialize MQTT client
    if (client == NULL)
    {
        ESP_LOGE(MQTT_TAG, "Failed to initialize MQTT client");
        return;
    }
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL); // Register event handler
}

void mqtt_start()
{
    esp_mqtt_client_start(client); // Start the MQTT client
}

void mqtt_restart()
{
    esp_err_t err;

    // Stop the MQTT client
    err = esp_mqtt_client_stop(client);
    if (err != ESP_OK)
    {
        ESP_LOGE("MQTT", "Failed to stop MQTT client: %s", esp_err_to_name(err));
    }
    vTaskDelay(pdMS_TO_TICKS(1000)); // Wait 1 second

    // Start the MQTT client again
    err = esp_mqtt_client_start(client);
    if (err != ESP_OK)
    {
        ESP_LOGE("MQTT", "Failed to restart MQTT client: %s", esp_err_to_name(err));
    }
    else
    {
        ESP_LOGI("MQTT", "MQTT restarted successfully!");
    }
}

void mqtt_stop()
{
    if (client)
    {
        ESP_LOGI(MQTT_TAG, "Stopping MQTT...");
        esp_mqtt_client_stop(client);
        esp_mqtt_client_destroy(client); // Free resources
        client = NULL;
    }
}

esp_err_t mqtt_update_credentials(char *MQTT_Saved_Broker, uint16_t *MQTT_Saved_Port, char *MQTT_Username, char *MQTT_Saved_Password, char *MQTT_Client_ID)
{
    esp_err_t mqtt_error;
    // MQTT configuration struct with broker URI, port, and credentials
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker = {
            .address = {
                .uri = MQTT_Saved_Broker ? MQTT_Saved_Broker : NULL,    // MQTT broker URI
                .port = *(MQTT_Saved_Port) ? *(MQTT_Saved_Port) : 1883, // MQTT broker port
            }},
        .credentials = {.client_id = MQTT_Client_ID ? MQTT_Client_ID : NULL,
                        .username = MQTT_Username ? MQTT_Username : NULL, // MQTT username
                        .authentication = {
                            .password = MQTT_Saved_Password ? MQTT_Saved_Password : NULL, // MQTT password
                        }},
    };
    client = esp_mqtt_client_init(&mqtt_cfg); // Initialize MQTT client
    if (client == NULL)
    {
        ESP_LOGE(MQTT_TAG, "Failed to initialize MQTT client");
        return 3;
    }
    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL); // Register event handler
    mqtt_error = esp_mqtt_client_start(client);                                         // Start the MQTT client
    return mqtt_error;
}

/**
 * @brief Publish a message to a specific MQTT topic
 * @param topic_Name Name of the topic
 * @param msg Message to publish
 * @param durationTime_InSec Delay after publishing (in seconds)
 */
void mqtt_publish_float_Msg(char *topic_Name, float msg)
{
    char msgBuffer[32];                                  // Buffer to store the float as a string
    snprintf(msgBuffer, sizeof(msgBuffer), "%.2f", msg); // Convert float to string with 2 decimal points

    esp_mqtt_client_publish(client, topic_Name, msgBuffer, 0, 1, 0); // Publish the string message to the topic
}

void mqtt_publish_string_Msg(char *topic_Name, char *msg)
{
    esp_mqtt_client_publish(client, topic_Name, msg, 0, 1, 0); // Publish the string message to the topic
}

/**
 * @brief Subscribe to an MQTT topic
 * @param topic_Name Name of the topic to subscribe to
 */
void mqtt_subscribe(char *topic_Name)
{
    esp_mqtt_client_subscribe(client, topic_Name, 0);          // Subscribe to the topic
    ESP_LOGI(MQTT_TAG, "Subscribed to topic: %s", topic_Name); // Log the subscription
}