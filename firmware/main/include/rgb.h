/******************************************************************************
 * @file        RGB_module.h
 * @brief       Implementation file for RGB LED control using ESP32 PWM.
 *
 * @author      Eng. Ali Mahrez
 * @email       a.alimahrez@gmx.com
 * @date        Dec 12, 2024
 * @version     Xbeta
 *
 * @details
 * This module provides RGB LED initialization and control functions using the
 * ESP32 LEDC PWM API. The functions allow setting custom colors and predefined
 * status indications for BLE, Wi-Fi, and MQTT states.
 ******************************************************************************/
#ifndef RGB_H
#define RGB_H

/** GPIO pin assignments for the RGB LED */
#define RED_PIN 15
#define GREEN_PIN 22
#define BLUE_PIN 23

/** LEDC configuration for PWM control */
#define LEDC_TIMER LEDC_TIMER_0           // Timer index
#define LEDC_MODE LEDC_HIGH_SPEED_MODE    // LEDC mode
#define LEDC_CHANNEL_RED LEDC_CHANNEL_0   // Channel for RED
#define LEDC_CHANNEL_GREEN LEDC_CHANNEL_1 // Channel for GREEN
#define LEDC_CHANNEL_BLUE LEDC_CHANNEL_2  // Channel for BLUE
#define LEDC_FREQUENCY 5000               // PWM frequency in Hz
#define LEDC_RESOLUTION LEDC_TIMER_8_BIT  // PWM resolution (8-bit)

/** Predefined RGB color codes */
#define BLUE_COLOR 0, 0, 255
#define RED_COLOR 255, 0, 0
#define YELLOW_COLOR 255, 255, 0
#define ORANGE_COLOR 255, 165, 0
#define GRAY_COLOR 192, 192, 192
#define PURPLE_COLOR 128, 0, 128
#define CYAN_COLOR 0, 255, 255
#define GREEN_COLOR 0, 255, 0

/**
 * @brief Initializes the RGB LED module and configures the LEDC PWM channels.
 */
void RGB_Init();

/**
 * @brief Sets the RGB LED color using PWM.
 * @param red   Intensity of the RED channel (0-255).
 * @param green Intensity of the GREEN channel (0-255).
 * @param blue  Intensity of the BLUE channel (0-255).
 */
void RGB_SetColor(uint8_t red, uint8_t green, uint8_t blue);

/**
 * @brief Indicates BLE mode start.
 */
void RGB_BLE_modeStart();

/**
 * @brief Indicates that Wi-Fi is disconnected.
 */
void RGB_wifi_Disconnected();

/**
 * @brief Indicates that Wi-Fi is connecting.
 */
void RGB_wifi_Connecting();

/**
 * @brief Indicates that Wi-Fi is connected but without internet access.
 */
void RGB_wifi_ConnectedNoInternet();

/**
 * @brief Indicates that Wi-Fi is connected and internet is available.
 */
void RGB_wifi_ConnectedInternet();

/**
 * @brief Indicates that the MQTT connection is disconnected.
 */
void RGB_mqtt_Disconnected();

/**
 * @brief Indicates that MQTT is connecting.
 */
void RGB_mqtt_Connecting();

/**
 * @brief Indicates that MQTT is connected.
 */
void RGB_mqtt_Connected();

#endif // RGB_H