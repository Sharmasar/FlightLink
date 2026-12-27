// Count every attempt. No retries, address probes or pin swapping.
#include "IMU.h"

void setup() {
  Serial.begin(115200);
  delay(1000);
  if (!Wire.begin(IMU_DATA, IMU_CLOCK, 100000U)) haltBoard("I2C setup failed");
}

void loop() {
  static unsigned streak = 0;
  unsigned n68 = 0, n70 = 0, other = 0, failed = 0;
  static int previous = -1;
  for (int i = 0; i < 20; ++i) {
    uint8_t id = 0;
    if (!readBlock(0x68, 0x75, &id, 1)) ++failed;
    else if (id == 0x68) ++n68;
    else if (id == 0x70) ++n70;
    else ++other;
    delay(50);
  }
  int stable = n68 == 20 ? 0x68 : (n70 == 20 ? 0x70 : -1);
  if (stable < 0 || stable != previous) streak = 0;
  if (stable >= 0 && streak < 3) ++streak;
  previous = stable;
  Serial.printf("addr=0x68 100kHz ID68=%u ID70=%u other=%u failed=%u streak=%u/3 %s\n",
    n68,n70,other,failed,streak,streak == 3 ? "PASS" : "CHECK");
  delay(500);
}
