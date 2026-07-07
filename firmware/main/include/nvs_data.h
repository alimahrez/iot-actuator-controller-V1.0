/******************************************************************************
 * @file        nvs_data.h
 * @brief       NVS (Non-Volatile Storage) interface for LoLWB OKTA-T platform
 * @author      Eng. Ali Mahrez
 * @date        Jan 2025
 * @version     v6.0
 *
 * @details
 * Provides functions to initialize NVS flash, save and restore different
 * data types, and erase keys or entire namespaces.
 ******************************************************************************/

#ifndef NVS_DATA_H
#define NVS_DATA_H

typedef enum
{
    ERROR_TO_OPENING_NVS,
    FAILED_TO_COMMIT_CHANGES,
    FAILED_TO_WRITE_ON_NVS,
    FAILED_TO_READ_FROM_NVS,
    FAILED_TO_ERASE_DATA_FORM_NVS,
    NVS_OK,
    
} nvs_err_t;


esp_err_t nvs_init();

nvs_err_t nvs_save_string(const char *nameSpace, const char *key, const char *string);

nvs_err_t nvs_save_uint8(const char *nameSpace, const char *key, uint8_t value);

nvs_err_t nvs_save_int8(const char *nameSpace, const char *key, int8_t value);

nvs_err_t nvs_save_uint16(const char *nameSpace, const char *key, uint16_t value);

nvs_err_t nvs_save_int16(const char *nameSpace, const char *key, int16_t value);

nvs_err_t nvs_save_uint32(const char *nameSpace, const char *key, uint32_t value);

nvs_err_t nvs_save_int32(const char *nameSpace, const char *key, int32_t value);

nvs_err_t nvs_save_uint64(const char *nameSpace, const char *key, uint64_t value);

nvs_err_t nvs_save_int64(const char *nameSpace, const char *key, int64_t value);

nvs_err_t nvs_restore_string(const char *nameSpace, const char *key, char *stringOut, size_t stringSize);

nvs_err_t nvs_restore_uint8(const char *nameSpace, const char *key, uint8_t *valueOut);

nvs_err_t nvs_restore_int8(const char *nameSpace, const char *key, int8_t *valueOut);

nvs_err_t nvs_restore_uint16(const char *nameSpace, const char *key, uint16_t *valueOut);

nvs_err_t nvs_restore_int16(const char *nameSpace, const char *key, int16_t *valueOut);

nvs_err_t nvs_restore_uint32(const char *nameSpace, const char *key, uint32_t *valueOut);

nvs_err_t nvs_restore_int32(const char *nameSpace, const char *key, int32_t *valueOut);

nvs_err_t nvs_restore_uint64(const char *nameSpace, const char *key, uint64_t *valueOut);

nvs_err_t nvs_restore_int64(const char *nameSpace, const char *key, int64_t *valueOut);

nvs_err_t nvs_erase_data(const char *nameSpace, const char *key);

nvs_err_t nvs_erase_all_data(const char *nameSpace);


#endif // NVS_DATA_H
