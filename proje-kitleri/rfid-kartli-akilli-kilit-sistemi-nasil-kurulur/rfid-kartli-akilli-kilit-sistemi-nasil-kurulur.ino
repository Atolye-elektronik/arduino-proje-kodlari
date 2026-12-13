// RFID Kartlı Akıllı Kilit Sistemi - RC522 + Servo
// Atölye Elektronik
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo kilitServo;

// Yetkili kart UID'sini buraya yaz (kartını okutup Seri Monitör'den kopyala)
byte yetkiliUID[4] = {0xDE, 0xAD, 0xBE, 0xEF};

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  kilitServo.attach(6);
  kilitServo.write(0); // kilitli pozisyon
  Serial.println("Kartinizi okutun...");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // UID'yi koda yapıştırılabilir biçimde yaz: {0x0A, 0x1B, ...}
  Serial.print("Kart UID: {");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print("0x");
    if (mfrc522.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
    if (i < mfrc522.uid.size - 1) Serial.print(", ");
  }
  Serial.println("}");

  if (kartEslesiyorMu()) {
    Serial.println("Yetkili kart! Kilit aciliyor...");
    kilitServo.write(90); // acik pozisyon
    delay(3000);
    kilitServo.write(0); // tekrar kilitle
  } else {
    Serial.println("Yetkisiz kart!");
  }

  mfrc522.PICC_HaltA();
}

bool kartEslesiyorMu() {
  if (mfrc522.uid.size != 4) return false;
  for (byte i = 0; i < 4; i++) {
    if (mfrc522.uid.uidByte[i] != yetkiliUID[i]) return false;
  }
  return true;
}
