// Park Sensörü

const int TRIG = 7;
const int ECHO = 6;
const int BUZZER = 10;
const int LED = 9;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
}

long mesafeOlc() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  return pulseIn(ECHO, HIGH, 30000) / 58;   // cm
}

void loop() {
  long cm = mesafeOlc();
  if (cm > 0 && cm < 8) {            // çok yakın: sürekli ses
    tone(BUZZER, 1500);
    digitalWrite(LED, HIGH);
    delay(100);
  } else if (cm > 0 && cm < 50) {    // yaklaşıyor: aralıklı bip
    tone(BUZZER, 1500);
    digitalWrite(LED, HIGH);
    delay(60);
    noTone(BUZZER);
    digitalWrite(LED, LOW);
    delay(cm * 8);                   // yaklaştıkça bekleme kısalır
  } else {                           // uzakta: sessiz
    noTone(BUZZER);
    digitalWrite(LED, LOW);
    delay(100);
  }
}
