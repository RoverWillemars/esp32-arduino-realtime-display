// Board test: prints a line every second.
#include <Arduino.h>

const unsigned long INTERVAL_MS = 1000;
unsigned long lastTick = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  if (millis() - lastTick >= INTERVAL_MS) {
    lastTick += INTERVAL_MS;
    Serial.println("Hello from the ESP32");
  }
}
