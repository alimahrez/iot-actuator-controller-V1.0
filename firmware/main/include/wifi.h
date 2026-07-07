/******************************************************************************
 * @file    wifi.h
 * @brief   Interface for Wi-Fi management on ESP32.
 *          Provides initialization, connection, reconnection, credential
 *          updates, and network information retrieval functions.
 *****************************************************************************/

#ifndef WIFI_H
#define WIFI_H

/**
 * @brief Initialize Wi-Fi with given SSID and password.
 *
 * @param SSID  Wi-Fi SSID
 * @param PASS  Wi-Fi password
 */
void wifi_init(char *SSID, char *PASS);

/**
 * @brief Start Wi-Fi connection to the configured AP.
 */
void wifi_start_connect();

/**
 * @brief Attempt to reconnect to the configured AP.
 */
void wifi_reconnect();

/**
 * @brief Update Wi-Fi credentials and reconnect.
 *
 * @param SSID  New SSID
 * @param PASS  New password
 * @return esp_err_t  ESP_OK if successful, error code otherwise
 */
esp_err_t wifi_update_credentials(char *SSID, char *PASS);

/**
 * @brief Check if there is an active internet connection.
 *
 * @return true  Internet is reachable
 * @return false Internet is not reachable
 */
bool wifi_is_online();

/**
 * @brief Get the currently connected SSID.
 *
 * @return char*  SSID string (static memory, do not free)
 */
char * wifi_get_ssid();

/**
 * @brief Get the IP address assigned to the Wi-Fi interface.
 *
 * @return char*  IP address string (static memory, do not free)
 */
char * wifi_get_ip_address();

/**
 * @brief Check if a specific SSID is visible during scanning.
 *
 * @param target_ssid SSID to search for
 * @return true  SSID is visible
 * @return false SSID not found
 */
bool is_ssid_visible(const char *target_ssid);

/**
 * @brief Check if the device is currently connected to a Wi-Fi network.
 *
 * @return true  Connected
 * @return false Not connected
 */
bool is_wifi_connected();

#endif // WIFI_H
