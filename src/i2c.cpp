// i2c.cpp
#include "i2c.h"
#include <Wire.h>


bool scanI2CDevice(uint8_t targetAddress) {
  byte error;           // Variable to store I2C transmission result
  bool found = false;   // Flag to indicate if target device is found

  Serial.println(F("Scanning I2C bus..."));  // Inform user that scanning has started

  // Loop through all possible I2C addresses (1 to 126)
  for (uint8_t address = 1; address < 127; address++) {
    Wire.beginTransmission(address);         // Begin I2C transmission to current address
    error = Wire.endTransmission();          // End transmission and capture error code

    if (error == 0) {                         // If no error, device responded
      Serial.print(F("Device found at address 0x"));
      Serial.println(address, HEX);          // Print the address in hexadecimal format

      if (address == targetAddress) {        // Check if this is the device we're looking for
        found = true;                        // Mark as found
      }
    }
  }

  // If target device wasn't found, print an error message
  if (!found) {
    Serial.print(F("ERROR: Device not found at expected address 0x"));
    Serial.println(targetAddress, HEX);
  }

  return found;  // Return result: true if found, false otherwise
}