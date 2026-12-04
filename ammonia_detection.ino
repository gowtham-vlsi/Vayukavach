
#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// =================================
// 1. WIFI CONFIGURATION
// =================================

const char* ssid = "SHABITH";
const char* password = "12345678";

// Replace with your laptop's IPv4 address
const char* serverURL = "http://172.16.128.229:5000/data";

// =================================
// 2. PIN CONFIGURATION
// =================================

#define MQ_PIN 34
#define LED_PIN 19

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// =================================
// 3. COMPONENT OBJECTS
// =================================

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

RTC_DS3231 rtc;

// =================================
// 4. SENSOR CONFIGURATION
// =================================

// Keep zero until baseline readings
// have been collected and reviewed.

const int BASELINE_RAW = 0;

// Demonstration anomaly margin.
// NOT an ammonia safety threshold.

const int DEMO_MARGIN = 400;

unsigned long lastSend = 0;

// =================================
// 5. READ MQ-135 SENSOR
// =================================

int readSensor() {

  long total = 0;

  for (int i = 0; i < 10; i++) {

    total += analogRead(MQ_PIN);

    delay(10);
  }

  return total / 10;
}

// =================================
// 6. SETUP
// =================================

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  analogReadResolution(12);

  Wire.begin(21, 22);

  // OLED initialization

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C
  )) {

    Serial.println("OLED ERROR");

    while (true) delay(100);
  }

  // RTC initialization

  if (!rtc.begin()) {

    Serial.println("RTC ERROR");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextColor(SSD1306_WHITE);
    display.println("RTC NOT FOUND");
    display.display();

    while (true) delay(100);
  }

  if (rtc.lostPower()) {

    Serial.println(
      "RTC battery/time needs checking!"
    );
  }

  // Initial OLED message

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.println("AMMONIA MONITOR");
  display.println();
  display.println("Starting system...");

  display.display();

  // WiFi connection

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  unsigned long start = millis();

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - start < 20000
  ) {

    delay(500);

    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("\nWiFi Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println("\nWiFi connection failed");
  }
}

// =================================
// 7. MAIN LOOP
// =================================

void loop() {

  // Read sensor

  int gasValue = readSensor();

  // Read RTC

  DateTime now = rtc.now();

  char dateTime[25];

  snprintf(
    dateTime,
    sizeof(dateTime),
    "%04d-%02d-%02d %02d:%02d:%02d",
    now.year(),
    now.month(),
    now.day(),
    now.hour(),
    now.minute(),
    now.second()
  );

  // Demonstration anomaly detection

  bool warning = false;

  if (BASELINE_RAW > 0) {

    warning =
      gasValue > (BASELINE_RAW + DEMO_MARGIN);
  }

  // LED indication

  digitalWrite(
    LED_PIN,
    warning ? HIGH : LOW
  );

  // =================================
  // 8. OLED DISPLAY
  // =================================

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);

  display.println("AIR MONITORING");

  display.print("MQ135: ");
  display.println(gasValue);

  display.print("Date: ");

  display.print(now.day());
  display.print("/");
  display.print(now.month());
  display.print("/");
  display.println(now.year());

  display.print("Time: ");

  if (now.hour() < 10) display.print("0");

  display.print(now.hour());
  display.print(":");

  if (now.minute() < 10) display.print("0");

  display.print(now.minute());
  display.print(":");

  if (now.second() < 10) display.print("0");

  display.println(now.second());

  display.print("Status: ");

  display.println(
    warning ? "ANOMALY" : "NORMAL"
  );

  display.print("WiFi: ");

  display.println(
    WiFi.status() == WL_CONNECTED
    ? "CONNECTED"
    : "OFFLINE"
  );

  display.display();

  // =================================
  // 9. SERIAL MONITOR
  // =================================

  Serial.print("Time: ");
  Serial.print(dateTime);

  Serial.print(" | MQ135: ");
  Serial.print(gasValue);

  Serial.print(" | Status: ");

  Serial.println(
    warning ? "ANOMALY" : "NORMAL"
  );

  // =================================
  // 10. SEND DATA TO PYTHON BACKEND
  // =================================

  if (millis() - lastSend >= 2000) {

    lastSend = millis();

    if (WiFi.status() == WL_CONNECTED) {

      HTTPClient http;

      http.begin(serverURL);

      http.addHeader(
        "Content-Type",
        "application/json"
      );

      String json = "{";

      json += "\"sensor_value\":";
      json += String(gasValue);

      json += ",\"timestamp\":\"";
      json += String(dateTime);

      json += "\",\"warning\":";
      json += warning ? "true" : "false";

      json += "}";

      int response = http.POST(json);

      Serial.print("HTTP Response: ");

      Serial.println(response);

      http.end();
    }
  }

  delay(500);
}
