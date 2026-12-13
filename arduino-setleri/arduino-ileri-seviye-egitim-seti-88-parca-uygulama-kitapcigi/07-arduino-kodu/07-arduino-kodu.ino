// LCD Ekrana Yazı Yazma
// Kütüphane: "LiquidCrystal I2C" (Frank de Brabander)

#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // adres 0x27, 16 sütun, 2 satır

void setup() {
  lcd.init();
  lcd.backlight();               // arka ışığı aç
  lcd.setCursor(0, 0);           // 1. satırın başı
  lcd.print("Merhaba Dunya!");
}

void loop() {
  lcd.setCursor(0, 1);           // 2. satırın başı
  lcd.print("Sayac: ");
  lcd.print(millis() / 1000);    // açılıştan beri geçen saniye
  delay(200);
}
