const int8_t LED = 13;
const int8_t BTN = 8;

int8_t led_state = 0;
int8_t btn_state = 0;
int8_t btn_prev_state = 0;

const uint32_t delay_ms = 20;
uint32_t prev_ms = 0;

int8_t debounce_ing = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(LED, OUTPUT);
  pinMode(BTN, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  btn_state = digitalRead(BTN);

  if (btn_state != btn_prev_state && !debounce_ing)
  {
    debounce_ing = 1;
    prev_ms = millis();
  }

  if (debounce_ing && millis() - prev_ms >= delay_ms)
  {
    debounce_ing = 0;
    
    if (btn_state == HIGH)
    {
      led_state = !led_state;
    }
    digitalWrite(LED, led_state);
  }

  btn_prev_state = btn_state;
}
