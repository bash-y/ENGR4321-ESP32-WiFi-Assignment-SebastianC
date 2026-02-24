#include <WiFi.h> #include <HTTPClient.h> #include <ArduinoJson.h>
#include <Wire.h> #include <LiquidCrystal_I2C.h>

const char* ssid = “Wokwi-GUEST”; const char* pass = ““;

LiquidCrystal_I2C lcd(0x27, 16, 2); const int LED_PIN = 2;

const char* cityName[3] = { “NEW YORK”, “LOS ANGELES”, “SAN ANTONIO” };
const char* tz[3] = { “America/New_York”, “America/Los_Angeles”,
“America/Chicago” };

int i = 0; unsigned long last = 0; const unsigned long interval = 5000;

void blink() { digitalWrite(LED_PIN, HIGH); delay(120);
digitalWrite(LED_PIN, LOW); }

bool getTimeForTZ(const char* timezone, char* out) { HTTPClient http;
String url =
String(“https://timeapi.io/api/Time/current/zone?timeZone=”) + timezone;

http.begin(url); int code = http.GET();

Serial.println(“—————-”); Serial.print(“GET:”); Serial.println(url);
Serial.print(“HTTP:”); Serial.println(code);

if (code != 200) { http.end(); return false; }

String body = http.getString(); http.end();

StaticJsonDocument<2048> doc; DeserializationError err =
deserializeJson(doc, body); if (err) return false;

const char* t = doc[“time”]; if (!t) return false;

strncpy(out, t, 8); out[8] = ‘\0’;

return true; }

void setup() { Serial.begin(115200);

pinMode(LED_PIN, OUTPUT); digitalWrite(LED_PIN, LOW);

Wire.begin(21, 22); lcd.init(); lcd.backlight();

lcd.clear(); lcd.setCursor(0, 0); lcd.print(“Connecting WiFi”);

WiFi.begin(ssid, pass); while (WiFi.status() != WL_CONNECTED) {
delay(250); Serial.print(“.”); }

Serial.println(“connected”); lcd.clear(); lcd.setCursor(0, 0);
lcd.print(“WiFi Connected”); delay(700); }

void loop() { if (millis() - last < interval) return; last = millis();

char t[9];

bool ok = getTimeForTZ(tz[i], t);

if (ok) { digitalWrite(LED_PIN, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(cityName[i]);
    lcd.setCursor(0, 1);
    lcd.print(t);

    blink();

} else { digitalWrite(LED_PIN, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(cityName[i]);
    lcd.setCursor(0, 1);
    lcd.print("API ERROR");

}

i = (i + 1) % 3; }
