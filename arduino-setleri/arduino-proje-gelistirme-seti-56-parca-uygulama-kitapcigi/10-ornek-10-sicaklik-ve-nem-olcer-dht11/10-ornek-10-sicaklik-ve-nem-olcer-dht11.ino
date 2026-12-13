// DHT11 ile Sıcaklık ve Nem Ölçer
// Kütüphane: "DHT sensor library" (Adafruit)

#include <DHT.h>

DHT dht(2, DHT11);   // veri pini 2, sensör tipi DHT11

void setup() {
  Serial.begin(9600);
  dht.begin();
}

void loop() {
  delay(2000);                        // DHT11 en fazla 2 sn'de bir ölçer
  float nem = dht.readHumidity();
  float sicaklik = dht.readTemperature();
  if (isnan(nem) || isnan(sicaklik)) {
    Serial.println("Sensör okunamadı, bağlantıyı kontrol edin");
    return;
  }
  Serial.print("Sıcaklık: ");
  Serial.print(sicaklik);
  Serial.print(" °C   Nem: %");
  Serial.println(nem);
}
