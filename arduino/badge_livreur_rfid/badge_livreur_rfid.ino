/*
 * WaterFlow - Module Livraisons - Badge RFID du livreur + barriere (servo)
 * Materiel : Arduino UNO + lecteur RFID RC522 + servo moteur SG90
 *
 * 1. Le livreur passe sa carte -> l'Arduino envoie "UID:04A1B2C3" a Qt
 * 2. Qt repond :  OK  (disponible) / OCC (en livraison)  -> la barriere se leve
 *                 ABS (en conge)   / INC (carte inconnue) -> la barriere reste fermee
 * 3. Si Qt ne repond pas en 2 s (application fermee, test seul) -> la barriere se leve quand meme
 * 4. La barriere reste levee 3 s puis redescend
 *
 * Bibliotheques : "MFRC522" de GithubCommunity  +  "Servo" (deja installee avec l'IDE)
 *
 * Cablage RC522 -> UNO : SDA->10  SCK->13  MOSI->11  MISO->12  RST->9  3.3V->3.3V  GND->GND
 * Cablage servo -> UNO : fil orange/jaune (signal)->6   fil rouge->5V   fil marron/noir->GND
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

MFRC522 rfid(10, 9);   // SDA (SS) = 10, RST = 9
Servo barriere;

const byte PIN_SERVO = 6;
const int ANGLE_FERMEE = 0;      // barriere en bas
const int ANGLE_OUVERTE = 90;    // barriere en haut
const unsigned long TEMPS_OUVERTE = 3000;   // ms
const unsigned long DELAI_REPONSE = 2000;   // ms : attente de la reponse de Qt

String dernierUid = "";
unsigned long dernierScan = 0;

// Mouvement doux de la barriere
void bouger(int depart, int arrivee) {
  int pas = (arrivee > depart) ? 1 : -1;
  for (int a = depart; a != arrivee; a += pas) {
    barriere.write(a);
    delay(10);
  }
  barriere.write(arrivee);
}

void ouvrirBarriere() {
  bouger(ANGLE_FERMEE, ANGLE_OUVERTE);   // la barriere monte
  delay(TEMPS_OUVERTE);
  bouger(ANGLE_OUVERTE, ANGLE_FERMEE);   // la barriere redescend
}

// Attend la reponse de Qt. Renvoie le code ("OK", "OCC", "ABS", "INC") ou "" si pas de reponse
String attendreReponse() {
  String recu = "";
  unsigned long debut = millis();
  while (millis() - debut < DELAI_REPONSE) {
    while (Serial.available()) {
      char c = Serial.read();
      if (c == '\n') {
        int p = recu.indexOf('|');
        return (p > 0) ? recu.substring(0, p) : recu;
      }
      if (c != '\r') recu += c;
    }
  }
  return "";
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  barriere.attach(PIN_SERVO);
  barriere.write(ANGLE_FERMEE);          // au demarrage : barriere fermee
  Serial.println("PRET");
}

void loop() {
  // Une carte est-elle presente ? Sinon on ne fait rien : la barriere reste fermee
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

  while (Serial.available()) Serial.read();   // vider les anciens messages
  Serial.print("UID:");
  Serial.println(uid);

  String code = attendreReponse();
  if (code == "OK" || code == "OCC" || code == "") {
    ouvrirBarriere();   // livreur reconnu (ou Qt absent pendant un test)
  }
  // "ABS" ou "INC" : la barriere reste fermee
}
