# FlightLink | My lab notebook

## My setup

- Freenove ESP32-S3 WROOM camera board with GPIO extension
- Motion sensor markings and header condition
- Arduino IDE 2.3.11, Espressif esp32 core 4.0.0, ESP32S3 Dev Module
- CH343 USB-to-UART, COM3, 115200 baud
- Signal pins and measured idle SDA / SCL voltages
- Power bank and observed runtime

## Evidence checklist

- [x] 01 | Verify the 1000 ms serial heartbeat on hardware
- [ ] 01 | Repeat at 500 ms and compare timestamps
- [ ] 02 | Three matching identity reads and a wiring photo
- [ ] 03 | Level reading, right bank and nose-up readings
- [ ] 04 | Live page, saved CSV and ten minutes on the power bank
- [ ] Five positions and three trials per position in Angle-tests.csv
- [ ] Uninterrupted 30-second log and received updates per second
- [ ] Three Wi-Fi interruptions and recovery observations
- [ ] Graph of gravity-only roll and filtered roll over time
- [ ] Demonstration video without passwords visible
- [ ] Reproduction steps, credits and limits

## 2026-12-27 | 01_Heartbeat on hardware

**Passed at 1000 ms.** The Arduino IDE Serial Monitor showed 13 consecutive FLIGHTLINK OK messages on COM3. The first visible line had stray characters before the message. Subsequent lines were readable.

| Tick | Board timestamp (ms) |
| --- | --- |
| 13 | 12015 |
| 14 | 13015 |
| 15 | 14015 |
| 16 | 15015 |
| 17 | 16015 |
| 18 | 17015 |
| 19 | 18015 |
| 20 | 19015 |
| 21 | 20015 |
| 22 | 21015 |
| 23 | 22015 |
| 24 | 23015 |
| 25 | 24015 |

Transcribed from the Serial Monitor screenshot. All 12 differences were 1000 ms on the board clock. This test does not measure USB latency or clock accuracy against an external reference.

## One entry per session

Copy this block before each session.

- Date and sketch
- Prediction before switching on
- One variable I changed
- What I measured, including units
- Data filename or screenshot
- First unexpected result
- What I did to isolate the cause
- Retest result
- Next check

## Wireless tests

| Run | STALE displayed | Pose froze | LIVE returned | Manual steps needed |
| --- | --- | --- | --- | --- |
| 1 | | | | |
| 2 | | | | |
| 3 | | | | |

## Decision for my demo

- Which filter setting I would use and why
- Where my test could be misleading
- Which part I can reproduce and explain without help
- What I would change in the next version
