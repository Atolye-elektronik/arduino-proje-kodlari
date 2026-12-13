// Step Motor ile Hassas Dönüş

#include <Stepper.h>

const int TUR = 2048;                   // 1 tur = 2048 adım
Stepper motor(TUR, 8, 10, 9, 11);       // IN1, IN3, IN2, IN4 sırası

void setup() {
  motor.setSpeed(10);                   // dakikada 10 tur
}

void loop() {
  motor.step(TUR);                      // 1 tur saat yönünde
  delay(1000);
  motor.step(-TUR);                     // 1 tur ters yönde
  delay(1000);
}
