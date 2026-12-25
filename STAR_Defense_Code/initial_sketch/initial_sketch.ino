/************************************************************
   STAR DEFENSE - FINAL ESP32 CODE
   Hardware:
   - ESP32 DevKit
   - KY-037 Sound Sensor (AO -> GPIO34)
   - SW-420 Vibration Sensor (DO -> GPIO27)
   - DHT11 Temp Sensor (DATA -> GPIO14)

   Features:
   - Blynk phone notifications
   - Break-in detection:
        1) Loud sound + vibration together
        2) Repeated vibration hits
   - Heat warning detection
   - Serial Monitor live readings
   - Cooldowns to reduce spam notifications

************************************************************/

// Copy secrets.example.h to secrets.h and enter your own Blynk and Wi-Fi settings.
#include "secrets.h"  // Define the template before including Blynk.

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// ---------------- WIFI ----------------
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASSWORD;

// ---------------- PINS ----------------
#define SOUND_PIN      34     // KY-037 AO
#define VIB_PIN        27     // SW-420 DO
#define DHT_PIN        14     // DHT11 DATA
#define BUZZER_PIN     22     // Buzzer +

// ---------------- SENSOR SETUP ----------------
                    #define DHTTYPE DHT11
DHT dht(DHT_PIN, DHTTYPE);

// ---------------- THRESHOLDS ----------------
// PROTOTYPE 3
int soundThreshold = 500;

// Temperature threshold (Celsius)
float heatThreshold = 43.0; 

// Repeated vibration logic
int vibHitThreshold = 5;          // number of hits,
unsigned long vibWindow = 7000;   // time window in ms

// // PROTOTYPE 2
// // Sound threshold (0 - 4095)
// // Increase if too sensitive
// int soundThreshold = 450;

// // Temperature threshold (Celsius)
// float heatThreshold = 37.0; 

// // Repeated vibration logic
// int vibHitThreshold = 4;          // number of hits,
// unsigned long vibWindow = 8000;   // time window in ms

// // PROTOTYPE 1
// // Sound threshold (0 - 4095)
// // Increase if too sensitive
// int soundThreshold = 400;

// // Temperature threshold (Celsius)
// float heatThreshold = 30.0; 

// // Repeated vibration logic
// int vibHitThreshold = 3;          // number of hits,
// unsigned long vibWindow = 10000;   // time window in ms

// ---------------- COOLDOWNS ----------------
unsigned long breakinCooldown = 30000; // 30 sec
unsigned long heatCooldown    = 60000; // 60 sec

// ---------------- TIMERS ----------------
unsigned long lastBreakinAlert = 0;
unsigned long lastHeatAlert = 0;

unsigned long lastStatusPrint = 0;
unsigned long statusInterval = 1000;

unsigned long vibHits[20];
int vibCount = 0;

// ----------------------------------------------------

void setup() {
  Serial.begin(115200);

  pinMode(VIB_PIN, INPUT);
  pinMode(SOUND_PIN, INPUT);

  dht.begin();

  Serial.println("Connecting to WiFi...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("STAR DEFENSE ONLINE");
}

// ----------------------------------------------------

void loop() {
  Blynk.run();

  // Read sensors
  int soundValue = analogRead(SOUND_PIN);
  int vibValue   = digitalRead(VIB_PIN);   // HIGH or LOW
  float tempC    = dht.readTemperature();

  unsigned long now = millis();

  // ================= SERIAL STATUS =================
  if (now - lastStatusPrint > statusInterval) {
    lastStatusPrint = now;

    Serial.print("Sound: ");
    Serial.print(soundValue);

    Serial.print(" | Vib: ");
    Serial.print(vibValue);

    Serial.print(" | Temp: ");
    Serial.print(tempC);

    Serial.println(" C");
  }

  // ================= BREAK-IN LOGIC =================
  bool loudSound = soundValue > soundThreshold;
  bool vibration = (vibValue == HIGH);

  // Condition 1: Loud sound + vibration together
  if (loudSound && vibration) {
    if (now - lastBreakinAlert > breakinCooldown) {

      Serial.println("BREAK-IN ALERT: Impact detected!");

      for (int i = 0; i < 20; i++) {
        tone(BUZZER_PIN, 400, 300);
        delay(800);
      }

      Blynk.logEvent("breakin_alert", String("STAR DEFENSE: Intruder Alert!"));

      lastBreakinAlert = now;
    }
  }

  // Condition 2: Repeated vibration hits
  if (vibration) {
    registerVibrationHit(now);
  }

  if (recentVibrationHits(now) >= vibHitThreshold) {
    if (now - lastBreakinAlert > breakinCooldown) {

      Serial.println("BREAK-IN ALERT: Repeated impacts!");
      
      // Buzzer alarm
      for (int i = 0; i < 20; i++) {
        tone(BUZZER_PIN, 400, 300);
        delay(800);
      }

      Blynk.logEvent("breakin_alert", "STAR DEFENSE: Signs of forced entry have been detected.");

      lastBreakinAlert = now;
      clearHits();
    }
  }

  // ================= HEAT ALERT =================
  if (!isnan(tempC) && tempC > heatThreshold) {
    if (now - lastHeatAlert > heatCooldown) {

      Serial.println("HEAT ALERT!");

      // Buzzer alarm
      for (int i = 0; i < 20; i++) {
        tone(BUZZER_PIN, 400, 300);
        delay(800);
      }

      Blynk.logEvent("heat_alert", "High Temperature Detected!");

      lastHeatAlert = now;
    }
  }

  /*
  // ================= OPTIONAL KNOCK DETECTION =================
  // Uncomment later if desired

  if (soundValue > 1700 && soundValue < soundThreshold && vibration) {
      Serial.println("Possible knock detected");
  }
  */

  delay(100);
}

// ====================================================
// FUNCTIONS
// ====================================================

void registerVibrationHit(unsigned long t) {

  static unsigned long lastHit = 0;

  // debounce
  if (t - lastHit < 300) return;

  lastHit = t;

  if (vibCount < 20) {
    vibHits[vibCount] = t;
    vibCount++;
  }
}

int recentVibrationHits(unsigned long now) {
  int count = 0;

  for (int i = 0; i < vibCount; i++) {
    if (now - vibHits[i] <= vibWindow) {
      count++;
    }
  }

  return count;
}

void clearHits() {
  vibCount = 0;
}