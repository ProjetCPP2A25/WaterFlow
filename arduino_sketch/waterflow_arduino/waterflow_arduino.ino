/*
 * WaterFlow - Gestion des commandes : partie Arduino
 *
 * Qt envoie UN caractère selon l'événement :
 *   'A' : commande ajoutée / modifiée avec succès  -> LED verte allumée 1 s + bip court
 *   'S' : stock bas (< 10 unités)                  -> LED rouge FIXE + bip
 *   'R' : commandes en retard de livraison         -> LED rouge CLIGNOTANTE
 *   'E' : erreur (stock insuffisant, échec BDD)    -> bip grave
 *   'N' : situation normale                        -> LED rouge éteinte
 * Arduino renvoie le même caractère à Qt (accusé de réception).
 *
 * Montage :
 *   LED verte  : broche 13 (LED intégrée de la carte, marche même sans composant)
 *   LED rouge  : broche 12 (+ résistance 220 ohms vers GND)
 *   Buzzer     : broche 8  (optionnel, l'autre patte vers GND)
 */

#define PIN_LED_VERTE 13
#define PIN_LED_ROUGE 12
#define PIN_BUZZER     8

#define DUREE_VERTE   1000   // ms : durée d'allumage de la LED verte
#define PERIODE_CLIGN  300   // ms : période de clignotement de la LED rouge

enum EtatRouge { ROUGE_OFF, ROUGE_FIXE, ROUGE_CLIGNOTE };

char data;                        // caractère lu
EtatRouge etatRouge = ROUGE_OFF;  // état courant de la LED rouge
bool verteActive = false;
unsigned long tVerte = 0;         // instant d'allumage de la LED verte
unsigned long tClign = 0;         // dernier changement d'état du clignotement

void setup() {
  pinMode(PIN_LED_VERTE, OUTPUT);
  pinMode(PIN_LED_ROUGE, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_LED_VERTE, LOW);
  digitalWrite(PIN_LED_ROUGE, LOW);
  Serial.begin(9600);             // liaison série à 9600 bauds (comme côté Qt)
}

void loop() {
  if (Serial.available()) {
    data = Serial.read();

    if (data == 'A') {                       // commande OK
      digitalWrite(PIN_LED_VERTE, HIGH);
      verteActive = true;
      tVerte = millis();
      tone(PIN_BUZZER, 1500, 100);
      Serial.write('A');
    }
    else if (data == 'S') {                  // stock bas
      etatRouge = ROUGE_FIXE;
      digitalWrite(PIN_LED_ROUGE, HIGH);
      tone(PIN_BUZZER, 1000, 300);
      Serial.write('S');
    }
    else if (data == 'R') {                  // retard de livraison
      etatRouge = ROUGE_CLIGNOTE;
      tClign = millis();
      Serial.write('R');
    }
    else if (data == 'E') {                  // erreur
      tone(PIN_BUZZER, 400, 600);
      Serial.write('E');
    }
    else if (data == 'N') {                  // tout est normal
      etatRouge = ROUGE_OFF;
      digitalWrite(PIN_LED_ROUGE, LOW);
      Serial.write('N');
    }
    // tout autre caractère (\n, \r ...) est ignoré
  }

  // Extinction automatique de la LED verte (sans delay() pour ne pas bloquer la lecture série)
  if (verteActive && millis() - tVerte >= DUREE_VERTE) {
    digitalWrite(PIN_LED_VERTE, LOW);
    verteActive = false;
  }

  // Clignotement de la LED rouge
  if (etatRouge == ROUGE_CLIGNOTE && millis() - tClign >= PERIODE_CLIGN) {
    digitalWrite(PIN_LED_ROUGE, !digitalRead(PIN_LED_ROUGE));
    tClign = millis();
  }
}
