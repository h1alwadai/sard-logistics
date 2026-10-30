/*
  SARD Logistics — Cold-chain sensor node (prototype)
  سَرْد اللوجستية — عقدة مستشعر سلسلة التبريد (نموذج أولي)

  Board  : ESP32 Dev Module
  Sensor : DHT22 (AM2302) temperature & humidity
  Alert  : LED + active buzzer when temperature leaves the allowed range

  What it does
  - Reads temperature and humidity every READ_INTERVAL_MS.
  - Raises a local alarm (LED + buzzer) immediately when the reading is
    outside [TEMP_MIN, TEMP_MAX] for ALERT_CONFIRM_READS readings in a row.
  - Sends each reading as JSON to SERVER_URL over Wi-Fi (HTTP POST).
  - Keeps working offline: if Wi-Fi drops, it still alarms locally and
    prints readings to the serial monitor.

  Libraries (Arduino Library Manager)
  - "DHT sensor library" by Adafruit
  - "Adafruit Unified Sensor" by Adafruit

  Wiring
  - DHT22 VCC  -> 3V3
  - DHT22 DATA -> GPIO 4  (10k pull-up to 3V3 if your module has none)
  - DHT22 GND  -> GND
  - LED (+)    -> GPIO 2 through 220 ohm resistor, (-) -> GND
  - Buzzer (+) -> GPIO 15, (-) -> GND

  Setup
  - Copy config.example.h to config.h and fill in your Wi-Fi and server.
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include "config.h"

#define DHT_PIN     4
#define DHT_TYPE    DHT22
#define LED_PIN     2
#define BUZZER_PIN  15

const unsigned long READ_INTERVAL_MS = 5000;   // DHT22 needs >= 2 s between reads
const int ALERT_CONFIRM_READS = 2;             // ignore a single noisy reading

DHT dht(DHT_PIN, DHT_TYPE);

unsigned long lastRead = 0;
int outOfRangeCount = 0;
bool alarmOn = false;
unsigned long readingsSent = 0;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  Serial.printf("Connecting to Wi-Fi \"%s\"", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
    delay(400);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " connected" : " offline (will retry)");
}

void setAlarm(bool on) {
  if (on == alarmOn) return;
  alarmOn = on;
  digitalWrite(LED_PIN, on ? HIGH : LOW);
  Serial.println(on ? "!! ALERT: temperature out of range" : "Temperature back in range");
}

void sendReading(float t, float h, bool outOfRange) {
  if (WiFi.status() != WL_CONNECTED) return;

  String body = "{";
  body += "\"device_id\":\"" + String(DEVICE_ID) + "\",";
  body += "\"shipment_id\":\"" + String(SHIPMENT_ID) + "\",";
  body += "\"temperature\":" + String(t, 1) + ",";
  body += "\"humidity\":" + String(h, 1) + ",";
  body += "\"temp_min\":" + String(TEMP_MIN, 1) + ",";
  body += "\"temp_max\":" + String(TEMP_MAX, 1) + ",";
  body += "\"alert\":" + String(outOfRange ? "true" : "false") + ",";
  body += "\"uptime_ms\":" + String(millis());
  body += "}";

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(body);
  http.end();

  if (code > 0) {
    readingsSent++;
  } else {
    Serial.printf("Send failed (%d)\n", code);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  dht.begin();
  Serial.println("\nSARD sensor node starting");
  Serial.printf("Allowed range: %.1f .. %.1f C\n", TEMP_MIN, TEMP_MAX);
  connectWiFi();
}

void loop() {
  // Buzzer beeps (0.2 s on / 0.8 s off) while the alarm is active
  digitalWrite(BUZZER_PIN, (alarmOn && (millis() % 1000) < 200) ? HIGH : LOW);

  if (millis() - lastRead < READ_INTERVAL_MS) return;
  lastRead = millis();

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (isnan(h) || isnan(t)) {
    Serial.println("Sensor read failed — check wiring");
    return;
  }

  bool outOfRange = (t < TEMP_MIN || t > TEMP_MAX);
  outOfRangeCount = outOfRange ? outOfRangeCount + 1 : 0;
  setAlarm(outOfRangeCount >= ALERT_CONFIRM_READS);

  Serial.printf("T=%.1f C  H=%.1f %%  %s\n", t, h, outOfRange ? "OUT OF RANGE" : "ok");

  connectWiFi();
  sendReading(t, h, outOfRange);
}
