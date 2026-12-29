#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 15
#define DHTTYPE DHT22
#define WIND_PIN 34

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char* topic_temp = "weather/suhu";
const char* topic_hum  = "weather/kelembapan";
const char* topic_wind = "weather/angin";

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("[WiFi] Menghubungkan ke ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("[WiFi] Terhubung! IP: ");
  Serial.println(WiFi.localIP());
}

void reconnect_mqtt() {
  while (!client.connected()) {
    Serial.print("[MQTT] Menghubungkan ke broker...");
    String clientId = "ESP32-Weather-" + String(random(0xffff), HEX);

    if (client.connect(clientId.c_str())) {
      Serial.println(" Berhasil!");
    } else {
      Serial.print(" Gagal (rc=");
      Serial.print(client.state());
      Serial.println("). Coba lagi dalam 3 detik...");
      delay(3000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect_mqtt();
  }
  client.loop();

  if (millis() - lastMsg > 2000) {
    lastMsg = millis();

    float suhu = dht.readTemperature();
    float hum  = dht.readHumidity();

    // Konversi nilai ADC (0 - 4095) potensiometer menjadi kecepatan angin 0.0 - 50.0 km/h
    int potVal = analogRead(WIND_PIN);
    float windSpeed = map(potVal, 0, 4095, 0, 500) / 10.0;

    if (isnan(suhu) || isnan(hum)) {
      Serial.println("[SENSOR] Gagal membaca data DHT22!");
      return;
    }

    char tempStr[8];
    char humStr[8];
    char windStr[8];

    dtostrf(suhu, 1, 1, tempStr);
    dtostrf(hum, 1, 1, humStr);
    dtostrf(windSpeed, 1, 1, windStr);

    client.publish(topic_temp, tempStr);
    client.publish(topic_hum, humStr);
    client.publish(topic_wind, windStr);

    Serial.print("[KIRIM] Suhu: ");
    Serial.print(tempStr);
    Serial.print(" °C | Kelembapan: ");
    Serial.print(humStr);
    Serial.print(" % | Angin: ");
    Serial.print(windStr);
    Serial.println(" km/h");
  }
}