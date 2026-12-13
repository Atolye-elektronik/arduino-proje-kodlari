/*
  Atölye Elektronik - Radar ve Akıllı Çöp Kutusu Kiti (AERADARPS)
  PROJE 1: RADAR
  Servo 15-165 derece arasında döner, her açıda HC-SR04 ile mesafe ölçer.
  Seri porta "aci,mesafe." biçiminde yazar; bilgisayardaki Processing
  radar ekranı (blog yazımızda) bu veriyi çizer. Seri Monitör'de de okunabilir.

  Bağlantı:
    HC-SR04 VCC -> 5V, GND -> GND, TRIG -> D10, ECHO -> D11
    SG90 turuncu (sinyal) -> D9, kırmızı -> 5V, kahverengi -> GND
  Sensörü servo kolunun üstüne bantla.
*/
#include <Servo.h>

const int TRIG = 10;
const int ECHO = 11;
const int SERVO_PIN = 9;

Servo radar;

int mesafeOlc() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);
  if (sure == 0) return 0;        // 0 = ölçüm yok (Processing çizmez)
  return sure / 58;
}

void olcVeGonder(int aci) {
  radar.write(aci);
  delay(30);                      // servo yerine otursun
  int cm = mesafeOlc();
  Serial.print(aci);
  Serial.print(",");
  Serial.print(cm);
  Serial.print(".");
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  radar.attach(SERVO_PIN);
  Serial.begin(9600);
}

void loop() {
  for (int a = 15; a <= 165; a++) olcVeGonder(a);
  for (int a = 165; a >= 15; a--) olcVeGonder(a);
}
