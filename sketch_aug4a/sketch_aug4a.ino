#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

const char* ssid = "ESP32_Servo_Merkezi";
const char* password = "12345678";

WebServer server(80);
Servo servo1;
Servo servo2;
Servo servo3;

const int servo3Pin = 14;
const int servo1Pin = 12;
const int servo2Pin = 13;

void handleControl() {
  if (server.hasArg("id")) {
    String id = server.arg("id");
    
    // ID'ye göre yapılacak işlemler
    if (id == "0") {
      servo1.write(55); // ID 0 gelirse Servo 1 -> 180 derece
    } 
    else if (id == "1") {
      servo1.write(35);   // ID 1 gelirse Servo 1 -> 0 derece
    }
    else if (id == "2") {
      servo1.write(29);
      delay(1000);
      servo3.write(0);
      delay(500);
      servo3.write(60); // ID 2 gelirse Servo 2 -> 180 derece
    }
    else if(id=="3"){
      servo1.write(0);
      delay(1000);
      servo3.write(0);
      delay(500);
      servo3.write(60);
  }

    server.send(200, "text/plain", "OK"); // Web sitesine onay gönder
  } 

  else {
    server.send(400, "text/plain", "ID bulunamadi");
  }
}

void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  // Servo ayarları
  ESP32PWM::allocateTimer(0);
  servo1.attach(servo1Pin, 500, 2000);
  servo2.attach(servo2Pin, 500, 2000);
  servo3.attach(servo3Pin, 500, 2000);
  
  servo1.write(0);
  servo2.write(0);
  servo3.write(60);

  // Gelen isteği karşıla
  server.on("/servo", handleControl); 
  server.begin();
}

void loop() {
  server.handleClient();
}

// const int ledPin = 4; 

// void setup() {

//   pinMode(ledPin, OUTPUT);


//   digitalWrite(ledPin, HIGH);

//   delay(2000); 


//   digitalWrite(ledPin, LOW);
  

// }

// void loop() {

// }