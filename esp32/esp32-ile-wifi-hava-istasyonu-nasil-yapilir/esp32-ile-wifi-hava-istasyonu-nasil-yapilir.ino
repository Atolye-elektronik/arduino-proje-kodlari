// ESP32 Wi-Fi Hava İstasyonu Kiti - Atölye Elektronik
// DHT11 sıcaklık/nem + LDR ışık seviyesi -> LCD ekranda ve telefonda canlı grafik.
// Sıcaklık telefondan girilen sınırı geçerse buzzer öter.
//
// KULLANIM: Kodu yükle -> telefonda Wi-Fi ağlarından "AtolyeHava" ağına bağlan
//           (şifre: 12345678) -> tarayıcıda 192.168.4.1 adresini aç.
// Kütüphaneler: "DHT sensor library" + "Adafruit Unified Sensor" + "LiquidCrystal I2C"
// Kart seçimi: Araçlar > Kart > ESP32 Arduino > "ESP32 Dev Module"
//
// PİNLER:  DHT11 S -> GPIO4 (+ -> 3V3)
//          LCD SDA -> GPIO21, SCL -> GPIO22, VCC -> VIN (5V), GND -> GND
//          LDR: 3V3 -> LDR -> GPIO34 -> 10K -> GND   (gerilim bölücü)
//          Buzzer + -> GPIO25

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

const char* AG_ADI = "AtolyeHava";
const char* AG_SIFRE = "12345678";

const int DHT_PIN = 4, LDR_PIN = 34, BUZZER = 25;

DHT dht(DHT_PIN, DHT11);
LiquidCrystal_I2C lcd(0x27, 16, 2);   // ekran boş kalırsa adresi 0x3F yapın
WebServer sunucu(80);

float sicaklik = NAN, nem = NAN;
int isik = 0;                 // 0-100 %
float sinir = 30.0;           // alarm sıcaklığı (telefondan değişir)
bool alarmAcik = true;
float tMin = 1000, tMaks = -1000;
unsigned long sonOlcum = 0;

const char SAYFA[] PROGMEM = R"HTML(
<!doctype html><html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Atölye Hava İstasyonu</title>
<style>
body{font-family:system-ui,Arial;background:#0f1d3a;color:#fff;margin:0;padding:16px}
h1{font-size:22px;margin:4px 0 14px}
.kutu{background:#1b2c52;border-radius:14px;padding:14px;margin-bottom:12px}
.uc{display:flex;gap:10px}.uc>div{flex:1}
.deger{font-size:30px;font-weight:700}.etiket{opacity:.7;font-size:13px}
canvas{width:100%;height:160px}
input{width:70px;font-size:18px;padding:6px;border-radius:8px;border:0}
button{padding:10px 14px;border:0;border-radius:10px;font-size:16px;font-weight:600;background:#f5c400;color:#0f1d3a}
#uyari{display:none;background:#d62828;padding:12px;border-radius:12px;font-weight:700;text-align:center}
</style></head><body>
<h1>🌤️ Atölye Hava İstasyonu</h1>
<div id="uyari">🔥 Sıcaklık sınırı aşıldı!</div>
<div class="kutu uc">
 <div><div class="etiket">Sıcaklık</div><div class="deger" id="t">--</div></div>
 <div><div class="etiket">Nem</div><div class="deger" id="h">--</div></div>
 <div><div class="etiket">Işık</div><div class="deger" id="l">--</div></div>
</div>
<div class="kutu"><div class="etiket">Son 2 dakika sıcaklık (°C)</div><canvas id="g" width="600" height="160"></canvas>
<div class="etiket" id="mm"></div></div>
<div class="kutu">Alarm sınırı: <input id="s" type="number" step="0.5"> °C <button onclick="kaydet()">Kaydet</button></div>
<script>
const v=[];const c=document.getElementById('g').getContext('2d');
function ciz(){c.clearRect(0,0,600,160);if(v.length<2)return;
 const a=Math.min(...v)-1,b=Math.max(...v)+1;c.strokeStyle='#f5c400';c.lineWidth=3;c.beginPath();
 v.forEach((x,i)=>{const X=i*600/59,Y=150-(x-a)/(b-a)*140;i?c.lineTo(X,Y):c.moveTo(X,Y)});c.stroke();
 c.fillStyle='#9fb0d6';c.font='14px Arial';c.fillText(b.toFixed(0),2,14);c.fillText(a.toFixed(0),2,156);}
let ilk=true;
function yenile(){fetch('/durum').then(r=>r.json()).then(d=>{
 document.getElementById('t').textContent=d.t==null?'--':d.t.toFixed(1)+'°';
 document.getElementById('h').textContent=d.h==null?'--':'%'+d.h.toFixed(0);
 document.getElementById('l').textContent='%'+d.l;
 document.getElementById('mm').textContent=d.t==null?'':'En düşük '+d.mn.toFixed(1)+'° · En yüksek '+d.mx.toFixed(1)+'°';
 document.getElementById('uyari').style.display=d.a?'block':'none';
 if(ilk){document.getElementById('s').value=d.s;ilk=false;}
 if(d.t!=null){v.push(d.t);if(v.length>60)v.shift();ciz();}}).catch(()=>{});}
function kaydet(){fetch('/sinir?d='+document.getElementById('s').value).then(yenile);}
setInterval(yenile,2000);yenile();
</script></body></html>
)HTML";

String durumJson() {
  bool asildi = alarmAcik && !isnan(sicaklik) && sicaklik >= sinir;
  String s = "{";
  s += "\"t\":" + (isnan(sicaklik) ? String("null") : String(sicaklik, 1));
  s += ",\"h\":" + (isnan(nem) ? String("null") : String(nem, 0));
  s += ",\"l\":" + String(isik);
  s += ",\"s\":" + String(sinir, 1);
  s += ",\"mn\":" + String(tMin < 999 ? tMin : 0, 1);
  s += ",\"mx\":" + String(tMaks > -999 ? tMaks : 0, 1);
  s += ",\"a\":" + String(asildi ? "true" : "false");
  s += "}";
  return s;
}

void anaSayfa() { sunucu.send_P(200, "text/html; charset=utf-8", SAYFA); }
void durum() { sunucu.send(200, "application/json", durumJson()); }
void sinirAyarla() {
  if (sunucu.hasArg("d")) sinir = sunucu.arg("d").toFloat();
  durum();
}

void ekranaYaz() {
  lcd.setCursor(0, 0);
  if (isnan(sicaklik)) {
    lcd.print("Sensor hatasi   ");
  } else {
    lcd.print("T:"); lcd.print(sicaklik, 1); lcd.print("C  N:%"); lcd.print((int)nem); lcd.print("   ");
  }
  lcd.setCursor(0, 1);
  lcd.print("Isik:%"); lcd.print(isik); lcd.print("  ");
  lcd.setCursor(9, 1);
  lcd.print(sicaklik >= sinir ? "ALARM! " : "4.1    ");   // 192.168.4.1 kısaltması
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER, OUTPUT);
  analogReadResolution(12);          // 0-4095
  dht.begin();
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.print("Atolye Hava");
  lcd.setCursor(0, 1);
  lcd.print("192.168.4.1");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AG_ADI, AG_SIFRE);
  Serial.print("Tarayicida ac: http://"); Serial.println(WiFi.softAPIP());

  sunucu.on("/", anaSayfa);
  sunucu.on("/durum", durum);
  sunucu.on("/sinir", sinirAyarla);
  sunucu.begin();
  delay(1500);
  lcd.clear();
}

void loop() {
  sunucu.handleClient();

  if (millis() - sonOlcum > 2000) {
    sonOlcum = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) { sicaklik = t; tMin = min(tMin, t); tMaks = max(tMaks, t); }
    if (!isnan(h)) nem = h;
    // LDR GPIO34 (ADC1: Wi-Fi açıkken de çalışır). Aydınlıkta değer büyür.
    isik = map(analogRead(LDR_PIN), 0, 4095, 0, 100);
    ekranaYaz();
  }

  bool asildi = alarmAcik && !isnan(sicaklik) && sicaklik >= sinir;
  digitalWrite(BUZZER, asildi && ((millis() / 400) % 2));
}
