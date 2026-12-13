// RFID Kart Numarası Okuma
// Kütüphane: "MFRC522"

#include <SPI.h>
#include <MFRC522.h>

MFRC522 okuyucu(10, 9);   // SDA (SS) pini 10, RST pini 9

void setup() {
  Serial.begin(9600);
  SPI.begin();
  okuyucu.PCD_Init();
  Serial.println("Kartı okuyucuya yaklaştırın...");
}

void loop() {
  if (!okuyucu.PICC_IsNewCardPresent()) return;   // kart yoksa bekle
  if (!okuyucu.PICC_ReadCardSerial()) return;
  Serial.print("Kart UID:");
  for (byte i = 0; i < okuyucu.uid.size; i++) {
    Serial.print(" ");
    Serial.print(okuyucu.uid.uidByte[i], HEX);
  }
  Serial.println();
  okuyucu.PICC_HaltA();   // aynı kartı tekrar tekrar okuma
  delay(1000);
}
