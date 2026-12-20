#include "WebApp.h"

#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include <WiFi.h>

#include "config.h"
#include "secrets.h"

namespace {
AsyncWebServer server(WEB_PORT);
AsyncWebSocket socket("/ws");

bool wifiUp = false;
uint32_t lastWifiAttempt = 0;
bool shownOnline = false;
uint32_t lastStatus = 0;

const char *statusText(bool online) { return online ? "ARD:1" : "ARD:0"; }

// Expects K:<id>:<key>. Runs in the network task, so it only queues the key.
void handleMessage(AsyncWebSocketClient *client, const uint8_t *data, size_t length) {
  char text[24];
  if (length >= sizeof(text)) {
    client->text("ERR");
    return;
  }
  memcpy(text, data, length);
  text[length] = '\0';

  unsigned long id;
  char key, extra;
  if (sscanf(text, "K:%10lu:%c%c", &id, &key, &extra) != 2) {
    client->text("ERR");
    return;
  }
  if (!ArduinoLink::queueKey(client->id(), id, key)) {
    char reply[24];
    snprintf(reply, sizeof(reply), "FAIL:%lu", id);
    client->text(reply);
  }
}

void onSocketEvent(AsyncWebSocket *, AsyncWebSocketClient *client, AwsEventType type,
                   void *arg, uint8_t *data, size_t length) {
  if (type == WS_EVT_CONNECT) {
    client->keepAlivePeriod(PAGE_KEEP_ALIVE_S);
    client->text(statusText(ArduinoLink::isOnline()));
  } else if (type == WS_EVT_DATA) {
    const AwsFrameInfo *frame = static_cast<AwsFrameInfo *>(arg);
    bool complete = frame->final && frame->index == 0 && frame->len == length;
    if (complete && frame->opcode == WS_TEXT) handleMessage(client, data, length);
  }
}

void startWifi() {
  lastWifiAttempt = millis();
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
}

void updateWifi() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (up != wifiUp) {
    wifiUp = up;
    lastWifiAttempt = millis();
    String address = up ? WiFi.localIP().toString() : String("0");
    ArduinoLink::setAddress(address.c_str());
    if (up) {
      Serial.printf("Wi-Fi connected, open http://%s\n", address.c_str());
    } else {
      Serial.println("Wi-Fi lost");
    }
  }
  if (!up && millis() - lastWifiAttempt >= WIFI_RETRY_MS) {
    Serial.println("Wi-Fi still down, trying again");
    WiFi.disconnect();
    startWifi();
  }
}

void updatePages() {
  socket.cleanupClients();
  ArduinoLink::setPages(socket.count());

  bool online = ArduinoLink::isOnline();
  if (online != shownOnline || millis() - lastStatus >= PAGE_STATUS_INTERVAL_MS) {
    shownOnline = online;
    lastStatus = millis();
    socket.textAll(statusText(online));
  }
}
}  // namespace

void WebApp::begin() {
  if (!LittleFS.begin()) Serial.println("Page files missing: upload the filesystem image");

  // Keep the Wi-Fi details out of the chip's settings storage.
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  startWifi();

  socket.onEvent(onSocketEvent);
  server.addHandler(&socket);
  server.serveStatic("/", LittleFS, "/")
      .setDefaultFile("index.html")
      .setCacheControl("no-cache");
  server.onNotFound([](AsyncWebServerRequest *request) {
    request->send(404, "text/plain", "Not found");
  });
  server.begin();
}

void WebApp::update() {
  updateWifi();
  updatePages();
}

void WebApp::reportKey(const ArduinoLink::KeyRequest &request, bool received) {
  char message[24];
  snprintf(message, sizeof(message), "%s:%lu", received ? "ACK" : "FAIL",
           static_cast<unsigned long>(request.id));
  socket.text(request.client, message);
}
