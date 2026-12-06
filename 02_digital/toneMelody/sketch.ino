#include "pitches.h"

const uint8_t BUZ = 8;
const uint8_t BTN = 7;

const int32_t NOTES[] = 
{
  NOTE_C4, NOTE_G3, NOTE_G3, NOTE_A3, NOTE_G3, 0, NOTE_B3, NOTE_C4
};

const size_t size = sizeof(NOTES) / sizeof(NOTES[0]);

const int32_t NOTE_DURAS[] =
{
  4, 8, 8, 4, 4, 4, 4, 4
};

int32_t note_dura = 0;
int32_t note_pause = 0;

uint8_t melody (void)
{
  for (size_t i = 0; i < size; i++)
  {
    note_dura = 1000 / NOTE_DURAS[i];
    note_pause = note_dura * 1.30;

    tone(BUZ, NOTES[i], note_dura);

    delay(note_pause);

    noTone(BUZ);
  }

  return 0;
}

void setup() {
  // put your setup code here, to run once:
  pinMode(BTN, INPUT_PULLUP);
}

void loop() {
  // put your main code here, to run repeatedly:
  if (digitalRead(BTN) == LOW)
  {
    int res = melody();
  }
}
