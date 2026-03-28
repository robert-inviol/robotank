# RoboTank Agent Control Guide

You are controlling a physical robot tank via HTTP API. The tank is real hardware — commands cause immediate physical movement. **Always send `/api/stop` when done moving.**

## Connection

- **IP:** `192.168.111.202` (on `zorp24` network)
- **Protocol:** HTTP GET requests
- **Response format:** JSON `{"ok":true,"msg":"..."}`

## API Endpoints

| Endpoint | Description |
|---|---|
| `GET /api/forward?speed=N` | Drive forward (speed 0-100%) |
| `GET /api/backward?speed=N` | Drive backward |
| `GET /api/left?speed=N` | Pivot left (left track back, right track forward) |
| `GET /api/right?speed=N` | Pivot right (right track back, left track forward) |
| `GET /api/stop` | Stop all motors immediately |
| `GET /api/status` | Get uptime and WiFi signal strength |

## Usage Examples

```bash
# Drive forward at 50% for 2 seconds, then stop
curl http://192.168.111.202/api/forward?speed=50
sleep 2
curl http://192.168.111.202/api/stop

# Turn right at 30%
curl http://192.168.111.202/api/right?speed=30
sleep 1
curl http://192.168.111.202/api/stop

# Check if tank is online
curl http://192.168.111.202/api/status
```

## Safety Rules

1. **Always stop.** Every movement command MUST be followed by a `/api/stop` call. Motors will run indefinitely until stopped.
2. **Start slow.** Use speed 20-40% for testing. Full speed (100%) is fast.
3. **Short moves.** Keep movements to 1-3 seconds. Send stop, reassess, then move again.
4. **Check status first.** Call `/api/status` before driving to confirm the tank is online.
5. **Stop on error.** If any command fails or times out, send `/api/stop` immediately.

## Driving Patterns

**Drive a square:**
```bash
for i in 1 2 3 4; do
  curl -s http://192.168.111.202/api/forward?speed=40
  sleep 2
  curl -s http://192.168.111.202/api/stop
  sleep 0.5
  curl -s http://192.168.111.202/api/right?speed=40
  sleep 0.7
  curl -s http://192.168.111.202/api/stop
  sleep 0.5
done
```

**Gradual speed ramp:**
```bash
for spd in 20 40 60 80; do
  curl -s "http://192.168.111.202/api/forward?speed=$spd"
  sleep 1
done
curl -s http://192.168.111.202/api/stop
```

## Hardware Notes

- **Steering:** Tank/skid steering — pivots by running tracks in opposite directions
- **Motor A** = right track, **Motor B** = left track
- **Speed control:** PWM (0-100% maps to 0-1023 PWM internally)
- **No sensors:** The tank has no feedback — it cannot detect obstacles, distance, or orientation
- **Power:** Motors run on external battery. If the tank stops responding, the battery may be dead
