/******************************************************************************
 * @file    relay.c
 * @brief   Functions to control relays including initialization, setting
 *          individual relay states, setting all relays at once, and restoring
 *          relay states from NVS storage.
 *
 * @author  Ali Mahrez
 * @date    2026-01-12
 * @version 1.0
 *
 * @note    Relays are controlled via GPIO pins defined as RELAY_1_PIN to
 *          RELAY_8_PIN. Relay states are saved and restored using NVS.
 *****************************************************************************/

#include "commen.h"
#include "config_soc.h"
#include "nvs_data.h"
#include "relay.h"


void relay_group_init()
{
    // Define an array of relay pins
    const gpio_num_t relayPins[] = {
        RELAY_1_PIN, RELAY_2_PIN, RELAY_3_PIN, RELAY_4_PIN,
        RELAY_5_PIN, RELAY_6_PIN, RELAY_7_PIN, RELAY_8_PIN};

    // Iterate through the array and set each pin as output
    for (size_t i = 0; i < sizeof(relayPins) / sizeof(relayPins[0]); i++)
    {
        gpio_set_direction(relayPins[i], GPIO_MODE_OUTPUT);
    }
}

void set_relay(uint8_t relayNumber, bool State)
{
    nvs_err_t err;
    // Define an array of relay pins
    const gpio_num_t relayPins[] = {
        RELAY_1_PIN, RELAY_2_PIN, RELAY_3_PIN, RELAY_4_PIN,
        RELAY_5_PIN, RELAY_6_PIN, RELAY_7_PIN, RELAY_8_PIN};

    // Ensure the relay number is within valid range
    if (relayNumber < 1 || relayNumber > sizeof(relayPins) / sizeof(relayPins[0]))
    {
        return; // Invalid relay number
    }

    // Set the GPIO level
    gpio_set_level(relayPins[relayNumber - 1], State ? TURN_ON : TURN_OFF);

    // Construct the storage key dynamically
    char storageKey[4];
    snprintf(storageKey, sizeof(storageKey), "R%u", relayNumber);

    err = nvs_save_uint32(NVS_NAME_SPACE, storageKey, State);
    if (err != NVS_OK)
    {
        ESP_LOGE("Factory_Init", "failed to Save relay status, error code: %d ", err);
        return;
    }
}

void set_relay_group(bool State)
{
    nvs_err_t err;
    // Define an array of relay pins
    const gpio_num_t relayPins[] = {
        RELAY_1_PIN, RELAY_2_PIN, RELAY_3_PIN, RELAY_4_PIN,
        RELAY_5_PIN, RELAY_6_PIN, RELAY_7_PIN, RELAY_8_PIN};

    // Iterate through the relay pins and set the level for each
    for (size_t i = 0; i < sizeof(relayPins) / sizeof(relayPins[0]); i++)
    {
        gpio_set_level(relayPins[i], State ? TURN_ON : TURN_OFF);

        // Dynamically construct the storage key for each relay
        char storageKey[4];
        snprintf(storageKey, sizeof(storageKey), "R%zu", i + 1);

        // Save the state to storage
        err = nvs_save_uint32(NVS_NAME_SPACE, storageKey, State);
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to Save relay status, error code: %d ", err);
            return;
        }
    }
}

void restore_relay_group_status()
{
    nvs_err_t err;
    const gpio_num_t relayPins[] = {
        RELAY_1_PIN, RELAY_2_PIN, RELAY_3_PIN, RELAY_4_PIN,
        RELAY_5_PIN, RELAY_6_PIN, RELAY_7_PIN, RELAY_8_PIN};

    uint32_t state[8];
    char storageKey[4];

    for (size_t i = 0; i < sizeof(relayPins) / sizeof(relayPins[0]); i++)
    {
        // Construct the storage key dynamically
        snprintf(storageKey, sizeof(storageKey), "R%zu", i + 1);

        // Load the relay state from memory
        err = nvs_restore_uint32(NVS_NAME_SPACE, storageKey, &state[i]);
        if (err != NVS_OK)
        {
            ESP_LOGE("Factory_Init", "failed to restore relay status, error code: %d ", err);
            return;
        }

        // Set the relay pin level
        gpio_set_level(relayPins[i], state[i]);
    }
}