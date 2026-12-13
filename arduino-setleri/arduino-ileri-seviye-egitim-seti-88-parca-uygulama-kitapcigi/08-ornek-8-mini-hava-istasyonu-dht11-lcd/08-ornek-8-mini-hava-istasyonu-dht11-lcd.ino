// Mini Hava İstasyonu (DHT11 + LCD)
// Kütüphaneler: "DHT sensor library", "LiquidCrystal I2C"

#include <DHT.h>
#include <LiquidCrystal_I2C.h>

DHT dht(2, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  dht.begin();
  lcd.init();
  lcd.backlight();
}

void loop() {
  float nem = dht.readHumidity();
  float sicaklik = dht.readTemperature();
  lcd.clear();
  if (isnan(nem) || isnan(sicaklik)) {
    lcd.print("Sensor hatasi");
  } else {
    lcd.print("Sicaklik: ");
    lcd.print(sicaklik, 1);
    lcd.print(" C");
    lcd.setCursor(0, 1);
    lcd.print("Nem: %");
    lcd.print(nem, 0);
  }
  delay(2000);
}
