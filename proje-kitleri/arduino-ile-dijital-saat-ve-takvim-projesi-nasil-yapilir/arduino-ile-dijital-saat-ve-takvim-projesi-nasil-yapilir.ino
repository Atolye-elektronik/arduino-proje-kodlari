// Dijital Saat & Takvim Projesi - DS1302 + LCD I2C
// Atölye Elektronik
#include <ThreeWire.h>
#include <RtcDS1302.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

ThreeWire myWire(4, 5, 2); // DAT, CLK, RST pinleri
RtcDS1302<ThreeWire> Rtc(myWire);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  Rtc.Begin();

  RtcDateTime derleme = RtcDateTime(__DATE__, __TIME__);

  if (Rtc.GetIsWriteProtected()) Rtc.SetIsWriteProtected(false); // yazma korumasini kaldir
  if (!Rtc.GetIsRunning()) Rtc.SetIsRunning(true);               // saat durmussa baslat

  if (!Rtc.IsDateTimeValid() || Rtc.GetDateTime() < derleme) {
    Rtc.SetDateTime(derleme);                                     // saati bilgisayardan al
  }
}

void loop() {
  RtcDateTime simdi = Rtc.GetDateTime();
  char satir[17];

  if (!Rtc.IsDateTimeValid()) {          // modul okunamiyorsa uyar
    lcd.setCursor(0, 0); lcd.print("RTC okunamadi!  ");
    lcd.setCursor(0, 1); lcd.print("Kablo/pil bakin ");
    delay(1000);
    return;
  }

  // %02d: sayinin basina 0 koyar (08 gibi), eski rakam ekranda kalmaz
  snprintf(satir, sizeof(satir), "%02d:%02d:%02d        ",
           (int)simdi.Hour(), (int)simdi.Minute(), (int)simdi.Second());
  lcd.setCursor(0, 0); lcd.print(satir);

  snprintf(satir, sizeof(satir), "%02d/%02d/%04d      ",
           (int)simdi.Day(), (int)simdi.Month(), (int)simdi.Year());
  lcd.setCursor(0, 1); lcd.print(satir);

  delay(1000);
}
