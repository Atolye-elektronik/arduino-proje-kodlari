/*
  Atölye Elektronik - Radar ve Akıllı Çöp Kutusu Kiti (AERADARPS)
  PROJE 2: AKILLI ÇÖP KUTUSU
  El sensörün önüne yaklaşınca servo kapağı açar, el çekilince 3 sn sonra kapatır.
  Bağlantı radar projesiyle AYNI:
    HC-SR04 TRIG -> D10, ECHO -> D11 ; SG90 sinyal -> D9
  Sensör kapağın önüne, servo kapağın menteşe tarafına yerleştirilir.
*/
#include <Servo.h>

const int TRIG = 10;
const int ECHO = 11;
const int SERVO_PIN = 9;

const int ACIK_ACI = 100;     // kapak açık açısı (kutuna göre ayarla)
const int KAPALI_ACI = 0;     // kapak kapalı açısı
const int ALGILAMA_CM = 20;   // bu mesafeden yakın el algılanır
const unsigned long BEKLEME = 3000;   // el çekildikten sonra açık kalma süresi (ms)

Servo kapak;
bool acik = false;
unsigned long sonGorulme = 0;

int mesafeOlc() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);
  if (sure == 0) return 999;
  return sure / 58;
}

void kapakAc() {
  if (!acik) {
    kapak.write(ACIK_ACI);
    acik = true;
    Serial.println("Kapak acildi");
  }
}

void kapakKapat() {
  if (acik) {
    // yavaş kapanış: parmak sıkışmasın
    for (int a = ACIK_ACI; a >= KAPALI_ACI; a -= 2) {
      kapak.write(a);
      delay(15);
    }
    acik = false;
    Serial.println("Kapak kapandi");
  }
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  kapak.attach(SERVO_PIN);
  kapak.write(KAPALI_ACI);
  Serial.begin(9600);
}

void loop() {
  int cm = mesafeOlc();
  if (cm < ALGILAMA_CM) {
    sonGorulme = millis();
    kapakAc();
  } else if (acik && millis() - sonGorulme > BEKLEME) {
    kapakKapat();
  }
  delay(100);
}
