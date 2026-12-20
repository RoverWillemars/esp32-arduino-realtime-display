// All pins and settings for the Arduino.
#pragma once
#include <Arduino.h>

// Screen. Every signal goes through a 1k/2k divider (5V -> 3.3V).
// MOSI (D11) and SCK (D13) are fixed by the Uno's SPI hardware.
const uint8_t PIN_TFT_CS = 10;
const uint8_t PIN_TFT_DC = 9;
const uint8_t PIN_TFT_RST = 8;
const uint32_t TFT_SPI_HZ = 4000000;

// Link. 1 = type messages in the USB serial monitor, 0 = ESP32 on D2/D3.
#define LINK_USE_USB 1
const uint8_t PIN_LINK_RX = 2;
const uint8_t PIN_LINK_TX = 3;
const uint32_t LINK_BAUD = 9600;
const uint8_t LINK_MAX_MESSAGE = 32;
const unsigned long LINK_TIMEOUT_MS = 6000;
