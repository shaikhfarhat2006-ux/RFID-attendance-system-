#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 9
#define OK_LED 3
#define BUZZER 4

MFRC522 rfid(SS_PIN, RST_PIN);s

void setup() {
  pinMode(OK_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(OK_LED, LOW);
  digitalWrite(BUZZER, LOW);

  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  Serial.println("Scan RFID card...");
}

void loop() {

  if (!rfid.PICC_IsNewCardPresent())
    return;

  if (!rfid.PICC_ReadCardSerial())
    return;

  String content = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    content.concat(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    content.concat(String(rfid.uid.uidByte[i], HEX));
  }

  content.toUpperCase();

  if (content == "A233DE1C") {
    Serial.println("Authorized Access");
    digitalWrite(OK_LED, HIGH);
    delay(2000);
    digitalWrite(OK_LED, LOW);
  }
  else {
  
    Serial.println("Access Denied");
    digitalWrite(BUZZER, HIGH);
    delay(1000);
    digitalWrite(BUZZER, LOW);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}