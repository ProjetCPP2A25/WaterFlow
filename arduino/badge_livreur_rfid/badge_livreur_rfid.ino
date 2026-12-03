/*
 * WaterFlow - Module Livraisons - Badge RFID du livreur (version RFID seul)
 * Materiel : Arduino UNO + lecteur RFID RC522 (pas de LED, pas d'ecran)
 *
 * L'Arduino envoie l'UID de la carte a Qt : "UID:04A1B2C3"
 * Qt repond (ex. "OK|Ali BEN SALAH|DISPONIBLE") et affiche le resultat dans l'application.
 *
 * Bibliotheque : "MFRC522" de GithubCommunity
 * Cablage RC522 -> UNO : SDA->10  SCK->13  MOSI->11  MISO->12  RST->9  3.3V->3.3V  GND->GND
 */

#include <SPI.h>
#include <MFRC522.h>

MFRC522 rfid(10, 9);   // SDA (SS) = 10, RST = 9

String dernierUid = "";
unsigned long dernierScan = 0;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("PRET");
}

void loop() {
  // Reponse de Qt : on la lit pour vider le buffer (resultat affiche dans Qt)
  while (Serial.available()) Serial.read();

  // Une carte est-elle presente ?
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  // UID en hexadecimal majuscule, ex. 04A1B2C3
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  // Meme carte laissee sur le lecteur : on ne l'envoie qu'une fois toutes les 2,5 s
  if (uid == dernierUid && millis() - dernierScan < 2500) return;
  dernierUid = uid;
  dernierScan = millis();

  Serial.print("UID:");
  Serial.println(uid);
}