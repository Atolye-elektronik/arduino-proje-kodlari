// ESP32 Wi-Fi Akıllı Ev Kiti - Atölye Elektronik
// Telefonun tarayıcısından (uygulama YOK) 2 röle + 3 LED kontrolü,
// DHT11 ile sıcaklık/nem, PIR ile hareket alarmı.
//
// KULLANIM: Kodu yükle -> telefonda Wi-Fi ağlarından "AtolyeEv" ağına bağlan
//           (şifre: 12345678) -> tarayıcıda 192.168.4.1 adresini aç.
// Kütüphane: "DHT sensor library" (Adafruit) + "Adafruit Unified Sensor"
// Kart seçimi: Araçlar > Kart > ESP32 Arduino > "ESP32 Dev Module"
//
// PİNLER:  Röle 1 -> GPIO26   Röle 2 -> GPIO27   (röle VCC -> VIN, GND -> GND)
//          DHT11 S -> GPIO4 (+ -> 3V3)            PIR OUT -> GPIO34 (VCC -> VIN)
//          Buzzer + -> GPIO25                     LED kırmızı/yeşil/mavi -> GPIO18/19/21 (330 ohm ile)

#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

const char* AG_ADI = "AtolyeEv";
const char* AG_SIFRE = "12345678";   // en az 8 karakter olmalı

const int ROLE1 = 26, ROLE2 = 27;
const int LED_K = 18, LED_Y = 19, LED_M = 21;
const int BUZZER = 25, PIR = 34, DHT_PIN = 4;

// Röle modülün "IN" girişi HIGH ile mi LOW ile mi çekiyor? Ters çalışırsa false yap.
const bool ROLE_HIGH_ILE_CALISIR = true;

DHT dht(DHT_PIN, DHT11);
WebServer sunucu(80);

bool role1 = false, role2 = false, ledK = false, ledY = false, ledM = false;
bool alarmAcik = false, hareket = false;
float sicaklik = NAN, nem = NAN;
unsigned long sonOlcum = 0, sonHareket = 0;

const char SAYFA[] PROGMEM = R"HTML(
<!doctype html><html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Atölye Akıllı Ev</title>
<style>
body{font-family:system-ui,Arial;background:#0f1d3a;color:#fff;margin:0;padding:16px}
h1{font-size:22px;margin:4px 0 14px}
.kutu{background:#1b2c52;border-radius:14px;padding:14px;margin-bottom:12px}
.deger{font-size:34px;font-weight:700}.etiket{opacity:.7;font-size:13px}
.ikili{display:flex;gap:12px}.ikili>div{flex:1}
button{width:100%;padding:16px;margin:6px 0;border:0;border-radius:12px;font-size:18px;font-weight:600;background:#33456e;color:#fff}
button.acik{background:#f5c400;color:#0f1d3a}
#uyari{display:none;background:#d62828;padding:12px;border-radius:12px;font-weight:700;text-align:center}
</style></head><body>
<h1>🏠 Atölye Akıllı Ev</h1>
<div id="uyari">⚠️ HAREKET ALGILANDI!</div>
<div class="kutu ikili">
 <div><div class="etiket">Sıcaklık</div><div class="deger" id="t">--</div></div>
 <div><div class="etiket">Nem</div><div class="deger" id="h">--</div></div>
</div>
<div class="kutu">
 <button id="r1" onclick="g('r1')">Röle 1 (Lamba)</button>
 <button id="r2" onclick="g('r2')">Röle 2 (Fan)</button>
</div>
<div class="kutu">
 <button id="lk" onclick="g('lk')">🔴 Kırmızı LED</button>
 <button id="ly" onclick="g('ly')">🟢 Yeşil LED</button>
 <button id="lm" onclick="g('lm')">🔵 Mavi LED</button>
</div>
<div class="kutu"><button id="al" onclick="g('al')">🔔 Hareket Alarmı</button></div>
<script>
function boya(d){for(const k of ['r1','r2','lk','ly','lm','al'])document.getElementById(k).className=d[k]?'acik':'';
 document.getElementById('t').textContent=d.t==null?'--':d.t.toFixed(1)+' °C';
 document.getElementById('h').textContent=d.h==null?'--':'%'+d.h.toFixed(0);
 document.getElementById('uyari').style.display=d.hr&&d.al?'block':'none';}
function g(k){fetch('/degistir?c='+k).then(r=>r.json()).then(boya);}
function yenile(){fetch('/durum').then(r=>r.json()).then(boya).catch(()=>{});}
setInterval(yenile,1500);yenile();
</script></body></html>
)HTML";

void roleYaz(int pin, bool acik) {
  digitalWrite(pin, (acik == ROLE_HIGH_ILE_CALISIR) ? HIGH : LOW);
}

void cikislariUygula() {
  roleYaz(ROLE1, role1);
  roleYaz(ROLE2, role2);
  digitalWrite(LED_K, ledK);
  digitalWrite(LED_Y, ledY);
  digitalWrite(LED_M, ledM);
}

String durumJson() {
  String s = "{";
  s += "\"r1\":" + String(role1 ? "true" : "false");
  s += ",\"r2\":" + String(role2 ? "true" : "false");
  s += ",\"lk\":" + String(ledK ? "true" : "false");
  s += ",\"ly\":" + String(ledY ? "true" : "false");
  s += ",\"lm\":" + String(ledM ? "true" : "false");
  s += ",\"al\":" + String(alarmAcik ? "true" : "false");
  s += ",\"hr\":" + String(hareket ? "true" : "false");
  s += ",\"t\":" + (isnan(sicaklik) ? String("null") : String(sicaklik, 1));
  s += ",\"h\":" + (isnan(nem) ? String("null") : String(nem, 0));
  s += "}";
  return s;
}

void anaSayfa() { sunucu.send_P(200, "text/html; charset=utf-8", SAYFA); }
void durum() { sunucu.send(200, "application/json", durumJson()); }

void degistir() {
  String c = sunucu.arg("c");
  if (c == "r1") role1 = !role1;
  else if (c == "r2") role2 = !role2;
  else if (c == "lk") ledK = !ledK;
  else if (c == "ly") ledY = !ledY;
  else if (c == "lm") ledM = !ledM;
  else if (c == "al") { alarmAcik = !alarmAcik; if (!alarmAcik) digitalWrite(BUZZER, LOW); }
  cikislariUygula();
  durum();
}

void setup() {
  Serial.begin(115200);
  pinMode(ROLE1, OUTPUT); pinMode(ROLE2, OUTPUT);
  pinMode(LED_K, OUTPUT); pinMode(LED_Y, OUTPUT); pinMode(LED_M, OUTPUT);
  pinMode(BUZZER, OUTPUT); pinMode(PIR, INPUT);
  cikislariUygula();
  dht.begin();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AG_ADI, AG_SIFRE);
  Serial.print("Telefonla su aga baglan: "); Serial.println(AG_ADI);
  Serial.print("Tarayicida ac: http://"); Serial.println(WiFi.softAPIP());

  sunucu.on("/", anaSayfa);
  sunucu.on("/durum", durum);
  sunucu.on("/degistir", degistir);
  sunucu.begin();
}

void loop() {
  sunucu.handleClient();

  // DHT11 en fazla 1 saniyede bir okunabilir; 2 saniyede bir okuyoruz
  if (millis() - sonOlcum > 2000) {
    sonOlcum = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) sicaklik = t;
    if (!isnan(h)) nem = h;
  }

  // PIR: hareket varsa 5 saniye boyunca "hareket" say
  if (digitalRead(PIR) == HIGH) sonHareket = millis();
  hareket = (millis() - sonHareket < 5000) && sonHareket != 0;

  if (alarmAcik && hareket) {
    bool bip = (millis() / 250) % 2;          // kesik kesik öter
    digitalWrite(BUZZER, bip);
    digitalWrite(LED_K, bip);
  } else if (alarmAcik) {
    digitalWrite(BUZZER, LOW);
    digitalWrite(LED_K, ledK);
  }
}
