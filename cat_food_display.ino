#include "lcd_display.h"
#include "leds.h"
#include "reed_switch.h"

#define REED_SWITCH_PIN 2
#define RED_LED_PIN 5
#define BLUE_LED_PIN 6

LCDDisplay display;
LEDs leds;
ReedSwitch reed;

void setup() {
  Serial.begin(9600);

  reed.init(REED_SWITCH_PIN);
  display.init();
  leds.init(RED_LED_PIN, BLUE_LED_PIN);
}

void loop() {
  reed.check();

  if (reed.isOpen() && !reed.wasOpenOnLastCheck()) {
    display.showOpen();
    leds.allOff();
  } else if (!reed.isOpen() && reed.hasBeenOpened()) {
    const long lastOpenedMillis = reed.lastOpened();
    display.showTimeSinceLastOpened(lastOpenedMillis);
    if (11 < lastOpenedMillis / 1000 / 60 / 60) {
      leds.red();
    }
    leds.blue();
  }
  delay(1000);
}
