// Hareket Algılayan Sesli Alarm Sistemi - PIR + Röle + Buzzer
// Atölye Elektronik

#define PIR_PIN 7
#define ROLE_PIN 8
#define BUZZER_PIN 9

// Röle modülünüz ters çalışıyorsa (sistem açılınca röle hemen
// çekiyor, hareket olunca bırakıyorsa) aşağıdaki HIGH'ı LOW yapın.
#define ROLE_AKTIF HIGH
#define ROLE_PASIF (ROLE_AKTIF == HIGH ? LOW : HIGH)

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  digitalWrite(ROLE_PIN, ROLE_PASIF); // açılışta röle kapalı başlasın
  pinMode(ROLE_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("Sensor isiniyor, lutfen bekleyin...");
  delay(30000); // PIR sensorun stabil hale gelmesi icin bekleme
  Serial.println("Sistem hazir.");
}

void loop() {
  int hareket = digitalRead(PIR_PIN);

  if (hareket == HIGH) {
    Serial.println("Hareket algilandi! Alarm tetiklendi.");
    digitalWrite(ROLE_PIN, ROLE_AKTIF);
    digitalWrite(BUZZER_PIN, HIGH);
    delay(5000); // alarm suresi
    digitalWrite(ROLE_PIN, ROLE_PASIF);
    digitalWrite(BUZZER_PIN, LOW);
  }
}
