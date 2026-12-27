# FlightLink

Can a handheld ESP32-S3 and MPU6050 reproduce the bank and pitch of a model aircraft on a laptop over Wi-Fi? This project will measure tilt error, update rate and how the display behaves when the link drops.

**Current status** · [USB heartbeat verified](Build-log.md) on the ESP32-S3. All 12 observed intervals were 1000 ms on the board clock. The sensor passed the identity check at 0x68 with AD0 grounded and returned 0x70. Motion and wireless testing are pending.

## See the idea

Open [Preview.html](Preview.html) from a **local copy** in a browser. Bank right, raise the nose, pause the feed and move the controls. The aircraft should hold its last pose and the status should change to **STALE**. Resume to see the new pose. The sliders produce synthetic data.

In the planned wireless demo, the board runs from a USB power bank. The ESP32 hosts the dashboard on its own Wi-Fi network. The browser requests the latest roll and pitch and can record a CSV. The two-angle estimate is intended for gentle tilts around level. It provides no absolute compass heading, position or flight control.

## Bench sequence

Use Arduino IDE 2 and the [Espressif Arduino core](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) for ESP32, tested here with version 4.0.0. Open one sketch at a time and keep its headers beside it. Record the exact versions and evidence in the [build log](Build-log.md).

| Stage | What to check before proceeding |
| --- | --- |
| [01 · Heartbeat](01_Heartbeat/01_Heartbeat.ino) | Use the board and USB data cable alone. Read five ticks at 115200 baud. Change the interval from 1000 to 500 ms, upload again and compare consecutive timestamps. |
| [02 · Identity](02_Identity/02_Identity.ino) | Check the wiring below first. Tie AD0 to GND and wait for streak=3/3 PASS. |
| [03 · Motion](03_Motion/03_Motion.ino) | Identify the nose, verify the signs of both angles and record the stationary readings. |
| [04 · Wireless](04_Wireless/04_Wireless.ino) | Start flat and still. Use the network and HTTP address printed over USB. Test the live display, then switch to power-bank operation and repeat. |

### Before connecting the sensor

Check the exact breakout against the [Freenove FNK0082 sensor chapter](https://docs.freenove.com/projects/fnk0082/en/latest/fnk0082/codes/C/26_Attitude_Sensor_MPU6050.html). Its supply instructions apply only to the matching module. Disconnect power before changing wires. Connect common ground and the verified supply first. Leave the signal wires disconnected from the ESP32 until you verify that idle SDA and SCL measure about 3.3 V relative to ground. Stop if either is near 5 V or uncertain. These sketches use **SDA on GPIO1** and **SCL on GPIO2**. With USB disconnected, connect AD0 to GND (B56 to B51 in the documented layout).

## Measurements to collect

- Repeat each [reference angle](Angle-tests.csv) three times. Report the mean absolute error for each pose.
- Record 30 seconds of fresh readings. Divide the number of intervals by the elapsed browser time in seconds to measure received updates per second.
- Interrupt the link three times and document the warning, last displayed pose and recovery.
- Compare gravity-only and filtered roll for the same motion. Explain the choice of filter time constant.

See [the walkthrough](START-HERE.md) for the full test procedure. Store unreviewed captures in the ignored `captures/` directory. Keep the network key out of screenshots, logs and commits.

## Project history

The initial commit contains the reference sketches, simulated dashboard and blank test worksheets. Hardware results will be recorded in the build log as each test is completed.
