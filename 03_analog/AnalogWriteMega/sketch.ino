const uint8_t PIN_MIN = 7;
const uint8_t PIN_MAX = 10;

const int32_t B_MIN = 0;
const int32_t B_MAX = 255;

void setup() {
  // put your setup code here, to run once:
  for (size_t i = PIN_MIN; i <= PIN_MAX; i++)
  {
    pinMode(i, OUTPUT);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  for (size_t i = PIN_MIN; i <= PIN_MAX; i++)
  {
    for (int32_t j = B_MIN; j <= B_MAX; j++)
    {
      analogWrite(i, j);
      delay(2);
    }

    for (int32_t j = B_MAX; j >= B_MIN; j--)
    {
      analogWrite(i, j);
      delay(2);
    }

    delay(100);
  }
}
