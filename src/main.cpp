#include <Arduino.h>
#include "includes.h"
#include "MediboxSetup.h"
#include "globals.h"

void setup()
{
  medibox_setup();
}

void loop()
{

  unsigned long currentTime = millis();
  update_time();
  print_time_now();


  if (currentTime - lastMenuCheck >= 20000)
  {
    main_menu();
    lastMenuCheck = currentTime;
  }

  if (currentTime - lastTestCheck >= 300000)
  {
    // test_code();
    lastTestCheck = currentTime;
  }

  // Button handling with debouncing (check every 50ms)
  if (currentTime - lastButtonCheck >= 50)
  {
    handle_buttons();
    lastButtonCheck = currentTime;
  }

  // Sensor checks every 60 seconds to avoid excessive readings
  if (currentTime - lastSensorCheck >= 10000)
  {
    humidity_checker();
    delay(TIME_MID);
    temperature_checker();
    lastSensorCheck = currentTime;
  }

  // Update time every 5 minutes for accuracy
  if (currentTime - lastTimeUpdate >= 300000)
  {
    update_time();
    lastTimeUpdate = currentTime;
  }

  // Check for medicine alarm trigger
  if (currentTime - lastMedicineCheck >= 10000)
  {
    check_medicine_schedule();
    lastMedicineCheck = currentTime;
  }

  // Small delay to prevent excessive CPU usage
  delay(10);
}
