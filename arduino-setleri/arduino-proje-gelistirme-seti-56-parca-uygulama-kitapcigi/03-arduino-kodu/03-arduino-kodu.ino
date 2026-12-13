// Potansiyometreyle Işık Ayarı

const int POT = A0;
const int LED = 9;

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  int deger = analogRead(POT);                  // 0 - 1023
  int parlaklik = map(deger, 0, 1023, 0, 255);  // 0 - 255'e çevir
  analogWrite(LED, parlaklik);
  delay(10);
}
