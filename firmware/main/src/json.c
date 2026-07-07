/******************************************************************************
 * @file        json.c
 * @brief       JSON parsing utilities for LoLWB OKTA-T platform using cJSON.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 *
 * @details
 * Provides helper functions to safely extract string and uint32_t values from
 * JSON payloads using the cJSON library. All functions include error checking
 * and log extracted values using ESP_LOGI for debugging.
 ******************************************************************************/

#include "commen.h"
#include "json.h"
#include "config_soc.h"


json_err_t json_extract_string(const char *json_str, const char *key, char *string, size_t max_len)
{
    if (json_str == NULL || key == NULL || string == NULL || max_len == 0)
        return INVALID_ARGUMENT;

    cJSON *json = cJSON_Parse(json_str);
    if (json == NULL)
        return FAILED_TO_PARSE_JSON;

    cJSON *item = cJSON_GetObjectItem(json, key);
    if (!cJSON_IsString(item))
    {
        cJSON_Delete(json);
        return INVALID_OF_KEY_MESSED;
    }

    strncpy(string, item->valuestring, max_len - 1);
    string[max_len - 1] = '\0'; //
    ESP_LOGI(JSON_TAG, "{ %s : %s }", key, string);

    // Clean up
    cJSON_Delete(json);

    return JOSN_OK;
}

json_err_t json_extract_uint32(const char *json_str, const char *key, uint32_t *value)
{
    if (json_str == NULL || key == NULL || value == NULL)
        return INVALID_ARGUMENT;

    cJSON *json = cJSON_Parse(json_str);
    if (json == NULL)
        return FAILED_TO_PARSE_JSON;

    cJSON *item = cJSON_GetObjectItem(json, key);
    if (!cJSON_IsNumber(item))
    {
        cJSON_Delete(json);
        return INVALID_OF_KEY_MESSED;
    }

    // Retrieve the value
    *value = (uint32_t)item->valueint;
    ESP_LOGI(JSON_TAG, "{ %s : %ld }", key, *value);

    // Clean up
    cJSON_Delete(json);
    return JOSN_OK;
}