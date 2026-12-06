const uint8_t BUZ = 8;
const uint8_t PHO = A0;

const int32_t val_min = 8;
const int32_t val_max = 1015;
const int8_t dura = 10;

int32_t val = 0;
int32_t pitch = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
}

void loop() {
  // put your main code here, to run repeatedly:
  val = analogRead(PHO);
  Serial.println(val);

  pitch = map(val,  val_min, val_max, 120, 1500);

  tone(BUZ, pitch, dura);
  delay(dura);
}
