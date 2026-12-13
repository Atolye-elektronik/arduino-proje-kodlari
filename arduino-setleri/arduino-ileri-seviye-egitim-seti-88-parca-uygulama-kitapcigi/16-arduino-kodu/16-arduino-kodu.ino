// Telefonla Bluetooth Kontrolü (HC-06)

#include <SoftwareSerial.h>

SoftwareSerial bt(10, 11);   // Arduino RX = 10, TX = 11

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  bt.begin(9600);            // HC-06'nın varsayılan hızı
  Serial.begin(9600);
}

void loop() {
  if (bt.available()) {          // telefondan veri geldi mi?
    char komut = bt.read();
    Serial.println(komut);
    if (komut == '1') {
      digitalWrite(LED_BUILTIN, HIGH);
      bt.println("LED yandi");
    }
    if (komut == '0') {
      digitalWrite(LED_BUILTIN, LOW);
      bt.println("LED sondu");
    }
  }
}
