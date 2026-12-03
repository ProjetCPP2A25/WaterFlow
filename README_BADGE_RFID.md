# Badge RFID du livreur + barrière (servo) — Scénario Arduino (module Livraisons)

## Le scénario

1. Le livreur passe **sa carte RFID** sur le lecteur (Arduino + RC522).
2. L'Arduino envoie l'UID de la carte à l'application Qt par le câble USB.
3. Qt cherche dans Oracle **à qui appartient la carte** (colonne `EMPLOYE.CARTE_RFID`).
4. Qt vérifie si le livreur est **disponible** :
   - actif (module Personnel : pas en congé ni suspendu),
   - **et** sans livraison en ce moment (statut « En cours », ou « Planifiée/Retardée » dont le créneau couvre l'heure actuelle).
5. Le passage est enregistré dans `POINTAGE_RFID` → le livreur apparaît dans la liste **« Livreurs disponibles maintenant »**.
6. Qt répond à l'Arduino :
   - `OK` (disponible) ou `OCC` (en livraison) → **la barrière (servo) se lève** 3 s puis redescend ;
   - `ABS` (en congé / suspendu) ou `INC` (carte inconnue) → **la barrière reste fermée**.
   - Si Qt ne répond pas en 2 s (application fermée, test de l'Arduino seul) → la barrière se lève quand même.

```
 Carte RFID ──> RC522 ──SPI──> Arduino ──USB "UID:04A1B2C3"──> Qt ──SQL──> Oracle
                                  ^                              |
                                  └── "OK|Ali BEN SALAH|DISPONIBLE" (barrière servo)
```

## Matériel

| Composant | Quantité |
|---|---|
| Arduino UNO + câble USB | 1 |
| Module RFID RC522 + cartes/badges 13,56 MHz | 1 + 2 ou 3 cartes |
| Servo moteur SG90 (+ bâtonnet/carton collé sur le bras = barrière) | 1 |
| Fils mâle-femelle | ~10 |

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

| Servo | Arduino UNO |
|---|---|
| Fil orange / jaune (signal) | **~6** |
| Fil rouge (+) | **5V** |
| Fil marron / noir (−) | **GND** (l'UNO a 3 broches GND) |

## Étapes

### 1. Arduino
1. Ouvrir `arduino/badge_livreur_rfid/badge_livreur_rfid.ino` dans l'IDE Arduino.
2. Installer la bibliothèque **MFRC522** (GithubCommunity). `Servo` est déjà incluse dans l'IDE.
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

1. Passer la carte d'**Ali** → **la barrière se lève**, « Ali BEN SALAH — DISPONIBLE », il apparaît dans la liste des disponibles.
2. Dans l'onglet Planification, mettre une livraison d'Ali au statut **En cours**, revenir et repasser la carte → barrière levée, « OCCUPÉ — Livraison n° X ». Il disparaît de la liste.
3. Passer la carte d'un livreur **en congé** → **barrière fermée**, « NON DISPONIBLE — En congé ».
4. Passer une carte non enregistrée → **barrière fermée**, « CARTE INCONNUE », puis l'associer en direct et la repasser → la barrière se lève.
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
| `arduino/badge_livreur_rfid/` | Programme Arduino (RFID + barrière servo) |

## Problèmes fréquents

- **« Ouverture de COMx impossible »** : le Moniteur série de l'IDE Arduino est ouvert → le fermer.
- **Le servo ne bouge pas** : signal sur **~6**, rouge sur **5V**, marron sur **GND** ; tester avec un sketch qui fait `write(0)` / `write(90)` sur la broche 6.
- **Le servo tremble / l'Arduino redémarre** : le port USB ne donne pas assez de courant → autre port USB ou alimentation externe.
- **Aucune carte n'est lue** : vérifier que le RC522 est sur **3.3 V** et les fils SPI (10, 11, 12, 13, 9).
- **« PC non connecté » sur l'écran** : l'application Qt est fermée ou l'onglet n'est pas connecté au bon port.
- **Erreur `Unknown module(s) in QT: serialport`** : installer Qt Serial Port (étape 2.1).
