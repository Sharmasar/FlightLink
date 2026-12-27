// FIRST TEST. Only plug in the Freenove ESP32-S3 using the UART/CH343 USB port.
// On USB-to-UART use USB CDC On Boot = Disabled. Serial Monitor = 115200 baud.
// After five ticks change 1000 to 500, upload and explain what changed.
const unsigned long INTERVAL_MS = 1000;

void setup() {
  Serial.begin(115200);
}

void loop() {
  static unsigned long tick = 0;
  Serial.print("FLIGHTLINK OK  tick=");
  Serial.print(++tick);
  Serial.print("  ms=");
  Serial.println(millis());
  delay(INTERVAL_MS);
}
