/******************************************************************************
 * @file        factory.h
 * @brief       Factory provisioning, device identity generation, and persistent
 *              configuration storage for LoLWB OKTA-T platform.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 * @details
 * This header declares all factory-level operations responsible for:
 *  - Generating model numbers and unique serial numbers for each device.
 *  - Saving kit identity, WiFi credentials, MQTT configuration, and default topics
 *    into ESP32 NVS persistent storage.
 *  - Reporting kit information via ESP_LOG for diagnostics.
 *
 * NOTE:
 * Static helper functions (model/serial generation, MAC extraction, check digit)
 * are implemented internally in the source file and are not part of the public API.
 ******************************************************************************/

#ifndef FACTORY_H
#define FACTORY_H

/**
 * @brief Save kit identity data (model number, serial number, firmware, hardware, manufacturer)
 *        into NVS persistent storage.
 *
 * @note Logs an error if any NVS operation fails.
 */
void save_kit_data();

/**
 * @brief Save Wi-Fi configuration (SSID, password, version, MAC) into NVS.
 *
 * @note Logs an error if any NVS operation fails.
 */
void save_wifi_data();

/**
 * @brief Save MQTT broker configuration (host, port, client ID, username, password) into NVS.
 *
 * @note Logs an error if any NVS operation fails.
 */
void save_mqtt_data();

/**
 * @brief Save default topics for relays, temperature, and humidity sensors into NVS.
 *
 * @note Logs an error if any NVS operation fails.
 */
void save_topics_data();

/**
 * @brief Report all kit information stored in NVS via ESP_LOGI.
 *
 * @note Logs model number, serial number, firmware version, hardware version, and manufacturer name.
 *       Errors are logged if NVS retrieval fails.
 */
void Reporting_kit_info();
#endif // FACTORY_H
