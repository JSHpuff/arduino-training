const uint8_t BUZS[] =
{
  9, 10, 11
};

const int32_t TONES[] =
{
  440, 494, 523
};

const int32_t DURAS[] =
{
  200, 500, 300
};

const size_t size = sizeof(BUZS) / sizeof(BUZS[0]);

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:
  for (size_t i = 0; i < size; i++)
  {
    tone(BUZS[i], TONES[i], DURAS[i]);
    delay(DURAS[i]);
    noTone(BUZS[i]);
  }
}
