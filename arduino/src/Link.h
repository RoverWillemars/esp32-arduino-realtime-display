// Serial protocol: reads messages, replies, then passes the result on.
#pragma once

namespace Link {
void begin();
// Call on every loop().
void update();
}
