#include <WiFi.h>
#include <WebServer.h>
// #include <DHT.h> // Aktifkan jika punya sensor DHT11/22

// --- GANTI INI ---
const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";
// -----------------

// #define DHTPIN 4
// #define DHTTYPE DHT11
// DHT dht(DHTPIN, DHTTYPE);

WebServer server(80);

void addCorsHeader() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleData() {
  addCorsHeader();
  
  // Ganti ini dengan pembacaan sensor asli
  // float h = dht.readHumidity();
  // float t = dht.readTemperature();
  
  // Simulasi data jika tidak ada sensor
  float t = random(250, 320) / 10.0; // Suhu 25.0 - 32.0 C
  float h = random(600, 800) / 10.0; // Kelembaban 60.0 - 80.0 %

  String json = "{\"suhu\": " + String(t) + ", \"kelembaban\": " + String(h) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  // dht.begin();
  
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

  // Tangani preflight request (PENTING untuk CORS)
  server.on("/data", HTTP_OPTIONS, []() {
    addCorsHeader();
    server.send(204);
  });

  server.begin();
}

void loop() {
  server.handleClient();
}