#ifndef MEDIBOX_SETUP_H
#define MEDIBOX_SETUP_H

#include <includes.h> // Include all necessary libraries for OLED, sensor, WiFi, etc.

/**
 * @brief External declaration of the OLED display object
 * Defined and instantiated in MediboxSetup.cpp
 */
extern Adafruit_SSD1306 display;

/**
 * @brief External declaration of the DHT sensor object
 * Defined and instantiated in MediboxSetup.cpp
 */
extern DHTesp dhtSensor;

/**
 * @brief Prints a line of text on the OLED display at the specified size and position.
 *
 * @param text The string to display
 * @param text_size Font size multiplier for the text
 * @param row Y-axis pixel position to start text
 * @param col X-axis pixel position to start text
 */

/**
 * @brief Initializes all hardware components, communication protocols, and services.
 * Sets up pins, serial, I2C, WiFi connection, time synchronization, and OLED initialization.
 * This function is expected to be called in the main setup() routine.
 */
void medibox_setup();

#endif // MEDIBOX_SETUP_H
