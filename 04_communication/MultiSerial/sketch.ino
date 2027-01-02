void setup() {
  Serial.begin(115200);
  Serial1.begin(115200);
  Serial.println("MultiSerial ready (TX1:18 -> RX1:19 loopback). Type anything:");
}

void loop() {
  // 從 Serial1 讀取，轉送到 Serial 0（Serial Monitor）
  if (Serial1.available()) {
    int inByte = Serial1.read();
    Serial.write(inByte);
  }

  // 從 Serial 0 讀取，轉送到 Serial1
  if (Serial.available()) {
    int inByte = Serial.read();
    Serial1.write(inByte);
  }
}