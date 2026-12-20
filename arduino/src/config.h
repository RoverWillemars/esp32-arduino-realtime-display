// All pins and settings for the Arduino.
#pragma once
#include <Arduino.h>

// Screen. Every signal goes through a 1k/2k divider (5V -> 3.3V).
// MOSI (D11) and SCK (D13) are fixed by the Uno's SPI hardware.
const uint8_t PIN_TFT_CS = 10;
const uint8_t PIN_TFT_DC = 9;
const uint8_t PIN_TFT_RST = 8;
const uint32_t TFT_SPI_HZ = 4000000;
