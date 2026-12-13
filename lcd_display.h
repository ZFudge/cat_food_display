#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <LiquidCrystal_I2C.h>

#include <Arduino.h>

struct LCDDisplay {

private:
  LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 20, 4);

public:
  // Display DEFAULT state
  void init() {
    this->lcd.init();
    this->lcd.clear();
    this->lcd.backlight();
    this->lcd.setCursor(0, 0);  // row 0
    this->lcd.print("REBOOTED");
    this->lcd.setCursor(0, 1);  // row 1
    this->lcd.print("Not opened yet");
  }
  // Display OPEN state
  void showOpen() {
    this->lcd.clear();
    this->lcd.setCursor(0, 0);  // row 0
    this->lcd.print("Opened!");
    this->lcd.setCursor(0, 1);  // row 1
  }
  // Display TIME SINCE last opened
  void showTimeSinceLastOpened(const long lastOpenedTS) {
    const long diffInSeconds = (millis() - lastOpenedTS) / 1000;
    const int totalMins = floor(diffInSeconds / 60);
    const int hours = floor(totalMins / 60);
    const int minutes = totalMins % 60;
    const int seconds = diffInSeconds % 60;
    this->lcd.clear();
    this->lcd.setCursor(0, 0);  // row 0
    this->lcd.print("Last Opened:");
    this->lcd.setCursor(0, 1);  // row 1
    String s = (String(hours) + " hr " + String(minutes) + " m " + String(seconds) + " s");
    this->lcd.print(s);
  }
};

#endif
