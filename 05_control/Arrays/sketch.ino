const uint8_t ledPins[] = { 2, 7, 4, 6, 5, 3 };
const size_t pinCount = sizeof(ledPins) / sizeof(ledPins[0]);
const uint16_t timer = 100;

void setup() {
  for (size_t i = 0; i < pinCount; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
}

void loop() {
  // 由左至右依序點亮
  for (size_t i = 0; i < pinCount; i++) {
    digitalWrite(ledPins[i], HIGH);
    delay(timer);
    digitalWrite(ledPins[i], LOW);
  }

  // 由右至左依序點亮
  for (int i = pinCount - 1; i >= 0; i--) {
    digitalWrite(ledPins[i], HIGH);
    delay(timer);
    digitalWrite(ledPins[i], LOW);
  }
}