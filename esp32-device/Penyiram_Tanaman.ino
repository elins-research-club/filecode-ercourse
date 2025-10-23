#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";

WebServer server(80);
const int pompaPin = 2; // Pin untuk relay pompa
const int sensorPin = 34; // Pin sensor kelembaban tanah (Analog)

void addCorsHeader() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleData() {
  addCorsHeader();
  int nilaiSensor = analogRead(sensorPin);
  // Asumsi: nilai > 3000 = Kering, < 1500 = Basah
  String statusTanah = "Lembab";
  if (nilaiSensor > 3000) statusTanah = "Kering";
  
  String json = "{\"nilai_sensor\": " + String(nilaiSensor) + ", \"status_tanah\": \"" + statusTanah + "\"}";
  server.send(200, "application/json", json);
}

void handleSiram() {
  addCorsHeader();
  digitalWrite(pompaPin, HIGH); // Nyalakan pompa
  server.send(200, "text/plain", "OK. Pompa Nyala");
  delay(2000); // Siram selama 2 detik
  digitalWrite(pompaPin, LOW); // Matikan pompa
}

void handleOptions() {
  addCorsHeader();
  server.send(204);
}

void setup() {
  Serial.begin(115200);
  pinMode(pompaPin, OUTPUT);
  pinMode(sensorPin, INPUT);
  digitalWrite(pompaPin, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung!");
  Serial.print("IP Address ESP32: http://");
  Serial.println(WiFi.localIP());

  server.on("/data", handleData);
  server.on("/siram", handleSiram);
  
  server.on("/data", HTTP_OPTIONS, handleOptions);
  server.on("/siram", HTTP_OPTIONS, handleOptions);

  server.begin();
}

void loop() {
  server.handleClient();
}