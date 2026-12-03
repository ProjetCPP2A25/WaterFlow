# Badge RFID du livreur — Scénario Arduino (module Livraisons)

## Le scénario

1. Le livreur passe **sa carte RFID** sur le lecteur (Arduino + RC522).
2. L'Arduino envoie l'UID de la carte à l'application Qt par le câble USB.
3. Qt cherche dans Oracle **à qui appartient la carte** (colonne `EMPLOYE.CARTE_RFID`).
4. Qt vérifie si le livreur est **disponible** :
   - actif (module Personnel : pas en congé ni suspendu),
   - **et** sans livraison en ce moment (statut « En cours », ou « Planifiée/Retardée » dont le créneau couvre l'heure actuelle).
5. Le passage est enregistré dans `POINTAGE_RFID` → le livreur apparaît dans la liste **« Livreurs disponibles maintenant »**.
6. Qt répond à l'Arduino : LED verte + bip (disponible), LED verte+rouge (occupé), LED rouge (absent / carte inconnue) et le nom s'affiche sur l'écran LCD.

```
 Carte RFID ──> RC522 ──SPI──> Arduino ──USB "UID:04A1B2C3"──> Qt ──SQL──> Oracle
                                  ^                              |
                                  └── "OK|Ali BEN SALAH|DISPONIBLE" (LED, LCD, buzzer)
```

## Matériel

| Composant | Quantité |
|---|---|
| Arduino UNO + câble USB | 1 |
| Module RFID RC522 + cartes/badges 13,56 MHz | 1 + 2 ou 3 cartes |
| LED verte, LED rouge + 2 résistances 220 Ω | 2 |
| Buzzer | 1 |
| Écran LCD 16x2 I2C (optionnel) | 1 |
| Breadboard + fils | — |

## Câblage

| RC522 | Arduino UNO |
|---|---|
| SDA (SS) | 10 |
| SCK | 13 |
| MOSI | 11 |
| MISO | 12 |
| RST | 9 |
| **3.3V** | **3.3V** (pas 5 V, sinon le module grille) |
| GND | GND |
| IRQ | non branché |

| Autre | Arduino |
|---|---|
| LED verte (+ 220 Ω) | 7 |
| LED rouge (+ 220 Ω) | 6 |
| Buzzer (+) | 5 |
| LCD I2C SDA / SCL | A4 / A5 (VCC 5V, GND) |

## Étapes

### 1. Arduino
1. Ouvrir `arduino/badge_livreur_rfid/badge_livreur_rfid.ino` dans l'IDE Arduino.
2. Installer les bibliothèques (Outils > Gérer les bibliothèques) : **MFRC522** (GithubCommunity) et **LiquidCrystal I2C** (Frank de Brabander).
   Pas d'écran LCD ? Mettre `#define AVEC_LCD 0`.
3. Choisir la carte *Arduino Uno* et le port COM, puis **Téléverser**.
4. **Fermer le Moniteur série** (sinon Qt ne peut pas ouvrir le port).

### 2. Qt
1. Le module **Qt Serial Port** doit être installé : *Qt Maintenance Tool* > Ajouter ou supprimer des composants > Qt 6.7.3 > *Additional Libraries* > cocher **Qt Serial Port**.
2. Dans Qt Creator : clic droit sur le projet > **Exécuter qmake**, puis **Compiler**.
   (Le `.pro` contient déjà `serialport` et les nouveaux fichiers.)
3. Lancer l'application → page **Livraisons** → onglet **Badge RFID**.
   L'Arduino est détecté et connecté automatiquement ; sinon choisir le port COM puis « Connecter ».

### 3. Base de données
Rien à faire : la colonne `CARTE_RFID` et la table `POINTAGE_RFID` sont créées au premier lancement.
(Script manuel si besoin : `sql/08_badge_rfid.sql` — il donne aussi des cartes de test.)

### 4. Associer les vraies cartes aux livreurs
1. Passer une carte neuve → « CARTE INCONNUE » s'affiche.
2. Choisir le livreur dans la liste → **Associer la carte**.
3. La carte est rejouée automatiquement : le livreur est reconnu.

## Démonstration devant le prof (≈ 2 min)

1. Passer la carte d'**Ali** → LED verte, « Ali BEN SALAH — DISPONIBLE », il apparaît dans la liste des disponibles.
2. Dans l'onglet Planification, mettre une livraison d'Ali au statut **En cours**, revenir et repasser la carte → LED orange, « OCCUPÉ — Livraison n° X ». Il disparaît de la liste.
3. Passer la carte de **Karim** (en congé) → LED rouge, « NON DISPONIBLE — En congé ».
4. Passer une carte non enregistrée → 3 bips, « CARTE INCONNUE », puis l'associer en direct.
5. Montrer le journal « Derniers passages de carte » (traçabilité en base).

**Sans Arduino** (pour tester à la maison) : exécuter `sql/08_badge_rfid.sql`, puis taper `A1A1A1A1` (Ali), `B2B2B2B2` (Sami) ou `C3C3C3C3` (Karim) dans « Test sans Arduino » → **Simuler le badge**.

## Fichiers ajoutés / modifiés

| Fichier | Rôle |
|---|---|
| `arduinorfid.h/.cpp` | Liaison série `QSerialPort` (détection du port, lecture `UID:`, envoi de la réponse) |
| `badgerfid.h/.cpp` | Modèle Oracle : schéma, identification du livreur, disponibilité, association, listes |
| `pagebadgerfid.h/.cpp` | Onglet « Badge RFID » (vue + contrôleur, aucune requête SQL) |
| `livraisons.h/.cpp` | Ajout de l'onglet + notification quand un livreur badge depuis un autre onglet |
| `Waterflow_clean.pro` | `QT += serialport` + nouveaux fichiers |
| `sql/08_badge_rfid.sql` | Script manuel + cartes de démonstration |
| `arduino/badge_livreur_rfid/` | Programme Arduino |

## Problèmes fréquents

- **« Ouverture de COMx impossible »** : le Moniteur série de l'IDE Arduino est ouvert → le fermer.
- **L'écran LCD reste vide** : tourner le potentiomètre bleu derrière l'écran, ou changer l'adresse `0x27` en `0x3F`.
- **Aucune carte n'est lue** : vérifier que le RC522 est sur **3.3 V** et les fils SPI (10, 11, 12, 13, 9).
- **« PC non connecté » sur l'écran** : l'application Qt est fermée ou l'onglet n'est pas connecté au bon port.
- **Erreur `Unknown module(s) in QT: serialport`** : installer Qt Serial Port (étape 2.1).
