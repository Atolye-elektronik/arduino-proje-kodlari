// Processing 4 - Radar ekranı (Arduino radar koduyla birlikte kullanılır)
// processing.org'dan Processing'i indir, bu kodu yapıştır, PORT satırını düzenle, çalıştır.
import processing.serial.*;
Serial port;
String veri = "";
int aci = 0, mesafe = 0;

void setup() {
  size(1200, 700);
  printArray(Serial.list());            // konsolda portları listeler
  port = new Serial(this, Serial.list()[0], 9600);   // gerekirse [0] yerine doğru sırayı yaz
  port.bufferUntil('.');
}

void serialEvent(Serial p) {
  veri = p.readStringUntil('.');
  veri = veri.substring(0, veri.length() - 1);
  int v = veri.indexOf(",");
  if (v > 0) {
    aci = int(veri.substring(0, v));
    mesafe = int(veri.substring(v + 1));
  }
}

void draw() {
  noStroke(); fill(0, 6); rect(0, 0, width, height);   // iz bırakan silinme
  translate(width / 2, height - 60);
  stroke(30, 250, 60); noFill(); strokeWeight(2);
  for (int r = 250; r <= 1000; r += 250) arc(0, 0, r, r, PI, TWO_PI);
  float a = radians(aci);
  line(0, 0, 520 * cos(a), -520 * sin(a));               // tarama çizgisi
  if (mesafe > 0 && mesafe < 40) {                        // 40 cm içindeki engel kırmızı
    float d = mesafe * 12.5;
    stroke(255, 10, 10); strokeWeight(8);
    line(d * cos(a), -d * sin(a), 520 * cos(a), -520 * sin(a));
  }
  resetMatrix(); fill(0); noStroke(); rect(0, height - 40, width, 40);
  fill(30, 250, 60); textSize(22);
  text("Aci: " + aci + "   Mesafe: " + (mesafe > 0 && mesafe < 40 ? mesafe + " cm" : "menzil disi"), 20, height - 12);
}
