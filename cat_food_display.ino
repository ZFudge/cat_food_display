#include "lcd_display.h"
#include "leds.h"
#include "sensor.h"

#define HALL_PIN 2

LCDDisplay display;
LEDs leds;
Sensor sensor;

void setup() {
  Serial.begin(9600);

  sensor.init(HALL_PIN);
  display.init();
}

void loop() {
  sensor.check();

  if (sensor.isOpen() && !sensor.wasOpenOnLastCheck()) {
    display.showOpen();
    leds.allOff();
  } else if (!sensor.isOpen() && sensor.hasBeenOpened()) {
    const long lastOpenedMillis = sensor.lastOpened();
    display.showTimeSinceLastOpened(lastOpenedMillis);
    if (11 < lastOpenedMillis / 1000 / 60 / 60) {
      leds.red();
    }
    leds.blue();
  }
  delay(1000);
}
