// Kumandayla LED Kontrolü
// Kütüphane: "IRremote" (sürüm 4 veya üstü)

#include <IRremote.hpp>

const int KIRMIZI = 12, YESIL = 10, MAVI = 8;

void setup() {
  pinMode(KIRMIZI, OUTPUT);
  pinMode(YESIL, OUTPUT);
  pinMode(MAVI, OUTPUT);
  IrReceiver.begin(2);
  Serial.begin(9600);
}

void degistir(int pin) {          // LED yanıyorsa söndür, sönükse yak
  digitalWrite(pin, !digitalRead(pin));
}

void loop() {
  if (IrReceiver.decode()) {
    int kod = IrReceiver.decodedIRData.command;
    Serial.println(kod, HEX);             // gelen tuş kodunu göster
    if (kod == 0x45) degistir(KIRMIZI);   // 1 tuşu
    if (kod == 0x46) degistir(YESIL);     // 2 tuşu
    if (kod == 0x47) degistir(MAVI);      // 3 tuşu
    if (kod == 0x19) {                    // 0 tuşu: hepsini kapat
      digitalWrite(KIRMIZI, LOW);
      digitalWrite(YESIL, LOW);
      digitalWrite(MAVI, LOW);
    }
    delay(200);                           // tuş tekrarını engelle
    IrReceiver.resume();
  }
}
