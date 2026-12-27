const int ledPin = 9;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  Serial.println("Enter brightness (0-255):");
}

void loop() {
  if (Serial.available() > 0) {
    int brightness = Serial.parseInt();
    brightness = constrain(brightness, 0, 255);
    analogWrite(ledPin, brightness);

    Serial.print("Brightness = ");
    Serial.println(brightness);

    // 清掉尾端殘留的 \r 或 \n
    while (Serial.available() > 0) {
      Serial.read();
    }
  }
}