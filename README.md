# 2 Katlı Otomatik Sulama Sistemi + DHT11 + Web Arayüzü

Arduino Uno tabanlı, **iki bağımsız kat** için otomatik sulama sistemi.
Her kat kendi toprak nem sensörü, rölesi, pompası ve güç kaynağıyla çalışır;
ortam sıcaklığı ve hava nemi DHT11 ile ölçülür; değerler tarayıcıdaki web
panelinde canlı izlenir.

---

## 📁 Dosyalar

| Dosya | Açıklama |
|-------|----------|
| `OtomatikSulama/OtomatikSulama.ino` | **Ana kod** — karta yüklenen, sistemi çalıştıran program |
| `arayuz/index.html` | **Web arayüzü** — Chrome/Edge'de açılır, değerleri canlı gösterir |
| `RoleTest/RoleTest.ino` | Yardımcı test kodu (röleyi tek başına test etmek için) |

---

## 🔌 Bağlantılar (Pinler)

### Arduino tarafı (hepsi ORTAK GND + 5V)
| Eleman | Arduino Pini |
|--------|--------------|
| Kat 1 toprak nem sensörü (A0 çıkışı) | **A0** |
| Kat 2 toprak nem sensörü (A0 çıkışı) | **A1** |
| Kat 1 röle IN | **D7** |
| Kat 2 röle IN | **D8** |
| DHT11 DATA | **D2** |
| Tüm sensör/röle VCC | **5V** |
| Tüm sensör/röle GND | **GND** |

> DHT11: VCC→5V, GND→GND, DATA→D2. (4 pinli çıplak sensörde DATA–VCC arası 10kΩ direnç.)

### Pompa / güç tarafı (BİRBİRİNDEN BAĞIMSIZ)
Her pompa **kendi ayrı güç kaynağından**, **kendi rölesinin COM + NO** vidasından geçer:

```
Kat 1:  GüçKaynağı1(+) → Röle1 COM
        Röle1 NO       → Pompa1(+)
        Pompa1(-)      → GüçKaynağı1(-)

Kat 2:  GüçKaynağı2(+) → Röle2 COM
        Röle2 NO       → Pompa2(+)
        Pompa2(-)      → GüçKaynağı2(-)
```

> ⚠️ **ÖNEMLİ:** Pompa güç kaynaklarının (–) ucunu **Arduino GND'sine BAĞLAMA**.
> İki pompa kaynağı birbirine de bağlanmaz. Röle elektriksel izolasyon sağlar;
> böylece motor gürültüsü sensörleri/Arduino'yu etkilemez ve iki kat birbirinden
> tamamen bağımsız kalır.

---

## ⚙️ Çalışma mantığı

- Toprak **KURU** (sensör değeri yüksek, > eşik) → o katın **pompası çalışır**.
- Toprak **ISLAK** (sensör değeri düşük) → o katın **pompası durur**.
- Röle **aktif-LOW** (JQC3F-05VDC-C / HW-307): `LOW = pompa ON`, `HIGH = pompa OFF`.
- Eşik değeri koddaki `esik[]` dizisinden her kat için ayrı ayarlanır (varsayılan 600).
- DHT11 her ~2 saniyede bir okunur; sıcaklık (°C) ve hava nemi (%) seri porta yazılır.

### Seri port çıktı biçimi (9600 baud)
```
KAT1 Nem: 418 | ISLAK | POMPA DURDU
KAT2 Nem: 447 | ISLAK | POMPA DURDU
DHT Sicaklik: 27.6 C | Hava Nem: 28.0 %
---
```

---

## 🖥️ Web arayüzünü kullanma

1. Arduino'yu USB ile bağla, karta güç ver.
2. **Arduino IDE Seri Monitör'ü KAPAT** (açıksa port meşgul olur).
3. `arayuz/index.html` dosyasını **Chrome** veya **Edge** ile aç.
4. **"Bağlan"** → açılan listeden Arduino portunu (ör. COM7 / USB Serial) seç.
5. Değerler canlı gelir. Başka bilgisayarda COM farklı olsa bile listeden seçmek yeterli.

> Sadece Chrome/Edge çalışır (Web Serial API). Firefox/Safari desteklemez.

---

## 🛠️ Kod yükleme (arduino-cli ile)

```
arduino-cli compile --fqbn arduino:avr:uno OtomatikSulama
arduino-cli upload  -p COM7 --fqbn arduino:avr:uno OtomatikSulama
```
(COM portu bilgisayara göre değişir; `arduino-cli board list` ile bulunur.)

Gerekli kütüphaneler: **DHT sensor library** (Adafruit) + **Adafruit Unified Sensor**.

---

## ✅ Eşik ayarı (kalibrasyon)

Seri Monitör'den (9600 baud) her katın değerini izle:
- Sensörü **kuru** toprağa koy → değeri not al (ör. ~1000)
- Sensörü **ıslak** toprağa koy → değeri not al (ör. ~350)
- Eşiği ikisinin ortasına ayarla, koddaki `esik[]` değerini güncelle, tekrar yükle.

---

## 🚀 Projeyi sıfırdan çalıştırma (yeni bilgisayarda)

Bu projeyi indiren biri şu adımlarla çalıştırır:

**1. Projeyi indir**
```
git clone https://github.com/godakvolkan/ozan.git
```
veya GitHub'da **Code → Download ZIP** ile indir.

**2. Donanımı kur** — yukarıdaki *Bağlantılar (Pinler)* bölümüne göre bağla.
Pompaların her biri **kendi ayrı güç kaynağından** beslenir; pompa GND'leri Arduino'ya bağlanmaz.

**3. Arduino koduna yükle** — [Arduino IDE](https://www.arduino.cc/en/software) ile:
- `OtomatikSulama/OtomatikSulama.ino` dosyasını aç.
- **Tools → Manage Libraries**'ten kur: `DHT sensor library` (Adafruit) + `Adafruit Unified Sensor`.
- **Tools → Board:** Arduino Uno, **Port:** bilgisayardaki COM (listeden seç).
- **Upload** (ok tuşu).

**4. Web arayüzünü aç**
- Arduino IDE **Seri Monitör'ü kapalı** olsun.
- `arayuz/index.html` dosyasını **Chrome** veya **Edge** ile aç.
- **"Bağlan"** → listeden Arduino portunu seç → değerler canlı gelir.

**Gerekenler:** Arduino IDE + Chrome/Edge + USB kablosu + kurulu devre.
COM portu her bilgisayarda farklı olabilir; hem IDE'de hem arayüzde listeden seçilir, koda yazılı değildir.
