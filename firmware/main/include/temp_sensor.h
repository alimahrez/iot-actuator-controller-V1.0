/******************************************************************************
 * @file    temp_sensor.h
 * @brief   Header file for DHT temperature and humidity sensor interface.
 *          Provides functions to read sensor data, get temperature/humidity,
 *          and handle sensor errors.
 *
 * @author  Ali Mahrez
 * @date    2025-07-12
 * @version 1.0
 *
 * @note    Works with DHT sensors connected to TEMP_SENSOR_GPIO pin.
 *****************************************************************************/
#ifndef TEMP_SENSOR_H
#define TEMP_SENSOR_H
/**
 * @brief DHT sensor response/error codes
 */
#define DHT_OK 0 /**< Successful read */
#define DHT_CHECKSUM_ERROR -1 /**< Checksum mismatch */
#define DHT_TIMEOUT_ERROR -2  /**< Timeout while reading sensor */

/**
 * @brief Maximum number of bytes read from the DHT sensor
 */
#define MAXdhtData 5 // to complete 40 = 5*8 Bits

/**
 * @brief Retrieve the last read humidity value.
 *
 * @return float Humidity percentage (0-100%).
 */
float get_humidity();

/**
 * @brief Retrieve the last read temperature value.
 *
 * @return float Temperature in Celsius.
 */
float get_temperature();

/**
 * @brief Handle and log error codes returned from the sensor.
 *
 * @param response Error code returned by read_dht_sensor()
 */
void error_handler(int response);

/**
 * @brief Measure the duration of a signal level on the sensor pin.
 *
 * @param usTimeOut Maximum time to wait (in microseconds)
 * @param state    Logic level to measure (true = high, false = low)
 * @return int     Duration in microseconds, or -1 on timeout
 */
int get_signal_level(int usTimeOut, bool state);

/**
 * @brief Read data from the DHT sensor and update internal temperature
 *        and humidity variables.
 *
 * @return int DHT_OK if successful, otherwise error code (DHT_TIMEOUT_ERROR,
 *             DHT_CHECKSUM_ERROR)
 */
int read_dht_sensor();

#endif // TEMP_SENSOR_H
