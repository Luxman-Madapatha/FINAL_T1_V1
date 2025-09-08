#include "helper_functions.h"
#include "menu_functions.h"

void check_medicine_schedule()
{
    if (CANCEL_PRESSED == false &&
        ((hours == ALARM_HOURS[0] &&
          minutes == ALARM_MINUTES[0]) ||
         (hours == ALARM_HOURS[1] && minutes == ALARM_MINUTES[1])))
    {
        medicine_alarm();
        delay(TIME_LOW);
    }
}
void handle_buttons()
{
    // Handle specific button actions
    if (digitalRead(OK) == LOW)
    {
        enable_alarm_menu();
    }

    if (digitalRead(CANCEL) == LOW)
    {
        disable_alarm_menu();
    }

    if (digitalRead(UP) == LOW)
    {
        set_alarm_tz_menu();
    }

    if (digitalRead(DOWN) == LOW)
    {
        set_alarm_time_menu();
    }
}

void test_code(void)
{
    // test code
}

// Function to check if it's time for medicine

void print_time_now(void)
{
    display.clearDisplay();

    // Format time string to fit display (10 chars max for safety)
    char timeStr[11];
    snprintf(timeStr, sizeof(timeStr), "%02d:%02d:%02d", hours, minutes, seconds);
    print_line(String(timeStr) + String(" TZ:") + String(TZ_offset / 3600), 1, 0, 10);

    print_line("ONE", 1, 20, 10);
    print_line("HH MM", 1, 40, 10);
    print_line(String(ALARM_HOURS[0]) + "  " + String(ALARM_MINUTES[0]), 1, 50, 10);

    print_line("TWO", 1, 20, 70);
    print_line("HH MM", 1, 40, 70);
    print_line(String(ALARM_HOURS[1]) + "  " + String(ALARM_MINUTES[1]), 1, 50, 70);

    delay(TIME_MID);
}

void update_time()
{
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo))
    {
        // Handle time fetch error
        return;
    }

    days = timeinfo.tm_mday;
    hours = timeinfo.tm_hour;
    minutes = timeinfo.tm_min;
    seconds = timeinfo.tm_sec;
}

void print_line(String text, int text_size, int row, int col)
{
    // display.clearDisplay();           // Clear the display buffer
    display.setTextSize(text_size);      // Set font size
    display.setTextColor(SSD1306_WHITE); // Set font color to white
    display.setCursor(col, row);         // Set cursor position
    display.println(text);               // Print text to buffer
    display.display();                   // Push buffer to the physical display
}

void temperature_alarm(void)
{
    const int tones[] = {NOTE_G3, NOTE_B4};
    const int toneDuration = 300;

    for (int i = 0; i < 2; i++)
    {
        digitalWrite(LED_RED, HIGH);
        tone(BUZZER, tones[i], toneDuration);
        delay(toneDuration);
        digitalWrite(LED_RED, LOW);

        if (i < 1)
            delay(TIME_LOW); // Pause between tones
    }
    noTone(BUZZER); // Ensure buzzer is off
}

// Improved humidity alarm
void humidity_alarm(void)
{
    const int tones[] = {NOTE_C4, NOTE_E4};
    const int toneDuration = 300;

    for (int i = 0; i < 2; i++)
    {
        digitalWrite(LED_BLUE, HIGH);
        tone(BUZZER, tones[i], toneDuration);
        delay(toneDuration);
        digitalWrite(LED_BLUE, LOW);

        if (i < 1)
            delay(TIME_LOW);
    }
    noTone(BUZZER);
}

void medicine_alarm(void)
{
    display.clearDisplay();
    print_line("Medicine Time", 2, 0, 0);

    CANCEL_PRESSED = false;
    unsigned long alarmStartTime = millis();
    const unsigned long MAX_ALARM_TIME = 300000; // 5 minutes max

    while (!CANCEL_PRESSED && (millis() - alarmStartTime < MAX_ALARM_TIME))
    {
        // Check cancel button with debouncing
        static unsigned long lastButtonCheck = 0;
        if (millis() - lastButtonCheck > 50)
        { // 50ms debounce
            if (digitalRead(CANCEL) == LOW)
            {
                CANCEL_PRESSED = true;
                break;
            }
            lastButtonCheck = millis();
        }

        // LED pattern
        digitalWrite(LED_RED, HIGH);
        digitalWrite(LED_BLUE, HIGH);

        // Play melody with interruption check
        for (int i = 0; i < 8 && !CANCEL_PRESSED; i++)
        {
            tone(BUZZER, notes[i]);

            // Check for cancellation during tone
            unsigned long toneStart = millis();
            while (millis() - toneStart < TIME_MID)
            {
                if (digitalRead(CANCEL) == LOW)
                {
                    CANCEL_PRESSED = true;
                    break;
                }
                yield(); // Allow other tasks
            }
            noTone(BUZZER);
        }

        digitalWrite(LED_RED, LOW);
        digitalWrite(LED_BLUE, LOW);

        if (!CANCEL_PRESSED)
        {
            delay(TIME_MID);
        }
    }

    // Clean up
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_BLUE, LOW);
    noTone(BUZZER);
    delay(TIME_LOW);
}

// Generic status display function
void display_status(const char *message, bool isOK)
{
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println(message);

    if (!isOK)
    {
        // Add warning indicator
        display.setCursor(0, 20);
        display.setTextSize(1);
        display.println("! WARNING !");
    }

    display.display();
    delay(TIME_HIGH);
}

// Cache for sensor data to avoid repeated readings
struct SensorCache
{
    TempAndHumidity data;
    unsigned long lastUpdate;
    static const unsigned long CACHE_DURATION = 2000; // 2 seconds

    bool isValid() const
    {
        return (millis() - lastUpdate) < CACHE_DURATION;
    }

    void update()
    {
        data = dhtSensor.getTempAndHumidity();
        lastUpdate = millis();
    }

    TempAndHumidity getData()
    {
        if (!isValid())
        {
            update();
        }
        return data;
    }
};

static SensorCache sensorCache;

// Improved humidity checker with better logic
void humidity_checker(void)
{
    TempAndHumidity data = sensorCache.getData();

    // Check for sensor error
    if (isnan(data.humidity))
    {
        display_status("Humi. Error", false);
        return;
    }

    if (data.humidity < HUM_LOW)
    {
        humidity_alarm();
        display_status("Humi. Low!", false);
    }
    else if (data.humidity > HUM_HIGH)
    {
        humidity_alarm();
        display_status("Humi. High!", false);
    }
    else
    {
        display_status("Humi. OK", true);
    }
}

// Improved temperature checker
void temperature_checker(void)
{
    TempAndHumidity data = sensorCache.getData();

    // Check for sensor error
    if (isnan(data.temperature))
    {
        display_status("Temp. Error", false);
        return;
    }

    if (data.temperature < TEMP_LOW)
    {
        temperature_alarm();
        display_status("Temp. Low!", false);
    }
    else if (data.temperature > TEMP_HIGH)
    {
        temperature_alarm();
        display_status("Temp. High!", false);
    }
    else
    {
        display_status("Temp. OK", true);
    }
}
