#include "DHT.h"
#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 20, 4);

// Sensor & Aktuator
#define DHTPIN 33
#define DHTTYPE DHT11
#define PIN_SOIL 34
#define PIN_RAIN 15
#define PIN_PIR 12
#define TRIG_PIN 26
#define ECHO_PIN 27
#define RELAY_PUMP1 5
#define RELAY_PUMP2 18
#define SERVO_PIN 2

// MQTT Topics
#define MQTT_TOPIC_CMD_ALL "CMD/ALL"
#define MQTT_TOPIC_CMD_PUMP1 "CMD/PUMP1"
#define MQTT_TOPIC_CMD_PUMP2 "CMD/PUMP2"
#define MQTT_TOPIC_PUMP1_STATUS "STATUS/PUMP1"
#define MQTT_TOPIC_PUMP2_STATUS "STATUS/PUMP2"
#define MQTT_TOPIC_SOIL "DATA/SOIL"
#define MQTT_TOPIC_RAIN "DATA/RAIN"
#define MQTT_TOPIC_TEMP "DATA/TEMP"
#define MQTT_TOPIC_HUMIDITY "DATA/HUMIDITY"
#define MQTT_TOPIC_WATER_LEVEL "DATA/RESERVOIR"
#define MQTT_TOPIC_PEST_STATUS "STATUS/PEST"

// WiFi & MQTT
const char* ssid = "Zuppa";
const char* password = "Ujang123";
const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);
DHT dht(DHTPIN, DHTTYPE);
Servo servo1;

// Konstanta Kalibrasi Sensor
const int soilDry = 3700;
const int soilMid = 1250;
const int soilWet = 125;
const int tankEmpty = 32;
const int tankFull = 6;

// Status
String pump1Status = "Off";
String pump2Status = "Off";
String pestStatus = "No";
String rainStatus = "No";

unsigned long lastMsg = 0;

// ---------- FUNGSI: Koneksi WiFi ----------
void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected: " + WiFi.localIP().toString());
}

// ---------- FUNGSI: Callback MQTT ----------
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  char command = (char)payload[0];
  if (command == 'a') {
    digitalWrite(RELAY_PUMP2, LOW);
    pump2Status = "On";
    client.publish(MQTT_TOPIC_PUMP2_STATUS, "On");
  } else if (command == 'b') {
    digitalWrite(RELAY_PUMP2, HIGH);
    pump2Status = "Off";
    client.publish(MQTT_TOPIC_PUMP2_STATUS, "Off");
  } else if (command == 'p') {
    digitalWrite(RELAY_PUMP1, LOW);
    pump1Status = "On";
    client.publish(MQTT_TOPIC_PUMP1_STATUS, "On");
  } else if (command == 'q') {
    digitalWrite(RELAY_PUMP1, HIGH);
    pump1Status = "Off";
    client.publish(MQTT_TOPIC_PUMP1_STATUS, "Off");
  }
}

// ---------- FUNGSI: Reconnect MQTT ----------
void reconnectMQTT() {
  while (!client.connected()) {
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      client.subscribe(MQTT_TOPIC_CMD_ALL);
      client.subscribe(MQTT_TOPIC_CMD_PUMP1);
      client.subscribe(MQTT_TOPIC_CMD_PUMP2);
    } else {
      delay(5000);
    }
  }
}

// ---------- FUNGSI: Baca Sensor ----------
int readSoilMoisture() {
  int soilRaw = analogRead(PIN_SOIL);
  return map(soilRaw, soilWet, soilDry, 100, 0);
}

int readWaterLevel() {
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.0343 / 2;
  return map(distance, tankEmpty, tankFull, 0, 100);
}

// ---------- FUNGSI: Kontrol Pompa ----------
void controlPumpBySoilRain(int soil, int rain) {
  if (rain == 1 && soil >= 80) {
    digitalWrite(RELAY_PUMP1, LOW);
    pump1Status = "On";
    client.publish(MQTT_TOPIC_PUMP1_STATUS, "On");
  } else {
    digitalWrite(RELAY_PUMP1, HIGH);
    pump1Status = "Off";
    client.publish(MQTT_TOPIC_PUMP1_STATUS, "Off");
  }
  rainStatus = (rain == 1) ? "No" : "Yes";
  client.publish(MQTT_TOPIC_RAIN, rainStatus.c_str());
}

void controlReservoir(int level) {
  if (level <= 15) {
    digitalWrite(RELAY_PUMP2, LOW);
    pump2Status = "On";
    client.publish(MQTT_TOPIC_PUMP2_STATUS, "On");
  } else if (level >= 100) {
    digitalWrite(RELAY_PUMP2, HIGH);
    pump2Status = "Off";
    client.publish(MQTT_TOPIC_PUMP2_STATUS, "Off");
  }
}

void handlePestDetection() {
  if (digitalRead(PIN_PIR) == HIGH) {
    pestStatus = "Yes";
    client.publish(MQTT_TOPIC_PEST_STATUS, "Yes");
    for (int pos = 0; pos <= 180; pos += 30) {
      servo1.write(pos);
      delay(15);
    }
    for (int pos = 180; pos >= 0; pos -= 30) {
      servo1.write(pos);
      delay(15);
    }
  } else {
    pestStatus = "No";
    servo1.write(0);
    client.publish(MQTT_TOPIC_PEST_STATUS, "No");
  }
}

// ---------- FUNGSI: LCD ----------
void updateLCD(float t, float h, int soil, int level) {
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Temp: "); lcd.print(t); lcd.print("C");
  lcd.setCursor(0,1); lcd.print("Hum : "); lcd.print(h); lcd.print("%");
  lcd.setCursor(0,2); lcd.print("Soil: "); lcd.print(soil); lcd.print("%");
  lcd.setCursor(0,3); lcd.print("Lvl : "); lcd.print(level); lcd.print("%");
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.begin();

  pinMode(PIN_SOIL, INPUT);
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_RAIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PUMP1, OUTPUT);
  pinMode(RELAY_PUMP2, OUTPUT);
  digitalWrite(RELAY_PUMP1, HIGH);
  digitalWrite(RELAY_PUMP2, HIGH);
  servo1.attach(SERVO_PIN);

  setupWiFi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(mqttCallback);
  lcd.setCursor(0,1); lcd.print("Smart Irrigation");
  delay(2000); lcd.clear();
}

// ---------- LOOP ----------
void loop() {
  if (!client.connected()) reconnectMQTT();
  client.loop();

  if (millis() - lastMsg > 4000) {
    lastMsg = millis();
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    int soil = readSoilMoisture();
    int level = readWaterLevel();
    int rain = digitalRead(PIN_RAIN);

    // Kirim ke MQTT
    char buf[10];
    dtostrf(t, 4, 2, buf); client.publish(MQTT_TOPIC_TEMP, buf);
    dtostrf(h, 4, 2, buf); client.publish(MQTT_TOPIC_HUMIDITY, buf);
    snprintf(buf, sizeof(buf), "%d", soil); client.publish(MQTT_TOPIC_SOIL, buf);
    snprintf(buf, sizeof(buf), "%d", level); client.publish(MQTT_TOPIC_WATER_LEVEL, buf);

    controlPumpBySoilRain(soil, rain);
    controlReservoir(level);
    handlePestDetection();
    updateLCD(t, h, soil, level);
  }
}
