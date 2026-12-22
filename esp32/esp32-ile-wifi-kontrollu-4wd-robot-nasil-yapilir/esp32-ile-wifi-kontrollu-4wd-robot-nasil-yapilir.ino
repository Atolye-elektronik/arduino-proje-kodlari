// ESP32 Wi-Fi Kontrollü 4WD Robot Kiti - Atölye Elektronik
// Telefonun tarayıcısındaki joystick ile sür; "OTOMATİK" modda HC-SR04 + servo ile engelden kaçar.
//
// KULLANIM: Kodu yükle -> telefonda Wi-Fi ağlarından "AtolyeRobot" ağına bağlan
//           (şifre: 12345678) -> tarayıcıda 192.168.4.1 adresini aç.
// Kütüphane: "ESP32Servo" (Kevin Harrington) - Kütüphane Yöneticisi'nden kurun.
// Kart seçimi: Araçlar > Kart > ESP32 Arduino > "ESP32 Dev Module"
//
// PİNLER:  L298N  ENA->GPIO14  IN1->GPIO27  IN2->GPIO26  IN3->GPIO25  IN4->GPIO33  ENB->GPIO32
//          (ENA/ENB üzerindeki jumper'ları çıkarın)
//          HC-SR04 TRIG->GPIO5   ECHO->10K->GPIO18 ve GPIO18->10K->10K->GND (3,3V'a indirir)
//          Servo sinyal (turuncu) -> GPIO13
//          Besleme: 2x18650 -> L298N 12V girişi;  L298N 5V çıkışı -> ESP32 VIN, HC-SR04 VCC, servo +

#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

const char* AG_ADI = "AtolyeRobot";
const char* AG_SIFRE = "12345678";

const int ENA = 14, IN1 = 27, IN2 = 26, IN3 = 25, IN4 = 33, ENB = 32;
const int TRIG = 5, ECHO = 18, SERVO_PIN = 13;

WebServer sunucu(80);
Servo kafa;

int solHedef = 0, sagHedef = 0;      // -255..255
bool otomatik = false;
int hiz = 200;                       // otomatik mod hızı
unsigned long sonKomut = 0;

const char SAYFA[] PROGMEM = R"HTML(
<!doctype html><html lang="tr"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
<title>Atölye Wi-Fi Robot</title>
<style>
body{font-family:system-ui,Arial;background:#0f1d3a;color:#fff;margin:0;padding:14px;text-align:center;touch-action:none;user-select:none}
h1{font-size:21px;margin:4px 0 10px}
#alan{width:280px;height:280px;margin:10px auto;border-radius:50%;background:#1b2c52;position:relative;border:3px solid #33456e}
#top{width:90px;height:90px;border-radius:50%;background:#f5c400;position:absolute;left:95px;top:95px}
button{padding:14px 18px;border:0;border-radius:12px;font-size:17px;font-weight:700;margin:6px;background:#33456e;color:#fff}
button.acik{background:#f5c400;color:#0f1d3a}
#mesafe{font-size:15px;opacity:.8}
</style></head><body>
<h1>🤖 Atölye Wi-Fi Robot</h1>
<div id="mesafe">Mesafe: -- cm</div>
<div id="alan"><div id="top"></div></div>
<button id="oto" onclick="oto()">OTOMATİK: KAPALI</button>
<button onclick="gonder(0,0)">DUR</button>
<script>
const alan=document.getElementById('alan'),top_=document.getElementById('top');let son=0,otom=false;
function gonder(l,r){fetch('/s?l='+l+'&r='+r).catch(()=>{});}
function konum(e){const b=alan.getBoundingClientRect(),t=e.touches?e.touches[0]:e;
 let x=(t.clientX-b.left-140)/140,y=(t.clientY-b.top-140)/140;const m=Math.hypot(x,y);if(m>1){x/=m;y/=m;}
 top_.style.left=(95+x*95)+'px';top_.style.top=(95+y*95)+'px';
 const ileri=-y,don=x;let l=Math.round((ileri+don)*255),r=Math.round((ileri-don)*255);
 l=Math.max(-255,Math.min(255,l));r=Math.max(-255,Math.min(255,r));
 sonL=l;sonR=r;basili=true;const z=Date.now();if(z-son>80){son=z;gonder(l,r);}}
let sonL=0,sonR=0,basili=false;
setInterval(()=>{if(basili)gonder(sonL,sonR);},400);   // parmak sabit dursa da komut tazelenir
function birak(){basili=false;top_.style.left='95px';top_.style.top='95px';gonder(0,0);}
alan.addEventListener('touchstart',konum);alan.addEventListener('touchmove',e=>{e.preventDefault();konum(e)},{passive:false});
alan.addEventListener('touchend',birak);
let fare=false;alan.onmousedown=e=>{fare=true;konum(e)};onmousemove=e=>{if(fare)konum(e)};onmouseup=()=>{if(fare){fare=false;birak()}};
function oto(){otom=!otom;fetch('/oto?a='+(otom?1:0));const b=document.getElementById('oto');
 b.textContent='OTOMATİK: '+(otom?'AÇIK':'KAPALI');b.className=otom?'acik':'';}
setInterval(()=>fetch('/m').then(r=>r.text()).then(t=>document.getElementById('mesafe').textContent='Mesafe: '+t+' cm').catch(()=>{}),700);
</script></body></html>
)HTML";

void motor(int en, int a, int b, int deger) {
  deger = constrain(deger, -255, 255);
  digitalWrite(a, deger > 0);
  digitalWrite(b, deger < 0);
  analogWrite(en, abs(deger));
}

void sur(int sol, int sag) {
  motor(ENA, IN1, IN2, sag);   // Motor A (OUT1-OUT2) = SAĞ
  motor(ENB, IN3, IN4, sol);   // Motor B (OUT3-OUT4) = SOL
}

int mesafeOlc() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long sure = pulseIn(ECHO, HIGH, 25000);   // 25 ms ~ 4 m
  if (sure == 0) return 400;
  return sure / 58;
}

int bak(int aci) {
  kafa.write(aci);
  delay(350);
  return mesafeOlc();
}

void anaSayfa() { sunucu.send_P(200, "text/html; charset=utf-8", SAYFA); }

void hizAyarla() {
  solHedef = sunucu.arg("l").toInt();
  sagHedef = sunucu.arg("r").toInt();
  sonKomut = millis();
  if (!otomatik) sur(solHedef, sagHedef);
  sunucu.send(200, "text/plain", "ok");
}

void otoAyarla() {
  otomatik = sunucu.arg("a") == "1";
  sur(0, 0);
  kafa.write(90);
  sunucu.send(200, "text/plain", otomatik ? "1" : "0");
}

void mesafeGonder() { sunucu.send(200, "text/plain", String(mesafeOlc())); }

void otomatikSurus() {
  int on = mesafeOlc();
  if (on > 25) { sur(hiz, hiz); return; }
  sur(0, 0); delay(150);
  sur(-hiz, -hiz); delay(300);          // biraz geri
  sur(0, 0);
  int sag = bak(20);
  int sol = bak(160);
  kafa.write(90); delay(200);
  if (sol > sag) sur(-hiz, hiz); else sur(hiz, -hiz);   // boş tarafa dön
  delay(380);
  sur(0, 0);
}

void setup() {
  Serial.begin(115200);
  int pinler[] = {ENA, IN1, IN2, IN3, IN4, ENB, TRIG};
  for (int p : pinler) pinMode(p, OUTPUT);
  pinMode(ECHO, INPUT);
  sur(0, 0);

  kafa.setPeriodHertz(50);
  kafa.attach(SERVO_PIN, 500, 2400);
  kafa.write(90);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AG_ADI, AG_SIFRE);
  Serial.print("Tarayicida ac: http://"); Serial.println(WiFi.softAPIP());

  sunucu.on("/", anaSayfa);
  sunucu.on("/s", hizAyarla);
  sunucu.on("/oto", otoAyarla);
  sunucu.on("/m", mesafeGonder);
  sunucu.begin();
}

void loop() {
  sunucu.handleClient();
  if (otomatik) {
    otomatikSurus();
  } else if (millis() - sonKomut > 1500 && (solHedef || sagHedef)) {
    // Telefon bağlantısı koparsa robot kendiliğinden durur (güvenlik)
    solHedef = sagHedef = 0;
    sur(0, 0);
  }
}
