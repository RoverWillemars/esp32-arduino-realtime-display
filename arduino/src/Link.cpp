#include "Link.h"

#include <Arduino.h>

#include "Display.h"
#include "KeyActions.h"
#include "config.h"

#if LINK_USE_USB
#define LINK_PORT Serial
#else
#include <SoftwareSerial.h>
static SoftwareSerial linkSerial(PIN_LINK_RX, PIN_LINK_TX);
#define LINK_PORT linkSerial
#endif

namespace {
char message[LINK_MAX_MESSAGE + 1];
uint8_t length = 0;
bool tooLong = false;

bool connected = false;
unsigned long lastHeard = 0;

bool hasLastSeq = false;
uint16_t lastSeq = 0;

// Reads a whole number and moves text past it. False if there is none,
// or if it does not fit in 16 bits.
bool readNumber(const char *&text, uint16_t &value) {
  if (!isDigit(*text)) return false;
  uint32_t total = 0;
  while (isDigit(*text)) {
    total = total * 10 + (*text++ - '0');
    if (total > 65535) return false;
  }
  value = total;
  return true;
}

bool isAddress(const char *text) {
  uint8_t dots = 0;
  for (uint8_t part = 0; part < 4; part++) {
    uint16_t value;
    if (!readNumber(text, value) || value > 255) return false;
    if (*text == '.') {
      dots++;
      text++;
    }
  }
  return dots == 3 && *text == '\0';
}

void heard() {
  lastHeard = millis();
  if (!connected) {
    connected = true;
    Display::setConnected(true);
  }
}

void replyOk() { LINK_PORT.println(F("OK")); }

// Each handler replies before anything is drawn, because drawing is slow.
// They return false if the message is not valid.
bool handleKey(const char *text) {
  uint16_t seq;
  if (!readNumber(text, seq) || *text++ != ':') return false;
  char key = toUpperCase(*text);
  if (!KeyActions::isAllowed(key) || text[1] != '\0') return false;

  LINK_PORT.print(F("OK:"));
  LINK_PORT.println(seq);
  heard();

  bool repeated = hasLastSeq && seq == lastSeq;
  hasLastSeq = true;
  lastSeq = seq;
  if (!repeated) KeyActions::handle(key);
  return true;
}

bool handleNetwork(const char *text) {
  bool down = strcmp_P(text, PSTR("0")) == 0;
  if (!down && !isAddress(text)) return false;
  replyOk();
  heard();
  Display::setAddress(down ? "" : text);
  return true;
}

bool handlePages(const char *text) {
  uint16_t count;
  if (!readNumber(text, count) || *text != '\0') return false;
  replyOk();
  heard();
  Display::setPages(count);
  return true;
}

bool handleMessage() {
  if (strcmp_P(message, PSTR("PING")) == 0) {
    LINK_PORT.println(F("PONG"));
    heard();
    return true;
  }
  if (strcmp_P(message, PSTR("HELLO")) == 0) {
    LINK_PORT.println(F("READY"));
    hasLastSeq = false;
    heard();
    return true;
  }
  if (strncmp_P(message, PSTR("K:"), 2) == 0) return handleKey(message + 2);
  if (strncmp_P(message, PSTR("NET:"), 4) == 0) return handleNetwork(message + 4);
  if (strncmp_P(message, PSTR("WEB:"), 4) == 0) return handlePages(message + 4);
  return false;
}
}  // namespace

void Link::begin() { LINK_PORT.begin(LINK_BAUD); }

void Link::update() {
  while (LINK_PORT.available()) {
    char c = LINK_PORT.read();
    if (c == '\r') continue;
    if (c != '\n') {
      if (length < LINK_MAX_MESSAGE) {
        message[length++] = c;
      } else {
        tooLong = true;
      }
      continue;
    }
    message[length] = '\0';
    bool empty = length == 0;
    bool valid = !tooLong && !empty && handleMessage();
    if (!valid && !empty) LINK_PORT.println(F("ERR"));
    length = 0;
    tooLong = false;
  }

  if (connected && millis() - lastHeard >= LINK_TIMEOUT_MS) {
    connected = false;
    Display::setConnected(false);
  }
}
