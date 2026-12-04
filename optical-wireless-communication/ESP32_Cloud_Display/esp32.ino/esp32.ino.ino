#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>


#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1


#define UNO_RX_PIN 16
#define UNO_TX_PIN 17


// Enter your details here
const char* ssid = "RH-2.4G-D752A0";
const char* password = "44953BD752A0";


unsigned long channelID = 3528243;
const char* writeAPIKey = "5VJYAPJXU4YVDW5N";


Adafruit_SSD1306 display(
 SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);


String receivedMessage = "";
unsigned long messageCount = 0;
unsigned long lastThingSpeakUpdate = 0;


void showMessage(String message, String status) {
 display.clearDisplay();
 display.setTextColor(SSD1306_WHITE);
 display.setTextSize(1);
 display.setCursor(0, 0);


 display.println("OPTICAL COMMUNICATION");
 display.println("---------------------");
 display.println("Status: " + status);
 display.println();
 display.print("Message: ");
 display.println(message);
 display.print("Count: ");
 display.println(messageCount);


 display.display();
}


void connectWiFi() {
 WiFi.mode(WIFI_STA);
 WiFi.begin(ssid, password);


 Serial.print("Connecting to Wi-Fi");


 int attempts = 0;
 while (WiFi.status() != WL_CONNECTED && attempts < 40) {
   delay(500);
   Serial.print(".");
   attempts++;
 }


 Serial.println();
if (WiFi.status() == WL_CONNECTED) {
   Serial.println("Wi-Fi connected!");
   Serial.print("IP address: ");
   Serial.println(WiFi.localIP());
 } else {
   Serial.println("Wi-Fi connection failed.");
 }
}


void updateThingSpeak(int rxBytes) {
 if (WiFi.status() != WL_CONNECTED) {
   Serial.println("ThingSpeak skipped: Wi-Fi disconnected.");
   return;
 }


 // ThingSpeak free accounts require at least 15 seconds
 // between channel updates.
 if (lastThingSpeakUpdate != 0) {
   unsigned long elapsed = millis() - lastThingSpeakUpdate;


   if (elapsed < 15000) {
     delay(15000 - elapsed);
   }
 }


 if (WiFi.status() != WL_CONNECTED) {
   Serial.println("Wi-Fi disconnected.");
   return;
 }


 HTTPClient http;


 String url = "http://api.thingspeak.com/update?api_key=";
 url += writeAPIKey;
 url += "&field1=" + String(rxBytes);
 url += "&field2=1";
 url += "&field3=" + String(messageCount);


 http.begin(url);
 int responseCode = http.GET();
Serial.print("ThingSpeak HTTP response: ");
 Serial.println(responseCode);


 if (responseCode == HTTP_CODE_OK) {
   String response = http.getString();
   response.trim();


   if (response.toInt() > 0) {
     Serial.println("ThingSpeak update successful!");
     Serial.print("Entry ID: ");
     Serial.println(response);
   } else {
     Serial.println("Update not recorded. Check your API key and rate limit.");
   }
 } else {
   Serial.println("ThingSpeak update failed.");
 }


 http.end();
 lastThingSpeakUpdate = millis();
}


void setup() {
 Serial.begin(115200);


 Serial2.begin(9600, SERIAL_8N1, UNO_RX_PIN, UNO_TX_PIN);
 Wire.begin(21, 22);


 if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
   Serial.println("OLED NOT FOUND");
   while (true) {
     delay(100);
   }
 }


 display.clearDisplay();
 display.setTextColor(SSD1306_WHITE);
 display.setTextSize(1);
 display.setCursor(0, 0);
 display.println("OPTICAL COMMUNICATION");
 display.println();
 display.println("Connecting to Wi-Fi...");
display.display();


 connectWiFi();


 if (WiFi.status() == WL_CONNECTED) {
   showMessage("Waiting for data", "ONLINE");
 } else {
   showMessage("Waiting for data", "OFFLINE");
 }


 Serial.println("ESP32 + OLED + ThingSpeak READY");
 Serial.println("Waiting for UNO 2...");
}


void loop() {
 while (Serial2.available()) {
   char c = Serial2.read();


   if (c == '\n' || c == '\r') {
     if (receivedMessage.length() > 0) {
       Serial.print("RECEIVED: ");
       Serial.println(receivedMessage);


       messageCount++;


       showMessage(receivedMessage, "RECEIVED");


       updateThingSpeak(receivedMessage.length());


       receivedMessage = "";
     }
   } else if (receivedMessage.length() < 100) {
     receivedMessage += c;
   }
 }
}


