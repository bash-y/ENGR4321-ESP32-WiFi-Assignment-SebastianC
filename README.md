# ENGR4321-ESP32-WiFi-Assignment  
## ESP32 World Clock (WiFi + API + JSON)

**Student:** Sebastian Cadena  
**Course:** ENGR 4321 – Microcontroller and Embedded Systems  

---

## 1. Project Overview

This project demonstrates ESP32 wireless communication using WiFi, HTTPS API requests, and JSON data parsing.  

The ESP32 connects to the **Wokwi-GUEST** network and retrieves real-time clock data from a public web API (TimeAPI.io). The returned JSON data is parsed and displayed on a 16x2 I2C LCD screen.  

The system automatically cycles through three cities:

- New York  
- Los Angeles  
- San Antonio  

A red LED provides system feedback by blinking after each successful API update.

This project satisfies the assignment requirements for:
- WiFi connectivity  
- Web API communication  
- JSON data exchange  
- Input and output integration  

---

## 2. System Block Diagram

```
ESP32
   ↓
WiFi (Wokwi-GUEST)
   ↓
TimeAPI.io (HTTPS JSON)
   ↓
JSON Parsing (ArduinoJson)
   ↓
LCD Display + Serial Output
   ↓
LED Status Indicator
```

---

## 3. Hardware Connections

### GPIO Connections

- GPIO 21 → I2C SDA (LCD)  
- GPIO 22 → I2C SCL (LCD)  
- GPIO 2 → LED (220Ω resistor to GND)  
- WiFi Network → Wokwi-GUEST (no password required)  

---

## 4. WiFi and API Interaction

The ESP32 connects using:

```cpp
WiFi.begin("Wokwi-GUEST", "");
```

The system sends HTTPS GET requests to:

```
https://timeapi.io/api/Time/current/zone?timeZone=America/New_York
https://timeapi.io/api/Time/current/zone?timeZone=America/Los_Angeles
https://timeapi.io/api/Time/current/zone?timeZone=America/Chicago
```

The API returns JSON formatted data such as:

```json
{
  "time": "23:37:08",
  "hour": 23,
  "minute": 37,
  "seconds": 8
}
```

The program extracts the `"time"` field and displays it in HH:MM:SS format on the LCD.

---

## 5. Input and Output

### Input
- Cloud-based time data from TimeAPI.io (JSON response)

### Output
- 16x2 I2C LCD displaying city and time  
- Serial Monitor logging HTTP codes  
- LED blinking on successful update  

---

## 6. Simulation Results

### WiFi Connected Display

### New York Time

### Los Angeles Time


### San Antonio Time

---

## 7. Wokwi Simulation Link

```
https://wokwi.com/projects/456815163738470401
```

---

## 8. Source Code

The complete `.ino` file is included in this repository.

---

## 9. Discussion

This project demonstrates an Internet-connected embedded system using the ESP32 platform. The system successfully connects to WiFi, retrieves data from a cloud API using HTTPS, parses JSON formatted data, and displays formatted time information on an I2C LCD display.  

The LED provides simple visual feedback confirming successful API communication.  

This implementation reinforces embedded networking, client-server interaction, and structured data handling using JSON.
