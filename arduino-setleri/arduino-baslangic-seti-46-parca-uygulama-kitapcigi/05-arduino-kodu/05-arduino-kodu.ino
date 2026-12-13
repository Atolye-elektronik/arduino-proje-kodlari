// Polis Çakarı

const int KIRMIZI = 9;
const int MAVI = 10;

void setup() {
  pinMode(KIRMIZI, OUTPUT);
  pinMode(MAVI, OUTPUT);
}

// Verilen pindeki LED'i 3 kez hızlıca çaktırır
void cak(int pin) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(pin, HIGH);
    delay(60);
    digitalWrite(pin, LOW);
    delay(60);
  }
}

void loop() {
  cak(KIRMIZI);
  delay(100);
  cak(MAVI);
  delay(100);
}
