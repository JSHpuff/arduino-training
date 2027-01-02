const uint8_t analogPin = A0;
const uint8_t ledPin = 13;
const int32_t threshold = 400;

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  int32_t analogValue = analogRead(analogPin);

  if (analogValue > threshold) {
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }

  Serial.println(analogValue);
  delay(100);
}