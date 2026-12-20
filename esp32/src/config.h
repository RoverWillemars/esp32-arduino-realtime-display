// All pins and settings for the ESP32.
#pragma once
#include <Arduino.h>

// Link to the Arduino. RX goes through a 1k/2k divider (5V -> 3.3V).
const int PIN_LINK_RX = 16;
const int PIN_LINK_TX = 17;
const uint32_t LINK_BAUD = 9600;
const size_t LINK_MAX_MESSAGE = 32;

// The Arduino needs about 500 ms to redraw its whole screen.
const uint32_t REPLY_TIMEOUT_MS = 1000;
const uint8_t MAX_RETRIES = 3;
const uint32_t PING_INTERVAL_MS = 2000;
// Status is repeated in case the Arduino restarted without being noticed.
const uint32_t STATUS_INTERVAL_MS = 10000;
const size_t KEY_QUEUE_LENGTH = 16;
