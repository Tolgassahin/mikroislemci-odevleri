# Mikroişlemci Ödevleri

Tiva C TM4C123GXL kartı ile yapılan 5 ödev.

| Ödev | Konu | Klasör |
|------|------|--------|
| 1 | LED yakma: kırmızı LED yanıp söner, SW1 süreyi 100 ms artırır, SW2 azaltır (100–2000 ms) | [odev1-led](odev1-led) |
| 2 | LCD ekrana isim ve okul numarası yazdırma, ardından kayan yazı | [odev2-lcd-isim](odev2-lcd-isim) |
| 3 | Timer kesmesi ile saat yapıp LCD'ye yazma | [odev3-timer-saat](odev3-timer-saat) |
| 4 | SharpDevelop'tan UART ile saat ve yazı gönderip LCD'ye yazma | [odev4-uart-saat-yazi](odev4-uart-saat-yazi) |
| 5 | LM35 sensörünü ADC ile okuyup değeri LCD'ye yazma ve UART ile SharpDevelop'a gönderme | [odev5-adc-lm35](odev5-adc-lm35) |

## Kullanılan programlar

- Code Composer Studio 7.4
- TivaWare 2.2.0.295 (`C:\ti\TivaWare_C_Series-2.2.0.295` klasöründe olmalı)
- SharpDevelop 4.4

## Bağlantılar

**16x2 LCD (4 bit mod)**

| LCD | Tiva |
|-----|------|
| VSS, RW, K | GND |
| VDD | VBUS (5 V) |
| A | VBUS (5 V), dirençle |
| V0 | 10k potansiyometrenin orta ucu |
| RS | PB0 |
| E | PB1 |
| D4–D7 | PB4–PB7 |

## Çalıştırma

**Tiva:** CCS'te Project > Import CCS Projects ile ödevin klasörünü seç, sonra Debug ve Resume'a bas.

**C#:** `.sln` dosyasını SharpDevelop ile aç, F5'e bas, kartın COM portunu seçip Bağlan'a tıkla.

## Seri haberleşme (UART0, 9600 baud, 8N1)

| Ödev | Yön | Biçim | Örnek |
|------|-----|-------|-------|
| 4 | Bilgisayar → Tiva | `#` + saat | `#14:05:09` |
| 4 | Bilgisayar → Tiva | `*` + yazı (en fazla 16 karakter) + satır sonu | `*Ahmet` |
| 5 | Tiva → Bilgisayar | Yarım saniyede bir satır | `ADC:0310  SICAKLIK:  24.9C` |
