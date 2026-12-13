// Bip Bip Uyarı Sesi

const int BUZZER = 8;

void setup() {
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {   // 3 kısa bip
    tone(BUZZER, 2000);           // 2000 Hz ses çıkar
    delay(150);
    noTone(BUZZER);               // sustur
    delay(150);
  }
  delay(2000);                    // 2 saniye sessizlik
}
