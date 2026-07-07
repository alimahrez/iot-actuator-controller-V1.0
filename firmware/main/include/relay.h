/******************************************************************************
 * @file    relay.h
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

#ifndef RELAY_MODULE_H
#define RELAY_MODULE_H

#define TURN_ON 1
#define TURN_OFF 0

/**
 * @brief Initialize all relay GPIO pins as output.
 */
void relay_group_init();

/**
 * @brief Set a specific relay ON or OFF.
 *
 * @param relayNumber Relay index (1-8)
 * @param State       Desired state: true = ON, false = OFF
 */
void set_relay(uint8_t relayNumber, bool State);

/**
 * @brief Set all relays ON or OFF at once.
 *
 * @param State Desired state for all relays: true = ON, false = OFF
 */
void set_relay_group(bool State);

/**
 * @brief Restore relay states from NVS and update GPIOs accordingly.
 */
void restore_relay_group_status();
#endif // RELAY_MODULE_H
