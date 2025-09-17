#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdbool.h>

// External boolean flags for system states
extern bool CANCEL_PRESSED;
extern bool ALARM_1_OFF;
extern bool ALARM_2_OFF;

// External timing variables (milliseconds)
extern unsigned int lastTimeUpdate;
extern unsigned int lastSensorCheck;
extern unsigned int lastButtonCheck;
extern unsigned int lastTestCheck;
extern unsigned int lastMedicineCheck;
extern unsigned int lastCancelCheck;
extern unsigned long lastMenuCheck;

extern const unsigned long MENU_CHECK_INTERVAL;
extern const unsigned long TEST_CHECK_INTERVAL;
extern const unsigned long BUTTON_CHECK_INTERVAL;
extern const unsigned long SENSOR_CHECK_INTERVAL;
extern const unsigned long TIME_UPDATE_INTERVAL;
extern const unsigned long MEDICINE_CHECK_INTERVAL;
extern const unsigned long CANCEL_CHECK_INTERVAL;

extern unsigned short ALARM_HOURS[];
extern unsigned short ALARM_MINUTES[];
extern float TZ_offset;

#endif // GLOBALS_H
