// Sensor axes for the reference estimator: +X nose, +Y left, +Z up.
// This exercise shows the two tilt angles estimated from gravity alone.
#include "IMU.h"

void setup() {
  Serial.begin(115200);
  delay(900);
  if (!startIMU()) haltBoard("IMU setup failed. Return to 02.");
}

void loop() {
  Reading v;
  if (!readIMU(v)) { Serial.println("READ ERROR"); delay(500); return; }
  float g = sqrtf(v.ax*v.ax + v.ay*v.ay + v.az*v.az);
  float bank = atan2f(v.ay, v.az) * 57.29578f;
  float pitch = atan2f(v.ax, hypotf(v.ay, v.az)) * 57.29578f;
  Serial.printf("a[g] %+.2f %+.2f %+.2f | norm %.2f | gyro[dps] %+.1f %+.1f %+.1f | R %+.1f P %+.1f\n",
    v.ax,v.ay,v.az,g,v.gx,v.gy,v.gz,bank,pitch);
  delay(100);
}
