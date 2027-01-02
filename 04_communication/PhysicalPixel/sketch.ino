const int ledPin = 13;
int incomingByte;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  Serial.println("PhysicalPixel ready. Type H (ON) or L (OFF):");
}

void loop() {
  if (Serial.available() > 0) {
    incomingByte = Serial.read();

    if (incomingByte == 'H') {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED ON");
    } else if (incomingByte == 'L') {
      digitalWrite(ledPin, LOW);
      Serial.println("LED OFF");
    }
  }
}