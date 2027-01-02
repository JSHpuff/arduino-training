const uint8_t analogPin = A0;
const uint8_t ledCount = 10;

const uint8_t ledPins[] = {
  2, 3, 4, 5, 6, 7, 8, 9, 10, 11
};

void setup() {
  for (uint8_t i = 0; i < ledCount; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  int32_t sensorReading = analogRead(analogPin);
  int32_t ledLevel = map(sensorReading, 0, 1023, 0, ledCount);

  for (uint8_t i = 0; i < ledCount; i++) {
    if (i < ledLevel) {
      digitalWrite(ledPins[i], HIGH);
    } else {
      digitalWrite(ledPins[i], LOW);
    }
  }
}