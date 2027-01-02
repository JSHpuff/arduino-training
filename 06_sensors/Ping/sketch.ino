const uint8_t trigPin = 7;
const uint8_t echoPin = 8;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.println("Ping ready (HC-SR04: TRIG=7, ECHO=8):");
}

void loop() {
  // 送出至少 10 µs 的觸發脈衝
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 量測回波高電位持續時間（µs）
  unsigned long duration = pulseIn(echoPin, HIGH);

  long inches = microsecondsToInches(duration);
  long cm = microsecondsToCentimeters(duration);

  Serial.print(inches);
  Serial.print("in, ");
  Serial.print(cm);
  Serial.println("cm");

  delay(100);
}

long microsecondsToInches(long microseconds) {
  return microseconds / 74 / 2;
}

long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}