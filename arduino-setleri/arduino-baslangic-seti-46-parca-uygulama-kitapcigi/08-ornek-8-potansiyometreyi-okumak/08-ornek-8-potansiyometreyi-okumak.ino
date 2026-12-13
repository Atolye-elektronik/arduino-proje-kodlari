// Potansiyometreyi Okumak

const int POT = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  int deger = analogRead(POT);          // 0 - 1023 arası
  float volt = deger * 5.0 / 1023.0;    // gerilime çevir
  Serial.print("Değer: ");
  Serial.print(deger);
  Serial.print("   Gerilim: ");
  Serial.print(volt);
  Serial.println(" V");
  delay(200);
}
