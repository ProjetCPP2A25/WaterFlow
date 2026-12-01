# WaterFlow — Équipements & Maintenance

Responsable attribué : **Skandar Mansour**  
Branche Git : **`skandar-equipements`**

## Architecture ESPRIT — Atelier 3
- `mainwindow.ui` : interface éditable dans Qt Designer (QStackedWidget et barre latérale).
- `mainwindow.h/.cpp` : Vue / Contrôleur, validation de saisie, déclenchement des actions CRUD, affichage QTableView, export PDF; **aucune requête SQL**.
- `equipement.h/.cpp` : classe C++ métier responsable de `ajouter()`, `afficher()`, `modifier()`, `supprimer()` et requêtes SQL préparées pour l'écriture.
- `connection.h/.cpp` : connexion Qt SQL unique par application. SQLite local par défaut pour les tests indépendants.

## Démarrer
Qt Creator → Fichier → Ouvrir fichier ou projet → `WaterFlow_equipements.pro` (ou `CMakeLists.txt`) → choisir kit **Desktop Qt 6/Qt 5 MinGW 64-bit** disposant de **Qt SQL, SQLite plugin, PrintSupport** → Compiler → Exécuter.

La base SQLite de développement est située dans `QStandardPaths::AppDataLocation`. Les données ne sont pas sauvegardées dans Git.

## Base commune et intégration
Le guide de l'université recommande la même connexion sur tous les postes. **Ne pas fusionner trois `main.cpp`/`mainwindow.ui` distincts tels quels.** Pour intégrer au WaterFlow de l'équipe : ajouter les classes métier à son projet commun, réutiliser sa classe Connection existante et déplacer les widgets du module vers la page correspondant à ce module dans son unique `mainwindow.ui` / `QStackedWidget`.

Option développeur : variable d'environnement `WATERFLOW_ODBC_DSN` (et `WATERFLOW_DB_USER`, `WATERFLOW_DB_PASSWORD`) permet d'utiliser un DSN ODBC existant; **les commandes SQL de création (SQLite) nécessitent une adaptation à Oracle/SQL Server, donc ne pas utiliser ODBC sans migration du schéma et vérification des dialectes**.

## Fonctionnalités
CRUD, filtre, tri, PDF, tableau de bord, journal simple et analyse. Attention : les règles métier avancées complexes (vrai MTBF, prévision calculée à partir des commandes, soldes de congé/assiduité) nécessitent des données et règles supplémentaires; les éléments affichés sont identifiés comme indicatifs.

## Validation
Sources générées et vérifiées statiquement; **non compilées sous Qt dans cet environnement**. Tester sous le kit MinGW 64-bit de votre équipe avant dépôt.
