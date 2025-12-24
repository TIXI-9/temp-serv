#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <DHT.h>
#include "resourses.h"

static const char* AP_SSID = "ESP32 Artem";
static const char* AP_PASS = "123456788";

AsyncWebServer server(80);

#define DHTPIN 21
#define DHTTYPE DHT11
#define RELAY_PIN 22
DHT dht(DHTPIN, DHTTYPE);

float temperatureThreshold = 26.0;

void startWifi() {
  WiFi.mode(WIFI_AP);
  bool ok = WiFi.softAP(AP_SSID, AP_PASS);
  Serial.println("AP started: ");
  Serial.println(ok ? "OK" : "FAILED");
  Serial.println("AP SSID:");
  Serial.println(AP_SSID);
  Serial.println("IP:");
  Serial.println(WiFi.softAPIP());
}

void setupRoutes() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* req) {
    req->send_P(200, "text/html", INDEX_HTML);
  });

  server.on("/sensor", HTTP_GET, [](AsyncWebServerRequest* req) {
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    String json = "{\"temperature\":";
    json += isnan(temperature) ? "null" : String(temperature);
    json += ",\"humidity\":";
    json += isnan(humidity) ? "null" : String(humidity);
    json += "}";
    req->send(200, "application/json", json);
  });

  server.on("/setThreshold", HTTP_GET, [](AsyncWebServerRequest *req){
    if(req->hasParam("value")){
      String value = req->getParam("value")->value();
      temperatureThreshold = value.toFloat();
      Serial.print("Новий поріг: ");
      Serial.println(temperatureThreshold);
      req->send(200, "text/plain", "OK");
    } else {
      req->send(400, "text/plain", "Missing value");
    }
  });

  server.begin();
}

void setup() {
  Serial.begin(9600);
  delay(200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
  dht.begin();
  startWifi();
  setupRoutes();
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last > 1000) {
    last = millis();
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    if (!isnan(temperature) && !isnan(humidity)) {
      Serial.print("Температура= ");
      Serial.print(temperature);
      Serial.print(" Вологість= ");
      Serial.print(humidity);
      Serial.println(" %");
      if (temperature >= temperatureThreshold) digitalWrite(RELAY_PIN, HIGH);
      else digitalWrite(RELAY_PIN, LOW);
    }
  }
}
