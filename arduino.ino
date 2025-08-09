#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  // I2C LCD: address 0x27, 16 columns, 2 rows

// Pins
const int MQ2_PIN    = A0;
const int FLAME_PIN  = 8;
const int BUZZER_PIN = 9;

// Thresholds
const int GAS_THRESHOLD    = 300;
const int SMOKE_THRESHOLD  = 350;

void setup() {
  Serial.begin(9600); // For ESP32 communication
  lcd.init();
  lcd.backlight();

  pinMode(FLAME_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Welcome message
  lcd.setCursor(0, 0);
  lcd.print("Welcome to Gas/");
  lcd.setCursor(0, 1);
  lcd.print("Fire Det. System");
  delay(3000);
  lcd.clear();
}

void loop() {
  int mq2Val = analogRead(MQ2_PIN);
  int flameVal = digitalRead(FLAME_PIN);
  bool fireDetected  = (flameVal == LOW);
  bool gasDetectedMid = (mq2Val > GAS_THRESHOLD && mq2Val <= SMOKE_THRESHOLD);
  bool gasDetectedHigh = (mq2Val > SMOKE_THRESHOLD);

  lcd.clear();

  if (fireDetected) {
    lcd.setCursor(4, 0); // Center "ALERT!"
    lcd.print("ALERT!");
    lcd.setCursor(0, 1);
    lcd.print("Fire: Detected");
    Serial.println("FIRE ALERT");
    digitalWrite(BUZZER_PIN, HIGH);

  } else if (gasDetectedMid) {
    lcd.setCursor(4, 0); // Center "ALERT!"
    lcd.print("ALERT!");
    lcd.setCursor(0, 1);
    lcd.print("Gas: Mid");
    Serial.println("GAS MID ALERT");
    digitalWrite(BUZZER_PIN, HIGH);

  } else if (gasDetectedHigh) {
    lcd.setCursor(4, 0);
    lcd.print("ALERT!");
    lcd.setCursor(0, 1);
    lcd.print("Gas: High");
    Serial.println("GAS HIGH ALERT");
    digitalWrite(BUZZER_PIN, HIGH);

  } else {
    lcd.setCursor(0, 0);
    lcd.print("Gas: Low       ");
    lcd.setCursor(0, 1);
    lcd.print("Fire: Clear    ");
    Serial.println("All Safe");
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(500);
}