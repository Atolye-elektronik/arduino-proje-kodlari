/*
  Atölye Elektronik - Park Sensörü Proje Kiti (AEPARKPS)
  HC-SR04 ile mesafe ölçülür; engel yaklaştıkça buzzer sıklaşır,
  LED'ler yeşil -> mavi -> kırmızı olur.

  Bağlantı (bağlantı şemasıyla aynı):
    HC-SR04 VCC -> 5V, GND -> GND, TRIG -> D9, ECHO -> D10
    Buzzer (+) -> D8, (-) -> GND
    Yeşil LED -> 330 ohm -> D5   (kısa bacak GND)
    Mavi  LED -> 330 ohm -> D6
    Kırmızı LED -> 330 ohm -> D7
*/

const int TRIG = 9;
const int ECHO = 10;
const int BUZZER = 8;
const int LED_YESIL = 5;
const int LED_MAVI = 6;
const int LED_KIRMIZI = 7;

// Mesafe eşikleri (cm) - kendi aracına göre değiştirebilirsin
const int UZAK = 50;     // 50 cm üstü: güvenli, ses yok
const int ORTA = 25;     // 25-50 cm: mavi, yavaş bip
const int YAKIN = 10;    // 10 cm altı: sürekli ses

long mesafeOlc() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);   // 30 ms = yaklaşık 5 m
  if (sure == 0) return 999;                // yankı gelmedi: çok uzak
  return sure / 58;                         // mikrosaniye -> cm
}

void ledler(bool y, bool m, bool k) {
  digitalWrite(LED_YESIL, y);
  digitalWrite(LED_MAVI, m);
  digitalWrite(LED_KIRMIZI, k);
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_YESIL, OUTPUT);
  pinMode(LED_MAVI, OUTPUT);
  pinMode(LED_KIRMIZI, OUTPUT);
  Serial.begin(9600);
  Serial.println("Park sensoru hazir");
}

void loop() {
  long cm = mesafeOlc();
  Serial.print("Mesafe: ");
  Serial.print(cm);
  Serial.println(" cm");

  if (cm > UZAK) {                 // güvenli
    ledler(HIGH, LOW, LOW);
    digitalWrite(BUZZER, LOW);
    delay(150);
  } else if (cm <= YAKIN) {        // çok yakın: sürekli ses
    ledler(LOW, LOW, HIGH);
    digitalWrite(BUZZER, HIGH);
    delay(100);
  } else {                         // yaklaşıyor: mesafe azaldıkça bip sıklaşır
    if (cm > ORTA) ledler(LOW, HIGH, LOW);
    else ledler(LOW, LOW, HIGH);
    int bekle = map(cm, YAKIN, UZAK, 60, 600);
    digitalWrite(BUZZER, HIGH);
    delay(60);
    digitalWrite(BUZZER, LOW);
    delay(bekle);
  }
}
