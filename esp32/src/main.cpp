// Link test: sends a new key to the Arduino every 3 seconds.
#include <Arduino.h>

#include "ArduinoLink.h"

const char TEST_KEYS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
const uint32_t TEST_INTERVAL_MS = 3000;
uint32_t lastKey = 0;
uint32_t keyCount = 0;
bool wasOnline = false;

void showResult(const ArduinoLink::KeyRequest &request, bool received) {
  Serial.printf("Key %c: %s\n", request.key, received ? "received" : "FAILED");
}

void setup() {
  Serial.begin(115200);
  Serial.println("Link test started, Arduino offline");
  ArduinoLink::begin(showResult);
}

void loop() {
  ArduinoLink::update();

  if (ArduinoLink::isOnline() != wasOnline) {
    wasOnline = !wasOnline;
    Serial.println(wasOnline ? "Arduino online" : "Arduino offline");
  }

  if (millis() - lastKey >= TEST_INTERVAL_MS) {
    lastKey = millis();
    if (wasOnline) {
      char key = TEST_KEYS[keyCount % (sizeof(TEST_KEYS) - 1)];
      ArduinoLink::queueKey(0, keyCount++, key);
    }
  }
}
