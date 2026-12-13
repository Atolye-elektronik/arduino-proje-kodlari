// Otomatik Gece Lambası

const int LDR = A0;
const int LED = 9;
const int ESIK = 400;   // Seri Port Ekranı'ndaki değerlere göre ayarlayın

void setup() {
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int isik = analogRead(LDR);
  Serial.println(isik);        // ayar yaparken değeri izleyin
  if (isik < ESIK) {
    digitalWrite(LED, HIGH);   // karanlık: lamba yanar
  } else {
    digitalWrite(LED, LOW);    // aydınlık: lamba söner
  }
  delay(200);
}
