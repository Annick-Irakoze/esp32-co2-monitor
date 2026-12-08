# ESP32 CO2 Monitor with Buzzer Alarm

An ESP32 project that watches the air in a room. An SGP30 sensor measures CO2 levels, and when the CO2 goes too high, a buzzer sounds the alarm.

## About the project

Indoor CO2 builds up when a room is full of people and the air is not fresh. Above about 1000 ppm, air quality is considered poor. This project keeps an eye on it: it reads the sensor continuously, prints the readings to the Serial Monitor, and sounds a buzzer when the CO2 passes 1000 ppm. A button mutes the buzzer for one minute, for times when you know about the alarm and do not need to keep hearing it.

## How it works

- The SGP30 sensor reports eCO2 (in ppm) and TVOC (in ppb) over I2C
- After every power-on or reset, the sensor needs 2 minutes to calibrate. The buzzer stays off during calibration so it never alarms on readings that are not ready
- Once calibrated, the buzzer (2000 Hz) sounds whenever CO2 is above 1000 ppm and stops when the air clears
- Pressing the button mutes the buzzer for 60 seconds. After a minute, the system goes back to checking and alarms again if the CO2 is still high
- If the sensor is not found at startup, the buzzer beeps on and off as an error signal
- Every second, the Serial Monitor prints the CO2 and TVOC values, the CO2 percentage, and the status of the button, mute, buzzer, and calibration

## Tech used

- ESP32 microcontroller
- C++ with the Arduino framework, written in Arduino IDE
- Adafruit SGP30 air quality sensor (eCO2 and TVOC)
- Piezo buzzer and a push button
- Libraries: Wire, Adafruit SGP30

## Wiring

- SGP30 on I2C: SDA on GPIO 21, SCL on GPIO 22
- Buzzer on GPIO 26
- Button on GPIO 14 (to ground, using the ESP32's internal pull-up)

## How to run it

1. Wire the sensor, buzzer, and button as above
2. Open the sketch in Arduino IDE, select your ESP32 board, and upload
3. Open the Serial Monitor at 115200 baud
4. Wait 2 minutes for calibration to complete, then the alarm is live

## Files

- The `.ino` sketch: all of the code, including sensor setup, calibration timing, the mute logic, and the buzzer control
