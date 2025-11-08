#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "HX711.h"

#define DOUT 4
#define CLK 5

HX711 scale;
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Change 0x27 → 0x3F if LCD not working

float calibration_factor = 37500;  // Adjust for grams

void setup() {
  Serial.begin(57600);
  lcd.init();
  lcd.backlight();

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print("Weight Machine");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);

  scale.begin(DOUT, CLK);
  scale.set_scale(calibration_factor);
  scale.tare();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Weight:");
}

void loop() {
  // Read weight in grams
  float weight = scale.get_units(5) * 1000.0;  // convert kg → g

  // Display weight on LCD
  lcd.setCursor(0, 1);
  lcd.print("                "); // clear line
  lcd.setCursor(0, 1);
  lcd.print(weight, 1);
  lcd.print(" g");

  // Print on Serial Monitor
  Serial.print("Weight: ");
  Serial.print(weight, 1);
  Serial.print(" g  |  Calib: ");
  Serial.println(calibration_factor);

  // Calibration adjustment via Serial
  if (Serial.available()) {
    char temp = Serial.read();
    if (temp == '+') calibration_factor += 10;
    else if (temp == '-') calibration_factor -= 10;
    scale.set_scale(calibration_factor);
  }

  delay(300);
}
