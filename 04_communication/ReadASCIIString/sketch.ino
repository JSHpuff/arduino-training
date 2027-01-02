const uint8_t redPin = 3;
const uint8_t greenPin = 5;
const uint8_t bluePin = 6;

void setup() {
  Serial.begin(115200);
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
  Serial.println("ReadASCIIString ready. Enter R,G,B (0-255), e.g. 255,100,0:");
}

void loop() {
  while (Serial.available() > 0) {
    int red = Serial.parseInt();
    int green = Serial.parseInt();
    int blue = Serial.parseInt();

    if (Serial.read() == '\n') {
      red = constrain(red, 0, 255);
      green = constrain(green, 0, 255);
      blue = constrain(blue, 0, 255);

      analogWrite(redPin, red);
      analogWrite(greenPin, green);
      analogWrite(bluePin, blue);

      Serial.print(red, HEX);
      Serial.print(" ");
      Serial.print(green, HEX);
      Serial.print(" ");
      Serial.println(blue, HEX);
    }
  }
}