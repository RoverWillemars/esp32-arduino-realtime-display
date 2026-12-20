// Screen test: red, green, blue, then a text page, repeating.
#include <Arduino.h>

#include "Display.h"

const unsigned long STEP_MS = 3000;
unsigned long lastStep = 0;
uint8_t step = 0;

void showStep() {
  unsigned long start = millis();
  Display::showTest(step);
  Serial.print(F("Test step "));
  Serial.print(step);
  Serial.print(F(" drawn in ms: "));
  Serial.println(millis() - start);
}

void setup() {
  Serial.begin(9600);
  Display::begin();
  showStep();
  lastStep = millis();
}

void loop() {
  if (millis() - lastStep >= STEP_MS) {
    step = (step + 1) % Display::TEST_STEPS;
    showStep();
    lastStep = millis();
  }
}
