#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "Conference";
const char* password = "jnccf@1234";

bool n;

// 🔗 PASTE YOUR WEB APP URL HERE
String scriptURL = "https://script.google.com/macros/s/AKfycbw3wnux8LMABChyhrEfvdcCU5_rN8SvYR344oe3XLzV8VoTtgVLS9ChZhqj1KPxeCY-wg/exec";

#define IR_PIN A0

int countInt = 0;
String count = "0";

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 60000; // 60seconds

bool lastIRState = HIGH;
bool currentIRState;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
}

void loop() {
   // 3.3v
  float volts = analogRead(IR_PIN)*(3.3/1024);  // value from sensor * (3.3/1024)
  int distance = 13*pow(volts, -1); // worked out from datasheet graph
  delay(100); // slow down serial port 
  
  if (distance <= 20){
    Serial.println(distance);   // print the distance
    currentIRState = 0;
  }
  else currentIRState = 1;

  // Detect object (HIGH → LOW transition)
  if (lastIRState == HIGH && currentIRState == LOW) {
    countInt++;
    count = String(countInt);
    n=1;
    Serial.println("Person detected, Count = " + count);
    delay(300); // debounce
  } else {
    n=0;
  }

 

  // Send to Google Sheet every 15 seconds
  if (millis() - lastSendTime >= sendInterval) {
    
      sendToGoogle();
    
    
    lastSendTime = millis();
  }

   lastIRState = currentIRState;
}

void sendToGoogle() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClientSecure client;
    client.setInsecure(); // needed for HTTPS

    String url = scriptURL +
                 "?count=" + count +
                 "&t=" + String(millis()); // cache buster

    Serial.println("Sending: " + url);

    http.begin(client, url);
    int httpCode = http.GET();

    Serial.print("HTTP Code: ");
    Serial.println(httpCode);

    http.end();
  } else {
    Serial.println("WiFi disconnected");
  }
}

