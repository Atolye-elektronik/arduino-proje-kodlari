// 4WD IR Kumandalı Robot Araba - Atölye Elektronik
// IRremote 4.x sürümü için
// Aynı taraftaki iki motor L298N'in aynı çıkışına paralel bağlıdır.
#include <IRremote.hpp>

#define IR_PIN 11
#define IN1 5   // sol motorlar
#define IN2 6
#define IN3 9   // sağ motorlar
#define IN4 10

// Kitteki 17 tuşlu kumandanın komut kodları
// (farklı kumandada Seri Monitör'deki "Komut" değerini yaz)
#define KOD_ILERI  0x18   // yukarı ok
#define KOD_GERI   0x52   // aşağı ok
#define KOD_SOL    0x08   // sol ok
#define KOD_SAG    0x5A   // sağ ok
#define KOD_DUR    0x1C   // OK tuşu

void ileri() { digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW); digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW); }
void geri()  { digitalWrite(IN1,LOW);  digitalWrite(IN2,HIGH); digitalWrite(IN3,LOW);  digitalWrite(IN4,HIGH); }
void sola()  { digitalWrite(IN1,LOW);  digitalWrite(IN2,HIGH); digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW); }
void saga()  { digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);  digitalWrite(IN3,LOW);  digitalWrite(IN4,HIGH); }
void dur()   { digitalWrite(IN1,LOW);  digitalWrite(IN2,LOW);  digitalWrite(IN3,LOW);  digitalWrite(IN4,LOW); }

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK); // tuşa basınca karttaki L ledi yanar
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  dur();
}

void loop() {
  if (IrReceiver.decode()) {
    uint8_t komut = IrReceiver.decodedIRData.command;
    Serial.print("Komut: 0x");
    Serial.println(komut, HEX);
    switch (komut) {
      case KOD_ILERI: ileri(); break;
      case KOD_GERI:  geri();  break;
      case KOD_SOL:   sola();  break;
      case KOD_SAG:   saga();  break;
      case KOD_DUR:   dur();   break;
    }
    IrReceiver.resume(); // sonraki tuşa hazırlan
  }
}
