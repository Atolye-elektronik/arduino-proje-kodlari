// Aç/Kapa Anahtarı

const int BUTON = 2;
const int LED = 9;

bool ledAcik = false;     // LED şu an yanıyor mu?
int oncekiDurum = LOW;    // butonun bir önceki durumu

void setup() {
  pinMode(BUTON, INPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  int durum = digitalRead(BUTON);
  // Yalnızca "basılı değil -> basılı" geçişinde çalış
  if (durum == HIGH && oncekiDurum == LOW) {
    ledAcik = !ledAcik;                  // durumu tersine çevir
    digitalWrite(LED, ledAcik ? HIGH : LOW);
    delay(50);                           // buton titreşimini bekle
  }
  oncekiDurum = durum;
}
