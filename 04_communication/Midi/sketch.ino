const uint8_t BUZ = 8;

void setup() {
  Serial.begin(115200);
}

void loop() {
  // 播放 F#-0 (0x1E) 到 F#-5 (0x59) 的半音階
  for (int note = 0x1E; note < 0x5A; note++) {
    noteOn(0x90, note, 0x45); // Note On
    delay(100);
    noteOn(0x90, note, 0x00); // Note Off (velocity = 0)
    delay(100);
  }
}

void noteOn(int cmd, int pitch, int velocity) {
  // 在 Serial Monitor 顯示原本要送出的 3 個 MIDI 位元組
  Serial.print("0x");
  Serial.print(cmd, HEX);
  Serial.print(" 0x");
  Serial.print(pitch, HEX);
  Serial.print(" 0x");
  Serial.println(velocity, HEX);

  // 將 MIDI 音高編號換算為頻率，由無源蜂鳴器發出聲音
  if (velocity > 0) {
    float freq = 440.0 * pow(2.0, (pitch - 69) / 12.0);
    tone(BUZ, (unsigned int)freq);
  } else {
    noTone(BUZ);
  }
}