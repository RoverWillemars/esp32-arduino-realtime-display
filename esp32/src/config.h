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

const uint16_t WEB_PORT = 80;
// How often pages are told whether the Arduino is online.
const uint32_t PAGE_STATUS_INTERVAL_MS = 2000;
// Finds phones that left without closing the page.
const uint16_t PAGE_KEEP_ALIVE_S = 5;
// Start the Wi-Fi connection again if it stays down this long.
const uint32_t WIFI_RETRY_MS = 20000;
