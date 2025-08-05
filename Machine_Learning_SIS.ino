#include <Arduino.h>
#include <DHT.h>
#include "irrigation_model.h"  // Model Decision Tree dari micromlgen

// --- Pin ---
#define SOIL_MOISTURE_PIN 34
#define DHT_PIN 4
#define RELAY_PIN 5
#define DHT_TYPE DHT11

// --- Objek sensor & model ---
DHT dht(DHT_PIN, DHT_TYPE);
Eloquent::ML::Port::DecisionTree model;

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(SOIL_MOISTURE_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Pompa OFF
  Serial.println("Sistem Irigasi Cerdas Berbasis ML Dimulai...");
}

void loop() {
  // --- Baca sensor ---
  float suhu = dht.readTemperature();
  float kelembapan = dht.readHumidity();
  int adc_soil = analogRead(SOIL_MOISTURE_PIN);

  // --- Validasi pembacaan ---
  if (isnan(suhu) || isnan(kelembapan)) {
    Serial.println("Gagal membaca sensor DHT!");
    delay(2000);
    return;
  }

  // --- Normalisasi input ---
  float input[12] = {0};  // Model butuh 12 fitur, sisanya isi 0
  input[0] = adc_soil / 4095.0;  // ADC 12-bit ESP32
  input[1] = suhu / 50.0;        // Suhu diasumsikan 0–50 °C
  input[2] = kelembapan / 100.0; // Kelembapan 0–100%
  // input[3] hingga input[11] = 0 (default)

  // --- Prediksi ---
  int hasil = model.predict(input);
  const char* label = model.predictLabel(input);

  // --- Tampilkan hasil ---
  Serial.println("===== DATA SENSOR =====");
  Serial.print("Soil Moisture (ADC): "); Serial.println(adc_soil);
  Serial.print("Suhu: "); Serial.print(suhu); Serial.println(" *C");
  Serial.print("Kelembapan: "); Serial.print(kelembapan); Serial.println(" %");
  Serial.print("Prediksi: "); Serial.println(label);
  Serial.println("========================");

  // --- Kontrol pompa ---
  if (hasil == 1) {
    digitalWrite(RELAY_PIN, HIGH);  // Pompa ON
    Serial.println("AKSI: Pompa DINYALAKAN.");
  } else {
    digitalWrite(RELAY_PIN, LOW);   // Pompa OFF
    Serial.println("AKSI: Pompa DIMATIKAN.");
  }

  Serial.println();
  delay(10000);  // Baca ulang setiap 10 detik
}
