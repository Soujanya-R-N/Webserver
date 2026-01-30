#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h> // Include DHT library

// WiFi credentials
const char* ssid = "S"; 
const char* password = "SMILE1234";

// Web server
WebServer server(80);

// Pins
const int ledPin = 13;    
const int buzzerPin = 35; 
const int dhtPin = 4; // Connect DHT data pin to GPIO14

// DHT setup
#define DHTTYPE DHT11 // Change to DHT22 if using DHT22
DHT dht(dhtPin, DHTTYPE);

// States
bool ledState = false;
bool buzzerState = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("WiFi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Initialize DHT
  dht.begin();

  // Server routes
  server.on("/", handleRoot);       
  server.on("/toggleLED", handleToggleLED);
  server.on("/toggleBuzzer", handleToggleBuzzer);

  server.begin();
}

void loop() {
  server.handleClient();
}

// Root webpage
void handleRoot() {
  float temp = dht.readTemperature();   // Celsius
  float hum = dht.readHumidity();

  // Handle failed readings
  if (isnan(temp) || isnan(hum)) {
    temp = 0;
    hum = 0;
  }

  String html = "<h2>ESP32 Control & DHT Sensor</h2>";

  // LED SWITCH
  html += "<h3>LED</h3>";
  html += "<label class='switch'>";
  html += "<input type='checkbox' id='led' ";
  html += ledState ? "checked" : "";
  html += " onclick='toggleLED()'>";
  html += "<span class='slider'></span>";
  html += "</label><br><br>";

  // BUZZER SWITCH
  html += "<h3>Buzzer</h3>";
  html += "<label class='switch'>";
  html += "<input type='checkbox' id='buzzer' ";
  html += buzzerState ? "checked" : "";
  html += " onclick='toggleBuzzer()'>";
  html += "<span class='slider'></span>";
  html += "</label><br><br>";

  // DHT SENSOR VALUES
  html += "<h3>Temperature & Humidity</h3>";
  html += "<p>Temperature: " + String(temp) + " &#8451;</p>";
  html += "<p>Humidity: " + String(hum) + " %</p>";

  // CSS FOR SWITCH
  html += "<style>"
          ".switch { position: relative; display: inline-block; width: 60px; height: 34px; }"
          ".switch input { opacity: 0; width: 0; height: 0; }"
          ".slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0;"
          " background-color: #ccc; transition: .4s; border-radius: 34px; }"
          ".slider:before { position: absolute; content: ''; height: 26px; width: 26px; left: 4px; bottom: 4px;"
          " background-color: white; transition: .4s; border-radius: 50%; }"
          "input:checked + .slider { background-color: #2196F3; }"
          "input:checked + .slider:before { transform: translateX(26px); }"
          "</style>";

  // JAVASCRIPT
  html += "<script>"
          "function toggleLED(){ var xhr = new XMLHttpRequest(); xhr.open('GET','/toggleLED',true); xhr.send(); }"
          "function toggleBuzzer(){ var xhr = new XMLHttpRequest(); xhr.open('GET','/toggleBuzzer',true); xhr.send(); }"
          // Auto-refresh every 5 seconds for DHT values
          "setTimeout(function(){ location.reload(); }, 5000);"
          "</script>";

  server.send(200, "text/html", html);
}

// Toggle LED
void handleToggleLED() {
  ledState = !ledState;
  digitalWrite(ledPin, ledState ? HIGH : LOW);

  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

// Toggle Buzzer
void handleToggleBuzzer() {
  buzzerState = !buzzerState;
  digitalWrite(buzzerPin, buzzerState ? HIGH : LOW);

  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}
