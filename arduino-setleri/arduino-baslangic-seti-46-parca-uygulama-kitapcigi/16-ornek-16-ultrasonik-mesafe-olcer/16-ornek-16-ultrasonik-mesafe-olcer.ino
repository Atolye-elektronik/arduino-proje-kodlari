// Ultrasonik Mesafe Ölçer

const int TRIG = 7;
const int ECHO = 6;

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  Serial.begin(9600);
}

long mesafeOlc() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);       // 10 µs'lik ses darbesi gönder
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 30000);  // yankı süresi (µs)
  return sure / 58;                        // santimetreye çevir
}

void loop() {
  long cm = mesafeOlc();
  if (cm == 0) {
    Serial.println("Menzil dışında");
  } else {
    Serial.print("Mesafe: ");
    Serial.print(cm);
    Serial.println(" cm");
  }
  delay(300);
}
