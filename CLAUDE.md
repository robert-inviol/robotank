# RoboTank

WiFi-controlled robot tank using ESP8266 (NodeMCU) + DoIt ESP 12E Motor Shield (L293DD direct GPIO).

## Hardware

- **Board:** NodeMCU ESP-12E DevKit v1.0 (ESP8266)
- **Motor Shield:** DoIt ESP 12E Motor Shield (L293DD, direct GPIO — no I2C)
- **Motor A:** Right track
- **Motor B:** Left track
- **USB Serial:** /dev/ttyUSB0 at 115200 baud

### Pin Mapping

| Function | NodeMCU | GPIO |
|---|---|---|
| Motor A (right) PWM | D1 | GPIO5 |
| Motor A (right) DIR | D3 | GPIO0 |
| Motor B (left) PWM | D2 | GPIO4 |
| Motor B (left) DIR | D4 | GPIO2 |

## Project Structure

```
platformio.ini              # PlatformIO config targeting nodemcuv2
src/
  main.cpp                  # Serial + WiFi + HTTP server
  motor.h                   # Motor control API header
  motor.cpp                 # Direct GPIO motor driver (L293DD)
  web_ui.h                  # Embedded HTML/JS joystick UI
  wifi_config.h             # WiFi credentials (gitignored)
  wifi_config.h.example     # Template for wifi_config.h
AGENT.md                    # Instructions for AI agent control
README.md                   # Project documentation
```

## Build & Flash

```bash
pio run                    # build
pio run --target upload    # flash
```

**Flash gotcha:** GPIO0 (D3) is the motor A direction pin AND the ESP8266 flash mode pin. The motor shield can prevent flashing — unstack it from the NodeMCU if uploads fail.

## WiFi Setup

Copy `src/wifi_config.h.example` to `src/wifi_config.h` and set your SSID/password. The tank joins the network in station mode and prints its IP to serial on boot.

## Control Interfaces

### HTTP API
| Endpoint | Description |
|---|---|
| `GET /` | Web UI with touch joystick |
| `GET /api/forward?speed=N` | Drive forward (N = 0-100%) |
| `GET /api/backward?speed=N` | Drive backward |
| `GET /api/left?speed=N` | Pivot left |
| `GET /api/right?speed=N` | Pivot right |
| `GET /api/stop` | Stop both motors |
| `GET /api/status` | JSON status (uptime, RSSI) |

### Serial Commands (115200 baud)
| Command | Description |
|---|---|
| `forward <speed>` | Both motors forward (speed 0-100%) |
| `backward <speed>` | Both motors backward |
| `left <speed>` | Pivot left |
| `right <speed>` | Pivot right |
| `stop` | Stop both motors |
| `motor <a\|b> <forward\|backward> <speed>` | Individual motor control |

## Current Status

- [x] Direct GPIO motor control (L293DD)
- [x] Serial command interface
- [x] WiFi station mode (joins existing network)
- [x] HTTP API endpoints
- [x] Web UI with touch joystick
- [x] Agent control documentation (AGENT.md)

## Important Notes

- Motors need external battery power on shield VM/GND terminals — USB only powers the ESP8266
- Motor commands run indefinitely — always send `stop` after movement
- Speed is 0-100% mapped to 0-1023 PWM internally
- No sensors or feedback — the tank drives blind
