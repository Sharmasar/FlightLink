// Run only after the four connections pass the voltage check in the guide.
#include "IMU.h"

void setup() {
  Serial.begin(115200);
  if (!Wire.begin(IMU_DATA, IMU_CLOCK, 100000U)) haltBoard("I2C setup failed");
}

void loop() {
  if (identifyIMU()) Serial.println("IDENTITY PASS");
  delay(1500);
}
