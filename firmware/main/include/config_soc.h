/******************************************************************************
 * @file        config_stack.h
 * @brief       Central configuration header for OKTA-T SE (LoLWB Firmware)
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 *
 * @details
 * This header defines all essential system configuration parameters used by
 * the firmware including:
 *
 *  - Kit identity and manufacturing information
 *  - Firmware mode (factory provisioning vs. normal operation)
 *  - Network configuration (Static IP / WiFi credentials)
 *  - MQTT broker settings, authentication, and publishing topics
 *  - GPIO mapping for relays, sensors, and hardware interfaces
 *  - NVS storage keys used for persistent configuration management
 *  - Runtime behavior flags and development-related options
 *
 * The definitions in this file directly control device behavior, provisioning,
 * connectivity, feature enablement, and compatibility with deployed hardware.
 * Any modification should be reviewed carefully, as incorrect configuration
 * may prevent the device from booting, communicating, or operating correctly.
 *
 ******************************************************************************/
#ifndef CONFIG_STACK_H
#define CONFIG_STACK_H

// **********************************************************************************************
// *************************************** KIT Info Config **************************************
// **********************************************************************************************
#define KIT_MODEL_NUM "IOT-ACT-150224"         /* Unique model identification code for the OKTA-T device series */
#define COMPANY_PREFIX "4000"               /* Company identification prefix used for device serialization and provisioning */
#define FIRMWARE_VERSION "LOLWB_v1_0"       /* Current firmware release version for LoLwb platform */
#define HARDWARE_VERSION "IOT-ACT"         /* Hardware revision identifier of the OKTA-T Spicial Edition board */
#define MANUFACTURER_NAME "SE"      /* Manufacturer name registered for production, branding, and device identity */

// **********************************************************************************************
// ********************************* FIRMWARE Building Mode *************************************
// **********************************************************************************************
/*
 * Factory Initialization Control Flag
 *
 * When set to true:
 *  - The firmware executes the factory provisioning routine.
 *  - Default configuration and production data are written (burned) to NVS flash.
 *  - Existing stored configuration will be overwritten.
 *
 * When set to false:
 *  - Factory initialization is skipped.
 *  - Device boots normally and operates using previously saved configuration
 *    already stored in device memory.
 */
#define FIRST_FACTORY_INIT_ACTIVATION false         // true
// **********************************************************************************************

// **********************************************************************************************
// *************************************** Network Config ***************************************
// **********************************************************************************************
#define STATIC_IP_CONFIG    "192.168.1.100"     // Device static IP address
#define SUBNET_MASK_CONFIG  "255.255.255.0"     // Network subnet mask
#define GETWAY_IP_CONFIG    "192.168.1.1"      // Network default gateway IP
#define WIFI_SSID           "HOME-2.4G"
#define WIFI_PASS           "12345678"

#define WIFI_VERSION        "2.4"

// **********************************************************************************************
// **************************************** MQTT Config *****************************************
// **********************************************************************************************
#define MQTT_HOST               "mqtt://192.168.1.70"
#define MQTT_HOST_TYPE          "local"
#define MQTT_USERNAME           "username"
#define MQTT_PASS               "password"
#define MQTT_CLIENT             "iot_actuator_controller_01"

#define RELAYS_DEFAULT_TOPIC    "iot_actuator_controller_01/relays"
#define HUMIDITY_TOPIC_SETTING  "iot_actuator_controller_01/humidity"
#define TEMP_TOPIC_SETTING      "iot_actuator_controller_01/temp"

#define MQTT_PORT (uint16_t)1883

// **********************************************************************************************
// ************************************* LOG TAGs Config ****************************************
// **********************************************************************************************

#define MAIN_TAG            "Main_APP"
#define NIMBLE_TAG          "Nimble_LOLWB_1"
#define DEVICE_NAME         "iot_actuator_controller_01"
#define JSON_TAG            "JSON"
#define WIFI_TAG            "WIFI_INFO"
#define MQTT_TAG            "MQTT_INFO"
#define UART_TAG            "UART_INFO"

// **********************************************************************************************
// ****************************** Reset button configuration ************************************
// **********************************************************************************************
/* TODO: Feature in progress — implementation not completed yet */
#define RESET_BUTTON_GPIO               GPIO_NUM_35
#define PRESSED_CONFIG_TIME             5000

// **********************************************************************************************
// ****************************** RELAY configuration *******************************************
// **********************************************************************************************
#define RELAY_1_PIN                     GPIO_NUM_19
#define RELAY_2_PIN                     GPIO_NUM_18
#define RELAY_3_PIN                     GPIO_NUM_2
#define RELAY_4_PIN                     GPIO_NUM_27
#define RELAY_5_PIN                     GPIO_NUM_26
#define RELAY_6_PIN                     GPIO_NUM_25
#define RELAY_7_PIN                     GPIO_NUM_33
#define RELAY_8_PIN                     GPIO_NUM_32

// **********************************************************************************************
// ************************** DHT22 Temp sensor configuration ***********************************
// **********************************************************************************************
#define TEMP_SENSOR_GPIO                GPIO_NUM_4

// **********************************************************************************************
// ********************************* NVS MEMORY KEYS ********************************************
// **********************************************************************************************
#define NVS_NAME_SPACE          "lolwb_space"

#define MODEL_NUM_KEY           "model_number"
#define SERIAL_NUM_KEY          "serial_number"
#define FIRMWARE_VERSION_KEY    "firm_version"
#define HARDWARE_VERSION_KEY    "hard_version"
#define MANUFACTURER_NAME_KEY   "manufac_name"

#define WIFI_SSID_KEY           "wifi_ssid"
#define WIFI_PASS_KEY           "wifi_pass"
#define WIFI_VERSION_KEY        "wifi_version"
#define WIFI_MAC_KEY            "Wifi_mac"

#define MQTT_HOST_KEY           "mqtt_host"
#define MQTT_HOST_TYPE_KEY      "mqtt_host_type"
#define MQTT_PORT_KEY           "mqtt_port"
#define MQTT_CLIENT_ID_KEY      "mqtt_client_id"
#define MQTT_USERNAME_KEY       "mqtt_username"
#define MQTT_PASS_KEY           "mqtt_password"

// **********************************************************************************************
// ********************************* URK Check Link MEMORY **************************************
// **********************************************************************************************
#define INTERNET_CHECK_SITE     "http://www.google.com"

// **********************************************************************************************
// *********************************** relays act keys ******************************************
// **********************************************************************************************
#define RELAYS_TOPIC_KEY        "relays_topic"
#define HUMIDITY_TOPIC_KEY      "humidity_topic"
#define TEMP_TOPIC_KEY          "temp_topic"


#endif // CONFIG_STACK_H
