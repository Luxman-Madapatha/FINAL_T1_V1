#include "globals.h"
#include <Arduino.h>

// External boolean flags for system states
bool CANCEL_PRESSED = false;
bool ALARM_1_OFF = false;
bool ALARM_2_OFF = false;

// Timer variables (use unsigned long for millis())
unsigned int lastTimeUpdate = 0;
unsigned int lastSensorCheck = 0;
unsigned int lastButtonCheck = 0;
unsigned int lastTestCheck = 0;
unsigned int lastMedicineCheck = 0;
unsigned int lastCancelCheck = 0;
unsigned long lastMenuCheck = 0;

// Define intervals for various tasks (in milliseconds)
const unsigned long MENU_CHECK_INTERVAL = 20000;     // 20 seconds
const unsigned long TEST_CHECK_INTERVAL = 300000;    // 5 minutes
const unsigned long BUTTON_CHECK_INTERVAL = 50;      // 50 ms (debounce)
const unsigned long SENSOR_CHECK_INTERVAL = 10000;   // 10 seconds
const unsigned long TIME_UPDATE_INTERVAL = 120000;   // 2 minutes
const unsigned long MEDICINE_CHECK_INTERVAL = 10000; // 10 seconds
const unsigned long CANCEL_CHECK_INTERVAL = 120000;  // 2 minutes

// Alarm time storage
unsigned short ALARM_HOURS[] = {0, 0};
unsigned short ALARM_MINUTES[] = {0, 0};
float TZ_offset = 19800;
