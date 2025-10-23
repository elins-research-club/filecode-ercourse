#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";

WebServer server(80);
const int pirPin = 4; // Pin untuk sensor PIR

void addCorsHeader() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleStatus() {
  addCorsHeader();
  int statusPIR = digitalRead(pirPin); // 1 = Ada Gerakan, 0 = Aman
  
  if (statusPIR == HIGH) {
    server.send(200, "application/json", "{\"status\": \"ADA GERAKAN!\"}");
  } else {
    server.send(200, "application/json", "{\"status\": \"Aman\"}");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(pirPin, INPUT);

  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung!");
  Serial.print("IP Address ESP32: http://");
  Serial.println(WiFi.localIP());

  server.on("/status", handleStatus);
  
  server.on("/status", HTTP_OPTIONS, []() {
    addCorsHeader();
    server.send(204);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}