#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

struct Sensor {
private:
  byte hallPin;
  bool _hasBeenOpened;
  bool _isOpenState;
  bool _previousIsOpenState;
  long _lastOpened;

public:
  void init(const byte hallPin) {
    this->hallPin = hallPin;
    pinMode(hallPin, INPUT_PULLUP);  // Use INPUT if your module has a built-in resistor
  }
  bool isOpen() {
    return this->_isOpenState;
  }
  bool wasOpenOnLastCheck() {
    return this->_previousIsOpenState;
  }
  bool hasBeenOpened() {
    return this->_hasBeenOpened;
  }
  bool lastOpened() {
    return this->_lastOpened;
  }
  void check() {
    const int sensorState = digitalRead(this->hallPin);
    this->_previousIsOpenState = this->_isOpenState;
    if (sensorState == HIGH) {
      this->_isOpenState = true;
      this->_lastOpened = millis();
      this->_hasBeenOpened = true;
      Serial.println("open");
    } else {
      this->_isOpenState = false;
      Serial.println("closed");
    }
  }
};

#endif
