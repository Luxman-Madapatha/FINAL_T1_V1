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

  // Handle CANCEL button press duration check every 2 minutes
  if (currentTime - lastCancelCheck >= CANCEL_CHECK_INTERVAL)
  {
    CANCEL_PRESSED = false;
    lastCancelCheck = currentTime;
  }

  // Check if 20 seconds have passed for menu
  if (currentTime - lastMenuCheck >= MENU_CHECK_INTERVAL)
  {
    main_menu();
    lastMenuCheck = currentTime;
  }

  // Check if 5 minutes have passed for test (commented out)
  if (currentTime - lastTestCheck >= TEST_CHECK_INTERVAL)
  {
    // test_code();
    lastTestCheck = currentTime;
  }

  // Check buttons every 50ms for debouncing
  if (currentTime - lastButtonCheck >= BUTTON_CHECK_INTERVAL)
  {
    handle_buttons();
    lastButtonCheck = currentTime;
  }

  // Check sensors every 10 seconds
  if (currentTime - lastSensorCheck >= SENSOR_CHECK_INTERVAL)
  {
    humidity_checker();    // Ensure these functions are non-blocking!
    temperature_checker(); // Ensure these functions are non-blocking!
    lastSensorCheck = currentTime;
  }

  // Update time from an external source every 2 minutes
  if (currentTime - lastTimeUpdate >= TIME_UPDATE_INTERVAL)
  {
    update_time(); // This might be a network call. Ensure it's non-blocking or handle it in a state machine.
    lastTimeUpdate = currentTime;
  }

  // Check medicine schedule every 10 seconds
  if (currentTime - lastMedicineCheck >= MEDICINE_CHECK_INTERVAL)
  {
    check_medicine_schedule();
    lastMedicineCheck = currentTime;
  }

  delay(10); // Small delay to prevent overwhelming the CPU
}
