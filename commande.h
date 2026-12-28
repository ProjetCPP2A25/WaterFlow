#ifndef COMMANDE_H
#define COMMANDE_H

#include <QString>
#include <QDate>
#include <QSqlQueryModel>

class Commande
{
private:
    QString id;
    QString client;
    QString produits;
    QString adresse;
    QString statut;
    QString transporteur;
    QString telephoneClient;

    int quantite = 0;
    int idProduit = 0;

    QDate dateCommande;
    QDate datePrevue;

    double montant = 0.0;
    QString m_erreur;

public:
    Commande() = default;

    Commande(
        const QString &id,
        const QString &client,
        const QString &produits,
        int quantite,
        const QDate &dateCommande,
        const QString &adresse,
        const QDate &datePrevue,
        const QString &statut,
        double montant,
        const QString &transporteur = QString(),
        int idProduit = 0,
        const QString &telephoneClient = QString()
        );

    QString getId() const { return id; }
    QString erreur() const { return m_erreur; }

    bool ajouter();
    bool modifier();
    bool supprimer(const QString &idCommande);

    bool supprimer(int idCommande)
    {
        return supprimer(QString::number(idCommande));
    }

    static QSqlQueryModel *afficher(
        const QString &texte = QString(),
        const QString &statut = QString(),
        bool triDateDesc = false
        );

    static QString prochainId();

    static bool mettreAJourLivraison(
        const QString &idCommande,
        const QString &statut,
        const QString &transporteur
        );

    static bool mettreAJourLivraison(
        int idCommande,
        const QString &statut,
        const QString &transporteur
        )
    {
        return mettreAJourLivraison(
            QString::number(idCommande),
            statut,
            transporteur
            );
    }
};

#endif