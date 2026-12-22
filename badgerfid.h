#pragma once
#include <QString>
#include <QList>
#include <QSqlQueryModel>
#include "livraison.h"

// Modèle « Badge RFID du livreur » (accès Oracle) — scénario Arduino du module Livraisons.
//
// Chaque livreur reçoit une carte RFID (colonne EMPLOYE.CARTE_RFID).
// Quand il passe sa carte sur le lecteur, l'application :
//   1. retrouve le livreur grâce à l'UID de la carte,
//   2. vérifie s'il est DISPONIBLE (actif et sans livraison en cours en ce moment),
//   3. enregistre le passage dans POINTAGE_RFID (il apparaît alors dans « Livreurs disponibles »).
struct ResultatBadge {
    enum Etat { Inconnue, PasLivreur, Absent, Occupe, Disponible };
    Etat etat = Inconnue;
    QString uid;
    int idEmploye = 0;
    QString nom;               // « Ali BEN SALAH »
    QString zone;
    QString statutEmploye;     // Actif / En congé / Suspendu
    int idLivraison = 0;       // livraison en cours (si Occupe)
    QString destination;       // adresse de la livraison en cours
    QString prochaine;         // prochaine livraison planifiée aujourd'hui (texte), si disponible

    QString libelleEtat() const;   // "DISPONIBLE", "OCCUPÉ", ...
    QString codeArduino() const;   // "OK", "OCC", "ABS", "INC"
};

class BadgeRfid
{
public:
    // Vérifie (lecture seule) la colonne EMPLOYE.CARTE_RFID, la table POINTAGE_RFID et sa séquence.
    // Le schéma est créé par sql/08_badge_rfid.sql (ou 09_correction_livraison.sql), jamais par l'application.
    static bool verifierSchema(QString *erreur = nullptr);

    // "04 a1 b2 c3" -> "04A1B2C3"
    static QString normaliserUid(const QString &uid);

    // Identifie le livreur et enregistre le pointage
    static ResultatBadge scanner(const QString &uid);

    // Associe une carte à un employé (une carte = un seul employé)
    static bool associer(int idEmploye, const QString &uid, QString *erreur = nullptr);
    static bool retirerCarte(int idEmploye);

    // Livreurs actifs (pour la liste « associer la carte à »)
    static QList<ChoixListe> livreurs();

    // Livreurs badgés aujourd'hui et libres maintenant
    static QSqlQueryModel *livreursDisponibles();
    static int nombreDisponibles();

    // 30 derniers passages de carte
    static QSqlQueryModel *journal();
};
