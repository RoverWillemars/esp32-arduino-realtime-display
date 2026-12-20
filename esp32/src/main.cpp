// Wireless key display, ESP32 side. It only passes messages on.
#include <Arduino.h>

#include "ArduinoLink.h"
#include "WebApp.h"

void setup() {
  Serial.begin(115200);
  ArduinoLink::begin(WebApp::reportKey);
  WebApp::begin();
}

void loop() {
  ArduinoLink::update();
  WebApp::update();
}
