const uint8_t sensorPin = A0;
const uint8_t ledPin = 9;
const uint8_t indicatorLedPin = 13;
const uint8_t buttonPin = 2;

int32_t sensorMin = 1023;
int32_t sensorMax = 0;
int32_t sensorValue = 0;

void setup() {
  pinMode(indicatorLedPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  // 按住按鍵期間持續執行校正
  while (digitalRead(buttonPin) == LOW) {
    calibrate();
  }

  digitalWrite(indicatorLedPin, LOW);

  sensorValue = analogRead(sensorPin);
  sensorValue = constrain(sensorValue, sensorMin, sensorMax);
  sensorValue = map(sensorValue, sensorMin, sensorMax, 0, 255);

  analogWrite(ledPin, sensorValue);
}

void calibrate() {
  digitalWrite(indicatorLedPin, HIGH);
  sensorValue = analogRead(sensorPin);

  if (sensorValue > sensorMax) {
    sensorMax = sensorValue;
  }
  if (sensorValue < sensorMin) {
    sensorMin = sensorValue;
  }
}