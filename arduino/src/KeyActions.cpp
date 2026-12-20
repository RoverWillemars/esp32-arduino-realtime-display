#include "KeyActions.h"

#include <Arduino.h>

#include "Display.h"

namespace {
typedef void (*Handler)(char key);

struct Action {
  char key;
  Handler handler;
};

// Used for every key that is not in the table below.
void showKey(char key) {
  Display::showKey(key);
  Display::addToHistory(key);
}

// Shows the key as usual, then changes the background colour.
void changeBackground(char key) {
  showKey(key);
  Display::nextBackground();
}

// To add an action: write a handler above, then add a line here.
// The last line marks the end of the table.
const Action ACTIONS[] = {
    {'C', changeBackground},
    {'\0', nullptr},
};
}  // namespace

bool KeyActions::isAllowed(char key) {
  return (key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9');
}

void KeyActions::handle(char key) {
  for (const Action *action = ACTIONS; action->handler; action++) {
    if (action->key == key) {
      action->handler(key);
      return;
    }
  }
  showKey(key);
}
