// Dijital Saat ve Takvim (DS1302 + LCD)
// Kütüphaneler: "Rtc by Makuna", "LiquidCrystal I2C"

#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <LiquidCrystal_I2C.h>

ThreeWire kablo(7, 6, 8);          // DAT, CLK, RST pinleri
RtcDS1302<ThreeWire> saat(kablo);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  saat.Begin();
  saat.SetIsWriteProtected(false);
  saat.SetIsRunning(true);
  RtcDateTime derleme(__DATE__, __TIME__);   // kodun yüklendiği an
  if (!saat.IsDateTimeValid() || saat.GetDateTime() < derleme) {
    saat.SetDateTime(derleme);               // saati bir kez ayarla
  }
}

void loop() {
  RtcDateTime t = saat.GetDateTime();
  char satir[17];
  sprintf(satir, "%02u.%02u.%04u", t.Day(), t.Month(), t.Year());
  lcd.setCursor(0, 0);
  lcd.print(satir);
  sprintf(satir, "%02u:%02u:%02u", t.Hour(), t.Minute(), t.Second());
  lcd.setCursor(0, 1);
  lcd.print(satir);
  delay(500);
}
