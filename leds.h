#ifndef LEDS_H
#define LEDS_H


#include <Arduino.h>

struct LEDs {

private:
  byte redPin;
  byte bluePin;

public:
  void init(const byte redPin, const byte bluePin) {
    this->redPin = redPin;
    this->bluePin = bluePin;
    pinMode(redPin, OUTPUT);
    pinMode(bluePin, OUTPUT);
  }
  void red() {
    digitalWrite(this->redPin, HIGH);
  }
  void blue() {
    digitalWrite(this->bluePin, HIGH);
  }
  void allOff() {
    digitalWrite(this->redPin, LOW);
    digitalWrite(this->bluePin, LOW);
  }
};

#endif
