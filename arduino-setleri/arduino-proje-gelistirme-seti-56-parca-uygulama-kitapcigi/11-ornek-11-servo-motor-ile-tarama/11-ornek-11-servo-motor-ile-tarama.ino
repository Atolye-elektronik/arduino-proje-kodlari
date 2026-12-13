// Servo Motor ile Tarama

#include <Servo.h>

Servo servo;

void setup() {
  servo.attach(9);   // servo sinyal kablosu 9. pinde
}

void loop() {
  for (int aci = 0; aci <= 180; aci++) {   // 0'dan 180 dereceye
    servo.write(aci);
    delay(15);
  }
  for (int aci = 180; aci >= 0; aci--) {   // 180'den 0 dereceye
    servo.write(aci);
    delay(15);
  }
}
