# Wireless key display

Press a key on a web page and see it on a small TFT screen.

    Browser <-- WebSocket --> ESP32 <-- serial 9600 --> Arduino Uno --> TFT screen

## How it works

1. You press a key on the web page, on a phone or a computer.
2. The page sends it over Wi-Fi to the **ESP32**, a small board with built-in Wi-Fi.
3. The ESP32 passes it through a wire to the **Arduino**.
4. The Arduino confirms the key, decides what it does and draws it on the screen.
5. The confirmation travels back, and the page puts a `✓` next to the key.

**Why two boards?** Each has one job. The ESP32 only handles the connection, and the
Arduino makes all the decisions. A new key action therefore needs a change on the Arduino
only.

**What if something goes wrong?** The boards check every 2 seconds that they can still
reach each other. If a message gets lost, the ESP32 sends it again. Every key has a
number, so the Arduino can tell a repeat from a new key press and does not show it twice.
If the connection drops, the screen and the page say so and reconnect by themselves.

**What is on the screen?** The link status, the Wi-Fi address, the number of open pages,
the last key in large text and the 12 most recent keys.

## Parts

- Arduino Uno R3
- ESP32 board with an ESP32-WROOM-32D module
- 2.4 inch 240x320 SPI TFT screen with an ILI9341 controller
- 6 x 1k and 6 x 2k resistors
- Breadboard, jumper wires and two USB data cables

## Circuit diagrams

Unplug both boards before changing any wire.

The Uno sends 5V signals, but the screen and the ESP32 are made for 3.3V. Two resistors
on each of those signals lower the voltage to a safe level. This is called a voltage
divider:

    Uno pin --- 1k ---+--- screen or ESP32 pin
                      |
                      2k
                      |
                     GND

    5V x 2k / (1k + 2k) = about 3.3V

### 1. Screen to Uno

Five signals control the screen, so there are five dividers. Power, ground and the
backlight (`LED`) connect directly.

![Circuit and breadboard diagram: Arduino Uno to the TFT screen](docs/wiring-screen.svg)

| Screen | Uno | Divider | Purpose |
|---|---|---|---|
| VCC | 5V | No | Power |
| GND | GND | No | Ground |
| CS | D10 | Yes | Selects the screen |
| RESET | D8 | Yes | Restarts the screen |
| DC | D9 | Yes | Marks data as a command or as pixels |
| SDI (MOSI) | D11 | Yes | Data |
| SCK | D13 | Yes | Clock that times the data |
| LED | 3.3V | No | Backlight |

Leave SDO (MISO) and the touch pins (`T_...`) unconnected. Check that your screen module
accepts 5V on VCC.

### 2. Uno to ESP32

Each board has one wire to send and one to receive. Only the wire from the Uno needs a
divider, because the ESP32 already sends 3.3V. The shared ground gives both boards the
same zero point.

![Circuit and breadboard diagram: Arduino Uno to the ESP32](docs/wiring-esp32.svg)

| Uno | ESP32 | Divider | Purpose |
|---|---|---|---|
| D3 | GPIO 16 (RX2) | Yes | Uno to ESP32 |
| D2 | GPIO 17 (TX2) | No | ESP32 to Uno |
| GND | GND | No | Shared ground |

Power each board from its own USB cable. Do not join their 5V or 3.3V pins.

## Setup

1. Install [PlatformIO](https://platformio.org/).
2. Copy `esp32/src/secrets.example.h` to `esp32/src/secrets.h` and fill in your Wi-Fi
   name and password. The network must be 2.4 GHz. Git ignores `secrets.h`.
3. Find the port of each board with `pio device list`.
4. Upload the Arduino program, the ESP32 program and the web page files. Replace the
   example ports with your own:

       pio run -d arduino -t upload --upload-port /dev/ttyACM0
       pio run -d esp32 -t upload --upload-port /dev/ttyUSB0
       pio run -d esp32 -t uploadfs --upload-port /dev/ttyUSB0

## Use

Open the address shown on the screen, for example `http://192.0.2.10`, on a device on the
same network. Press the on-screen buttons or use your keyboard. Only A-Z and 0-9 are
accepted. `C` also changes the background colour.

On the page, `✓` means the Arduino received the key and `✗` means it was not confirmed.

## Security

The page has no login and its traffic is not encrypted. Use it only on a home network you
trust, do not make it reachable from the internet, and do not type passwords or private
text into it. The Wi-Fi details are stored on the ESP32, so erase it before giving it
away.

## Add a key action

Only `arduino/src/KeyActions.cpp` needs a new handler and one line in the table:

```cpp
void myAction(char key) {
  showKey(key);
  // Do something here.
}

const Action ACTIONS[] = {
    {'C', changeBackground},
    {'M', myAction},
    {'\0', nullptr},
};
```

Then upload the Arduino program again. The ESP32 does not change.

## Serial protocol

Text lines ending in `\n`, at most 32 characters. The Arduino only replies; it never
starts a message.

| ESP32 sends | Arduino replies | Meaning |
|---|---|---|
| `HELLO` | `READY` | Start again; reset the sequence number |
| `PING` | `PONG` | Link check |
| `NET:<ip>` or `NET:0` | `OK` | Wi-Fi address, or Wi-Fi is down |
| `WEB:<count>` | `OK` | Number of open pages |
| `K:<seq>:<key>` | `OK:<seq>` | Key pressed |

Anything else gets `ERR`. The ESP32 tries again if a reply does not arrive. The Arduino
ignores a key whose sequence number is the same as the last one, so no key is shown twice.

To test the Arduino on its own, set `LINK_USE_USB` to 1 in `arduino/src/config.h`, upload,
and type these messages in the serial monitor.

## If something does not work

| Problem | Try |
|---|---|
| ESP32 upload fails | Run it again. If it waits at `Connecting...`, hold the `BOOT` button |
| Screen is white | Check the five signal wires and their resistors |
| Screen is dark | Check `LED`, `VCC` and `GND` |
| Screen says `Disconnected` | Check `D2`, `D3` and the shared `GND` |
| Screen says `no Wi-Fi` | Check `secrets.h` and that the network is 2.4 GHz |
| Page does not open | Use the address on the screen, with `http://`, on the same network |
