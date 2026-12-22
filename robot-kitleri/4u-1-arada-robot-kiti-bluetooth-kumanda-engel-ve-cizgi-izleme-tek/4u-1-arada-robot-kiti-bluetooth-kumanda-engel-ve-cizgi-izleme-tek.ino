// 4'ü 1 Arada Robot - Bluetooth + IR Kumanda + Engelden Kaçma + Çizgi İzleme
// Atölye Elektronik - IRremote 4.x sürümü için
// L298N: ENA=5, ENB=6 (PWM hız, ENA/ENB jumper'ları çıkarılır) | IN1=4, IN2=7, IN3=8, IN4=9
// HC-06: D0/D1 | IR: D11 | HC-SR04: TRIG A0, ECHO A1 | Servo: D3 | Çizgi: A2-A5
#include <IRremote.hpp>
#include <Servo.h>

#define IN1 4    // Sağ motor (Motor A, OUT1-OUT2)
#define IN2 7
#define IN3 8    // Sol motor (Motor B, OUT3-OUT4)
#define IN4 9
#define ENA 5    // Sağ motor hız (PWM)
#define ENB 6    // Sol motor hız (PWM)
#define IR_PIN 11
#define TRIG A0
#define ECHO A1
#define SERVO_PIN 3
#define S1 A2    // çizgi sensörü: en sol prob
#define S2 A3
#define S3 A4
#define S4 A5    // en sağ prob

// Sensör siyah çizginin üstündeyken HIGH veriyorsa HIGH bırakın.
// Robot çizgiden kaçıyorsa (ters davranıyorsa) LOW yapın.
#define SIYAH HIGH

// Kitteki 17 tuşlu kumandanın komut kodları
#define KOD_ILERI 0x18   // yukarı ok
#define KOD_GERI  0x52   // aşağı ok
#define KOD_SOL   0x08   // sol ok
#define KOD_SAG   0x5A   // sağ ok
#define KOD_ENGEL 0x1C   // OK tuşu: engelden kaçma aç/kapat
#define KOD_CIZGI 0x16   // * tuşu: çizgi izleme aç/kapat
#define KOD_DUR   0x0D   // # tuşu: dur, elle kontrole dön

// ==========================================
// HIZ AYARLARI (0-255)
// 18650 Li-ion pilde 120-150, 4'lü AA pilde ~200 önerilir.
// ==========================================
int SURUS_HIZ = 150;  // telefon ve kumandayla sürerken
int ILERI_HIZ = 125;  // engel modunda düz giderken
int GERI_HIZ  = 110;  // engel modunda geri manevra
int DONUS_HIZ = 95;   // engel modunda dönüş (motor kalkmazsa 100-115)
int CIZGI_HIZ = 120;  // çizgi modunda düz giderken
int CIZGI_DONUS = 110; // çizgi modunda dönüşte dıştaki teker
int CIZGI_SERT  = 100; // keskin dönüşte tekerler

// Servo yumuşak hareket ayarları
int SERVO_ADIM = 3;
int SERVO_GECIKME = 12;

enum Mod { ELLE, ENGEL, CIZGI };
Mod mod = ELLE;
int sonYon = 0;   // çizgi kaybolursa: -1 sola, 1 sağa ara
Servo kafa;
int servoAci = 90;

void yon(int a, int b, int c, int d) {
  digitalWrite(IN1, a); digitalWrite(IN2, b);
  digitalWrite(IN3, c); digitalWrite(IN4, d);
}
void hiz(int h) { analogWrite(ENA, h); analogWrite(ENB, h); }
void ileri(int h) { hiz(h); yon(HIGH, LOW, HIGH, LOW); }
void geri(int h)  { hiz(h); yon(LOW, HIGH, LOW, HIGH); }
void sola(int h)  { hiz(h); yon(HIGH, LOW, LOW, HIGH); }
void saga(int h)  { hiz(h); yon(LOW, HIGH, HIGH, LOW); }
void dur()        { hiz(0); yon(LOW, LOW, LOW, LOW); }

// Her tekerin ayrı hızı (çizgi modu). sol / sag: -255 ... 255 (eksi = geri)
void motor(int sol, int sag) {
  digitalWrite(IN1, sag > 0); digitalWrite(IN2, sag < 0);
  digitalWrite(IN3, sol > 0); digitalWrite(IN4, sol < 0);
  analogWrite(ENA, abs(sag));
  analogWrite(ENB, abs(sol));
}

void servoTara(int hedef) {
  hedef = constrain(hedef, 0, 180);
  int adim = (hedef > servoAci) ? SERVO_ADIM : -SERVO_ADIM;
  for (int a = servoAci; (adim > 0) ? (a < hedef) : (a > hedef); a += adim) {
    kafa.write(a);
    delay(SERVO_GECIKME);
  }
  kafa.write(hedef);
  servoAci = hedef;
  delay(150);
}

long mesafe() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);
  if (sure == 0) return 400;
  return sure * 0.034 / 2;
}

void modSec(Mod yeni) {
  if (yeni == mod) return;
  dur();
  if (yeni == CIZGI) sonYon = 0;
  if (yeni == ENGEL) servoTara(90);
  mod = yeni;
}

void komut(char c) {
  switch (toupper(c)) {
    case 'F': modSec(ELLE); ileri(SURUS_HIZ); break;
    case 'B': modSec(ELLE); geri(SURUS_HIZ);  break;
    case 'L': modSec(ELLE); sola(SURUS_HIZ);  break;
    case 'R': modSec(ELLE); saga(SURUS_HIZ);  break;
    case 'S': modSec(ELLE); dur();            break;
    case 'A': modSec(ENGEL); break;   // engelden kaçma
    case 'C': modSec(CIZGI); break;   // çizgi izleme
    case 'M': modSec(ELLE);  break;   // elle kontrol
  }
}

bool siyahMi(int pin) { return digitalRead(pin) == SIYAH; }

void cizgiIzle() {
  bool a = siyahMi(S1), b = siyahMi(S2), c = siyahMi(S3), d = siyahMi(S4);
  if (b && c)            { motor(CIZGI_HIZ, CIZGI_HIZ); }                     // tam ortada: düz
  else if (b && !c)      { motor(0, CIZGI_DONUS);  sonYon = -1; }              // hafif sola
  else if (c && !b)      { motor(CIZGI_DONUS, 0);  sonYon = 1;  }              // hafif sağa
  else if (a)            { motor(-CIZGI_SERT, CIZGI_SERT); sonYon = -1; }      // keskin sola
  else if (d)            { motor(CIZGI_SERT, -CIZGI_SERT); sonYon = 1;  }      // keskin sağa
  else {                                                                       // çizgi yok: son yöne ara
    if (sonYon < 0)      motor(-CIZGI_SERT, CIZGI_SERT);
    else if (sonYon > 0) motor(CIZGI_SERT, -CIZGI_SERT);
    else                 motor(0, 0);
  }
}

void engeldenKac() {
  if (mesafe() > 25) { ileri(ILERI_HIZ); return; }
  dur(); delay(200);
  geri(GERI_HIZ); delay(300);
  dur();
  servoTara(150); long sol = mesafe();
  servoTara(30);  long sag = mesafe();
  servoTara(90);
  if (sol > sag) sola(DONUS_HIZ); else saga(DONUS_HIZ);
  delay(550);
  dur();
}

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  pinMode(S1, INPUT); pinMode(S2, INPUT); pinMode(S3, INPUT); pinMode(S4, INPUT);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  kafa.attach(SERVO_PIN); kafa.write(90); servoAci = 90;
  dur();
}

void loop() {
  while (Serial.available() > 0) komut(Serial.read());

  if (IrReceiver.decode()) {
    uint8_t kod = IrReceiver.decodedIRData.command;
    // Tuşu basılı tutunca gelen tekrar sinyali modu tekrar değiştirmesin
    bool tekrar = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
    Serial.print("IR komut: 0x");
    Serial.println(kod, HEX);
    switch (kod) {
      case KOD_ILERI: modSec(ELLE); ileri(SURUS_HIZ); break;
      case KOD_GERI:  modSec(ELLE); geri(SURUS_HIZ);  break;
      case KOD_SOL:   modSec(ELLE); sola(SURUS_HIZ);  break;
      case KOD_SAG:   modSec(ELLE); saga(SURUS_HIZ);  break;
      case KOD_ENGEL: if (!tekrar) modSec(mod == ENGEL ? ELLE : ENGEL); break;
      case KOD_CIZGI: if (!tekrar) modSec(mod == CIZGI ? ELLE : CIZGI); break;
      case KOD_DUR:   modSec(ELLE); dur(); break;
    }
    IrReceiver.resume();
  }

  if (mod == ENGEL) engeldenKac();
  else if (mod == CIZGI) cizgiIzle();
}
