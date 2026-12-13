// Butonla LED Kontrolü

const int BUTON = 2;
const int LED = 9;

void setup() {
  pinMode(BUTON, INPUT);   // 10K direnç butonu boşta LOW tutar
  pinMode(LED, OUTPUT);
}

void loop() {
  int durum = digitalRead(BUTON);   // basılı: HIGH, değil: LOW
  if (durum == HIGH) {
    digitalWrite(LED, HIGH);
  } else {
    digitalWrite(LED, LOW);
  }
}
