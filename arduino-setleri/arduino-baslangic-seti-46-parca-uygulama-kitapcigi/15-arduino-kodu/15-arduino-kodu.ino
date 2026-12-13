// Gökkuşağı Renk Geçişi

const int KIRMIZI = 9;
const int YESIL = 11;
const int MAVI = 10;

void renk(int r, int g, int b) {
  analogWrite(KIRMIZI, r);
  analogWrite(YESIL, g);
  analogWrite(MAVI, b);
}

// Bir renkten diğerine 100 adımda yavaşça geçer
void gecis(int r1, int g1, int b1, int r2, int g2, int b2) {
  for (int i = 0; i <= 100; i++) {
    renk(r1 + (r2 - r1) * i / 100,
         g1 + (g2 - g1) * i / 100,
         b1 + (b2 - b1) * i / 100);
    delay(20);
  }
}

void setup() {
  pinMode(KIRMIZI, OUTPUT);
  pinMode(YESIL, OUTPUT);
  pinMode(MAVI, OUTPUT);
}

void loop() {
  gecis(255, 0, 0,   255, 255, 0);   // kırmızı -> sarı
  gecis(255, 255, 0, 0, 255, 0);     // sarı -> yeşil
  gecis(0, 255, 0,   0, 255, 255);   // yeşil -> turkuaz
  gecis(0, 255, 255, 0, 0, 255);     // turkuaz -> mavi
  gecis(0, 0, 255,   255, 0, 255);   // mavi -> mor
  gecis(255, 0, 255, 255, 0, 0);     // mor -> kırmızı
}
