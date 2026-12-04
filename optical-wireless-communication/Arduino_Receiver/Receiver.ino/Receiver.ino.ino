
#include <SoftwareSerial.h>

#define SENSOR_PIN 2
#define BIT_TIME 500

#define START_BYTE 0x7E
#define END_BYTE   0x7F

// UNO 2 D11 -> voltage divider -> ESP32 GPIO16
// UNO 2 GND -> ESP32 GND
SoftwareSerial espSerial(10, 11); // RX, TX

// R-0423 active LOW:
// Laser ON  = LOW
// Laser OFF = HIGH

bool waitForSync() {
  while (digitalRead(SENSOR_PIN) == HIGH) {
    delay(1);
  }

  unsigned long startTime = millis();

  while (digitalRead(SENSOR_PIN) == LOW) {
    delay(1);
  }

  unsigned long pulseLength = millis() - startTime;

  return pulseLength >= 750 && pulseLength <= 1250;
}

byte receiveByte() {
  while (!waitForSync()) {
    // Search for the next sync pulse
  }

  // Skip the 500 ms separator after sync
  delay(BIT_TIME);

  byte data = 0;

  for (int i = 7; i >= 0; i--) {
    delay(BIT_TIME / 2);

    // Active-LOW receiver: LOW means transmitted bit 1
    if (digitalRead(SENSOR_PIN) == LOW) {
      data |= (1 << i);
    }

    delay(BIT_TIME / 2);
  }

  return data;
}

void setup() {
  pinMode(SENSOR_PIN, INPUT);

  Serial.begin(9600);
  espSerial.begin(9600);

  Serial.println("============================");
  Serial.println("UNO 2 OPTICAL RECEIVER");
  Serial.println("ACTIVE-LOW MODE");
  Serial.println("ESP32 FORWARDING ENABLED");
  Serial.println("Waiting for message...");
}

void loop() {
  byte startByte = receiveByte();

  Serial.print("START BYTE: 0x");
  if (startByte < 16) Serial.print("0");
  Serial.println(startByte, HEX);

  if (startByte != START_BYTE) {
    Serial.println("ERROR: BAD START");
    return;
  }

  Serial.println("START OK");

  byte length = receiveByte();

  if (length == 0 || length > 50) {
    Serial.print("ERROR: BAD LENGTH: ");
    Serial.println(length);
    return;
  }

  Serial.print("LENGTH: ");
  Serial.println(length);

  String message = "";
  byte calculatedChecksum = 0;

  for (int i = 0; i < length; i++) {
    byte data = receiveByte();

    message += (char)data;
    calculatedChecksum ^= data;
  }

  byte receivedChecksum = receiveByte();
  byte endByte = receiveByte();

  Serial.println("----------------------------");
  Serial.print("MESSAGE: ");
  Serial.println(message);

  Serial.print("CALCULATED CHECKSUM: 0x");
  Serial.println(calculatedChecksum, HEX);

  Serial.print("RECEIVED CHECKSUM: 0x");
  Serial.println(receivedChecksum, HEX);

  Serial.print("END BYTE: 0x");
  Serial.println(endByte, HEX);

  if (endByte == END_BYTE &&
      calculatedChecksum == receivedChecksum) {
    Serial.println("CHECKSUM: OK");
    Serial.println("STATUS: MESSAGE VALID");

    espSerial.println(message);

    Serial.print("FORWARDED TO ESP32: ");
    Serial.println(message);
  } else {
    Serial.println("STATUS: MESSAGE CORRUPTED");
  }

  Serial.println("============================");
}
