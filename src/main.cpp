#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

const int ledPin = 2;
const char* SSID = "Victors Machine";
const char* PASSWORD = "COOL12345";

WebServer server(80);


String page() {

return  R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>Basic LED Control</title>
</head>
<body>
    <h1>Brigitte's ESP32 Webpage</h1>
    <p>Click a link below to change the LED status:</p>
    <p><a href="/led-on">Turn Pin 2 ON</a></p>
    <p><a href="/led-off">Turn Pin 2 OFF</a></p>
</body>
</html>
  )rawliteral";
}

void handleRoot() {
 
  server.send(200, "text/html", page());
}

void handleON() {
  digitalWrite(ledPin, HIGH);
  Serial.println("LED turned ON!");
  
 
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOFF() {
  digitalWrite(ledPin, LOW);
  Serial.println("LED turned OFF!");
  
 
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  delay(500);


  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); 

  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected Successfully!");
  

  server.on("/", handleRoot);
  server.on("/led-on", handleON);   
  server.on("/led-off", handleOFF); 
  
 
  server.begin(); 
  Serial.println(WiFi.localIP());
}

void loop() {
  server.handleClient(); 
}
