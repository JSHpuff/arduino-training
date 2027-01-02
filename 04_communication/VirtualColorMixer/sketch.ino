const uint8_t redPin = A0;
const uint8_t greenPin = A1;
const uint8_t bluePin = A2;

void setup() {
  Serial.begin(9600);
  Serial.println("VirtualColorMixer ready (R,G,B):");
}

void loop() {
  int r = map(analogRead(redPin), 0, 1023, 0, 255);
  delay(1);
  int g = map(analogRead(greenPin), 0, 1023, 0, 255);
  delay(1);
  int b = map(analogRead(bluePin), 0, 1023, 0, 255);

  Serial.print(r);
  Serial.print(",");
  Serial.print(g);
  Serial.print(",");
  Serial.println(b);

  delay(100);
}