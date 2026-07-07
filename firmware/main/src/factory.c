/******************************************************************************
 * @file        factory.c
 * @brief       Factory provisioning, device identity generation, and persistent
 *              configuration storage for LoLWB OKTA-T SE platform.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 *
 * @details
 * This module is responsible for handling factory initialization routines and
 * storing essential configuration parameters permanently in NVS memory.
 * Core functionalities include:
 *
 *  - Generating device model number based on KIT model and EFUSE MAC address
 *  - Creating a unique serial number with a checksum validation digit
 *  - Saving WiFi credentials, network configuration, and firmware metadata
 *  - Storing MQTT broker settings and dynamically generated topics
 *  - Persisting data into ESP32 NVS storage with validation and error handling
 *  - Reporting device identity and configuration information for diagnostics
 *
 * The data stored here is critical for:
 *  - Device provisioning
 *  - Field deployment identification
 *  - Secure connectivity
 *  - Consistent firmware lifecycle management
 *
 * NOTE:
 * Changing the logic in this file may affect factory programming workflow,
 * device traceability, and production behavior — handle with care.
 *
 ******************************************************************************/

#include "commen.h"
#include "config_soc.h"
#include "nvs_data.h"
#include "factory.h"
#include "json.h"

/**
 * @brief Get the device model number based on KIT model and MAC address.
 *
 * @param[out] buffer Pointer to character array to store the model number.
 * @param[in] size   Size of the buffer.
 *
 * @note The model number is composed of KIT_MODEL_NUM + last two MAC bytes.
 */
static void get_model_number(char *buffer, size_t size)
{
    uint8_t mac[6];
    esp_efuse_mac_get_default(mac);
    snprintf(buffer, size, "%s%02X%02X", KIT_MODEL_NUM, mac[4], mac[5]);
}

/**
 * @brief Calculate a check digit for a given string using weighted sum.
 *
 * @param[in] data Null-terminated string for which to calculate the check digit.
 * @return int The calculated check digit (0-9).
 *
 * @note Used for serial number validation.
 */
static int calculate_check_digit(const char *data)
{
    int sum = 0;
    for (size_t i = 0; i < strlen(data); i++)
    {
        int num = data[i] - '0';
        sum += (i % 2 == 0) ? num * 3 : num; 
    }
    int check_digit = (10 - (sum % 10)) % 10;
    return check_digit;
}

/**
 * @brief Generate a unique serial number for the device.
 *
 * @param[out] buffer Pointer to character array to store the serial number.
 * @param[in] size   Size of the buffer.
 *
 * @note Serial number format: 622-<COMPANY_PREFIX>-<MAC_PART>-<CHECK_DIGIT>
 */
static void generate_serial_number(char *buffer, size_t size)
{
    uint8_t mac[6];
    esp_efuse_mac_get_default(mac);

    // Compose core serial part from MAC bytes for uniqueness
    char serial_part[20];
    snprintf(serial_part, sizeof(serial_part), "%02X%02X%02X%02X", mac[5], mac[4], mac[3], mac[2]);

    // Calculate check digit
    int check_digit = calculate_check_digit(serial_part);

    // Final serial number in this format: 622-4000-ABCD-CheckDigit
    snprintf(buffer, size, "622-%s-%s-%d", COMPANY_PREFIX, serial_part, check_digit);
}

/**
 * @brief Generate default MQTT or device topic based on MAC address.
 *
 * @param[in] topic Base topic string, can be NULL.
 * @return char* Pointer to static buffer containing full topic string.
 *
 * @note Returned buffer is static; do not modify or free it.
 */
static char *generate_default_topics(char *topic)
{
    static char buffer[64]; // Correct type: char array to hold your string
    uint8_t mac[6];
    esp_efuse_mac_get_default(mac);
    snprintf(buffer, sizeof(buffer), "okta_t%02X%02X/%s", mac[4], mac[5], topic ? topic : "null");
    return buffer;
}

/**
 * @brief Generate the Wi-Fi MAC address as a human-readable string.
 *
 * @return char* Pointer to static buffer containing MAC address in XX:XX:XX:XX:XX:XX format.
 *
 * @note Returned buffer is static; do not modify or free it.
 */
static char *generate_wifi_mac()
{
    static char buffer[64];
    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(buffer, sizeof(buffer), "%02X:%02X:%02X:%02X:%02X:%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return buffer;
}


void save_kit_data()
{
    nvs_err_t err;
    char buffer[32];

    get_model_number(buffer, sizeof(buffer));
    err = nvs_save_string(NVS_NAME_SPACE, MODEL_NUM_KEY, buffer);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save model Number, error code: %d ", err);
        return;
    }
    memset(buffer, 0, sizeof(buffer));
    //****************************************************************************
    generate_serial_number(buffer, sizeof(buffer));
    err = nvs_save_string(NVS_NAME_SPACE, SERIAL_NUM_KEY, buffer);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save serial Number, error code: %d ", err);
        return;
    }

    //****************************************************************************
    err = nvs_save_string(NVS_NAME_SPACE, FIRMWARE_VERSION_KEY, FIRMWARE_VERSION);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save firmware version, error code: %d ", err);
        return;
    }
    /************************************************************************** */
    err = nvs_save_string(NVS_NAME_SPACE, HARDWARE_VERSION_KEY, HARDWARE_VERSION);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save hardware version, error code: %d ", err);
        return;
    }
    /************************************************************************** */
    err = nvs_save_string(NVS_NAME_SPACE, MANUFACTURER_NAME_KEY, MANUFACTURER_NAME);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save manufacturer name, error code: %d ", err);
        return;
    }
}

void save_wifi_data()
{
    nvs_err_t err;

    err = nvs_save_string(NVS_NAME_SPACE, WIFI_SSID_KEY, WIFI_SSID);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save wifi, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, WIFI_PASS_KEY, WIFI_PASS);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save WIFI PASS, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, WIFI_VERSION_KEY, WIFI_VERSION);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save wifi version, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, WIFI_MAC_KEY, generate_wifi_mac());
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save wifi mac, error code: %d ", err);
        return;
    }
}

void save_mqtt_data()
{
    nvs_err_t err;
    err = nvs_save_string(NVS_NAME_SPACE, MQTT_HOST_KEY, MQTT_HOST);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save mqtt host, error code: %d ", err);
        return;
    }
    err = nvs_save_string(NVS_NAME_SPACE, MQTT_HOST_TYPE_KEY, MQTT_HOST_TYPE);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save mqtt host type, error code: %d ", err);
        return;
    }
    err = nvs_save_uint16(NVS_NAME_SPACE, MQTT_PORT_KEY, MQTT_PORT);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save mqtt port, error code: %d ", err);
        return;
    }
    err = nvs_save_string(NVS_NAME_SPACE, MQTT_CLIENT_ID_KEY, MQTT_CLIENT);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save mqtt client id, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, MQTT_USERNAME_KEY, MQTT_USERNAME);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save mqtt username, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, MQTT_PASS_KEY, MQTT_PASS);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save mqtt password, error code: %d ", err);
        return;
    }
}

void save_topics_data()
{
    nvs_err_t err;
    err = nvs_save_string(NVS_NAME_SPACE, RELAYS_TOPIC_KEY, generate_default_topics(RELAYS_DEFAULT_TOPIC));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save relay topic, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, HUMIDITY_TOPIC_KEY,HUMIDITY_TOPIC_SETTING);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save humidity topic, error code: %d ", err);
        return;
    }

    err = nvs_save_string(NVS_NAME_SPACE, TEMP_TOPIC_KEY, TEMP_TOPIC_SETTING);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to save temp topic, error code: %d ", err);
        return;
    }
}

void Reporting_kit_info()
{
    nvs_err_t err;
    char string_buffer[32];

    err = nvs_restore_string(NVS_NAME_SPACE, MODEL_NUM_KEY, string_buffer, sizeof(string_buffer));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore model number, error code: %d ", err);
        return;
    }
    ESP_LOGI(" ", " ");
    ESP_LOGI("************************ kit NO ", " %s ************************", string_buffer);
    ESP_LOGI(" ", " ");
    /* *************** Reporting the Kit Info ************************** */
    ESP_LOGI("REPORT **(1)**", "************** ( KIT INFO REPORT ) ******************************");
    err = nvs_restore_string(NVS_NAME_SPACE, MODEL_NUM_KEY, string_buffer, sizeof(string_buffer));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore model number, error code: %d ", err);
        return;
    }
    ESP_LOGI("model number     ", "%s", string_buffer);
    err = nvs_restore_string(NVS_NAME_SPACE, SERIAL_NUM_KEY, string_buffer, sizeof(string_buffer));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore serial number, error code: %d ", err);
        return;
    }
    ESP_LOGI("serial number    ", "%s", string_buffer);
    err = nvs_restore_string(NVS_NAME_SPACE, FIRMWARE_VERSION_KEY, string_buffer, sizeof(string_buffer));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore  firmware version, error code: %d ", err);
        return;
    }
    ESP_LOGI("Firmware Version ", "%s", string_buffer);
    err = nvs_restore_string(NVS_NAME_SPACE, HARDWARE_VERSION_KEY, string_buffer, sizeof(string_buffer));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore  HARDWARE VERSION, error code: %d ", err);
        return;
    }
    ESP_LOGI("Hardware Version ", "%s", string_buffer);
    err = nvs_restore_string(NVS_NAME_SPACE, MANUFACTURER_NAME_KEY, string_buffer, sizeof(string_buffer));
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to restore  MANUFACTURER NAME, error code: %d ", err);
        return;
    }
    ESP_LOGI("manufacturer name", "%s", string_buffer);
    ESP_LOGI(" ", " ");
}