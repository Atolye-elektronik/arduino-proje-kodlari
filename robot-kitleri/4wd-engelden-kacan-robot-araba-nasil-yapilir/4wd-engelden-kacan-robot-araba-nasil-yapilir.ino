// 4WD Engelden Kacan Robot - HC-SR04 + SG90 + L298N (18650 Li-ion & Yumusak Servo Taramali)
// Ayni taraftaki iki motor L298N'in ayni cikisina paralel baglidir.
// Atolye Elektronik
#include <Servo.h>

// Motor Yon Pinleri (Dijital)
#define IN1 4
#define IN2 7
#define IN3 8
#define IN4 9

// Motor Hiz Pinleri (PWM)
#define ENA 5
#define ENB 6

// Sensor ve Servo Pinleri
#define TRIG A0
#define ECHO A1
#define SERVO_PIN 3

// ==========================================
// HIZ AYARLARI (18650 Li-ion icin dusurulmus PWM degerleri)
// ==========================================
int ILERI_HIZ = 150; // 4WD baslangic degeri (dort motor daha fazla guc ister)
int GERI_HIZ  = 140; // Geri manevra hizi
int DONUS_HIZ = 170; // 4WD yerinde donerken tekerler surtunur; donmezse 190-220 yapin

// ==========================================
// SERVO YUMUSAK HAREKET AYARLARI
// ==========================================
int SERVO_ADIM = 3;      // Her dongude kac derece ilerlesin (1-5 arasi ideal)
int SERVO_GECIKME = 12;  // Adimlar arasi bekleme (ms) - buyudukce daha sakin doner

Servo kafa;
int mevcutServoAci = 90;

void hizAta(int solHiz, int sagHiz) {
  solHiz = constrain(solHiz, 0, 255);
  sagHiz = constrain(sagHiz, 0, 255);
  analogWrite(ENA, sagHiz);   // Motor A (OUT1-OUT2) = SAĞ
  analogWrite(ENB, solHiz);   // Motor B (OUT3-OUT4) = SOL
}

void servoTara(int hedefAci) {
  hedefAci = constrain(hedefAci, 0, 180);

  if (mevcutServoAci < hedefAci) {
    for (int aci = mevcutServoAci; aci <= hedefAci; aci += SERVO_ADIM) {
      kafa.write(aci);
      delay(SERVO_GECIKME);
    }
  } else if (mevcutServoAci > hedefAci) {
    for (int aci = mevcutServoAci; aci >= hedefAci; aci -= SERVO_ADIM) {
      kafa.write(aci);
      delay(SERVO_GECIKME);
    }
  }

  kafa.write(hedefAci);
  mevcutServoAci = hedefAci;
  delay(150); // Hedef acida ultrasonik olcumun kararli olmasi icin kisa bekleme
}

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);

  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);

  kafa.attach(SERVO_PIN);
  kafa.write(90); // ileri bak
  mevcutServoAci = 90;
  dur();
  delay(500);
}

long mesafe() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);
  if (sure == 0) return 400;
  return sure * 0.034 / 2; // cm
}

void ileri() {
  hizAta(ILERI_HIZ, ILERI_HIZ);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void geri() {
  hizAta(GERI_HIZ, GERI_HIZ);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void sola() {
  hizAta(DONUS_HIZ, DONUS_HIZ);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
}

void saga() {
  hizAta(DONUS_HIZ, DONUS_HIZ);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}

void dur() {
  hizAta(0, 0);
  digitalWrite(IN1, LOW);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, LOW);
}

void loop() {
  if (mesafe() > 25) {
    ileri();
    return;
  }

  dur(); delay(200);
  geri(); delay(300);
  dur();

  // Sol ve sag tarafi yumusak hareketle tara ve daha genis acikliga don
  servoTara(150);
  long sol = mesafe();

  servoTara(30);
  long sag = mesafe();

  servoTara(90);

  if (sol > sag) {
    sola();
  } else {
    saga();
  }

  delay(650); // 4WD icin; 90 dereceye yakin donus icin zeminle test edin
  dur();
}
