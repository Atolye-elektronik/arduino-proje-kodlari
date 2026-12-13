// RGB LED ile Renkler

const int KIRMIZI = 9;
const int YESIL = 11;
const int MAVI = 10;
const bool ORTAK_ANOT = false;  // LED'iniz ortak anot ise true yapın

void renk(int r, int g, int b) {
  if (ORTAK_ANOT) { r = 255 - r; g = 255 - g; b = 255 - b; }
  analogWrite(KIRMIZI, r);
  analogWrite(YESIL, g);
  analogWrite(MAVI, b);
}

void setup() {
  pinMode(KIRMIZI, OUTPUT);
  pinMode(YESIL, OUTPUT);
  pinMode(MAVI, OUTPUT);
}

void loop() {
  renk(255, 0, 0);     delay(1000);  // kırmızı
  renk(0, 255, 0);     delay(1000);  // yeşil
  renk(0, 0, 255);     delay(1000);  // mavi
  renk(255, 255, 0);   delay(1000);  // sarı
  renk(0, 255, 255);   delay(1000);  // turkuaz
  renk(255, 0, 255);   delay(1000);  // mor
  renk(255, 255, 255); delay(1000);  // beyaz
}
