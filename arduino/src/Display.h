// The only module that touches the screen library.
// Each function redraws only its own part of the screen.
#pragma once
#include <Arduino.h>

namespace Display {
void begin();
void setConnected(bool connected);
// Wi-Fi address as text. Empty means Wi-Fi is down.
void setAddress(const char *address);
void setPages(uint16_t count);
void showKey(char key);
void addToHistory(char key);
// Switches to the next background colour and redraws everything.
void nextBackground();
}
