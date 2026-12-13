// Harici LED'i Yakıp Söndürme

const int LED = 9;   // LED'in bağlı olduğu pin

void setup() {
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);   // yak
  delay(500);
  digitalWrite(LED, LOW);    // söndür
  delay(500);
}
