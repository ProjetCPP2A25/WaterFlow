#pragma once
#include <QString>

// Session de l'utilisateur connecté + droits d'accès par menu (module Personnel de Dhia, intégré).
//
// Les comptes sont ceux de la table EMPLOYE (e-mail + mot de passe haché SHA-256). Le DEPARTEMENT
// de l'employé détermine l'unique section qu'il peut ouvrir. Le compte « admin » (intégré, hors base,
// mot de passe admin123) voit tout : il sert à créer les premiers employés.
//
// Connexion en 2 étapes :
//   1. verifierIdentifiants()  : e-mail + mot de passe
//   2. envoyerCode() puis verifierCode() : code à 6 chiffres envoyé par e-mail à l'adresse de l'employé.
//      La session ne s'ouvre qu'avec le bon code.
//
// Le nom de l'utilisateur connecté sert aussi à la traçabilité (historique des livraisons, bordereaux).
class Session
{
public:
    // Sections de l'application (une par département)
    enum Section { Aucune = 0, SecPersonnel = 1, SecEquipements = 2, SecProduction = 3,
                   SecCommandes = 4, SecLivraisons = 5 };

    enum class Resultat { Refuse, SansAcces, Ok };
    enum class ResultatCode { Valide, Incorrect, Expire, TropDEssais };

    static Resultat verifierIdentifiants(const QString &email, const QString &password);
    static bool codeRequis();                               // false pour le compte admin intégré
    static QString emailCode();                             // adresse qui reçoit le code
    static bool envoyerCode(QString *erreur = nullptr);     // génère un code et l'envoie par e-mail
    static ResultatCode verifierCode(const QString &code);  // ouvre la session si le code est bon
    static int essaisRestants();
    static void ouvrirSession();                            // ouvre directement la session (admin intégré)
    static void logout();

    static bool isLoggedIn();
    static bool isAdmin();
    static QString nom();                                   // nom affiché
    static QString email();
    static QString departement();                           // département de l'employé connecté

    // Compatibilité avec le reste de l'application (historique, bordereaux) :
    static QString utilisateur();                           // nom affiché, « système » hors session
    static void fermer() { logout(); }

    // true si l'utilisateur connecté a le droit d'ouvrir cette section.
    static bool canAccess(int section);

    // Libellé d'une section (ex. SecPersonnel -> "Personnel").
    static QString nomSection(int section);

    // Section ouverte par un département (Aucune si aucun). Ex. "Production & stocks" -> SecProduction.
    static int sectionPourDepartement(const QString &departement);
};
