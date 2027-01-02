void setup() {
  Serial.begin(115200);
  for (int thisPin = 2; thisPin < 7; thisPin++) {
    pinMode(thisPin, OUTPUT);
  }
  Serial.println("switchCase2 ready. Type a-e (any other key turns all OFF):");
}

void loop() {
  if (Serial.available() > 0) {
    int inByte = Serial.read();

    if (inByte == '\r' || inByte == '\n') {
      return;
    }

    switch (inByte) {
      case 'a':
        digitalWrite(2, HIGH);
        break;
      case 'b':
        digitalWrite(3, HIGH);
        break;
      case 'c':
        digitalWrite(4, HIGH);
        break;
      case 'd':
        digitalWrite(5, HIGH);
        break;
      case 'e':
        digitalWrite(6, HIGH);
        break;
      default:
        for (int thisPin = 2; thisPin < 7; thisPin++) {
          digitalWrite(thisPin, LOW);
        }
        break;
    }
  }
}