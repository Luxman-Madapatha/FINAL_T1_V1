#ifndef HELPER_FUNCTION_H // Change include guard macro to match new file name
#define HELPER_FUNCTION_H

#include <Arduino.h>      // For Arduino types like uint8_t, String, etc.
#include "MediboxSetup.h" // To access extern display and constants

void humidity_checker(void);
void temperature_checker(void);
void medicine_alarm(void);
void temperature_alarm(void);
void humidity_alarm(void);
void test_code(void);

void print_line(String text, int text_size, int row, int col);
void print_time_now(void);
void update_time();
void handle_buttons(void);
void check_medicine_schedule(void);

#endif // HELPER_FUNCTION_H
