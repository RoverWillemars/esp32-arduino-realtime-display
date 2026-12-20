// The only module that touches the screen library.
#pragma once
#include <Arduino.h>

namespace Display {
const uint8_t TEST_STEPS = 4;

void begin();
// Draws one step of the colour and text test (0 to TEST_STEPS - 1).
void showTest(uint8_t step);
}
