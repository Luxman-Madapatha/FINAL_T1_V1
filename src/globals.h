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
extern unsigned long lastMenuCheck;

extern unsigned short ALARM_HOURS[];
extern unsigned short ALARM_MINUTES[];
extern float TZ_offset;

#endif // GLOBALS_H
