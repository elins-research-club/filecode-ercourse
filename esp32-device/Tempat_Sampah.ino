#include <WiFi.h>
#include <WebServer.h>
// #include <ESP32Servo.h> // Aktifkan jika pakai Servo

const char* ssid = "NAMA_WIFI_ANDA";
const char* password = "PASSWORD_WIFI_ANDA";

WebServer server(80);
// Servo myServo;
const int trigPin = 5;
const int echoPin = 18;
// const int servoPin = 19;

// (Simulasi) Ganti dengan pin Servo
const int servoPin = 2; 

long durasi;
int jarak;

void addCorsHeader() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
}

void handleData() {
  addCorsHeader();
  
  // Baca Sensor Ultrasonic (simulasi jika tidak ada)
  // digitalWrite(trigPin, LOW);
  // delayMicroseconds(2);
  // digitalWrite(trigPin, HIGH);
  // delayMicroseconds(10);
  // digitalWrite(trigPin, LOW);
  // durasi = pulseIn(echoPin, HIGH);
  // jarak = durasi * 0.034 / 2; // Ke cm
  
  // Simulasi data
  jarak = random(3, 30); // Jarak 3cm (penuh) - 30cm (kosong)
  
  String statusPenuh = "Kosong";
  if (jarak < 10) statusPenuh = "Penuh"; // Anggap penuh jika < 10cm

  String json = "{\"jarak_cm\": " + String(jarak) + ", \"status\": \"" + statusPenuh + "\"}";
  server.send(200, "application/json", json);
}

void handleBuka() {
  addCorsHeader();
  // myServo.write(90); // Buka
  digitalWrite(servoPin, HIGH); // Simulasi: LED nyala
  server.send(200, "text/plain", "OK. Tutup Dibuka");
  delay(1000);
  // myServo.write(0); // Tutup lagi
  digitalWrite(servoPin, LOW); // Simulasi: LED mati
}

void handleOptions() {
  addCorsHeader();
  server.send(204);
}

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(servoPin, OUTPUT);
  // myServo.attach(servoPin);
  // myServo.write(0); // Posisi awal: tutup
  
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
  server.on("/buka", handleBuka);
  
  server.on("/data", HTTP_OPTIONS, handleOptions);
  server.on("/buka", HTTP_OPTIONS, handleOptions);

  server.begin();
}

void loop() {
  server.handleClient();
}