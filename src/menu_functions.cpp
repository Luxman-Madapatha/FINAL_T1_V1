#include "menu_functions.h"
#include "helper_functions.h"
#include "globals.h"

void set_alarm_time_menu(void)
{
    // Placeholder for alarm setting logic
    display.clearDisplay();
    print_line("Set Alarm 1 & 2 Time Menu", 1, 0, 0);
    delay(TIME_HIGH);

    while (true)
    {
        display.clearDisplay();
        print_line("Current Alarm Times\n-------------------", 1, 0, 0);

        print_line("ONE", 1, 20, 0);
        print_line("HH MM", 1, 40, 0);
        print_line(String(ALARM_HOURS[0]) + "  " + String(ALARM_MINUTES[0]), 1, 50, 0);

        print_line("TWO", 1, 20, 60);
        print_line("HH MM", 1, 40, 60);
        print_line(String(ALARM_HOURS[1]) + "  " + String(ALARM_MINUTES[1]), 1, 50, 60);
        delay(TIME_HIGH);
        delay(TIME_MID);

        for (int i = 0; i < 2; i++)
        {
            display.clearDisplay();
            print_line("Set Alarm " + String(i + 1) + " Time", 1, 0, 0);
            delay(TIME_HIGH);

            for (int hr = 0; hr < 24; hr++)
            {
                display.clearDisplay();
                print_line("Hours:\n\n", 1, 0, 0);
                print_line(String(hr), 2, 25, 25);
                delay(TIME_HIGH);

                if (digitalRead(OK) == LOW)
                {
                    ALARM_HOURS[i] = hr;
                    break;
                }
                else if (digitalRead(CANCEL) == LOW)
                {
                    return;
                }
            }

            for (int min = 0; min < 60; min += 5)
            {
                display.clearDisplay();
                print_line("Minutes:\n\n", 1, 0, 0);
                print_line(String(min), 2, 25, 25);
                delay(TIME_HIGH);

                if (digitalRead(OK) == LOW)
                {
                    ALARM_MINUTES[i] = min;
                    break;
                }
                else if (digitalRead(CANCEL) == LOW)
                {
                    return;
                }
            }
        }
    }

    delay(TIME_HIGH);
}

void set_alarm_tz_menu(void)
{
    // Placeholder for alarm checking logic
    display.clearDisplay();
    print_line("Currect TZ:" + String(TZ_offset / 3600), 1, 20, 0);
    print_line("Set Alarm TZ offset\n\n", 1, 40, 0);
    delay(TIME_HIGH);

    while (true)
    {
        for (float i = -12; i <= 12; i += +0.5)
        {
            display.clearDisplay();
            print_line("TZ Offset (Hrs):\n\n", 1, 0, 0);
            print_line(String(i), 2, 25, 25);
            delay(TIME_HIGH);

            if (digitalRead(OK) == LOW)
            {
                TZ_offset = i * 3600;
                configTime(TZ_offset, UTC_OFFSET_DST, NTP_SERVER);
                update_time();
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                print_line(String(TZ_offset), 1, 20, 0);
                delay(TIME_V_HIGH);
                return;
            }
            else if (digitalRead(CANCEL) == LOW)
            {
                display.clearDisplay();
                print_line("Cancelled", 1, 0, 0);
                delay(TIME_MID);
                return;
            }
        }
    }
}

void disable_alarm_menu(void)
{

    String disable_options[] = {
        "Disable Alarm 1?",
        "Disable Alarm 2?",
        "Disable All Alarms?",
        "Exit this Menu"};

    display.clearDisplay();
    print_line("Disable Alarm Menu", 1, 0, 0);
    delay(TIME_MID);

    bool button_pressed = false;
    while (!button_pressed)
    {
        display.clearDisplay();
        print_line(ALARM_1_OFF ? "Alarm 1 is off" : "Alarm 1 is on", 1, 0, 0);
        delay(TIME_HIGH);
        display.clearDisplay();
        print_line(ALARM_2_OFF ? "Alarm 2 is off" : "Alarm 2 is on", 1, 1, 0);
        delay(TIME_HIGH);

        for (int i = 0; i < 4; i++)
        {
            display.clearDisplay();
            print_line(disable_options[i], 1, 0, 0);
            delay(TIME_HIGH);

            if (i == 0 & digitalRead(OK) == LOW)

            {
                ALARM_1_OFF = true;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
            }
            else if (i == 1 & digitalRead(OK) == LOW)

            {
                ALARM_2_OFF = true;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
            }
            else if (i == 2 & digitalRead(OK) == LOW)

            {
                ALARM_1_OFF = true;
                ALARM_2_OFF = true;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
            }

            else if (i == 3 & digitalRead(OK) == LOW)

            {
                button_pressed = true;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
                break;
            }
        }
    }
}

void enable_alarm_menu(void)
{

    String disable_options[] = {
        "Enable Alarm 1?",
        "Enable Alarm 2?",
        "Enable All Alarms?",
        "Exit this Menu"};

    display.clearDisplay();
    print_line("Enable Alarm Menu", 1, 0, 0);
    delay(TIME_MID);

    bool button_pressed = false;
    while (!button_pressed)
    {
        display.clearDisplay();
        print_line(ALARM_1_OFF ? "Alarm 1 is off" : "Alarm 1 is on", 1, 0, 0);
        delay(TIME_HIGH);
        display.clearDisplay();
        print_line(ALARM_2_OFF ? "Alarm 2 is off" : "Alarm 2 is on", 1, 1, 0);
        delay(TIME_HIGH);

        for (int i = 0; i < 4; i++)
        {
            display.clearDisplay();
            print_line(disable_options[i], 1, 0, 0);
            delay(TIME_HIGH);

            if (i == 0 & digitalRead(OK) == LOW)

            {
                ALARM_1_OFF = false;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
            }
            else if (i == 1 & digitalRead(OK) == LOW)

            {
                ALARM_2_OFF = false;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
            }
            else if (i == 2 & digitalRead(OK) == LOW)

            {
                ALARM_1_OFF = false;
                ALARM_2_OFF = false;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
            }

            else if (i == 3 & digitalRead(OK) == LOW)

            {
                button_pressed = true;
                display.clearDisplay();
                print_line("Done", 1, 0, 0);
                delay(TIME_MID);
                break;
            }
        }
    }
}

void main_menu()
{
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    String menu[] = {
        "Main Menu Help\n\n---------------",
        "Press 'UP' btn:\n\nSet TZ Offset [Hrs]",
        "Press 'DOWN' btn:\n\nSet Alarm Time",
        "Press 'BLUE' btn:\n\nDisable Alarm",
        "Press 'RED' btn:\n\nEnable Alarm",
        "Main Menu End\n\n-------------"};

    for (int i = 0; i < 6; i++)
    {
        display.clearDisplay();
        delay(TIME_MID);
        display.setCursor(0, 0);
        display.println(menu[i]);
        display.display();
        delay(TIME_MID);
    }
}
