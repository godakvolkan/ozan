// ==========================================================
//   2 KATLI OTOMATİK SULAMA + DHT11 (sıcaklık & hava nemi)
//   Her kat BAĞIMSIZ: kendi sensörü, rölesi, pompası, güç kaynağı
//   Toprak KURU  -> o katın pompası ÇALIŞIR
//   Toprak ISLAK -> o katın pompası DURUR
//   Röle: JQC3F-05VDC-C (HW-307, aktif-LOW)  => LOW=ON, HIGH=OFF
//
//   BAĞLANTILAR:
//     KAT 1 toprak sensör: VCC->5V, GND->GND, A0->A0
//     KAT 1 röle         : VCC->5V, GND->GND, IN->D7
//     KAT 2 toprak sensör: VCC->5V, GND->GND, A0->A1
//     KAT 2 röle         : VCC->5V, GND->GND, IN->D8
//     DHT11              : VCC->5V, GND->GND, DATA->D2
//        (4 pinli çıplak DHT11 ise DATA ile VCC arası 10k direnç)
//
//   POMPALAR (birbirini etkilememesi için AYRI güç kaynağı):
//     Kat1: GucKaynagi1(+)->Role1 COM, Role1 NO->Pompa1(+), Pompa1(-)->GucKaynagi1(-)
//     Kat2: GucKaynagi2(+)->Role2 COM, Role2 NO->Pompa2(+), Pompa2(-)->GucKaynagi2(-)
//     Pompa guc kaynaklarinin (-) ucunu Arduino GND'sine BAGLAMA.
// ==========================================================

#include "DHT.h"

// --- DHT11 ---
#define DHTPIN  2          // DHT11 DATA pini -> D2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// --- Kanal (kat) tanımları ---
const int KAT_SAYISI = 2;
const int sensorPin[KAT_SAYISI] = { A0, A1 };  // Kat1, Kat2 toprak sensörü
const int rolePin[KAT_SAYISI]   = { 7, 8 };    // Kat1, Kat2 röle IN

// Her katın eşik değeri (0-1023). KURU->yüksek, ISLAK->düşük.
int esik[KAT_SAYISI] = { 600, 600 };

// DHT11 her döngüde değil, ~2 sn'de bir okunur (sensör sınırı)
unsigned long sonDhtOkuma = 0;
float sicaklik = NAN;
float havaNem  = NAN;

int nemOku(int pin) {
  analogRead(pin);        // ilk okuma atılır (ADC oturması)
  delay(5);
  return analogRead(pin);
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  for (int k = 0; k < KAT_SAYISI; k++) {
    pinMode(rolePin[k], OUTPUT);
    digitalWrite(rolePin[k], HIGH);   // Başlangıçta pompa KAPALI (aktif-LOW)
  }
}

void loop() {
  // --- Toprak nem + pompa kontrolü (her kat bağımsız) ---
  for (int k = 0; k < KAT_SAYISI; k++) {
    int nem = nemOku(sensorPin[k]);
    bool kuru = (nem > esik[k]);

    if (kuru) {
      digitalWrite(rolePin[k], LOW);   // KURU -> pompa ÇALIŞIR (aktif-LOW)
    } else {
      digitalWrite(rolePin[k], HIGH);  // ISLAK -> pompa DURUR
    }

    // Biçim: KAT1 Nem: 929 | KURU | POMPA CALISIYOR
    Serial.print("KAT");
    Serial.print(k + 1);
    Serial.print(" Nem: ");
    Serial.print(nem);
    Serial.print(" | ");
    Serial.print(kuru ? "KURU" : "ISLAK");
    Serial.print(" | ");
    Serial.println(kuru ? "POMPA CALISIYOR" : "POMPA DURDU");
  }

  // --- DHT11 (en az 2 sn arayla oku) ---
  if (millis() - sonDhtOkuma >= 2000) {
    sonDhtOkuma = millis();
    float t = dht.readTemperature();   // Celsius
    float h = dht.readHumidity();      // %
    if (!isnan(t) && !isnan(h)) {      // geçerli okuma ise güncelle
      sicaklik = t;
      havaNem  = h;
    }
  }

  // Biçim: DHT Sicaklik: 24.5 C | Hava Nem: 48.0 %
  Serial.print("DHT Sicaklik: ");
  if (isnan(sicaklik)) Serial.print("HATA"); else Serial.print(sicaklik, 1);
  Serial.print(" C | Hava Nem: ");
  if (isnan(havaNem)) Serial.print("HATA"); else Serial.print(havaNem, 1);
  Serial.println(" %");

  Serial.println("---");   // Döngü ayracı
  delay(1000);             // 1 saniyede bir
}
