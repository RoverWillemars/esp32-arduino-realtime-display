// Wireless key display, Arduino side.
#include <Arduino.h>

#include "Display.h"
#include "Link.h"

void setup() {
  Display::begin();
  Link::begin();
}

void loop() { Link::update(); }
