const int32_t sensorMin = 0;
const int32_t sensorMax = 1023;

void setup() {
  Serial.begin(115200);
  Serial.println("switchCase ready. Turn potentiometer:");
}

void loop() {
  int32_t sensorReading = analogRead(A0);
  int32_t range = map(sensorReading, sensorMin, sensorMax, 0, 3);

  switch (range) {
    case 0:
      Serial.println("dark");
      break;
    case 1:
      Serial.println("dim");
      break;
    case 2:
      Serial.println("medium");
      break;
    case 3:
      Serial.println("bright");
      break;
  }

  delay(200);
}