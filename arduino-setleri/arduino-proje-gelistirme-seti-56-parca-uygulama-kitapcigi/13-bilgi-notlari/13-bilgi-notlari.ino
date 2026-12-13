// IR Kumanda Tuş Kodlarını Okuma
// Kütüphane: "IRremote" (sürüm 4 veya üstü)

#include <IRremote.hpp>

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(2, ENABLE_LED_FEEDBACK);   // alıcı 2. pinde
  Serial.println("Kumandadan bir tuşa basın...");
}

void loop() {
  if (IrReceiver.decode()) {                  // bir sinyal geldi mi?
    Serial.print("Tuş kodu: 0x");
    Serial.println(IrReceiver.decodedIRData.command, HEX);
    IrReceiver.resume();                      // sonraki sinyale hazırlan
  }
}
