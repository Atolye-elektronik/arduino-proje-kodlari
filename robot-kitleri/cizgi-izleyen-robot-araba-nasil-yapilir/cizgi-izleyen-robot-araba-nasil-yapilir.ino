// Çizgi İzleyen Robot Araba - Atölye Elektronik
// BEYAZ zemin, SİYAH bant
// Çizgi sensörü MOTOR TARAFINA takılır, robot o yöne doğru gider.
// Koddaki sağ/sol, sarhoş teker öndeymiş gibi bakılınca geçerlidir.

#define IN1 4        // Sağ motor (Motor A, OUT1-OUT2) yön pini 1
#define IN2 7        // Sağ motor (Motor A, OUT1-OUT2) yön pini 2
#define IN3 8        // Sol motor (Motor B, OUT3-OUT4) yön pini 1
#define IN4 9        // Sol motor (Motor B, OUT3-OUT4) yön pini 2

#define ENA 5        // Sağ motor PWM hız pini
#define ENB 6        // Sol motor PWM hız pini

#define S1 A3        // sol motor (Motor B) tarafındaki dış prob
#define S2 A2        // Orta-sol çizgi sensörü
#define S3 A1        // Orta-sağ çizgi sensörü
#define S4 A0        // sağ motor (Motor A) tarafındaki dış prob

// Beyaz zemin / siyah bant için çizgi algılama mantığı:
// Siyah bant üzerinde HIGH okuyan sensör yapısına göre ayarlanmıştır.
#define CIZGI HIGH

// Hız ve dönüş parametreleri (0 - 255 PWM aralığı)
int HIZ      = 175;  // Düz gidiş hızı (orta sensörler çizgideyken)
int DONUS    = 155;  // Hafif virajda dış tekerlek hızı
int IC_HIZ   = 65;   // Hafif virajda iç tekerlek hızı
int SERT     = 110;  // Keskin sol dönüş / arama torku
int SAG_SERT = 135;  // Keskin sağ dönüş / arama torku

int sonYon = 0;      // Çizgi kaybolduğunda arama yönü (-1: sol, 0: yok, 1: sağ)

// Motor sürme fonksiyonu:
// Robotun arka tarafı ön kabul edildiği için polarite terslenmiştir.
void motor(int sol, int sag) {
  int mSol = -sol;
  int mSag = -sag;

  digitalWrite(IN1, mSag > 0); digitalWrite(IN2, mSag < 0);
  digitalWrite(IN3, mSol > 0); digitalWrite(IN4, mSol < 0);
  analogWrite(ENA, constrain(abs(mSag), 0, 255));
  analogWrite(ENB, constrain(abs(mSol), 0, 255));
}

// Sensörün çizgi üzerinde olup olmadığını döndürür
bool cizgiMi(int pin) { return digitalRead(pin) == CIZGI; }

void setup() {
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(S1, INPUT); pinMode(S2, INPUT);
  pinMode(S3, INPUT); pinMode(S4, INPUT);
  Serial.begin(9600);
  motor(0, 0);
  delay(1000);       // Piste yerleştirme için kısa bekleme
}

void loop() {
  bool a = cizgiMi(S1), b = cizgiMi(S2), c = cizgiMi(S3), d = cizgiMi(S4);

  // Seri monitörden sensör durumlarını anlık takip etme
  Serial.print(a); Serial.print(b); Serial.print(c); Serial.println(d);

  if (b && c)            { motor(HIZ, HIZ);            }  // tam ortada: düz
  else if (b && !c)      { motor(IC_HIZ, DONUS);       sonYon = -1; }  // hafif sola
  else if (c && !b)      { motor(DONUS, IC_HIZ);       sonYon = 1;  }  // hafif sağa
  else if (a)            { motor(-SERT, SERT);         sonYon = -1; }  // keskin sola
  else if (d)            { motor(SAG_SERT, -SAG_SERT); sonYon = 1;  }  // keskin sağa
  else {                                                // çizgi yok: son yöne ara
    if (sonYon < 0)      motor(-SERT, SERT);
    else if (sonYon > 0) motor(SAG_SERT, -SAG_SERT);
    else                 motor(0, 0);
  }
}
