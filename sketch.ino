#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* serverUrl = "https://iot-backend-production-09fd.up.railway.app/readings";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClientSecure client;
    client.setInsecure();
    
    HTTPClient http;
    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");
    
    float temperature = millis() / 1000.0;
    String body = "{\"value\":" + String(temperature) + "}";
    
    int responseCode = http.POST(body);
    Serial.println("Response: " + String(responseCode));
    http.end();
  }
  delay(5000);
}