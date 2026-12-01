#pragma once
#include <QtSql>
#include <QVariantMap>
#include <QSqlQueryModel>
// Modèle métier: toutes les requêtes liées à Equipement restent ici.
class Equipement {
public:
    int id = -1;
    QVariant nom;
    QVariant type;
    QVariant zone;
    QVariant mise_service;
    QVariant frequence;
    QVariant derniere_maintenance;
    QVariant etat;
    QVariant responsable;
    bool ajouter(QString *erreur = nullptr) const;
    bool modifier(QString *erreur = nullptr) const;
    static bool supprimer(int id, QString *erreur = nullptr);
    static bool trouver(int id, Equipement *sortie, QString *erreur = nullptr);
    static QSqlQueryModel *afficher(QObject *parent, const QString &recherche = QString(),
                                    const QString &statut = QString());
    static QVariantMap indicateurs();
    static QString analyse();
    static bool initialiser(QString *erreur = nullptr);
    static bool journaliser(int id, const QString &action, const QString &commentaire, QString *erreur = nullptr);
};
