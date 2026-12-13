// Kartlı Kapı Kilidi
// Kütüphaneler: "MFRC522" ve Servo

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

MFRC522 okuyucu(10, 9);
Servo kilit;
byte YETKILI[4] = {0xDE, 0xAD, 0xBE, 0xEF};   // kendi kartınızın UID'si

void setup() {
  Serial.begin(9600);
  SPI.begin();
  okuyucu.PCD_Init();
  kilit.attach(6);
  kilit.write(0);                     // kilitli konum
}

bool kartDogruMu() {
  for (byte i = 0; i < 4; i++) {
    if (okuyucu.uid.uidByte[i] != YETKILI[i]) return false;
  }
  return true;
}

void loop() {
  if (!okuyucu.PICC_IsNewCardPresent()) return;
  if (!okuyucu.PICC_ReadCardSerial()) return;
  Serial.print("UID:");
  for (byte i = 0; i < 4; i++) {
    Serial.print(" ");
    Serial.print(okuyucu.uid.uidByte[i], HEX);
  }
  Serial.println();
  if (kartDogruMu()) {
    Serial.println("Hoş geldiniz, kapı açıldı");
    kilit.write(90);                  // kilidi aç
    delay(3000);
    kilit.write(0);                   // tekrar kilitle
  } else {
    Serial.println("Yetkisiz kart!");
  }
  okuyucu.PICC_HaltA();
  delay(500);
}
