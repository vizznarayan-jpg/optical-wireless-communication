#define LASER_PIN 8

#define BIT_TIME 500
#define SYNC_TIME 1000

#define START_BYTE 0x7E
#define END_BYTE   0x7F

void sendBit(bool bitValue) {
  if (bitValue) {
    digitalWrite(LASER_PIN, HIGH);
  } else {
    digitalWrite(LASER_PIN, LOW);
  }

  delay(BIT_TIME);
}

void sendByte(byte data) {
  digitalWrite(LASER_PIN, HIGH);
  delay(SYNC_TIME);

  digitalWrite(LASER_PIN, LOW);
  delay(BIT_TIME);

  for (int i = 7; i >= 0; i--) {
    bool bitValue = (data >> i) & 1;
    sendBit(bitValue);
  }

  digitalWrite(LASER_PIN, LOW);
  delay(BIT_TIME);
}

void sendMessage(String message) {
  byte checksum = 0;

  for (int i = 0; i < message.length(); i++) {
    checksum ^= (byte)message[i];
  }

  sendByte(START_BYTE);
  sendByte((byte)message.length());

  for (int i = 0; i < message.length(); i++) {
    sendByte((byte)message[i]);
  }

  sendByte(checksum);
  sendByte(END_BYTE);

  digitalWrite(LASER_PIN, LOW);
}

void setup() {
  pinMode(LASER_PIN, OUTPUT);
  digitalWrite(LASER_PIN, LOW);

  Serial.begin(9600);

  Serial.println("============================");
  Serial.println("UNO 1 LASER TRANSMITTER");
  Serial.println("============================");
  Serial.println("BIT TIME : 500 ms");
  Serial.println("SYNC     : 1000 ms");
  Serial.println();
  Serial.println("Type a message and press ENTER");
}

void loop() {
  if (Serial.available()) {
    String message = Serial.readStringUntil('\n');
    message.trim();

    if (message.length() == 0) {
      return;
    }

    if (message.length() > 50) {
      message = message.substring(0, 50);
    }

    Serial.println();
    Serial.print("TRANSMITTING: ");
    Serial.println(message);

    sendMessage(message);

    Serial.println("TRANSMISSION COMPLETE");
    Serial.println();
  }
}