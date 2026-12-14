# 4WD IR Kumandalı Robot Araba Nasıl Yapılır? (Kod + Bağlantı Şeması)

4WD IR Kumandalı Robot Araba Kiti, telefon ya da uygulama gerektirmeden kutudan çıkan kumandayla sürülen dört çeker bir robot. Her tekerin kendi motoru olduğu için halıda ve eğimli zeminde 2WD'ye göre daha güçlü ilerler. Bu yazıda 4WD bağlantısını, kurulumu ve hazır Arduino kodunu veriyoruz.

**Bağlantı şeması, malzeme listesi ve adım adım anlatım:** [4WD IR Kumandalı Robot Araba Nasıl Yapılır? (Kod + Bağlantı Şeması)](https://atolyeelektronik.com/blogs/haberler/4wd-ir-kumandali-robot-araba-nasil-yapilir)

## Kod
[`4wd-ir-kumandali-robot-araba-nasil-yapilir.ino`](4wd-ir-kumandali-robot-araba-nasil-yapilir.ino) — Arduino IDE ile açıp kartı seçerek yükleyin.

## Bağlantı (14.12.2026 güncel pinler)

| Parça | Arduino |
|---|---|
| L298N ENA / ENB (jumper'ları çıkarın) | D5 / D6 (PWM hız) |
| L298N IN1 / IN2 (sol motor) | D4 / D7 |
| L298N IN3 / IN4 (sağ motor) | D8 / D9 |
| IR alıcı OUT | D11 (VCC→5V, GND→GND; ters bağlamayın) |

Gerekli kütüphane: **IRremote 4.x**. Ayarlar: `HIZ = 160` (halıda/zayıf pilde 180-200), `DURMA_GECIKMESI_MS = 250` (kesik kesik gidiyorsa 300-350, geç duruyorsa 200).

## Malzemeler

- [4WD IR Kumandalı Robot Araba Kiti](https://atolyeelektronik.com/products/4wd-ir-kumandali-robot-araba-kiti-18650-pil-yuvali-arduino-motor-surucu-kumanda-jumper-kablo-hediyeli)

## Hangi seti almalı?

Seçim rehberi: [Arduino Robot Araba Kiti Nereden Alınır? Seçim Rehberi](https://atolyeelektronik.com/pages/arduino-robot-kiti-nereden-alinir)

---
Kodlar [Atölye Elektronik](https://atolyeelektronik.com) tarafından hazırlanmıştır. Sorularınız için sitedeki WhatsApp destek hattından yazabilirsiniz.
