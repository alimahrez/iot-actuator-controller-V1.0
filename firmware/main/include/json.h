/******************************************************************************
 * @file        json.h
 * @brief       JSON parsing utilities for LoLWB OKTA-T platform using cJSON.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Nov 2025
 * @version     LoLWB v1.0
 *
 *
 * @details
 * Provides functions to extract string and uint32_t values from JSON payloads.
 * Includes robust error handling and logging for debugging purposes.
 ******************************************************************************/

#ifndef JSON_H
#define JSON_H

typedef enum
{
    INVALID_ARGUMENT,
    FAILED_TO_PARSE_JSON,
    INVALID_OF_KEY_MESSED,
    JOSN_OK,
}
json_err_t;

/**
 * @brief Extract a string value from a JSON string by key.
 *
 * @param[in]  json_str JSON string to parse.
 * @param[in]  key      Key of the value to extract.
 * @param[out] string   Buffer to store the extracted string.
 * @param[in]  max_len  Maximum length of the output buffer.
 * @return json_err_t   Error code: JOSN_OK if successful, otherwise error type.
 *
 * @note Ensures null termination of the extracted string. Logs the key/value
 *       for debugging. Returns error codes for invalid arguments, parsing
 *       failures, or missing/invalid key.
 */
json_err_t json_extract_string(const char *json_str, const char *key, char *string, size_t max_len);

/**
 * @brief Extract a uint32_t value from a JSON string by key.
 *
 * @param[in]  json_str JSON string to parse.
 * @param[in]  key      Key of the value to extract.
 * @param[out] value    Pointer to uint32_t to store the extracted value.
 * @return json_err_t   Error code: JOSN_OK if successful, otherwise error type.
 *
 * @note Logs the key/value for debugging. Returns error codes for invalid
 *       arguments, parsing failures, or missing/invalid key.
 */
json_err_t json_extract_uint32(const char *json_str, const char *key, uint32_t *value);


#endif // JSON_H
