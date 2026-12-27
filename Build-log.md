# FlightLink | My lab notebook

## My setup

- Freenove ESP32-S3 WROOM camera board with GPIO extension
- MPU-6050 on an HW-123E breakout with an eight-pin soldered header
- Arduino IDE 2.3.11, Espressif esp32 core 4.0.0, ESP32S3 Dev Module
- CH343 USB-to-UART, COM3, 115200 baud
- I2C wiring uses SDA on GPIO1, SCL on GPIO2 and AD0 tied to GND (B56 to B51).
- Power bank and observed runtime

## Evidence checklist

- [x] 01 | Verify the 1000 ms serial heartbeat on hardware
- [ ] 01 | Repeat at 500 ms and compare timestamps
- [x] 02 | Check module supply and idle signal voltages before connecting GPIOs
- [x] 02 | Three consecutive batches of 20 matching identity reads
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

## 2026-12-27 | MPU-6050 voltage check

Measured at the USB-powered breakout relative to module GND using an AstroAI DM6000AR in DC voltage mode, before connecting the signal wires to the ESP32.

| Pin | Reading |
| --- | ---: |
| VCC | 5.097 V |
| SCL | 3.320 V |
| SDA | 3.320 V |

Both idle lines measured near 3.3 V. The next test reads WHO_AM_I three times to confirm communication.

## 2026-12-27 | Intermittent identity reads

The fixed GPIO1 SDA / GPIO2 SCL test captured two cycles at address 0x68. At 100 kHz, 10 of 40 transactions returned a byte. At 25 kHz, 9 of 40 returned a byte. All eight summaries showed 0x70 as the last ID. No reads succeeded at address 0x69. The breakout is marked MPU-6050, but the observed ID is consistent with an MPU-6500. Exact chip identity remains unconfirmed.

The revised test uses the motion driver's repeated-start read at 100 kHz. Require three consecutive batches of 20 identical supported IDs with no failures before testing motion.

## 2026-12-27 | 100 kHz fixed-address baseline

Arduino CLI monitor in VS Code, COM3 at 115200 baud. The 45 batches of 20 WHO_AM_I reads at address 0x68 yielded 619 IDs of 0x70 and 281 transaction failures. No other IDs were returned. Only batches 15 and 19 were perfect. The longest streak was one batch, below the three-batch target.

Successful reads per batch in capture order (out of 20 each)

    14 12 12 13 14 14 11 12 8 13 15 13 15 18 20 17 19 19 20 15 10 14 16 11 13 14 12 12 9 14 13 12 15 13 14 16 12 14 12 12 15 12 12 15 13

The next test keeps the firmware unchanged and holds AD0 low to check address selection.

## 2026-12-27 | Identity test passed with AD0 grounded

With the B51 to B56 jumper installed, the unchanged 100 kHz test at address 0x68 returned ID 0x70 on all 400 attempts in the first 20 complete batches shown. Each displayed 3/3 PASS. The earlier baseline was 619/900. The final truncated line was excluded. Keep the jumper installed. The result supports the wiring change, but a power cycle or reseated contact could also have contributed.

Next check the 14-byte motion reads with 03_Motion. Identity reads alone do not validate the accelerometer or gyroscope.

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
