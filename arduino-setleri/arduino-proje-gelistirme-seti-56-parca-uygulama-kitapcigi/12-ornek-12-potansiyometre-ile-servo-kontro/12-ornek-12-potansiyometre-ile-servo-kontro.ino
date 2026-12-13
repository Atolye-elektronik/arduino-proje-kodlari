// Potansiyometre ile Servo Kontrolü

#include <Servo.h>

Servo servo;
const int POT = A0;

void setup() {
  servo.attach(9);
}

void loop() {
  int deger = analogRead(POT);             // 0 - 1023
  int aci = map(deger, 0, 1023, 0, 180);   // 0 - 180 dereceye çevir
  servo.write(aci);
  delay(15);
}
