// Kapı Zili

const int BUTON = 2;
const int BUZZER = 8;

void setup() {
  pinMode(BUTON, INPUT);
  pinMode(BUZZER, OUTPUT);
}

void loop() {
  if (digitalRead(BUTON) == HIGH) {   // butona basıldı
    tone(BUZZER, 880);                // "ding" (ince)
    delay(300);
    tone(BUZZER, 660);                // "dong" (kalın)
    delay(500);
    noTone(BUZZER);
    delay(300);
  }
}
