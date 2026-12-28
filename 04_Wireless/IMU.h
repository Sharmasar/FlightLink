#pragma once
#include <Arduino.h>
#include <Wire.h>

// Freenove FNK0082 only. Different from the tutorial pins so camera PCLK
// on GPIO13 stays free. Verify the exact breakout BEFORE connecting its power.
constexpr int IMU_DATA = 1;   // SDA
constexpr int IMU_CLOCK = 2;  // SCL
static uint8_t addressIMU = 0;

static bool readBlock(uint8_t addr, uint8_t reg, uint8_t* dst, size_t n) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(addr, n) != n) return false;
  for (size_t i = 0; i < n; ++i) dst[i] = Wire.read();
  return true;
}

static bool knownID(uint8_t id) {
  return id == 0x68 || id == 0x70;  // MPU6050 or MPU6500-compatible
}

static bool identifyIMU() {
  addressIMU = 0;
  for (uint8_t addr = 0x68; addr <= 0x69; ++addr) {
    uint8_t id = 0;
    if (!readBlock(addr, 0x75, &id, 1)) continue;
    Serial.printf("I2C 0x%02X  WHO_AM_I 0x%02X\n", (unsigned)addr, (unsigned)id);
    if (!knownID(id)) continue;
    for (int i = 0; i < 4; ++i) {
      delay(15);
      uint8_t check = 0;
      if (!readBlock(addr, 0x75, &check, 1) || check != id) {
        Serial.println("Unstable IMU identity.");
        return false;
      }
    }
    addressIMU = addr;
    return true;
  }
  Serial.println("No supported IMU detected.");
  return false;
}

static bool setReg(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(addressIMU);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

static bool configureIMU() {
  if (!identifyIMU()) return false;
  if (!setReg(0x6B, 0x01)) return false; // wake, X gyro PLL
  delay(120);
  return setReg(0x6C, 0) && setReg(0x1A, 3) && setReg(0x19, 9)
      && setReg(0x1B, 0) && setReg(0x1C, 0);  // 100 Hz, +/-250 dps, +/-2 g
}

static bool startIMU() {
  if (!Wire.begin(IMU_DATA, IMU_CLOCK, 100000U)) {
    Serial.println("I2C initialization failed.");
    return false;
  }
  for (unsigned attempt = 1; attempt <= 5; ++attempt) {
    Serial.printf("IMU startup %u/5 (SDA=1 SCL=2)\n", attempt);
    if (configureIMU()) return true;
    if (attempt < 5) delay(500);
  }
  return false;
}

struct Reading { float ax, ay, az, gx, gy, gz; };
static int16_t pair16(const uint8_t* b) {
  return (int16_t)(((uint16_t)b[0] << 8) | b[1]);
}

static bool readIMU(Reading &v) {
  uint8_t b[14];
  if (!readBlock(addressIMU, 0x3B, b, sizeof(b))) return false;
  v.ax = pair16(b)/16384.0f; v.ay = pair16(b+2)/16384.0f;
  v.az = pair16(b+4)/16384.0f;
  // Bytes 6 and 7 are temperature. Keep gyro units in degrees/second.
  v.gx = pair16(b+8)/131.0f; v.gy = pair16(b+10)/131.0f;
  v.gz = pair16(b+12)/131.0f;
  return true;
}

static void haltBoard(const char* message) {
  for (;;) { Serial.println(message); delay(1500); }
}
