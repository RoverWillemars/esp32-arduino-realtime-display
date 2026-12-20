// Board test: blinks the built-in LED and prints a line every second.
#include <Arduino.h>

const unsigned long INTERVAL_MS = 1000;
unsigned long lastTick = 0;
bool ledOn = false;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastTick >= INTERVAL_MS) {
    lastTick += INTERVAL_MS;
    ledOn = !ledOn;
    digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
    Serial.println(F("Hello from the Arduino Uno"));
  }
}
