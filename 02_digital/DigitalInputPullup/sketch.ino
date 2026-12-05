const uint8_t LED = 13;
const uint8_t BTN = 8;

uint8_t led_state = 0;
uint8_t btn_state = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
}

void loop() {
  // put your main code here, to run repeatedly:
  btn_state = digitalRead(BTN);
  Serial.println(btn_state);

  led_state = (btn_state == HIGH) ? LOW : HIGH;
  digitalWrite(LED, led_state);
}
