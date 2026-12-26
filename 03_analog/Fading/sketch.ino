const uint8_t LED = 9;

int32_t fade_min = 0;
int32_t fade_max = 255;
int32_t fade_step = 5;

void setup() {
  // put your setup code here, to run once:

}

void loop() {
  // put your main code here, to run repeatedly:
  for (int i = fade_min; i <= fade_max; i += fade_step)
  {
    analogWrite(LED, i);
    delay(30);
  }

  for (int i = fade_max; i >= fade_min; i -= fade_step)
  {
    analogWrite(LED, i);
    delay(30);
  }
}
