// #include <Arduino.h>
#include<WiFi.h>
#include<WebServer.h>
// const int ledPin = 2;
const char* SSID= "Victors Machine";
const char* PASSWORD=" ";
WebServer server(80);
String page(){
  return "hello brigitte";
}

void handleRoute(){
server.send(200,"text/html",page());
}
void setup() {
 WiFi.begin(SSID,PASSWORD);
 Serial.begin(115200);
 Serial.printf("connecting");
 WiFi.mode(WIFI_STA);
//  pinMode(ledPin,OUTPUT);
//  Serial.printf("chip: %s\n", ESP.getChipModel());
//  Serial.printf("cores: %d\n", ESP.getChipCores());
//  Serial.printf("frequency: %d MHz", ESP.getCpuFreqMHz());
//  Serial.printf("setup() running on core %d\n", xPortGetCoreID());

 while(WiFi.status() != WL_CONNECTED ){
delay(500);
  Serial.print("......");

  
 }
Serial.print(SSID);

server.on("/", handleRoute);
Serial.println(WiFi.localIP());
}


void loop() {
// digitalWrite(ledPin,HIGH);
// delay(1000);
// digitalWrite(ledPin,LOW);
// delay(1000);
server.handleClient();
}