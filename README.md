# ⏳ Smart Desk Companion

Arduino tabanlı, zamanlayıcı bloklaması olmayan (non-blocking) ve mod mimarisine sahip akıllı masaüstü verimlilik asistanı. 

Bu proje; Pomodoro zamanlayıcı, OLED ekran arayüzü, ortam sıcaklık/nem takibi ile görsel/işitsel geri bildirim mekanizmalarını tek bir yapıda birleştirir.

---

## 📌 Öne Çıkan Özellikler

- **State Machine (Durum Makinesi) Mimarisi:** Sistemin `switch-case` yapısı ile 3 farklı modda yönetilmesi:
  - **Mod 0 (AYAR):** Potansiyometre ile sürenin 5'er dakikalık adımlarla (1-60 dk) ayarlanması.
  - **Mod 1 (ÇALIŞMA):** `millis()` tabanlı, işlemciyi kilitlemeyen `DK:SN` formatında geri sayım.
  - **Mod 2 (BİTİŞ):** Süre dolduğunda ritmik buzzer alarmı ve flaşör status LED uyarısı.
- **Non-Blocking (Bloklamasız) Kodlama:** `delay()` yerine `millis()` kullanılarak buton tepkiselliğinin ve sensör okumalarının kesintisiz sağlanması.
- **Yazılımsal Debounce:** Buton mekanik sıçramalarının (ark/bounce) kod seviyesinde filtrelenmesi.
- **Ortam Sensörü:** DHT11 ile sıcaklık ve nem değerlerinin periyodik olarak OLED ekrana basılması.

---

## 🛠️ Donanım Bileşenleri

| Bileşen | Adet | Bağlantı / Pin |
| :--- | :---: | :--- |
| **Arduino Nano / UNO** | 1 | Mikrodenetleyici |
| **SH1106 OLED Ekran (128x64)** | 1 | I2C (SCL -> A5, SDA -> A4) |
| **DHT11 Sıcaklık & Nem Sensörü** | 1 | Dijital Pin `D2` |
| **Push Buton** | 1 | Dijital Pin `D3` (Internal Pull-Up) |
| **Piezo Buzzer** | 1 | Dijital Pin `D4` |
| **Ortak Anot RGB LED** | 1 | Kırmızı: `D5`, Yeşil: `D6`, Mavi: `D7` (220Ω ile) |
| **Potansiyometre (10k)** | 1 | Analog Pin `A0` |

---

## 💻 Kullanılan Kütüphaneler

- `DHT11` (Driti Trimi)
- `Adafruit_SH110X`
- `Adafruit_GFX`
- `Wire`

---

## 🚀 İleride Yapılacak Geliştirmeler (Gelecek Planı)

- [ ] Breadboard devresini **Altium Designer** ortamında özel PCB tasarımına dönüştürmek.
- [ ] Masaüstü için minimalist 3D koruma kutusu tasarlamak.
