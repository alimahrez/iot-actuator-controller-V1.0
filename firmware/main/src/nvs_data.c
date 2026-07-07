/******************************************************************************
 * @file        nvs_data.c
 * @brief       NVS (Non-Volatile Storage) interface for LoLWB OKTA-T platform
 * @author      Eng. Ali Mahrez
 * @date        Jan 2025
 * @version     v6.0
 *
 * @details
 * Provides functions to initialize NVS flash, save and restore different
 * data types, and erase keys or entire namespaces.
 ******************************************************************************/

#include "commen.h"
#include "nvs_data.h"

esp_err_t nvs_init()
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    return ret;
}





nvs_err_t nvs_save_string(const char *nameSpace, const char *key, const char *string)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;

    else
    {
        err = nvs_set_str(Store_Handle, key, string);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_uint8(const char *nameSpace, const char *key, uint8_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_u8(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_int8(const char *nameSpace, const char *key, int8_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_i8(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_uint16(const char *nameSpace, const char *key, uint16_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_u16(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_int16(const char *nameSpace, const char *key, int16_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_i16(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_uint32(const char *nameSpace, const char *key, uint32_t value){
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_u32(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_int32(const char *nameSpace, const char *key, int32_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_i32(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_uint64(const char *nameSpace, const char *key, uint64_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_u64(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_save_int64(const char *nameSpace, const char *key, int64_t value)
{
    esp_err_t err;
    nvs_handle_t Store_Handle;

    err = nvs_open(nameSpace, NVS_READWRITE, &Store_Handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_set_i64(Store_Handle, key, value);
        if (err != ESP_OK)
            return FAILED_TO_WRITE_ON_NVS;

        err = nvs_commit(Store_Handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Store_Handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_string(const char *nameSpace, const char *key, char *stringOut, size_t stringSize)
{
        nvs_handle_t Ret_handle;
        esp_err_t err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);

        if (err != ESP_OK)
            return ERROR_TO_OPENING_NVS;

        else
        {
            err = nvs_get_str(Ret_handle, key, stringOut, &stringSize);
            if (err != ESP_OK)
                return FAILED_TO_READ_FROM_NVS;
            nvs_close(Ret_handle);
            return NVS_OK;
        }
}

nvs_err_t nvs_restore_uint8(const char *nameSpace, const char *key, uint8_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_u8(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_int8(const char *nameSpace, const char *key, int8_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_i8(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_uint16(const char *nameSpace, const char *key, uint16_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_u16(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_int16(const char *nameSpace, const char *key, int16_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_i16(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_uint32(const char *nameSpace, const char *key, uint32_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_u32(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_int32(const char *nameSpace, const char *key, int32_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_i32(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_uint64(const char *nameSpace, const char *key, uint64_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_u64(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_restore_int64(const char *nameSpace, const char *key, int64_t *valueOut)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_get_i64(Ret_handle, key, valueOut);
        if (err != ESP_OK)
            return FAILED_TO_READ_FROM_NVS;
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_erase_data(const char *nameSpace, const char *key)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_erase_key(Ret_handle, key);
        if (err != ESP_OK)
            return FAILED_TO_ERASE_DATA_FORM_NVS;

        err = nvs_commit(Ret_handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;
        
        nvs_close(Ret_handle);
        return NVS_OK;
    }
}

nvs_err_t nvs_erase_all_data(const char *nameSpace)
{
    nvs_handle_t Ret_handle;
    esp_err_t err;

    err = nvs_open(nameSpace, NVS_READONLY, &Ret_handle);
    if (err != ESP_OK)
        return ERROR_TO_OPENING_NVS;
    else
    {
        err = nvs_erase_all(Ret_handle);
        if (err != ESP_OK)
            return FAILED_TO_ERASE_DATA_FORM_NVS;

        err = nvs_commit(Ret_handle);
        if (err != ESP_OK)
            return FAILED_TO_COMMIT_CHANGES;

        nvs_close(Ret_handle);
        return NVS_OK;
    }
}