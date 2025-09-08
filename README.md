![Smart Medibox System Architecture](./ESP32_cct_diagram.png)

# Smart Medibox - EN5006 Programming Assignment 1 💊



## 🔗 Useful Links
- [ESP32 pinouts](https://www.upesy.com/blogs/tutorials/esp32-pinout-reference-gpio-pins-ultimate-guide) - ESP32 pinouts
- [Wokwi Simulator](https://wokwi.com) - Online Arduino simulator
- [PlatformIO Documentation](https://docs.platformio.org/) - Development platform
- [ESP32 Datasheet](https://www.espressif.com/en/products/socs/esp32) - Official documentation
- [Project Repository](https://github




A sophisticated IoT-based smart medicine box designed for medication adherence through automated alarms, environmental monitoring, and an intuitive user interface. Built on ESP32 platform for EN5006 Electronic Product Development course.

## 📋 Assignment Requirements Fulfilled

✅ **All functionality implemented as per assignment specifications:**

1. **Menu System with Complete Options**

   - Set time zone by taking UTC offset as input
   - Set 2 individual alarms with custom times
   - View active alarms status
   - Delete specific alarms

2. **NTP Time Synchronization**

   - Fetches time from NTP server over Wi-Fi
   - Displays current time in selected time zone on OLED
   - Automatic time updates every 5 minutes

3. **Alarm System**

   - Rings alarm with proper visual and audible indications
   - Two configurable daily alarms
   - Stop alarm using push button
   - Snooze functionality (5-minute delay)

4. **Environmental Monitoring**

   - DHT22 sensor for temperature and humidity
   - Warnings when healthy limits:
     - **Temperature**: 24°C ≤ Temp ≤ 32°C
     - **Humidity**: 65% ≤ Humidity ≤ 80%
   - Distinct alerts for temperature and humidity warnings

5. **User Interface**
   - Four-button navigation (UP, DOWN, OK, CANCEL)
   - OLED display for clear information presentation
   - Accessibility-focused design

## 🌟 Key Features

- **🔄 Automated Medication Alarms** - Two configurable daily alarms
- **🌡️ Environmental Monitoring** - DHT22 sensor for temperature/humidity
- **⏰ WiFi Time Synchronization** - Automatic NTP time sync
- **📺 Intuitive OLED Interface** - 128x64 pixel SSD1306 display
- **🎮 Tactile User Control** - Four-button interface
- **🔊 Audible & Visual Alerts** - Buzzer with multi-color LED indicators
- **⚙️ Configurable Settings** - Customizable alarms and timezone
- **🔧 PlatformIO & Wokwi Compatible** - Tested on both environments
- **♿ Accessibility Focused** - Designed for users with disabilities
- **⏱️ Optimized Timing** - Intelligent scheduling prevents conflicts

## 🧪 Testing & Development Environment

### 🖥️ PlatformIO on VSCode (Primary Development)

- **Platform**: Visual Studio Code with PlatformIO extension
- **Framework**: Arduino framework for ESP32
- **Testing**: Full hardware integration testing
- **Benefits**: Advanced debugging, serial monitor integration

### 🌐 Wokwi Online Simulator (Rapid Prototyping)

- **Platform**: Wokwi Arduino Simulator (browser-based)
- **Testing**: Virtual hardware simulation
- **Benefits**: No physical hardware required, rapid prototyping

**✅ Both environments fully supported** with configuration files included.

## 🛠️ Hardware Components

| Component            | Quantity | Notes                    |
| :------------------- | :------- | :----------------------- |
| ESP32 Dev Module     | 1        | Main microcontroller     |
| SSD1306 OLED Display | 1        | I2C interface, 128x64    |
| DHT22 Sensor         | 1        | Temperature & humidity   |
| Active Buzzer        | 1        | Audible alerts           |
| LED (Red)            | 1        | Critical alerts/warnings |
| LED (Blue)           | 1        | Status/information       |
| Push Buttons         | 4        | UP, DOWN, OK, CANCEL     |
| Resistor (100Ω)      | 1        | Buzzer current limiting  |
| Resistors (220Ω)     | 2        | For LEDs                 |
| Resistors (1KΩ)      | 4        | For buttons              |
| Breadboard/PCB       | 1        | Circuit foundation       |
| Jumper Wires         | -        | Connections              |

## 📋 Pinout Configuration

| GPIO     | Component | Purpose         |
| :------- | :-------- | :-------------- |
| 18       | Buzzer    | Audible alerts  |
| 19       | LED       | Blue (Status)   |
| 23       | LED       | Red (Alert)     |
| 27       | Button    | UP navigation   |
| 26       | Button    | DOWN navigation |
| 25       | Button    | CANCEL/back     |
| 14       | Button    | OK/confirm      |
| 32       | Sensor    | DHT22 Data      |
| SDA (21) | OLED      | I2C Data        |
| SCL (22) | OLED      | I2C Clock       |

## 🚀 Software Setup & Installation

### Prerequisites

- Arduino IDE or PlatformIO (Recommended)
- ESP32 board support package

📄 License
MIT License - see LICENSE file for details.

🙏 Acknowledgments
Libraries: Adafruit (SSD1306, GFX), beegee_tokyo (DHTesp)

Development Tools: PlatformIO on VSCode, Wokwi Simulator

Course: EN5006 Electronic Product Development

Inspiration: Medication adherence and healthcare outcomes

⚠️ Disclaimer
This device is a prototype for educational purposes. Always consult healthcare professionals regarding medication schedules. Not responsible for missed doses or health-related issues.
