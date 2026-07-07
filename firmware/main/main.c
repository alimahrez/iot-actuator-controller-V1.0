/***************************************************************
 *  Main Application File
 *  Platform: ESP32 (ESP-IDF)
 *
 *  Description:
 *  ---------------------------------------------
 *  This firmware implements:
 *   - WiFi STA connection using static IP
 *   - Internet availability validation (Global / Local mode)
 *   - MQTT secure connection + subscriptions
 *   - Relay control (single relay or full group switching)
 *   - DHT temperature / humidity telemetry publishing
 *   - RGB status indication for system states
 *   - Persistent configuration stored in NVS
 *
 *  System Synchronization:
 *  ---------------------------------------------
 *  Application operation depends on
 *      WIFI_CONNECTED_BIT     → WiFi Connected + IP acquired
 *      INTERNET_OK_BIT        → Internet Verified (Global mode)
 *      MQTT_CONNECTED_BIT     → MQTT Broker Connected
 *
 ***************************************************************/
#include "commen.h"
#include "config_soc.h"
#include "nvs_data.h"
#include "wifi.h"
#include "factory.h"
#include "mqtt.h"
#include "json.h"
#include "relay.h"
#include "data_restore.h"
#include "temp_sensor.h"
#include "rgb.h"

/* --------------------------------------------------------------------------------------- */
/* ---------------------------- System Control Defines ----------------------------------- */
/* --------------------------------------------------------------------------------------- */

#define ENABLE_STATE 1
#define TIME_IN_MS_CONSTANT 1000
#define WIFI_CONNECTED_BIT BIT0
#define INTERNET_OK_BIT BIT1
#define MQTT_CONNECTED_BIT BIT2

/* --------------------------------------------------------------------------------------- */
/* ------------------------ Application Event Group Handle ------------------------------- */
/* --------------------------------------------------------------------------------------- */
static EventGroupHandle_t app_event_group;

/* --------------------------------------------------------------------------------------- */
/* --------------------------- Runtime Topic Containers ---------------------------------- */
/* --------------------------------------------------------------------------------------- */
sensor_topic s_topics;
act_topic a_topics;

/****************************************************************
 * @brief Handle incoming MQTT control commands
 *
 * This function validates that the received MQTT message matches
 * the expected relay topic and that command processing is enabled.
 * It extracts:
 *      relayNo → target relay number OR 16 (group control)
 *      state   → desired relay state (ON / OFF)
 *
 * Supported Behavior:
 *      relayNo 1→8  → control individual relay
 *      relayNo 16   → control full relay group
 *
 * Any other number will be logged as invalid input.
 ****************************************************************/
void handle_mqtt_command(const char *expected_topic, bool enable_state)
{
    if ((strncmp(General_event->topic, expected_topic, General_event->topic_len) == 0) && (enable_state == ENABLE_STATE))
    {
        uint32_t relayNumber, relayState;
        ESP_LOGI(MQTT_TAG, "Received message on topic: %.*s", General_event->topic_len, General_event->topic);
        ESP_LOGI(MQTT_TAG, "Message: %.*s", General_event->data_len, General_event->data);

        /* Extract JSON payload fields */
        json_extract_uint32(General_event->data, "relayNo", &relayNumber);
        json_extract_uint32(General_event->data, "state", &relayState);

        /* Individual Relay Control */
        if (relayNumber >= 1 && relayNumber <= 8)
        {
            set_relay((uint8_t)relayNumber, (bool)relayState);
            ESP_LOGI(MQTT_TAG, "Relay %ld is %s", relayNumber, relayState ? "ON" : "OFF");
        }
        else if (relayNumber == 16)
        {
            /* Full Relay Group Control */
            set_relay_group((bool)relayState);
            ESP_LOGI(MQTT_TAG, "All relays set to %s", relayState ? "ON" : "OFF");
        }
        /* Invalid Command Handling */
        else
        {
            ESP_LOGW(MQTT_TAG, "Invalid relay number: %ld", relayNumber);
        }
    }
}

/****************************************************************
 * @brief WiFi Event Handler
 *
 * Handles:
 *  - Disconnection → triggers reconnection & RGB status
 *  - Successful IP acquisition → set WiFi event flag
 ****************************************************************/
static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        RGB_wifi_Disconnected();
        wifi_reconnect();
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ESP_LOGI(WIFI_TAG, "WIFI Connected and got ip");
        xEventGroupSetBits(app_event_group, WIFI_CONNECTED_BIT);
    }
}


/* --------------------------------------------------------------------------------------- */
/* --------------------------- MQTT EVENT CALLBACK HANDLERS ------------------------------ */
/* --------------------------------------------------------------------------------------- */
void mqtt_connect_event()
{
    ESP_LOGI(MQTT_TAG, "connect to mqtt broker");
    xEventGroupSetBits(app_event_group, MQTT_CONNECTED_BIT);
    mqtt_subscribe(a_topics.relay_topic);
    RGB_mqtt_Connected();
}

void mqtt_data_action_event()
{
    ESP_LOGI(MQTT_TAG, "mqtt receive data");
    handle_mqtt_command(a_topics.relay_topic, true);
}

void mqtt_unsubscribed_event()
{
    ESP_LOGI(MQTT_TAG, "mqtt unsubscribed");
}

void mqtt_disconnected_event()
{
    ESP_LOGI(MQTT_TAG, "mqtt disconnected");
    RGB_mqtt_Disconnected();
}


/****************************************************************
 * @brief WiFi Connection Task
 *
 * Restores WiFi credentials from NVS, initializes WiFi,
 * configures STATIC IP, starts station mode and attempts
 * connection.
 *
 * This task executes ONCE and then deletes itself.
 ****************************************************************/
void wifi_connection_task(void *param)
{
    nvs_err_t err;
    char ssid[32];
    char password[32];

    /* Restore WiFi credentials */
    err = nvs_restore_string(NVS_NAME_SPACE, WIFI_SSID_KEY, ssid, sizeof(ssid));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore wifi ssid, error code: %d ", err);
        return;
    }
    err = nvs_restore_string(NVS_NAME_SPACE, WIFI_PASS_KEY, password, sizeof(password));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore wifi ssid, error code: %d ", err);
        return;
    }

    /* Initialize network stack */
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_t *netif = esp_netif_create_default_wifi_sta();

    /* Static IP configuration */
    esp_netif_dhcpc_stop(netif);

    // configure static IP
    esp_netif_ip_info_t ip_info;
    ip_info.ip.addr = ipaddr_addr(STATIC_IP_CONFIG);
    ip_info.netmask.addr = ipaddr_addr(SUBNET_MASK_CONFIG);
    ip_info.gw.addr = ipaddr_addr(GETWAY_IP_CONFIG);

    esp_netif_set_ip_info(netif, &ip_info);

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();

    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    wifi_config_t wifi_config;

    memset(&wifi_config, 0, sizeof(wifi_config_t));
    strncpy((char *)wifi_config.sta.ssid, ssid, sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, password, sizeof(wifi_config.sta.password) - 1);
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &wifi_config);
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_connect());

    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL));

    vTaskDelete(NULL);
}

/****************************************************************
 * @brief Internet Validation Task
 *
 * Waits until WiFi is connected. Then:
 *  - If MQTT mode = GLOBAL → checks real Internet availability
 *  - If MQTT mode = LOCAL  → skips validation
 *
 * Sets INTERNET_OK_BIT accordingly.
 ****************************************************************/
void internet_check_task(void *pvParameters)
{
    EventBits_t bits = xEventGroupWaitBits(app_event_group, WIFI_CONNECTED_BIT, false, true, portMAX_DELAY);
    nvs_err_t err;
    char mqtt_host_type[32];
    if (bits & WIFI_CONNECTED_BIT)
    {
        err = nvs_restore_string(NVS_NAME_SPACE, MQTT_HOST_TYPE_KEY, mqtt_host_type, sizeof(mqtt_host_type));
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore MQTT Host Type, error code: %d ", err);
            return;
        }

        if (!(strcmp(mqtt_host_type, "global")))
        {
            ESP_LOGI(" ********** ", "Checking Internet...");
            if (wifi_is_online())
            {
                xEventGroupSetBits(app_event_group, INTERNET_OK_BIT);
                ESP_LOGI(" ********** ", "Internet OK");
            }
            else
            {
                ESP_LOGW(" ********** ", "No internet");
            }
        }
        else
        {
            xEventGroupSetBits(app_event_group, INTERNET_OK_BIT); // Not needed for local
            ESP_LOGW(" ********** ", "Local Connection");
        }
    }
    vTaskDelete(NULL);
}

/****************************************************************
 * @brief MQTT Initialization Task
 *
 * Waits until internet is verified, restores MQTT configuration
 * parameters from NVS, initializes MQTT client and starts it.
 ****************************************************************/
void mqtt_task(void *pvParameters)
{
    EventBits_t bits = xEventGroupWaitBits(app_event_group, INTERNET_OK_BIT, false, true, portMAX_DELAY);
    nvs_err_t err;
    char mqtt_host[32];
    char mqtt_client_id[32];
    char mqtt_username[32];
    char mqtt_password[32];
    uint16_t mqtt_port;

    if (bits & INTERNET_OK_BIT)
    {
        err = nvs_restore_string(NVS_NAME_SPACE, MQTT_HOST_KEY, mqtt_host, sizeof(mqtt_host));
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore MQTT Hostxxxx, error code: %d ", err);
            return;
        }
        ESP_LOGW("Factory_Init", "%s ", mqtt_host);

        err = nvs_restore_string(NVS_NAME_SPACE, MQTT_CLIENT_ID_KEY, mqtt_client_id, sizeof(mqtt_client_id));
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore MQTT client id, error code: %d ", err);
            return;
        }
        err = nvs_restore_string(NVS_NAME_SPACE, MQTT_USERNAME_KEY, mqtt_username, sizeof(mqtt_username));
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore MQTT user name, error code: %d ", err);
            return;
        }
        err = nvs_restore_string(NVS_NAME_SPACE, MQTT_PASS_KEY, mqtt_password, sizeof(mqtt_password));
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore MQTT pass, error code: %d ", err);
            return;
        }
        err = nvs_restore_uint16(NVS_NAME_SPACE, MQTT_PORT_KEY, &mqtt_port);
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore MQTT port, error code: %d ", err);
            return;
        }
        mqtt_init(mqtt_host, &mqtt_port, mqtt_username, mqtt_password, mqtt_client_id);
        mqtt_start();
    }
    vTaskDelete(NULL);
}

/****************************************************************
 * @brief Telemetry Publishing Task
 *
 * Periodically publishes temperature & humidity readings only
 * when MQTT connection is active.
 ****************************************************************/
void sensor_pub_task(void *pvParameters)
{
    float dht_read;
    while (1)
    {
        if ((xEventGroupGetBits(app_event_group) & MQTT_CONNECTED_BIT))
        {
            dht_read = read_dht_sensor();
            mqtt_publish_float_Msg(s_topics.humidity_topic, get_humidity());
            mqtt_publish_float_Msg(s_topics.temp_topic, get_temperature());
            vTaskDelay(1000 / portTICK_PERIOD_MS);
        }
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

/****************************************************************
 * @brief Application Entry Point
 *
 * System initialization sequence:
 *  1. Initialize NVS
 *  2. If factory mode enabled → perform provisioning and exit
 *  3. Load topics + device information
 *  4. Initialize relay system & RGB
 *  5. Register MQTT event callbacks
 *  6. Create system tasks
 ****************************************************************/
void app_main(void)
{
    esp_err_t ret;
    ret = nvs_init();
    if (ret != ESP_OK)
    {
        ESP_LOGE(MAIN_TAG, "failed to initialize nvs flash, error code: %d ", ret);
        return;
    }

#if FIRST_FACTORY_INIT_ACTIVATION == true
    save_kit_data();
    save_wifi_data();
    save_mqtt_data();
    save_topics_data();
    Reporting_kit_info();
    return;
#endif

    Reporting_kit_info();

    sensors_topics_ret(&s_topics);
    actuators_topics_ret(&a_topics);

    relay_group_init();
    restore_relay_group_status();
    RGB_Init();

    app_event_group = xEventGroupCreate();

    mqtt_connect_callback(mqtt_connect_event);
    mqtt_data_action_callback(mqtt_data_action_event);
    mqtt_unsubscribed_callback(mqtt_unsubscribed_event);
    mqtt_disconnected_callback(mqtt_disconnected_event);

    xTaskCreate(wifi_connection_task, "wifi connection task", 4096, NULL, 5, NULL);
    xTaskCreate(internet_check_task, "internet_check_task", 4096, NULL, 5, NULL);
    xTaskCreate(mqtt_task, "mqtt_task", 4096, NULL, 5, NULL);
    xTaskCreate(sensor_pub_task, "sensor_pub_task", 4096, NULL, 5, NULL);

    return;
}
