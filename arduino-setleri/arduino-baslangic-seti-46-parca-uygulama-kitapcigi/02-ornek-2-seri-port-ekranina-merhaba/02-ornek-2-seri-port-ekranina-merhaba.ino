// Seri Port Ekranına Merhaba

int sayac = 0;   // geçen saniyeyi tutan değişken

void setup() {
  Serial.begin(9600);                         // 9600 hızında haberleş
  Serial.println("Merhaba! Arduino çalışıyor.");
}

void loop() {
  sayac = sayac + 1;          // sayacı 1 artır
  Serial.print("Geçen süre: ");
  Serial.print(sayac);
  Serial.println(" saniye");  // println satır sonuna geçer
  delay(1000);
}
