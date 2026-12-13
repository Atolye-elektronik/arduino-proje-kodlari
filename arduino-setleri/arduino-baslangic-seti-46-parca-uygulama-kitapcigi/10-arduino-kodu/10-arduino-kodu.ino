// Işık Ölçer

const int LDR = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int isik = analogRead(LDR);   // aydınlık: büyük, karanlık: küçük
  Serial.print("Işık seviyesi: ");
  Serial.print(isik);
  if (isik < 400) {
    Serial.println("  -> Karanlık");
  } else {
    Serial.println("  -> Aydınlık");
  }
  delay(300);
}
