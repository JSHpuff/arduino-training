const uint8_t BTN = 2;

int32_t firstSensor = 0;   // A0（0~255）
int32_t secondSensor = 0;  // A1（0~255）
int32_t thirdSensor = 0;   // D2 按鍵（0 或 255）
int32_t inByte = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BTN, INPUT_PULLUP);
  establishContact();
}

void loop() {
  if (Serial.available() > 0) {
    inByte = Serial.read();

    firstSensor = map(analogRead(A0), 0, 1023, 0, 255);
    delay(10);
    secondSensor = map(analogRead(A1), 0, 1023, 0, 255);
    thirdSensor = map(digitalRead(BTN) == LOW ? 1 : 0, 0, 1, 0, 255);

    Serial.print(firstSensor);
    Serial.print(",");
    Serial.print(secondSensor);
    Serial.print(",");
    Serial.println(thirdSensor);
  }
}

void establishContact() {
  while (Serial.available() <= 0) {
    Serial.println("0,0,0");
    delay(300);
  }
}