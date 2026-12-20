// Sends messages to the Arduino one at a time, with retries.
#pragma once
#include <Arduino.h>

namespace ArduinoLink {
// client and id say who sent the key, so the result can be reported back.
struct KeyRequest {
  uint32_t client;
  uint32_t id;
  char key;
};
typedef void (*ResultHandler)(const KeyRequest &request, bool received);

void begin(ResultHandler onResult);
// Call on every loop().
void update();
bool isOnline();

// Safe to call from a WebSocket callback. False if the key is not A-Z, a-z
// or 0-9, or if the queue is full.
bool queueKey(uint32_t client, uint32_t id, char key);

// Call these two from loop() only. Address "0" means Wi-Fi is down.
void setAddress(const char *address);
void setPages(uint16_t count);
}
