/******************************************************************************
 * @file        RGB_module.c
 * @brief       Implementation file for RGB LED control using ESP32 PWM.
 *
 * @author      Eng. Ali Mahrez
 * @company     Smart Egat
 * @email       a.mahrez@smart-egat.com
 * @date        Dec 12, 2024
 * @version     Xbeta
 * @copyright   © 2024 Smart Egat. All rights reserved.
 *
 * @details
 * This module provides RGB LED initialization and control functions using the
 * ESP32 LEDC PWM API. The functions allow setting custom colors and predefined
 * status indications for BLE, Wi-Fi, and MQTT states.
 ******************************************************************************/

#include "commen.h"
#include "config_soc.h"
#include "rgb.h"

/**
 * @brief Initializes the LEDC peripheral and configures PWM channels for RGB LEDs.
 */
void RGB_Init()
{
    // Configure the LEDC timer
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_MODE,
        .timer_num = LEDC_TIMER,
        .duty_resolution = LEDC_RESOLUTION,
        .freq_hz = LEDC_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK};
    ledc_timer_config(&ledc_timer);

    // Configure the LEDC channels for RED, GREEN, and BLUE pins
    ledc_channel_config_t ledc_channel = {
        .gpio_num = RED_PIN,
        .speed_mode = LEDC_MODE,
        .channel = LEDC_CHANNEL_RED,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = LEDC_TIMER,
        .duty = 0, // Initially off
        .hpoint = 0};
    ledc_channel_config(&ledc_channel);

    // Configure GREEN channel
    ledc_channel.gpio_num = GREEN_PIN;
    ledc_channel.channel = LEDC_CHANNEL_GREEN;
    ledc_channel_config(&ledc_channel);

    // Configure BLUE channel
    ledc_channel.gpio_num = BLUE_PIN;
    ledc_channel.channel = LEDC_CHANNEL_BLUE;
    ledc_channel_config(&ledc_channel);
}

/**
 * @brief Sets the RGB LED color by adjusting the PWM duty cycle for each channel.
 * @param red   Intensity of the RED channel (0-255).
 * @param green Intensity of the GREEN channel (0-255).
 * @param blue  Intensity of the BLUE channel (0-255).
 */
void RGB_SetColor(uint8_t red, uint8_t green, uint8_t blue)
{
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_RED, red);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_RED);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_GREEN, green);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_GREEN);

    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL_BLUE, blue);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL_BLUE);
}

/**
 * @brief Indicates BLE mode start with a BLUE color.
 */
void RGB_BLE_modeStart()
{
    RGB_SetColor(BLUE_COLOR);
}

/**
 * @brief Indicates Wi-Fi disconnection with a RED color.
 */
void RGB_wifi_Disconnected()
{
    RGB_SetColor(RED_COLOR);
}

/**
 * @brief Indicates Wi-Fi connecting state with a YELLOW color.
 */
void RGB_wifi_Connecting()
{
    RGB_SetColor(YELLOW_COLOR);
}

/**
 * @brief Indicates Wi-Fi connected but no internet access with an ORANGE color.
 */
void RGB_wifi_ConnectedNoInternet()
{
    RGB_SetColor(ORANGE_COLOR);
}

/**
 * @brief Indicates Wi-Fi connected with internet access using a GRAY color.
 */
void RGB_wifi_ConnectedInternet()
{
    RGB_SetColor(GRAY_COLOR);
}

/**
 * @brief Indicates MQTT disconnection with a PURPLE color.
 */
void RGB_mqtt_Disconnected()
{
    RGB_SetColor(PURPLE_COLOR);
}

/**
 * @brief Indicates MQTT connecting state with a CYAN color.
 */
void RGB_mqtt_Connecting()
{
    RGB_SetColor(CYAN_COLOR);
}

/**
 * @brief Indicates MQTT connected with a GREEN color.
 */
void RGB_mqtt_Connected()
{
    RGB_SetColor(GREEN_COLOR);
}
