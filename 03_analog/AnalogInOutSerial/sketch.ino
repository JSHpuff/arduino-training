const uint8_t LED = 9;
const uint8_t SENSOR = A0;

int32_t sensor_val = 0;
int32_t output_val = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  sensor_val = analogRead(A0);

  output_val = map(sensor_val, 0, 1023, 0, 255);

  analogWrite(LED, output_val);

  Serial.print("sensor = ");
  Serial.println(sensor_val);
  Serial.print("output = ");
  Serial.println(output_val);

  delay(2);
}
