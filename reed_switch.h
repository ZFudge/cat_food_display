#ifndef REED_SWITCH_H
#define REED_SWITCH_H

struct ReedSwitch {
private:
  byte pin;
  bool _hasBeenOpened;
  bool _isOpenState;
  bool _previousIsOpenState;
  long _lastOpened;

public:
  void init(const byte pin) {
    this->pin = pin;
    pinMode(pin, INPUT_PULLUP);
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

  long lastOpened() {
    return this->_lastOpened;
  }

  void check() {
    const int sensorState = digitalRead(this->pin);
    this->_previousIsOpenState = this->_isOpenState;
    if (sensorState == HIGH) {
      Serial.print("open   ");
      this->_isOpenState = true;
      this->_lastOpened = millis();
      this->_hasBeenOpened = true;
    } else {
      Serial.print("closed ");
      this->_isOpenState = false;
    }
    Serial.println("_lastOpened " + String(this->_lastOpened) + " millis() " + String(millis()));
  }
};

#endif
