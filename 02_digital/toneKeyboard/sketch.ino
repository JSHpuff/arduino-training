#include "pitches.h"

const uint8_t BUZ = 8;
const uint8_t BTNS[] = 
{
  2, 3, 4
};

const int32_t NOTES[] = 
{
  NOTE_C4, NOTE_D4, NOTE_E4
};

const size_t key_size = sizeof(BTNS) / sizeof(BTNS[0]);

int32_t activate_key = -1;

void setup() {
  // put your setup code here, to run once:
  for (size_t i = 0; i < key_size; i++)
  {
    pinMode(BTNS[i], INPUT_PULLUP);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  activate_key = -1;

  for (size_t i = 0; i < key_size; i++)
  {
    if (digitalRead(BTNS[i]) == LOW)
    {
      activate_key = NOTES[i];
      break;
    }
  }

  if (activate_key != -1)
  {
    tone(BUZ, activate_key);
  }
  else
  {
    noTone(BUZ);
  }

}
