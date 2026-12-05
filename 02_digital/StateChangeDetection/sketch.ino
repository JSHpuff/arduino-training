const uint8_t LED = 13;
const uint8_t BTN = 8;

uint8_t led_state = 0;
uint8_t btn_state = 0;
uint8_t btn_prev_state = 0;

uint32_t btn_cnt = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  pinMode(BTN, INPUT);
}

void loop() {
  btn_state = digitalRead(BTN);

  if (btn_state != btn_prev_state) 
  {
    if (btn_state == HIGH) 
    {
      Serial.print("Count: ");
      Serial.println(++btn_cnt);

      if (btn_cnt % 4 == 0) 
      {
        Serial.println("ON");
        digitalWrite(LED, HIGH);
      } else 
      {
        Serial.println("OFF");
        digitalWrite(LED, LOW);
      }
    }
    delay(50);
  }

  btn_prev_state = btn_state;
}
