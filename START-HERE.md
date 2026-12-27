# FlightLink | Start here

A hand-held roll and pitch demonstrator for the Freenove FNK0082 ESP32-S3 kit with its matching MPU6050 breakout. The aircraft stays in place on screen. This is a tabletop experiment for gentle tilts of about 30 degrees, with no flight controls or navigation.

Use FlightLink-Build-Plan.pdf alongside this folder. Page 2 sets the pace. Page 3 is your first session. Check off a step only when your hardware produces the expected result. The sketches are reference code. No physical board, Arduino build or real-world measurement was available for verification when the files were prepared.

## Optional 60-second preview

Double-click Preview.html after extracting the ZIP. Open it locally in Edge or Chrome. Check that OFFLINE PREVIEW appears. Set roll to +25 degrees and pitch to +10 degrees. Pause the feed, wait a second and move the sliders. The last pose should hold. Resume, then return to level. These readings are simulated.

## Work in this order

1. Open 01_Heartbeat/01_Heartbeat.ino in Arduino IDE 2. Install the esp32 package (tested with 4.0.0) by Espressif Systems using page 3. Select ESP32S3 Dev Module and the COM port for the USB-to-UART connector. For that connector use USB CDC On Boot Disabled if shown. Verify and upload. Use 115200 baud in Serial Monitor for all four sketches. First change the interval from 1000 to 500 ms. Upload again. Save a screenshot of both intervals. No sensor, external battery or breadboard today.
2. Check your module against the official Freenove sensor chapter linked on page 4. Disconnect power before changing any wires. Follow the power check, idle voltage check and only then the signal connections on that page. The included software uses GPIO1 for SDA and GPIO2 for SCL. Do not mix this pin map with the Freenove example. Open 02_Identity/02_Identity.ino. With power disconnected, connect AD0 to GND (B56 to B51 in this layout). This supersedes the original PDF instruction to leave AD0 open. Reconnect USB, upload and wait for streak=3/3 PASS.
3. Upload 03_Motion/03_Motion.ino. When flat and still, check that az is roughly +1 g. Find the nose by raising the edge that makes ax positive. Secure the sensor. With the nose away from you, lowering the right side should produce positive R. Raising the nose should produce positive P. For each movement, write down what changes while moving and what remains after stopping.
4. Read the sampleTilt function in 04_Wireless/04_Wireless.ino. Sketch the path from raw sensor values to the two filtered angles. Predict what a smaller TAU_SECONDS will do. Upload 04 with the original settings first. Keep the board flat and still for five seconds after every reset. Open Serial Monitor and tap RESET to see the network, password and address. Keep the key private.
5. Join FLIGHTLINK-01 on the laptop. Stay connected even when Windows warns there is no internet. Type the printed HTTP address with /pose added at the end. Refresh and confirm changing sample numbers. Remove /pose to open the onboard dashboard. Keep the tab visible. The live page has Record CSV and no sliders. It works without an internet connection.
6. Save any data, disconnect the laptop USB cable, then power the ESP32 over USB from the phone bank. Rejoin its network and reload the board address. Check that it runs for 10 minutes. Record CSV, move gently, stop and save. Save before reloading the page. The new recording starts empty after a save.
7. Use the blank sheets below for real tests. Film the hardware and live page together. If something breaks, go back to the last working sketch. See page 7 of the guide.

## How the files fit

Open one .ino at a time. Each folder is an independent Arduino sketch. Keep all .h files beside their .ino file. Use a fresh copy of the reference before experimenting.

- IMU.h contains the I2C driver and measurement scaling. The three copies are initially identical. If you change sensor pins, apply that change in all three copies.
- Station.h contains the live HTML and JavaScript stored on the ESP32. The browser requests /pose about every 50 ms when possible. Preview.html is the same web page running in local file mode. Editing Preview.html alone does not change the board. To change the live page, edit Station.h and upload 04 again.
- Angle-tests.csv is the blank static test sheet for page 8. Each run is the mean angle from the last second of a three-second hold. Subtract the target from each run, take each absolute value, then average the three errors. Compare each row with the 5 degree goal.
- Build-log.md is your lab notebook. Record the package version, changes, failures, actual results and what you would improve.

## What to measure

For an uninterrupted 30-second recording, count data rows N, excluding the header. The received update rate is 1000 times (N minus 1) divided by (last browser_ms minus first browser_ms). Aim for at least 10 fresh updates per second. The sample column counts board samples. A jump in that number is expected. Do not count it as proof of radio packet loss. Board and browser clocks start at different times. Subtracting them will not measure one-way delay.

For the filter experiment, graph roll_deg and gravity_roll_deg against board_ms for the same recording. Choose a stationary section and measure the spread of each trace. Repeat the same slow banks with TAU_SECONDS changed from 0.35f to 0.10f. Compare the two runs and choose which setting to keep. Preserve both original CSV files.

## Before showing anyone

Only publish your own readings, changes and conclusions. Credit the starter code and libraries. State which parts you implemented, diagnosed or validated. Keep passwords and private screenshots out of the repository. A compelling result includes a measurement, a failure mode and one decision you can defend.
