/*
  Atölye Elektronik - Trafik Lambası ve Yaya Butonu Kiti (AETRAFIKPS)
  Araç lambası yeşil yanar; yaya butona basınca sarı -> kırmızı olur,
  yaya için yeşil yanar ve buzzer bip sesiyle geçişi bildirir,
  süre bitmeden yaya yeşili yanıp söner, sonra araçlara geçiş verilir.

  Bağlantı (Arduino Nano, her LED 330 ohm dirençle, LED'in kısa bacağı GND):
    Araç kırmızı -> D2, araç sarı -> D3, araç yeşil -> D4
    Yaya kırmızı -> D5, yaya yeşil -> D6
    Buton: bir ucu D7, diğer ucu GND
      (INPUT_PULLUP: Arduino'nun içindeki direnç kullanılır, 10k direnç GEREKMEZ)
    Buzzer (+) -> D8, (-) -> GND
*/

const int ARAC_KIRMIZI = 2;
const int ARAC_SARI = 3;
const int ARAC_YESIL = 4;
const int YAYA_KIRMIZI = 5;
const int YAYA_YESIL = 6;
const int BUTON = 7;
const int BUZZER = 8;

const unsigned long MIN_ARAC_YESIL = 5000;   // araçlar en az bu kadar yeşil görsün (ms)
const unsigned long YAYA_SURESI = 6000;      // yaya geçiş süresi (ms)

unsigned long yesilBaslangic = 0;
bool istekVar = false;

void aracYesil() {
  digitalWrite(ARAC_KIRMIZI, LOW);
  digitalWrite(ARAC_SARI, LOW);
  digitalWrite(ARAC_YESIL, HIGH);
  digitalWrite(YAYA_KIRMIZI, HIGH);
  digitalWrite(YAYA_YESIL, LOW);
  yesilBaslangic = millis();
}

void yayaGecisi() {
  // araç: yeşil -> sarı -> kırmızı
  digitalWrite(ARAC_YESIL, LOW);
  digitalWrite(ARAC_SARI, HIGH);
  delay(2000);
  digitalWrite(ARAC_SARI, LOW);
  digitalWrite(ARAC_KIRMIZI, HIGH);
  delay(1000);
  // yaya: yeşil + sesli uyarı
  digitalWrite(YAYA_KIRMIZI, LOW);
  digitalWrite(YAYA_YESIL, HIGH);
  unsigned long bas = millis();
  while (millis() - bas < YAYA_SURESI) {
    digitalWrite(BUZZER, HIGH); delay(80);
    digitalWrite(BUZZER, LOW);  delay(420);
  }
  // süre bitiyor: yaya yeşili yanıp söner, ses hızlanır
  for (int i = 0; i < 6; i++) {
    digitalWrite(YAYA_YESIL, LOW);  digitalWrite(BUZZER, HIGH); delay(150);
    digitalWrite(YAYA_YESIL, HIGH); digitalWrite(BUZZER, LOW);  delay(150);
  }
  digitalWrite(YAYA_YESIL, LOW);
  digitalWrite(YAYA_KIRMIZI, HIGH);
  delay(1000);
  // araç: kırmızı + sarı -> yeşil
  digitalWrite(ARAC_SARI, HIGH);
  delay(1500);
  aracYesil();
}

void setup() {
  int cikislar[] = {ARAC_KIRMIZI, ARAC_SARI, ARAC_YESIL, YAYA_KIRMIZI, YAYA_YESIL, BUZZER};
  for (int i = 0; i < 6; i++) pinMode(cikislar[i], OUTPUT);
  pinMode(BUTON, INPUT_PULLUP);   // butona basılınca LOW okunur
  aracYesil();
}

void loop() {
  if (digitalRead(BUTON) == LOW && !istekVar) {   // butona basıldı
    istekVar = true;
    digitalWrite(BUZZER, HIGH); delay(50); digitalWrite(BUZZER, LOW);   // istek alındı sesi
  }
  if (istekVar && millis() - yesilBaslangic >= MIN_ARAC_YESIL) {
    yayaGecisi();
    istekVar = false;
  }
}
