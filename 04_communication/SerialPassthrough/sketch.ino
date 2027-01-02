void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);
  Serial.println("SerialPassthrough ready (TX1:18 -> RX1:19 loopback). Type anything:");
}

void loop() {
  while (Serial.available()) {
    Serial1.write(Serial.read());
  }

  while (Serial1.available()) {
    Serial.write(Serial1.read());
  }
}