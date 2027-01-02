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

    firstSensor = analogRead(A0) / 4;
    delay(10);
    secondSensor = analogRead(A1) / 4;
    thirdSensor = (digitalRead(BTN) == LOW) ? 255 : 0;

    Serial.print("A0: ");
    Serial.print(firstSensor);
    Serial.print(", A1: ");
    Serial.print(secondSensor);
    Serial.print(", BTN: ");
    Serial.println(thirdSensor);
  }
}

void establishContact() {
  while (Serial.available() <= 0) {
    Serial.println("A");
    delay(300);
  }
}