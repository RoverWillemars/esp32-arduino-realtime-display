#include "Display.h"

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#include "config.h"

namespace {
Adafruit_ILI9341 tft(PIN_TFT_CS, PIN_TFT_DC, PIN_TFT_RST);

void fillWithName(uint16_t colour, const __FlashStringHelper *name) {
  tft.fillScreen(colour);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(5);
  tft.setCursor(20, 140);
  tft.print(name);
}

void showTextPage() {
  tft.fillScreen(ILI9341_BLACK);
  // The border shows whether the whole screen area is used.
  tft.drawRect(0, 0, tft.width(), tft.height(), ILI9341_YELLOW);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 30);
  tft.print(F("Screen test OK"));
  tft.setTextSize(1);
  tft.setCursor(20, 60);
  tft.print(F("Small text: ABC 0123456789"));
  tft.setTextSize(15);
  tft.setCursor(80, 120);
  tft.print('A');
}
}  // namespace

void Display::begin() {
  tft.begin(TFT_SPI_HZ);
  tft.setRotation(0);
}

void Display::showTest(uint8_t step) {
  switch (step) {
    case 0: fillWithName(ILI9341_RED, F("RED")); break;
    case 1: fillWithName(ILI9341_GREEN, F("GREEN")); break;
    case 2: fillWithName(ILI9341_BLUE, F("BLUE")); break;
    default: showTextPage(); break;
  }
}
