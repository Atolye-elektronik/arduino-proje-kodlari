# Kumandayla Kontrol Edilen Robot Araba Nasıl Yapılır?

Herkesin telefonuyla uğraşmak istemediği durumlar için, klasik bir kumandayla kontrol edilen robot yapmak hem basit hem de eğlenceli bir alternatiftir. Bu yazıda IR Kumandalı Robot Araba Kiti ile kurulumu anlatıyoruz.

**Bağlantı şeması, malzeme listesi ve adım adım anlatım:** [Kumandayla Kontrol Edilen Robot Araba Nasıl Yapılır?](https://atolyeelektronik.com/blogs/haberler/kumandayla-kontrol-edilen-robot-araba-nasil-yapilir)

## Kod
[`kumandayla-kontrol-edilen-robot-araba-nasil-yapilir.ino`](kumandayla-kontrol-edilen-robot-araba-nasil-yapilir.ino) — Arduino IDE ile açıp kartı seçerek yükleyin.

## Bağlantı (14.12.2026 güncel pinler)

| Parça | Arduino |
|---|---|
| L298N ENA / ENB (jumper'ları çıkarın) | D5 / D6 (PWM hız) |
| L298N IN1 / IN2 (sol motor) | D4 / D7 |
| L298N IN3 / IN4 (sağ motor) | D8 / D9 |
| IR alıcı OUT | D11 (VCC→5V, GND→GND; ters bağlamayın) |

Gerekli kütüphane: **IRremote 4.x**. Ayarlar: `HIZ = 160` (halıda/zayıf pilde 180-200), `DURMA_GECIKMESI_MS = 250` (kesik kesik gidiyorsa 300-350, geç duruyorsa 200).

## Malzemeler

- [IR Kumandalı Robot Araba Kiti](https://atolyeelektronik.com/products/ir-kumandali-robot-araba-kiti-2wd-arduino-motor-surucu-kumanda)
- [18650 Pil Yuvalı IR Kumandalı Robot Kiti](https://atolyeelektronik.com/products/ir-kumandali-robot-araba-kiti-3-7v-li-ion-sarjli-set-2wd-arduino-motor-surucu-kumanda)

## Hangi seti almalı?

Seçim rehberi: [Arduino Robot Araba Kiti Nereden Alınır? Seçim Rehberi](https://atolyeelektronik.com/pages/arduino-robot-kiti-nereden-alinir)

---
Kodlar [Atölye Elektronik](https://atolyeelektronik.com) tarafından hazırlanmıştır. Sorularınız için sitedeki WhatsApp destek hattından yazabilirsiniz.
