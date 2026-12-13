// DC Motor Hız ve Yön Kontrolü (L298N)

const int ENA = 9;    // hız (PWM)
const int IN1 = 7;    // yön
const int IN2 = 8;    // yön

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
}

void hizlan() {
  for (int hiz = 80; hiz <= 255; hiz += 5) {   // yavaştan hızlıya
    analogWrite(ENA, hiz);
    delay(50);
  }
  delay(1000);
  analogWrite(ENA, 0);                          // dur
  delay(1000);
}

void loop() {
  digitalWrite(IN1, HIGH);    // ileri
  digitalWrite(IN2, LOW);
  hizlan();
  digitalWrite(IN1, LOW);     // geri
  digitalWrite(IN2, HIGH);
  hizlan();
}
