#include "ArduinoLink.h"

#include "config.h"

namespace {
enum class Message { None, Hello, Ping, Network, Pages, Key };

HardwareSerial &port = Serial2;
QueueHandle_t keyQueue;
ArduinoLink::ResultHandler reportResult;

bool online = false;

// The message that is waiting for a reply.
Message current = Message::None;
char text[LINK_MAX_MESSAGE + 1];
char expected[LINK_MAX_MESSAGE + 1];
uint8_t retries = 0;
uint32_t sentAt = 0;
ArduinoLink::KeyRequest currentKey;

char reply[LINK_MAX_MESSAGE + 1];
size_t replyLength = 0;

uint16_t sequence = 0;
uint32_t lastExchange = 0;
uint32_t lastStatus = 0;
char address[16] = "0";
uint16_t pages = 0;
bool addressDue = false;
bool pagesDue = false;

void transmit() {
  port.print(text);
  port.print('\n');
  sentAt = millis();
}

// Sends text, which must already be filled in.
void start(Message message, const char *expectedReply) {
  // Late replies to an earlier message must not count for this one.
  while (port.available()) port.read();
  replyLength = 0;
  strlcpy(expected, expectedReply, sizeof(expected));
  current = message;
  retries = 0;
  transmit();
}

void startSimple(Message message, const char *messageText, const char *expectedReply) {
  strlcpy(text, messageText, sizeof(text));
  start(message, expectedReply);
}

void failWaitingKeys() {
  ArduinoLink::KeyRequest request;
  while (xQueueReceive(keyQueue, &request, 0) == pdTRUE) reportResult(request, false);
}

void finish(bool received) {
  Message done = current;
  current = Message::None;
  lastExchange = millis();
  if (done == Message::Key) reportResult(currentKey, received);
  if (done == Message::Hello && received) {
    online = true;
    sequence = 0;
    addressDue = pagesDue = true;
    lastStatus = millis();
  }
}

// HELLO is repeated by the offline check, so it needs no retries here.
bool retry() {
  if (current == Message::Hello || retries >= MAX_RETRIES) return false;
  retries++;
  transmit();
  return true;
}

void handleReply() {
  if (current == Message::None) return;
  if (strcmp(reply, expected) == 0) {
    finish(true);
  } else if (strcmp(reply, "ERR") == 0 && !retry()) {
    finish(false);
  }
}

void readReplies() {
  while (port.available()) {
    char c = port.read();
    if (c == '\n') {
      reply[replyLength] = '\0';
      replyLength = 0;
      handleReply();
    } else if (c != '\r') {
      // A line that is too long is noise: start again.
      if (replyLength >= LINK_MAX_MESSAGE) replyLength = 0;
      reply[replyLength++] = c;
    }
  }
}

void checkTimeout() {
  if (millis() - sentAt < REPLY_TIMEOUT_MS || retry()) return;
  online = false;
  finish(false);
}

void sendNext() {
  uint32_t now = millis();
  if (!online) {
    failWaitingKeys();
    if (now - lastExchange >= PING_INTERVAL_MS) startSimple(Message::Hello, "HELLO", "READY");
    return;
  }
  if (now - lastStatus >= STATUS_INTERVAL_MS) {
    lastStatus = now;
    addressDue = pagesDue = true;
  }
  if (xQueueReceive(keyQueue, &currentKey, 0) == pdTRUE) {
    sequence++;
    char ok[12];
    snprintf(text, sizeof(text), "K:%u:%c", sequence, currentKey.key);
    snprintf(ok, sizeof(ok), "OK:%u", sequence);
    start(Message::Key, ok);
  } else if (addressDue) {
    addressDue = false;
    snprintf(text, sizeof(text), "NET:%s", address);
    start(Message::Network, "OK");
  } else if (pagesDue) {
    pagesDue = false;
    snprintf(text, sizeof(text), "WEB:%u", pages);
    start(Message::Pages, "OK");
  } else if (now - lastExchange >= PING_INTERVAL_MS) {
    startSimple(Message::Ping, "PING", "PONG");
  }
}
}  // namespace

void ArduinoLink::begin(ResultHandler onResult) {
  reportResult = onResult;
  keyQueue = xQueueCreate(KEY_QUEUE_LENGTH, sizeof(KeyRequest));
  port.begin(LINK_BAUD, SERIAL_8N1, PIN_LINK_RX, PIN_LINK_TX);
}

void ArduinoLink::update() {
  readReplies();
  if (current != Message::None) checkTimeout();
  if (current == Message::None) sendNext();
}

bool ArduinoLink::isOnline() { return online; }

bool ArduinoLink::queueKey(uint32_t client, uint32_t id, char key) {
  if (key >= 'a' && key <= 'z') key -= 'a' - 'A';
  bool allowed = (key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9');
  if (!allowed) return false;
  KeyRequest request = {client, id, key};
  return xQueueSend(keyQueue, &request, 0) == pdTRUE;
}

void ArduinoLink::setAddress(const char *newAddress) {
  if (strcmp(newAddress, address) == 0) return;
  strlcpy(address, newAddress, sizeof(address));
  addressDue = true;
}

void ArduinoLink::setPages(uint16_t count) {
  if (count == pages) return;
  pages = count;
  pagesDue = true;
}
