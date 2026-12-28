# Intégration du module Personnel (Dhia) dans WaterFlow

Le module Personnel de Dhia (branche `integration`, dossier `WaterFlow-int`) est fusionné dans
l'application Livraisons / Commandes : même exécutable, même base Oracle, même menu latéral,
même design (thème jour / sombre, bandeau animé, cartes KPI).

## Ce qui vient de Dhia (logique conservée)

| Fonction | Où |
|---|---|
| Connexion par **e-mail + mot de passe** (table EMPLOYE, SHA-256) | `Employe::verifierIdentifiants`, `Employe::authentifier` |
| **Code à 6 chiffres envoyé par e-mail** (10 min, 3 essais, « Renvoyer le code ») | `Employe::envoyerCode / verifierCode`, `Employe::envoyerMail` |
| **Mot de passe oublié** par question de sécurité (+ e-mail d'alerte si mauvaise réponse) | `Employe::questionDe / reponseCorrecte / changerMotDePasse` |
| **Menu selon le poste** de l'employé | `Employe::sectionsAutorisees / canAccess`, `MainWindow::appliquerAcces` |
| Fiche employé : mot de passe, question et réponse de sécurité, e-mail obligatoire et unique | `employe.cpp` |
| Compte intégré `admin` / `admin123` (accès complet, sans code) | `employe.cpp` |

## Ce qui a changé par rapport à son interface

- Plus de `personnel.ui` séparé ni de menu latéral interne : la page Personnel reste dans le
  `mainwindow.ui` unique (widgets `pers…`), avec un **bandeau animé** et **5 cartes KPI**
  (employés, actifs, en congé / suspendus, livreurs, comptes de connexion), comme la page Livraisons.
- Nouvelle section **« Compte de connexion »** dans la fiche (mot de passe, question, réponse).
  La fiche défile dans sa carte pour que la fenêtre tienne sur un écran de portable.
- Nouveau champ **« Zone de travail (livreur) »** (actif seulement pour le poste Livreur) :
  il alimente `EMPLOYE.ZONE_LIVREUR`, utilisé par l'attribution automatique des livraisons.
- Écrans **connexion / code / mot de passe oublié** au design WaterFlow (dégradé bleu, thème sombre).
- Une seule classe pour le département : `Employe` (`employe.h/.cpp`) regroupe le CRUD, la connexion,
  la session, l'envoi d'e-mails et la page Personnel. `Employe::utilisateur()` sert à l'historique
  des livraisons et aux bordereaux. Seul `smtp_config.h` reste à part (mot de passe, non publié).

## Accès par poste

| Poste de l'employé | Sections ouvertes |
|---|---|
| Technicien | Personnel, Livraisons |
| Livreur | Commandes, Livraisons |
| `admin` | Tout, y compris le tableau de bord |

Un autre poste (ancienne saisie libre) ouvre la section de son département :

| Département de l'employé | Section ouverte |
|---|---|
| Personnel (ou RH / Ressources humaines) | Personnel |
| Commandes | Commandes |
| Livraisons (ou Logistique) | Livraisons |
| Équipements, Production & stocks | (modules pas encore intégrés : aucune page visible) |

Le tableau de bord (vue des trois modules) est réservé à l'administrateur.

## Base de données

Rien n'est supprimé. Au démarrage, l'application ajoute si besoin à EMPLOYE les colonnes
`MOT_DE_PASSE`, `QUESTION_SECURITE`, `REPONSE_SECURITE` et `ZONE_LIVREUR` (`Employe::preparerSchema`).

Pour la démo, lancer une fois `sql/07_comptes_employes.sql` (après 02, 03 et 06) : il renomme les
départements de test (Logistique → Livraisons…) et donne aux employés de test le mot de passe
`waterflow` (question « Quelle est votre ville de naissance ? », réponse `tunis`).

⚠ Le script de Dhia `04_migration_employe_securite.sql` n'est **pas** repris : il vidait EMPLOYE,
LIVRAISON, REGROUPE et MANT.

## E-mail (SMTP)

`smtp_config.h` contient le compte Gmail de Dhia (mot de passe d'application). Sans SMTP valide,
seul `admin` peut se connecter (le code ne peut pas partir). Ne publiez pas ce fichier sur un dépôt
public : régénérez le mot de passe d'application si c'est déjà le cas.

## À tester sur le PC (Oracle + Qt 6.11)

1. Démarrer, se connecter en `admin` / `admin123` : les 4 sections et le tableau de bord sont visibles.
2. Personnel : créer un employé avec **votre vraie adresse e-mail**, département « Livraisons »,
   poste « Livreur », une zone, un mot de passe et une réponse. Vérifier les cartes KPI.
3. Se déconnecter, se connecter avec cet e-mail : le code arrive par mail ; seules les pages Commandes et Livraisons sont visibles.
4. Livraisons : créer une livraison dans la zone du livreur → il doit être attribué automatiquement.
5. « Mot de passe oublié ? » : mauvaise réponse → accès refusé + e-mail d'alerte ; bonne réponse → nouveau mot de passe.
6. Modifier un ancien employé sans compte : l'application exige un mot de passe et une réponse.
