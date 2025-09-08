#include "globals.h"
#include <Arduino.h>

bool CANCEL_PRESSED = false;
bool ALARM_1_OFF = false;
bool ALARM_2_OFF = false;

unsigned int lastTimeUpdate = 0;
unsigned int lastSensorCheck = 0;
unsigned int lastButtonCheck = 0;
unsigned int lastTestCheck = 0;
unsigned int lastMedicineCheck = 0;
unsigned long lastMenuCheck = 0;

unsigned short ALARM_HOURS[] = {0, 0};
unsigned short ALARM_MINUTES[] = {0, 0};
float TZ_offset = 19800;
