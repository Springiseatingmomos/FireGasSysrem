#define BLYNK_TEMPLATE_ID "TMPL6hgteDz0Z"
#define BLYNK_TEMPLATE_NAME "FireGasSensor"
#define BLYNK_AUTH_TOKEN "KU3Jx_xQbJl1baNrqMyogAWz5gyXQDCC"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Salsabil";
char pass[] = "12345678";

// Cooldown timers
unsigned long lastGas = 0, lastFire = 0;
const unsigned long cooldown = 10000; // 10 seconds

void setup() {
  Serial.begin(9600); // Debug
  Serial2.begin(9600, SERIAL_8N1, 16, 17); // RX on GPIO16 (connect to Arduino TX)

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  if (Serial2.available()) {
    String msg = Serial2.readStringUntil('\n');
    msg.trim();

    unsigned long now = millis();

    if (msg == "FIRE ALERT" && now - lastFire > cooldown) {
      Blynk.logEvent("alert", "🔥 Fire Detected!");
      Serial.println("Sent: Fire Alert");
      lastFire = now;

    } else if ((msg == "GAS MID ALERT" || msg == "GAS HIGH ALERT") && now - lastGas > cooldown) {
      Blynk.logEvent("alert", "💨 " + msg);
      Serial.println("Sent: " + msg);
      lastGas = now;

    } else if (msg == "All Safe") {
      Serial.println("Status: All Clear");
    } else {
      Serial.println("Ignored: " + msg);
    }
  }
}