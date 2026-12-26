const uint8_t LED = 13;
const int32_t SENSOR = A0;

int32_t val = 0;
int32_t min_val = 0;
int32_t max_val = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(LED, OUTPUT);

  digitalWrite(LED, HIGH);

  while (millis() < 5000)
  {
    val = analogRead(SENSOR);

    if (val > max_val)
    {
      max_val = val;
    }

    if (val < min_val)
    {
      min_val = val;
    }
  }

  digitalWrite(LED, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  val = analogRead(SENSOR);

  val = constrain(val, min_val, max_val);
  val = map(val, min_val, max_val, 0, 255);

  analogWrite(LED, val);
}
