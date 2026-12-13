// Hareket Algılayan Alarm (PIR)

const int PIR = 2;
const int LED = 9;
const int BUZZER = 10;

void setup() {
  pinMode(PIR, INPUT);
  pinMode(LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println("Sensör ısınıyor (30 sn)...");
  delay(30000);                      // PIR'in ilk ısınma süresi
  Serial.println("Alarm hazır");
}

void loop() {
  if (digitalRead(PIR) == HIGH) {    // hareket var
    digitalWrite(LED, HIGH);
    tone(BUZZER, 2000);
    delay(200);
    digitalWrite(LED, LOW);
    noTone(BUZZER);
    delay(200);
  }
}
