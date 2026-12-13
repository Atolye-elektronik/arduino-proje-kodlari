// Step Motor ile Hassas Konumlandırma - 28BJY-48 + ULN2003
// Atölye Elektronik
#include <Stepper.h>

const int adimSayisi = 2048; // tam tur icin adim sayisi

Stepper motor(adimSayisi, 8, 10, 9, 11); // ULN2003 IN1-IN2-IN3-IN4 sirasi

void setup() {
  Serial.begin(9600);
  motor.setSpeed(10); // devir/dakika
}

void loop() {
  Serial.println("Saat yonunde tam tur...");
  motor.step(adimSayisi);
  delay(1000);

  Serial.println("Saat yonunun tersine yarim tur...");
  motor.step(-adimSayisi / 2);
  delay(1000);
}
