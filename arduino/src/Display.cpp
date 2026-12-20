#include "Display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "config.h"

namespace {
Adafruit_ILI9341 tft(PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);

// Dark colours, so that the text stays readable.
const uint16_t BACKGROUNDS[] = {ILI9341_BLACK, ILI9341_NAVY, ILI9341_PURPLE, ILI9341_DARKCYAN};
const uint8_t BACKGROUND_COUNT = sizeof(BACKGROUNDS) / sizeof(BACKGROUNDS[0]);
const uint16_t LABEL = ILI9341_LIGHTGREY;
const uint16_t TEXT = ILI9341_WHITE;
const uint16_t KEY = ILI9341_YELLOW;

// Layout, for a 240 x 320 upright screen.
const int16_t MARGIN = 8;
const int16_t STATUS_HEIGHT = 32;
const int16_t ADDRESS_Y = 44;
const int16_t PAGES_Y = 68;
const int16_t VALUE_X = MARGIN + 36;
const int16_t PAGES_X = MARGIN + 72;
const uint8_t KEY_SIZE = 15;
const int16_t KEY_X = 82;
const int16_t KEY_Y = 110;
const int16_t HISTORY_LABEL_Y = 262;
const int16_t HISTORY_Y = 280;
const uint8_t HISTORY_LENGTH = 12;
const uint8_t ADDRESS_LENGTH = 15;

// Newest first. Unused places are spaces.
char history[HISTORY_LENGTH + 1];
char shownAddress[ADDRESS_LENGTH + 1];
uint16_t shownPages = 0;
bool shownConnected = false;
char shownKey = ' ';
uint8_t background = 0;

// Text is drawn with its background, so it replaces what was there.
void startText(int16_t x, int16_t y, uint8_t size, uint16_t colour) {
  tft.setCursor(x, y);
  tft.setTextSize(size);
  tft.setTextColor(colour, BACKGROUNDS[background]);
}

// Prints text and fills the rest of its width with spaces.
void printPadded(const char *text, uint8_t width) {
  uint8_t used = strlen(text);
  tft.print(text);
  while (used++ < width) tft.print(' ');
}

void drawAddress() {
  startText(VALUE_X, ADDRESS_Y, 2, TEXT);
  printPadded(shownAddress[0] ? shownAddress : "no Wi-Fi", ADDRESS_LENGTH);
}

void drawPages() {
  char text[6];
  utoa(shownPages, text, 10);
  startText(PAGES_X, PAGES_Y, 2, TEXT);
  printPadded(text, 5);
}
void drawStatus() {
  uint16_t colour = shownConnected ? ILI9341_DARKGREEN : ILI9341_MAROON;
  tft.fillRect(0, 0, tft.width(), STATUS_HEIGHT, colour);
  tft.setCursor(MARGIN, 9);
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.print(shownConnected ? F("Connected") : F("Disconnected"));
}

void drawKey() {
  startText(KEY_X, KEY_Y, KEY_SIZE, KEY);
  tft.print(shownKey);
}

void drawHistory() {
  startText(MARGIN, HISTORY_Y, 3, TEXT);
  tft.print(history);
}

void drawEverything() {
  tft.fillScreen(BACKGROUNDS[background]);

  startText(MARGIN, ADDRESS_Y, 2, LABEL);
  tft.print(F("IP"));
  startText(MARGIN, PAGES_Y, 2, LABEL);
  tft.print(F("Pages"));
  startText(MARGIN, HISTORY_LABEL_Y, 1, LABEL);
  tft.print(F("Recent keys (newest first)"));

  drawStatus();
  drawAddress();
  drawPages();
  if (shownKey != ' ') drawKey();
  drawHistory();
}
}  // namespace

void Display::begin() {
  memset(history, ' ', HISTORY_LENGTH);
  tft.begin(TFT_SPI_HZ);
  tft.setRotation(0);
  tft.setTextWrap(false);
  drawEverything();
}

void Display::setConnected(bool connected) {
  shownConnected = connected;
  drawStatus();
}

void Display::setAddress(const char *address) {
  if (strcmp(address, shownAddress) == 0) return;
  strncpy(shownAddress, address, ADDRESS_LENGTH);
  drawAddress();
}

void Display::setPages(uint16_t count) {
  if (count == shownPages) return;
  shownPages = count;
  drawPages();
}

void Display::showKey(char key) {
  shownKey = key;
  drawKey();
}

void Display::addToHistory(char key) {
  memmove(history + 1, history, HISTORY_LENGTH - 1);
  history[0] = key;
  drawHistory();
}

void Display::nextBackground() {
  background = (background + 1) % BACKGROUND_COUNT;
  drawEverything();
}
