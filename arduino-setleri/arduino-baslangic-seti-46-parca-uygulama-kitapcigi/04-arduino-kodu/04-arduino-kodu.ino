// Nefes Alan LED

const int LED = 9;   // ~ işaretli (PWM) bir pin olmalı

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  // Yavaşça aydınlan: 0'dan 255'e
  for (int parlaklik = 0; parlaklik <= 255; parlaklik++) {
    analogWrite(LED, parlaklik);
    delay(5);
  }
  // Yavaşça karar: 255'ten 0'a
  for (int parlaklik = 255; parlaklik >= 0; parlaklik--) {
    analogWrite(LED, parlaklik);
    delay(5);
  }
}
