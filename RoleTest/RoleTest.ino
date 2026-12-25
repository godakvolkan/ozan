// RÖLE TEST KODU
// D7'yi 3 sn HIGH, 3 sn LOW yapar. Hangi durumda rölenin
// kırmızı LED'i yanıyor ve pompa çalışıyor/duruyor gözlemle.

const int rolePin = 7;

void setup() {
  Serial.begin(9600);
  pinMode(rolePin, OUTPUT);
}

void loop() {
  digitalWrite(rolePin, HIGH);
  Serial.println(">>> ROLE PIN = HIGH");
  delay(3000);

  digitalWrite(rolePin, LOW);
  Serial.println(">>> ROLE PIN = LOW");
  delay(3000);
}
