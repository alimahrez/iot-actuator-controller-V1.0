/******************************************************************************
 * @file    wifi.h
 * @author  Eng Ali Mahrez
 * @version 1.0
 * @date    2025-08-12
 * @brief   Wi-Fi management interface for ESP32-based IoT devices.
 *
 * @details This header defines a high-level interface for managing Wi-Fi
 *          connections on ESP32 platforms. It provides functions for:
 *           - Initializing Wi-Fi in station mode
 *           - Connecting, reconnecting, and updating credentials
 *           - Retrieving network information such as SSID and IP address
 *           - Checking internet connectivity and SSID visibility
 *
 *          These functions abstract the low-level ESP-IDF Wi-Fi APIs and
 *          offer a simple interface for IoT projects, enabling reliable
 *          Wi-Fi management with error logging and runtime checks.
 *
 * @note    All functions log status messages using ESP_LOG for debugging.
 *          Some functions return static buffers; do not free returned pointers.
 *
 * @example
 *          // Initialize and connect to Wi-Fi
 *          wifi_init("MySSID", "MyPass");
 *          wifi_start_connect();
 *
 *          // Update credentials later
 *          wifi_update_credentials("NewSSID", "NewPass");
 *
 *          // Check connectivity
 *          if (wifi_is_online()) {
 *              ESP_LOGI("WIFI", "Internet is reachable");
 *          }
 *
 *****************************************************************************/

#include "commen.h"
#include "wifi.h"
#include "config_soc.h"


void wifi_init(char *SSID, char *PASS)
{
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);

    wifi_config_t wifi_config;
    memset(&wifi_config, 0, sizeof(wifi_config_t));
    strncpy((char *)wifi_config.sta.ssid, SSID, sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, PASS, sizeof(wifi_config.sta.password) - 1);
    wifi_config.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;

    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(ESP_IF_WIFI_STA, &wifi_config);

    ESP_LOGI(WIFI_TAG, "Wi-Fi has been initialized successfully" );
    esp_wifi_start();
}

void wifi_start_connect()
{
    esp_err_t ret;

    ret = esp_wifi_start();
    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "esp_wifi_start failed: %s", esp_err_to_name(ret));
        return;
    }

    ret = esp_wifi_connect();
    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "esp_wifi_connect failed: %s", esp_err_to_name(ret));
        return;
    }

    ESP_LOGI(WIFI_TAG, "Attempting to connect to the AP...");
}

void wifi_reconnect()
{
    esp_err_t ret;

    ret = esp_wifi_connect();
    if (ret != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "esp_wifi_reconnect failed: %s", esp_err_to_name(ret));
        return;
    }

    ESP_LOGI(WIFI_TAG, "reconnect to the AP .... ");
}

esp_err_t wifi_update_credentials(char *SSID, char *PASS)
{
    esp_err_t err;
    esp_wifi_stop();
    wifi_config_t wifi_config;
    memset(&wifi_config, 0, sizeof(wifi_config_t));
    strncpy((char *)wifi_config.sta.ssid, SSID, sizeof(wifi_config.sta.ssid) - 1);
    strncpy((char *)wifi_config.sta.password, PASS, sizeof(wifi_config.sta.password) - 1);
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(ESP_IF_WIFI_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    err = esp_wifi_connect();
    return err;
}

bool wifi_is_online()
{
    esp_http_client_config_t config = {
        .url = INTERNET_CHECK_SITE , // Testing connection to Google
    };
    esp_http_client_handle_t client = esp_http_client_init(&config);

    esp_err_t err = esp_http_client_perform(client);
    esp_http_client_cleanup(client);

    if (err != ESP_OK)
        return false;
    else
        return true;
}

char * wifi_get_ssid()
{
    static char data[33] = ""; // Static memory to persist after function returns
    wifi_ap_record_t ap_info;

    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK)
    {
        strncpy(data, (char *)ap_info.ssid, 32); // Copy SSID safely
        data[32] = '\0';                         // Ensure null termination
        ESP_LOGI(WIFI_TAG, "Connected to: %s", data);
        return data;
    }
    else
    {
        strcpy(data, "Not connected"); // Store message in static memory
        ESP_LOGI(WIFI_TAG, "Not connected to any Wi-Fi network.");
        return data;
    }
}

char * wifi_get_ip_address()
{
    static char IpAddress[16] = ""; // Static memory to persist after function returns
    esp_netif_ip_info_t ip_info;
    esp_netif_t *netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");

    if (netif && esp_netif_get_ip_info(netif, &ip_info) == ESP_OK)
    {
        if (ip_info.ip.addr != 0) // Check if a valid IP is assigned
        {
            snprintf(IpAddress, sizeof(IpAddress), IPSTR, IP2STR(&ip_info.ip)); // Format IP as string
            ESP_LOGI(WIFI_TAG, "Connected with IP: %s", IpAddress);
        }
        else
        {
            strcpy(IpAddress, "No IP assigned");
            ESP_LOGI(WIFI_TAG, "No IP assigned (Disconnected).");
        }
    }
    else
    {
        strcpy(IpAddress, "No IP assigned");
        ESP_LOGI(WIFI_TAG, "No IP assigned (Disconnected).");
    }

    return IpAddress;
}

bool is_ssid_visible(const char *target_ssid)
{
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    esp_wifi_init(&cfg);
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_start();


    wifi_scan_config_t scan_config = {
        .ssid = NULL,
        .bssid = NULL,
        .channel = 0,
        .show_hidden = true,
        .scan_type = WIFI_SCAN_TYPE_ACTIVE,
    };

    esp_err_t err = esp_wifi_scan_start(&scan_config, true); // true = blocking scan
    if (err != ESP_OK)
    {
        ESP_LOGE(WIFI_TAG, "WiFi scan failed: %s", esp_err_to_name(err));
        return false;
    }

    uint16_t ap_num = 0;
    esp_wifi_scan_get_ap_num(&ap_num);

    wifi_ap_record_t *ap_records = malloc(sizeof(wifi_ap_record_t) * ap_num);
    if (!ap_records)
    {
        ESP_LOGE(WIFI_TAG, "Failed to allocate memory for AP records");
        return false;
    }

    esp_wifi_scan_get_ap_records(&ap_num, ap_records);

    bool found = false;
    
    // ESP_LOGI(WIFI_TAG, "Found %d access points:", ap_num);
    // for (int i = 0; i < ap_num; i++)
    // {
    //     ESP_LOGI(WIFI_TAG, "SSID: %s, RSSI: %d", (char *)ap_records[i].ssid, ap_records[i].rssi);
    // }

    for (int i = 0; i < ap_num; i++)
    {
        if (strcmp((const char *)ap_records[i].ssid, target_ssid) == 0)
        {
            ESP_LOGI(WIFI_TAG, "Found SSID: %s (RSSI: %d)", ap_records[i].ssid, ap_records[i].rssi);
            found = true;
            break;
        }
    }



    free(ap_records);
    return found;
}

bool is_wifi_connected()
{
    wifi_ap_record_t ap_info;
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK)
    {
        // Connected
        return true;
    }
    else
    {
        // Not connected
        return false;
    }
}