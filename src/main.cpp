/**
 * @file main.cpp
 * @brief Arduino sketch for reading temperature and humidity from a DHT11 sensor.
 *
 * This sketch uses the DHT library to interface with a DHT11 temperature and
 * humidity sensor. Readings are printed to the Serial console at 9600 baud.
 *
 * Requirements:
 *  - Arduino core
 *  - DHT sensor library (https://github.com/adafruit/DHT-sensor-library or equivalent)
 *
 * Usage:
 *  - Connect the DHT11 data pin to the digital pin defined by @ref DHTPIN.
 *  - Power the sensor with 3.3V/5V and connect ground.
 *  - Open the Serial Monitor at 9600 baud to view readings.
 *
 * @author
 * @date 2026-02-11
 * @version 1.0
 */

#include <Arduino.h>
#include <DHT.h>

/**
 * @def DHTPIN
 * @brief Arduino digital pin where the DHT data line is connected.
 */
#define DHTPIN 2

/**
 * @def DHTTYPE
 * @brief The model of DHT sensor being used. Change to DHT22 if using that sensor.
 */
#define DHTTYPE DHT11

/**
 * @brief DHT sensor instance.
 *
 * Constructed with the configured pin and sensor type. The DHT object exposes
 * readHumidity() and readTemperature() methods used below.
 */
DHT dht(DHTPIN, DHTTYPE);

/**
 * @brief Arduino setup routine.
 *
 * This function initializes the Serial interface and the DHT sensor. It
 * prints a one-line initialization message to the Serial console.
 *
 * @note Called once by the Arduino runtime before entering the main loop.
 */
void setup() {
    Serial.begin(9600);
    dht.begin();
    Serial.println("DHT11 initialized");
}

/**
 * @brief Main Arduino loop.
 *
 * Periodically reads humidity and temperature from the DHT sensor and prints
 * the values to the Serial console. If a read fails (NaN result), an error
 * message is printed and the function returns early; the next iteration will
 * be attempted after the configured delay.
 *
 * Behavior / Outputs:
 *  - On success: prints "Humidity: <value> % | Temperature: <value> °C"
 *  - On failure: prints "Failed to read from DHT sensor!"
 *
 * Timing:
 *  - The loop waits 2000 ms between sensor reads to allow the DHT sensor to
 *    provide fresh data and avoid bus saturation.
 */
void loop() {
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
        Serial.println("Failed to read from DHT sensor!");
        delay(2000);
        return;
    }

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.print(" % | ");
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    delay(2000);
}