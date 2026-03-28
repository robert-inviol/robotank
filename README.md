# RoboTank

WiFi-controlled robot tank built with an ESP8266 and an L293DD H-bridge motor shield. Drive it from your phone with a touch joystick, from the command line with curl, or hand the keys to an AI agent.

```
    _______________
   /               \
  |  [] ESP8266 []  |
  |   ___________   |
  |  | L293DD    |  |
  |  |___________|  |
  |                 |
 [|]  LEFT TRACK  [|]
 [|]              [|]
 [|] RIGHT TRACK  [|]
  |_________________|
```

## Features

- **Phone control** — join the same WiFi network, open the tank's IP, drive with a virtual joystick
- **HTTP API** — `curl` your tank around from any machine on the network
- **Serial control** — plug in USB and send text commands at 115200 baud
- **PWM speed control** — variable speed 0-100% on both tracks
- **Tank steering** — skid-steer pivot turns via independent track control

## Hardware

| Component | Details |
|---|---|
| MCU | NodeMCU ESP-12E DevKit v1.0 (ESP8266) |
| Motor Driver | DoIt ESP-12E Motor Shield (L293DD, direct GPIO) |
| Motors | 2x DC gear motors (tank tracks) |
| Power | External battery pack on shield VM/GND terminals |

### Pin Mapping

| Function | NodeMCU | GPIO |
|---|---|---|
| Motor A (right) PWM | D1 | GPIO5 |
| Motor A (right) DIR | D3 | GPIO0 |
| Motor B (left) PWM | D2 | GPIO4 |
| Motor B (left) DIR | D4 | GPIO2 |

## Quick Start

### 1. Build & Flash

```bash
pio run                    # build
pio run --target upload    # flash
```

> **Tip:** If upload fails, the motor shield may be holding GPIO0. Unstack the shield from the NodeMCU, flash, then reattach.

### 2. Connect

The tank joins your WiFi network on boot (configured in `src/wifi_config.h`) and prints its IP to serial. Open `http://<tank-ip>` in a browser from any device on the same network.

### 3. Drive

**From a browser:** Open the tank's IP — drag the joystick to drive.

**From the command line:**
```bash
curl http://<tank-ip>/api/forward?speed=50
sleep 1
curl http://<tank-ip>/api/stop
```

**From serial (115200 baud):**
```
forward 50
stop
left 30
stop
```

## HTTP API

| Endpoint | Description |
|---|---|
| `GET /` | Web UI with touch joystick |
| `GET /api/forward?speed=N` | Drive forward (N = 0-100%) |
| `GET /api/backward?speed=N` | Drive backward |
| `GET /api/left?speed=N` | Pivot left |
| `GET /api/right?speed=N` | Pivot right |
| `GET /api/stop` | Stop both motors |
| `GET /api/status` | JSON status (uptime, RSSI) |

## Serial Commands

| Command | Description |
|---|---|
| `forward <speed>` | Both motors forward (speed 0-100%) |
| `backward <speed>` | Both motors backward |
| `left <speed>` | Pivot left |
| `right <speed>` | Pivot right |
| `stop` | Stop both motors |
| `motor <a\|b> <forward\|backward> <speed>` | Individual motor control |

## Project Structure

```
platformio.ini      # PlatformIO config (nodemcuv2)
src/
  main.cpp          # Serial + WiFi + HTTP server
  motor.h           # Motor control API
  motor.cpp         # Direct GPIO motor driver (L293DD)
  web_ui.h          # Embedded HTML/JS joystick UI
AGENT.md            # Instructions for AI agent control
```

## Agent Control

See [AGENT.md](AGENT.md) for instructions on driving the tank programmatically or with an AI agent.

## Gotchas

- **Flash mode:** GPIO0 (D3) is both the motor A direction pin and the ESP8266 flash mode pin. The motor shield can prevent flashing — unstack it if uploads fail.
- **Motor power:** Motors need an external battery on the shield's VM/GND screw terminals. USB only powers the ESP8266, not the motors.
- **No braking:** `stop` sets PWM to 0 (coast). Motors will not brake actively.
- **No feedback:** There are no encoders or sensors — the tank drives blind.
