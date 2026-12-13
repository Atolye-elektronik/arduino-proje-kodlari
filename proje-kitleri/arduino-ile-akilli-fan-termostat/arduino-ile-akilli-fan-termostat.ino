/*
  Atölye Elektronik - Akıllı Fan / Termostat Kiti (AEFANPS)
  DHT11 sıcaklık ve nemi ölçer, 16x2 LCD'de gösterir.
  Sıcaklık ESIK değerini geçince röle fanı çalıştırır, ESIK - 1 derecenin altına
  inince durdurur (1 derece fark, rölenin sürekli açılıp kapanmasını önler).

  Bağlantı:
    DHT11 VCC -> 5V, GND -> GND, DATA -> D7
    LCD (I2C) VCC -> 5V, GND -> GND, SDA -> A4, SCL -> A5
    Röle VCC -> 5V, GND -> GND, IN -> D8
    Fan: pil (+) -> röle COM, röle NO -> motor, motorun diğer ucu -> pil (-)
  Kütüphaneler: "DHT sensor library" (Adafruit) + "LiquidCrystal I2C" (Frank de Brabander)
*/
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

const int DHT_PIN = 7;
const int ROLE_PIN = 8;
const float ESIK = 28.0;          // fanın çalışacağı sıcaklık (derece C)
const bool ROLE_AKTIF = LOW;      // çoğu röle modülü LOW ile çeker; seninki HIGH ise HIGH yap

DHT dht(DHT_PIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // ekran boşsa 0x3F dene
bool fanAcik = false;

void fan(bool ac) {
  fanAcik = ac;
  digitalWrite(ROLE_PIN, ac ? ROLE_AKTIF : !ROLE_AKTIF);
}

void setup() {
  pinMode(ROLE_PIN, OUTPUT);
  fan(false);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Akilli Fan");
  lcd.setCursor(0, 1);
  lcd.print("Esik: ");
  lcd.print(ESIK, 0);
  lcd.print((char)223);
  lcd.print("C");
  Serial.begin(9600);
  delay(2000);                    // DHT11 ilk ölçüm için hazırlansın
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    lcd.clear();
    lcd.print("Sensor okunamadi");
    lcd.setCursor(0, 1);
    lcd.print("DATA->D7 kontrol");
    delay(2000);
    return;
  }

  if (!fanAcik && t >= ESIK) fan(true);
  if (fanAcik && t <= ESIK - 1.0) fan(false);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");              // ör. "T:23.5°C  N:%45" (15 karakter)
  lcd.print(t, 1);
  lcd.print((char)223);
  lcd.print("C  N:%");
  lcd.print((int)h);
  lcd.setCursor(0, 1);
  lcd.print(fanAcik ? "FAN: ACIK" : "FAN: KAPALI");

  Serial.print(t); Serial.print(" C, %"); Serial.print(h);
  Serial.println(fanAcik ? " fan acik" : " fan kapali");
  delay(2000);                    // DHT11 en sık 1 sn'de bir okunur
}
