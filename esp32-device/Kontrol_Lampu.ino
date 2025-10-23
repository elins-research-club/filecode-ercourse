#include <WiFi.h>
#include <WebServer.h>

// --- GANTI INI ---
const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";
// -----------------

WebServer server(80);
const int ledPin = 2; // LED internal ESP32
bool ledStatus = false;

// Fungsi untuk mengirim header CORS (WAJIB agar JS bisa akses)
void addCorsHeader() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleOn() {
  addCorsHeader();
  digitalWrite(ledPin, HIGH);
  ledStatus = true;
  server.send(200, "text/plain", "Lampu NYALA");
}

void handleOff() {
  addCorsHeader();
  digitalWrite(ledPin, LOW);
  ledStatus = false;
  server.send(200, "text/plain", "Lampu MATI");
}

void handleStatus() {
  addCorsHeader();
  if (ledStatus) {
    server.send(200, "application/json", "{\"status\": \"NYALA\"}");
  } else {
    server.send(200, "application/json", "{\"status\": \"MATI\"}");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Menghubungkan ke WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung!");
  Serial.print("IP Address ESP32: http://");
  Serial.println(WiFi.localIP());

  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.on("/status", handleStatus);
  
  // Tangani preflight request (PENTING untuk CORS)
  server.on("/on", HTTP_OPTIONS, []() {
    addCorsHeader();
    server.send(204);
  });
  server.on("/off", HTTP_OPTIONS, []() {
    addCorsHeader();
    server.send(204);
  });
  server.on("/status", HTTP_OPTIONS, []() {
    addCorsHeader();
    server.send(204);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}