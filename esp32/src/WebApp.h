// Wi-Fi, web server and WebSocket.
#pragma once
#include "ArduinoLink.h"

namespace WebApp {
void begin();
// Call on every loop().
void update();
// Tells the page that sent a key whether the Arduino confirmed it.
void reportKey(const ArduinoLink::KeyRequest &request, bool received);
}
