#include <Wire.h>
#include "Adafruit_SGP30.h"

// ESP32 pin assignments
#define SDA_PIN 21
#define SCL_PIN 22
#define BUZZER_PIN 26
#define BUTTON_PIN 14


#define CO2_THRESHOLD 1000

#define CALIBRATION_TIME 120000UL   // 2 minutes
#define MUTE_TIME 60000UL           // 1 minute

Adafruit_SGP30 sgp;

bool muted = false;
bool buzzerOn = false;

unsigned long startTime = 0;
unsigned long muteStartTime = 0;
unsigned long lastPrintTime = 0;

void buzzerOff() {
  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
  buzzerOn = false;
}

void buzzerSound() {
  tone(BUZZER_PIN, 2000);   // 2000 Hz buzzer sound
  buzzerOn = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  buzzerOff();

  Wire.begin(SDA_PIN, SCL_PIN);

  Serial.println("Starting CO2 Monitor System...");
  Serial.println("Initializing SGP30 sensor...");

  if (!sgp.begin()) {
    Serial.println("ERROR: SGP30 sensor not found. Check wiring.");

    while (1) {
      buzzerSound();
      delay(300);
      buzzerOff();
      delay(300);
    }
  }

  Serial.println("Sensor found.");
  Serial.println("Sensor needs 2 minutes to calibrate after every reset/power-on.");

  startTime = millis();
}

void loop() {
  unsigned long currentTime = millis();

  bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);
  bool calibrated = (currentTime - startTime >= CALIBRATION_TIME);

  if (!sgp.IAQmeasure()) {
    Serial.println("Sensor reading failed.");
    buzzerOff();
    delay(1000);
    return;
  }

  int co2 = sgp.eCO2;
  int tvoc = sgp.TVOC;
  float co2Percent = co2 / 10000.0;

  // Button mute logic
  if (buttonPressed && !muted) {
    muted = true;
    muteStartTime = currentTime;
    buzzerOff();
    Serial.println("Button pressed: buzzer muted for 60 seconds.");
  }

  // End mute after 60 seconds
  if (muted && (currentTime - muteStartTime >= MUTE_TIME)) {
    muted = false;
    Serial.println("Mute finished. System is checking CO2 again.");
  }

  // Buzzer control
  if (!calibrated) {
    buzzerOff();
  }
  else if (muted) {
    buzzerOff();
  }
  else if (co2 > CO2_THRESHOLD) {
    buzzerSound();
  }
  else {
    buzzerOff();
  }

  // Serial monitor output every 1 second
  if (currentTime - lastPrintTime >= 1000) {
    lastPrintTime = currentTime;

    Serial.println("---------- CO2 MONITOR ----------");

    Serial.print("CO2 value: ");
    Serial.print(co2);
    Serial.println(" ppm");

    Serial.print("TVOC value: ");
    Serial.print(tvoc);
    Serial.println(" ppb");

    Serial.print("CO2 percentage: ");
    Serial.print(co2Percent, 4);
    Serial.println(" %");

    Serial.print("Button status: ");
    Serial.println(buttonPressed ? "PRESSED" : "NOT PRESSED");

    Serial.print("Muted: ");
    Serial.println(muted ? "YES" : "NO");

    Serial.print("Buzzer status: ");
    Serial.println(buzzerOn ? "ON" : "OFF");

    Serial.print("Calibration status: ");
    if (calibrated) {
      Serial.println("COMPLETE");
    } else {
      Serial.print("WAITING... ");
      Serial.print((CALIBRATION_TIME - (currentTime - startTime)) / 1000);
      Serial.println(" seconds remaining");
    }

    Serial.println("---------------------------------");
  }

  delay(100);
}