#include "MediboxSetup.h"

// Instantiate the OLED display with defined screen width, height, I2C interface, and reset pin
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Instantiate the DHT sensor object
DHTesp dhtSensor;

/**
 * @brief Initializes pins, serial, I2C, WiFi, time, and OLED display
 * This function is meant to be called once in setup()
 */
void medibox_setup()
{
  // Initialize LED pins as outputs
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);

  // Initialize button pins as inputs
  pinMode(UP, INPUT);
  pinMode(DOWN, INPUT);
  pinMode(OK, INPUT);
  pinMode(CANCEL, INPUT);

  // Setup the DHT22 sensor pin and type
  dhtSensor.setup(DHT, DHTesp::DHT22);

  // Start serial communication for debugging and logging
  Serial.begin(115200);

  // Initialize I2C communication
  Wire.begin();

  // Check if OLED display is connected on the expected I2C address
  if (!scanI2CDevice(SCREEN_ADDRESS))
  {
    Serial.println(F("Halting due to missing display..."));
    // Halt program if no display found
    while (true)
    {
      delay(1000);
    }
  }

  // Connect to WiFi network with given SSID, password, and channel
  WiFi.begin(WIFI_SSID, WIFI_PASS, WIFI_CHANNEL);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(250); // Wait until connected
  }

  // Print WiFi connection status and IP address
  Serial.println("");
  Serial.println("WiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  delay(TIME_MID); // Wait before proceeding

  // Configure time via NTP using defined time zone and server
  configTime(TZ_offset, UTC_OFFSET_DST, NTP_SERVER);
  update_time();

  // Initialize OLED display with proper settings
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 initialization failed"));
    // Halt program if display initialization fails
    while (true)
    {
      delay(1000);
    }
  }
  // Initialize timers to current time at setup to avoid immediate triggers
  unsigned long currentTime = millis();
  lastMenuCheck = currentTime;
  lastTestCheck = currentTime;
  lastButtonCheck = currentTime;
  lastSensorCheck = currentTime;
  lastTimeUpdate = currentTime;
  lastMedicineCheck = currentTime;

  // Clear previous display content and show welcome message
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(F("Welcome to Medibox!"));
  display.display();
  delay(TIME_MID);
}
