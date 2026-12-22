// 3'ü 1 Arada Robot - Bluetooth + IR Kumanda + Engelden Kaçma
// Atölye Elektronik - IRremote 4.x sürümü için
// L298N: ENA=5, ENB=6 (PWM hız, ENA/ENB jumper'ları çıkarılır) | IN1=4, IN2=7, IN3=8, IN4=9
// HC-06: D0 (RX), D1 (TX) | IR alıcı: D11 | HC-SR04: TRIG A0, ECHO A1 | Servo: D3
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

// Kitteki 17 tuşlu kumandanın komut kodları
#define KOD_ILERI 0x18   // yukarı ok
#define KOD_GERI  0x52   // aşağı ok
#define KOD_SOL   0x08   // sol ok
#define KOD_SAG   0x5A   // sağ ok
#define KOD_OK    0x1C   // OK tuşu: otonom aç/kapat
#define KOD_DUR   0x0D   // # tuşu: dur

// ==========================================
// HIZ AYARLARI (0-255)
// 18650 Li-ion pilde 120-150, 4'lü AA pilde ~200 önerilir.
// ==========================================
int SURUS_HIZ = 150;  // telefon ve kumandayla sürerken
int ILERI_HIZ = 125;  // otonom modda düz giderken
int GERI_HIZ  = 110;  // otonom modda geri manevra
int DONUS_HIZ = 95;   // otonom modda dönüş (motor kalkmazsa 100-115 yapın)

// Servo yumuşak hareket ayarları
int SERVO_ADIM = 3;      // her adımda kaç derece (1-5 arası ideal)
int SERVO_GECIKME = 12;  // adımlar arası bekleme (ms)

Servo kafa;
int servoAci = 90;
bool otonom = false;

void hiz(int h) { analogWrite(ENA, h); analogWrite(ENB, h); }
void yon(int a, int b, int c, int d) {
  digitalWrite(IN1, a); digitalWrite(IN2, b);
  digitalWrite(IN3, c); digitalWrite(IN4, d);
}
void ileri(int h) { hiz(h); yon(HIGH, LOW, HIGH, LOW); }
void geri(int h)  { hiz(h); yon(LOW, HIGH, LOW, HIGH); }
void sola(int h)  { hiz(h); yon(HIGH, LOW, LOW, HIGH); }
void saga(int h)  { hiz(h); yon(LOW, HIGH, HIGH, LOW); }
void dur()        { hiz(0); yon(LOW, LOW, LOW, LOW); }

void servoTara(int hedef) {
  hedef = constrain(hedef, 0, 180);
  int adim = (hedef > servoAci) ? SERVO_ADIM : -SERVO_ADIM;
  for (int a = servoAci; (adim > 0) ? (a < hedef) : (a > hedef); a += adim) {
    kafa.write(a);
    delay(SERVO_GECIKME);
  }
  kafa.write(hedef);
  servoAci = hedef;
  delay(150);  // ölçüm öncesi kısa bekleme
}

long mesafe() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);
  if (sure == 0) return 400;
  return sure * 0.034 / 2;  // cm
}

void otonomAdim() {
  if (mesafe() > 25) { ileri(ILERI_HIZ); return; }
  dur(); delay(200);
  geri(GERI_HIZ); delay(300);
  dur();
  servoTara(150); long sol = mesafe();
  servoTara(30);  long sag = mesafe();
  servoTara(90);
  if (sol > sag) sola(DONUS_HIZ); else saga(DONUS_HIZ);
  delay(550);  // 90 dereceye yakın dönüş için zeminde test edin
  dur();
}

void komut(char c) {
  switch (toupper(c)) {
    case 'F': otonom = false; ileri(SURUS_HIZ); break;
    case 'B': otonom = false; geri(SURUS_HIZ);  break;
    case 'L': otonom = false; sola(SURUS_HIZ);  break;
    case 'R': otonom = false; saga(SURUS_HIZ);  break;
    case 'S': otonom = false; dur();            break;
    case 'A': otonom = true;                    break;  // otonom aç
    case 'M': otonom = false; dur();            break;  // otonom kapat
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);
  kafa.attach(SERVO_PIN); kafa.write(90); servoAci = 90;
  dur();
}

void loop() {
  while (Serial.available() > 0) komut(Serial.read());

  if (IrReceiver.decode()) {
    uint8_t kod = IrReceiver.decodedIRData.command;
    // Tuşu basılı tutunca gelen tekrar sinyalinde OK tuşu modu tekrar değiştirmesin
    bool tekrar = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
    Serial.print("IR komut: 0x");
    Serial.println(kod, HEX);
    switch (kod) {
      case KOD_ILERI: otonom = false; ileri(SURUS_HIZ); break;
      case KOD_GERI:  otonom = false; geri(SURUS_HIZ);  break;
      case KOD_SOL:   otonom = false; sola(SURUS_HIZ);  break;
      case KOD_SAG:   otonom = false; saga(SURUS_HIZ);  break;
      case KOD_DUR:   otonom = false; dur();            break;
      case KOD_OK:    if (!tekrar) { otonom = !otonom; dur(); } break;
    }
    IrReceiver.resume();
  }

  if (otonom) otonomAdim();
}
