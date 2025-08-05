#include <Arduino.h>
#include <DHT.h>
#include <eFLL/eFLL.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define SOIL_PIN 34
#define RELAY_PIN 5

DHT dht(DHTPIN, DHTTYPE);
Fuzzy *fuzzy = new Fuzzy();

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // INPUT 1: Kelembapan Tanah (ADC)
  FuzzyInput *soil = new FuzzyInput(1);
  soil->addFuzzySet(new FuzzySet(0, 0, 200, 340));   // Basah
  soil->addFuzzySet(new FuzzySet(300, 408, 408, 475)); // Lembab
  soil->addFuzzySet(new FuzzySet(450, 600, 1023, 1023)); // Kering
  fuzzy->addFuzzyInput(soil);

  // INPUT 2: Suhu
  FuzzyInput *temp = new FuzzyInput(2);
  temp->addFuzzySet(new FuzzySet(0, 0, 18, 26));    // Dingin
  temp->addFuzzySet(new FuzzySet(22, 28, 34));      // Normal
  temp->addFuzzySet(new FuzzySet(30, 38, 50, 50));  // Panas
  fuzzy->addFuzzyInput(temp);

  // INPUT 3: Kelembapan Udara
  FuzzyInput *humid = new FuzzyInput(3);
  humid->addFuzzySet(new FuzzySet(0, 0, 35, 55));     // Rendah
  humid->addFuzzySet(new FuzzySet(50, 67, 84));       // Sedang
  humid->addFuzzySet(new FuzzySet(80, 90, 100, 100)); // Tinggi
  fuzzy->addFuzzyInput(humid);

  // OUTPUT: Durasi
  FuzzyOutput *durasi = new FuzzyOutput(1);
  durasi->addFuzzySet(new FuzzySet(0, 0, 5, 15));      // Sangat Singkat
  durasi->addFuzzySet(new FuzzySet(10, 20, 30));       // Singkat
  durasi->addFuzzySet(new FuzzySet(25, 45, 60));       // Sedang
  durasi->addFuzzySet(new FuzzySet(50, 70, 90));       // Lama
  durasi->addFuzzySet(new FuzzySet(80, 100, 120, 120));// Sangat Lama
  fuzzy->addFuzzyOutput(durasi);

  // RULES
  fuzzy->addFuzzyRule(new FuzzyRule(1, IF, soil->getFuzzySets()[2], AND, temp->getFuzzySets()[2], THEN, durasi->getFuzzySets()[4])); // KERING & PANAS → SANGAT LAMA
  fuzzy->addFuzzyRule(new FuzzyRule(2, IF, soil->getFuzzySets()[0], THEN, durasi->getFuzzySets()[0]));                               // BASAH → SANGAT SINGKAT
  fuzzy->addFuzzyRule(new FuzzyRule(3, IF, soil->getFuzzySets()[1], AND, temp->getFuzzySets()[2], THEN, durasi->getFuzzySets()[1])); // LEMBAB & PANAS → SINGKAT
  fuzzy->addFuzzyRule(new FuzzyRule(4, IF, soil->getFuzzySets()[2], AND, temp->getFuzzySets()[1], THEN, durasi->getFuzzySets()[2])); // KERING & NORMAL → SEDANG
  fuzzy->addFuzzyRule(new FuzzyRule(5, IF, temp->getFuzzySets()[0], OR, humid->getFuzzySets()[2], THEN, durasi->getFuzzySets()[1])); // DINGIN | UDARA TINGGI → SINGKAT
}

void loop() {
  int soilADC = analogRead(SOIL_PIN);
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();

  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Gagal membaca DHT!");
    delay(2000);
    return;
  }

  // Set nilai ke sistem fuzzy
  fuzzy->setInput(1, soilADC);
  fuzzy->setInput(2, suhu);
  fuzzy->setInput(3, kelembapan);

  // Jalankan fuzzy
  fuzzy->fuzzify();
  float durasi = fuzzy->defuzzify(1); // Hasil dalam detik

  Serial.println("===== SIMULASI FUZZY =====");
  Serial.print("Soil Moisture (ADC): "); Serial.println(soilADC);
  Serial.print("Suhu: "); Serial.print(suhu); Serial.println(" C");
  Serial.print("Kelembapan: "); Serial.print(kelembapan); Serial.println(" %");
  Serial.print("Durasi Irigasi (detik): "); Serial.println(durasi);
  Serial.println("==========================");

  if (durasi > 5) {
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Pompa AKTIF.");
    delay(durasi * 1000); // konversi ke ms
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Pompa OFF.");
  } else {
    Serial.println("Pompa tidak dinyalakan (durasi terlalu singkat).");
  }

  delay(10000); // tunggu sebelum loop selanjutnya
}
