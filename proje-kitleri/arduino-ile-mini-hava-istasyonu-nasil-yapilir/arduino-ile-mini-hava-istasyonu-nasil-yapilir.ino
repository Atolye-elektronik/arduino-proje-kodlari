// Sıcaklık-Nem İzleme Ekran Kiti - DHT11 + LCD I2C
// Atölye Elektronik
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHT_PIN 7
#define DHT_TYPE DHT11

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Adresin farklıysa I2C tarama koduyla bul

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  delay(2000); // DHT11 iki okuma arasında en az 1-2 saniye ister

  float sicaklik = dht.readTemperature();
  float nem = dht.readHumidity();

  if (isnan(sicaklik) || isnan(nem)) {
    Serial.println("Sensor okunamadi!");
    lcd.setCursor(0, 0); lcd.print("Sensor hatasi!  ");
    lcd.setCursor(0, 1); lcd.print("Kablo D7 kontrol");
    return;
  }

  char sayi[8], satir[17];

  // Sabit genişlikte yaz: değer kısalınca eski rakam ekranda kalmasın
  dtostrf(sicaklik, 5, 1, sayi);
  snprintf(satir, sizeof(satir), "Sicaklik:%s%cC  ", sayi, (char)223); // 223 = derece işareti
  lcd.setCursor(0, 0); lcd.print(satir);

  dtostrf(nem, 3, 0, sayi);
  snprintf(satir, sizeof(satir), "Nem:     %s %%   ", sayi);
  lcd.setCursor(0, 1); lcd.print(satir);

  Serial.print("Sicaklik: "); Serial.print(sicaklik);
  Serial.print(" C  Nem: "); Serial.print(nem); Serial.println(" %");
}
