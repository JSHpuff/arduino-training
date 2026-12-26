const size_t NUMS = 10;

int32_t readings[NUMS] = {0};
int32_t index = 0;
int32_t total = 0;
float average = 0.0f;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  total -= readings[index];
  readings[index] = analogRead(A0);
  total += readings[index];
  index += 1;

  if (index >= NUMS)
  {
    index = 0;
  }

  average = (float)total / (float)NUMS;
  Serial.println(average);

  delay(1);
}
