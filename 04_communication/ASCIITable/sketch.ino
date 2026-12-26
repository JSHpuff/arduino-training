int32_t showing = 33;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  while (!Serial)
  {
    ;
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.write(showing);
  
  Serial.print(", dec: ");
  Serial.print(showing);

  Serial.print(", hex: ");
  Serial.print(showing, HEX);

  Serial.print(", oct: ");
  Serial.print(showing, OCT);

  Serial.print(", bin: ");
  Serial.println(showing, BIN);

  if (showing == 126)
  {
    while (true)
    {
      continue;
    }
  }

  showing++;
}
