// Yanıp Sönen LED (kart üzerindeki L LED'i)

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);   // 13. pindeki dahili LED çıkış olsun
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH);  // LED'i yak
  delay(1000);                      // 1000 ms = 1 saniye bekle
  digitalWrite(LED_BUILTIN, LOW);   // LED'i söndür
  delay(1000);                      // 1 saniye bekle
}
