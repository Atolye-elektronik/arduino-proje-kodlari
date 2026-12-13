// NTC ile Dijital Termometre

const int NTC = A0;
const float SABIT_DIRENC = 10000.0;  // 10K direnç
const float NTC_25 = 10000.0;        // NTC'nin 25°C'deki direnci
const float BETA = 3950.0;           // NTC'nin beta katsayısı

void setup() {
  Serial.begin(9600);
}

void loop() {
  int deger = analogRead(NTC);
  // Gerilim bölücüden NTC'nin direncini hesapla
  float r = SABIT_DIRENC * (1023.0 - deger) / deger;
  // Beta formülü ile sıcaklık (Kelvin -> Celsius)
  float kelvin = 1.0 / (1.0 / 298.15 + log(r / NTC_25) / BETA);
  float derece = kelvin - 273.15;
  Serial.print("Sıcaklık: ");
  Serial.print(derece, 1);
  Serial.println(" °C");
  delay(500);
}
