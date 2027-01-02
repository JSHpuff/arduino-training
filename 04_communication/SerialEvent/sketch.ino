String inputString = "";
bool stringComplete = false;

void setup() {
  Serial.begin(115200);
  inputString.reserve(200);
  Serial.println("SerialEvent ready. Type a line and press Enter:");
}

void loop() {
  if (stringComplete) {
    Serial.print("Received: ");
    Serial.println(inputString);

    inputString = "";
    stringComplete = false;
  }
}

/*
  Arduino 的 main() 會在每次 loop() 結束後自動檢查 Serial，
  如果有收到資料就會呼叫這個 serialEvent() 函式。
*/
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();

    if (inChar == '\n') {
      stringComplete = true;
    } else if (inChar != '\r') {
      inputString += inChar;
    }
  }
}