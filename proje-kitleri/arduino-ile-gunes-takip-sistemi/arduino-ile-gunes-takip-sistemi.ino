/*
  Atölye Elektronik - Güneş Takip Sistemi Kiti (AEGUNESPS)
  4 LDR ışığın hangi yönden geldiğini bulur; 2 servo düzeneği o yöne çevirir.
  LDR'leri artı (+) şeklinde bir karton ayırıcının dört köşesine yerleştir.

  Bağlantı (her LDR için gerilim bölücü):
    5V -> LDR -> analog pin -> 10k direnç -> GND
    Sol üst -> A0, Sağ üst -> A1, Sol alt -> A2, Sağ alt -> A3
    Yatay servo sinyal -> D9, Dikey servo sinyal -> D10 (kırmızılar 5V, kahverengiler GND)
*/
#include <Servo.h>

const int LDR_SOL_UST = A0;
const int LDR_SAG_UST = A1;
const int LDR_SOL_ALT = A2;
const int LDR_SAG_ALT = A3;

const int TOLERANS = 25;     // bu farktan küçükse hareket etme (titremeyi önler)
const int ADIM = 1;          // her döngüde kaç derece dönsün
const int MIN_ACI = 10;
const int MAX_ACI = 170;

Servo yatay;
Servo dikey;
int yatayAci = 90;
int dikeyAci = 90;

void setup() {
  yatay.attach(9);
  dikey.attach(10);
  yatay.write(yatayAci);
  dikey.write(dikeyAci);
  Serial.begin(9600);
}

void loop() {
  int su = analogRead(LDR_SOL_UST);
  int sau = analogRead(LDR_SAG_UST);
  int sa = analogRead(LDR_SOL_ALT);
  int saa = analogRead(LDR_SAG_ALT);

  int ust = (su + sau) / 2;
  int alt = (sa + saa) / 2;
  int sol = (su + sa) / 2;
  int sag = (sau + saa) / 2;

  // Daha çok ışık = daha yüksek okuma (LDR 5V tarafında)
  if (abs(sol - sag) > TOLERANS) {
    if (sol > sag) yatayAci += ADIM; else yatayAci -= ADIM;
    yatayAci = constrain(yatayAci, MIN_ACI, MAX_ACI);
    yatay.write(yatayAci);
  }
  if (abs(ust - alt) > TOLERANS) {
    if (ust > alt) dikeyAci += ADIM; else dikeyAci -= ADIM;
    dikeyAci = constrain(dikeyAci, MIN_ACI, MAX_ACI);
    dikey.write(dikeyAci);
  }

  Serial.print("SolUst:"); Serial.print(su);
  Serial.print(" SagUst:"); Serial.print(sau);
  Serial.print(" SolAlt:"); Serial.print(sa);
  Serial.print(" SagAlt:"); Serial.print(saa);
  Serial.print(" Yatay:"); Serial.print(yatayAci);
  Serial.print(" Dikey:"); Serial.println(dikeyAci);
  delay(20);
}
