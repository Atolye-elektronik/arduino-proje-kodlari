// 4WD IR Kumandalı Robot Araba - Atölye Elektronik
// Aynı taraftaki iki motor L298N'in aynı çıkışına paralel bağlıdır.
// IRremote 4.x sürümü için
#include <IRremote.hpp>

#define IR_PIN 11

#define IN1 4   // Motor A (OUT1-OUT2) yön 1
#define IN2 7   // Motor A (OUT1-OUT2) yön 2
#define IN3 8   // Motor B (OUT3-OUT4) yön 1
#define IN4 9   // Motor B (OUT3-OUT4) yön 2

// Motor Hiz Pinleri (PWM)
#define ENA 5
#define ENB 6

// Hız (0-255). Kumandada # tuşu hızlandırır, * tuşu yavaşlatır.
int hiz = 160;            // açılıştaki hız, 200 altı dengeli
const int HIZ_MIN = 100;  // bunun altında motorlar dönmeyebilir
const int HIZ_MAX = 255;
const int HIZ_ADIM = 20;  // her basışta değişim

// Tuş bırakıldıktan sonra bu süre (ms) içinde yeni sinyal gelmezse durur
const unsigned long DURMA_GECIKMESI_MS = 250;
unsigned long sonKomutZamani = 0;
bool hareketVar = false;

// Kitteki 17 tuşlu kumandanın komut kodları
// (farklı kumandada Seri Monitör'deki "Komut" değerini yaz)
#define KOD_ILERI  0x18   // yukarı ok
#define KOD_GERI   0x52   // aşağı ok
#define KOD_SOL    0x08   // sol ok
#define KOD_SAG    0x5A   // sağ ok
#define KOD_DUR    0x1C   // OK tuşu
#define KOD_HIZLI  0x0D   // # tuşu: hızlandır
#define KOD_YAVAS  0x16   // * tuşu: yavaşlat

void hizVer() {
  analogWrite(ENA, hiz);
  analogWrite(ENB, hiz);
}

void hizDegistir(int fark) {
  hiz = constrain(hiz + fark, HIZ_MIN, HIZ_MAX);
  if (hareketVar) hizVer(); // giderken de hemen uygula
  Serial.print("Hiz: ");
  Serial.println(hiz);
}

void ileri() {
  hizVer();
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  hareketVar = true;
}

void geri() {
  hizVer();
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  hareketVar = true;
}

void sola() {
  hizVer();
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  hareketVar = true;
}

void saga() {
  hizVer();
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  hareketVar = true;
}

void dur() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  hareketVar = false;
}

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK); // tuşa basınca karttaki L ledi yanar

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  dur();
}

void loop() {
  if (IrReceiver.decode()) {
    uint8_t komut = IrReceiver.decodedIRData.command;
    bool tekrar = (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) != 0;

    if (!tekrar) {
      Serial.print("Komut: 0x");
      Serial.println(komut, HEX);
    }

    switch (komut) {
      case KOD_ILERI:
        ileri();
        sonKomutZamani = millis();
        break;
      case KOD_GERI:
        geri();
        sonKomutZamani = millis();
        break;
      case KOD_SOL:
        sola();
        sonKomutZamani = millis();
        break;
      case KOD_SAG:
        saga();
        sonKomutZamani = millis();
        break;
      case KOD_DUR:
        dur();
        break;
      case KOD_HIZLI:
        if (!tekrar) hizDegistir(HIZ_ADIM); // basılı tutunca tekrar etmez
        break;
      case KOD_YAVAS:
        if (!tekrar) hizDegistir(-HIZ_ADIM);
        break;
    }

    IrReceiver.resume(); // sonraki tuşa hazırlan
  }

  if (hareketVar && (millis() - sonKomutZamani >= DURMA_GECIKMESI_MS)) {
    dur();
  }
}