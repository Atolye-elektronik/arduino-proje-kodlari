// 4WD Bluetooth Kontrollü Robot - Basılı Tutunca Çalış, Bırakınca Dur
// Atölye Elektronik - HC-06 + L298N (ENA/ENB jumper'ları çıkarılır)
// Aynı taraftaki iki motor L298N'in aynı çıkışına paralel bağlıdır.
// Motor Pinleri: IN1=4, IN2=7, IN3=8, IN4=9 | PWM Hız: ENA=5, ENB=6 | Bluetooth: Pin 0 (RX), Pin 1 (TX)

#define IN1 4   // Motor A (OUT1-OUT2) yön 1
#define IN2 7   // Motor A (OUT1-OUT2) yön 2
#define IN3 8   // Motor B (OUT3-OUT4) yön 1
#define IN4 9   // Motor B (OUT3-OUT4) yön 2

// Motor Hiz Pinleri (PWM)
#define ENA 5
#define ENB 6

const int HIZ = 170; // 0-255 arası. 4WD dört motoru çevirir: 18650'de 150-200 dene

void setup() {
  Serial.begin(9600);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  dur();
}

void loop() {
  while (Serial.available() > 0) {
    char komut = toUpperCase(Serial.read());

    switch (komut) {
      case 'F': ileri(); break;
      case 'B': geri();  break;
      case 'R': sag();   break;
      case 'L': sol();   break;
      case 'S': dur();   break;
    }
  }
}

void hizAyarla(int hiz) {
  analogWrite(ENA, hiz);
  analogWrite(ENB, hiz);
}

void ileri() {
  hizAyarla(HIZ);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void geri() {
  hizAyarla(HIZ);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void sol() {
  hizAyarla(HIZ);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void sag() {
  hizAyarla(HIZ);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void dur() {
  hizAyarla(0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}