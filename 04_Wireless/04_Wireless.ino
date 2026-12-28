// FLIGHTLINK | Reference build, FNK0082 and matching Freenove MPU6050.
// First get 01, 02 and 03 working. No camera, SD, servo or flight controls.
// Only tilt gently. This two-axis estimator is for hand-held demonstrations.
#include "IMU.h"
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <esp_random.h>
#include "Station.h"

WebServer server(80);
const char* ssid = "FLIGHTLINK-01";
constexpr float TAU_SECONDS = 0.35f; // first experiment: compare 0.10 and 0.70
float biasX=0, biasY=0, bankDeg=0, pitchDeg=0, directR=0, directP=0, normG=0;
uint32_t lastTry=0, lastGood=0, sampleN=0;
bool validSample=false;

void calibrate() {
  Serial.println("Keep sensor flat and still, chip up. Waiting for 200 consecutive valid samples.");
  delay(1500);
  unsigned count = 0;
  float sx=0, sy=0;
  for (unsigned i=0; i<1500; ++i) {
    Reading a;
    if (!readIMU(a)) {
      Serial.printf("I2C read error after %u samples. Restarting IMU calibration.\n", count);
      if (!configureIMU()) haltBoard("IMU link lost. Repeat 02_Identity.");
    } else if (a.az<0.85f || a.az>1.15f || fabsf(a.ax)>0.20f || fabsf(a.ay)>0.20f ||
               fabsf(a.gx)>12 || fabsf(a.gy)>12 || fabsf(a.gz)>12) {
      if (count || i%50 == 0)
        Serial.printf("Outside limits: a[g] %.2f %.2f %.2f gyro[dps] %.1f %.1f %.1f\n",
                      a.ax,a.ay,a.az,a.gx,a.gy,a.gz);
    } else {
      sx+=a.gx; sy+=a.gy;
      if (++count == 200) {
        biasX=sx/count; biasY=sy/count;
        Serial.println("Calibration passed.");
        return;
      }
      delay(10);
      continue;
    }
    count=0;
    sx=sy=0;
    delay(10);
  }
  haltBoard("Calibration timed out. Check readings and RESET on a flat surface.");
}

void sampleTilt() {
  uint32_t now=millis();
  if (now-lastTry<10) return;
  lastTry=now;
  Reading a;
  if (!readIMU(a)) { validSample=false; return; }
  normG=sqrtf(a.ax*a.ax+a.ay*a.ay+a.az*a.az);
  if (normG<0.65f || normG>1.35f || a.az<=0.15f) { validSample=false; return; }
  // +X sensor points forward, +Y left, +Z up. Positive bank = right wing down.
  directR=atan2f(a.ay,a.az)*57.29578f;
  directP=atan2f(a.ax,hypotf(a.ay,a.az))*57.29578f;
  float dt=(now-lastGood)*0.001f;
  if (!validSample || dt>0.10f) {
    bankDeg=directR; pitchDeg=directP;
  } else {
    // Small-angle approximation. Treat body rates as independent near level.
    float alpha=TAU_SECONDS/(TAU_SECONDS+dt);
    bankDeg=alpha*(bankDeg+(a.gx-biasX)*dt)+(1-alpha)*directR;
    pitchDeg=alpha*(pitchDeg-(a.gy-biasY)*dt)+(1-alpha)*directP;
  }
  sampleN++; lastGood=now; validSample=true;
}

void servePose() {
  sampleTilt();
  server.sendHeader("Cache-Control","no-store");
  if (!validSample || millis()-lastGood>200) {
    server.send(503,"text/plain","Invalid tilt or IMU sample");
    return;
  }
  char body[220];
  snprintf(body,sizeof(body),
    "{\"n\":%lu,\"ms\":%lu,\"r\":%.2f,\"p\":%.2f,\"ar\":%.2f,\"ap\":%.2f,\"g\":%.3f}",
    (unsigned long)sampleN,(unsigned long)lastGood,bankDeg,pitchDeg,directR,directP,normG);
  server.send(200,"application/json",body);
}

void setup() {
  Serial.begin(115200);
  delay(1200);
  if (!startIMU()) haltBoard("IMU setup failed. Return to 02.");
  calibrate();

  // Generate a per-board passphrase on first run, kept locally between boots.
  if (!WiFi.mode(WIFI_AP)) haltBoard("Wi-Fi mode failed.");
  Preferences prefs;
  if (!prefs.begin("flightlink",false)) haltBoard("Storage unavailable.");
  String key=prefs.getString("pass","");
  if (key.length()!=16) {
    char tmp[17];
    snprintf(tmp,sizeof(tmp),"%08lx%08lx",(unsigned long)esp_random(),(unsigned long)esp_random());
    key=tmp;
    if (!prefs.putString("pass",key)) haltBoard("Could not store AP passphrase.");
  }
  prefs.end();
  if (!WiFi.softAP(ssid,key.c_str())) haltBoard("Access point failed.");
  server.on("/",HTTP_GET,[](){
    server.sendHeader("Cache-Control","no-store");
    server.send_P(200,"text/html; charset=utf-8",STATION);
  });
  server.on("/pose",HTTP_GET,servePose);
  server.begin();
  Serial.printf("Network %s\nPrivate key %s\n",ssid,key.c_str());
  Serial.print("Open http://"); Serial.println(WiFi.softAPIP());
  Serial.println("If you missed the key, open Serial Monitor and press RESET on a flat desk.");
}
void loop() {
  sampleTilt();
  server.handleClient();
  delay(1);
}
