// ==== OLED Display Configuration ====
#define SCREEN_WIDTH 128    // OLED display width in pixels
#define SCREEN_HEIGHT 64    // OLED display height in pixels
#define OLED_RESET -1       // No reset pin used (handled via software)
#define SCREEN_ADDRESS 0x3C // I2C address of the OLED display (typical for SSD1306)

// ==== Buzzer Configuration ====
#define BUZZER 18 // GPIO pin connected to the buzzer

// ==== LED Indicators ====
#define LED_BLUE 19 // GPIO pin for blue LED (status or info)
#define LED_RED 23  // GPIO pin for red LED (warning or alert)

// ==== Button Inputs ====
#define UP 27     // GPIO pin for 'Up' button
#define DOWN 26   // GPIO pin for 'Down' button
#define CANCEL 25 // GPIO pin for 'Cancel' button
#define OK 14     // GPIO pin for 'OK' or 'Confirm' button
#define DHT 32    // GPIO pin connected to DHT sensor (temperature & humidity)

// ==== Humidity Thresholds (% RH) ====
#define HUM_LOW 65  // Lower humidity limit
#define HUM_HIGH 80 // Upper humidity limit

// ==== Temperature Thresholds (°C) ====
#define TEMP_LOW 24  // Lower temperature limit
#define TEMP_HIGH 32 // Upper temperature limit

// ==== Time Constants (milliseconds) ====
#define TIME_LOW 200     // Short delay (e.g., debounce or blink)
#define TIME_MID 500     // Medium delay (e.g., tone duration)
#define TIME_HIGH 2000   // Long delay (e.g., alert or timeout)
#define TIME_V_HIGH 3000 // Long delay (e.g., alert or timeout)
