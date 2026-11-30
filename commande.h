#ifndef COMMANDE_H
#define COMMANDE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>

class Commande
{
private:
    QString id_commande;
    QString numero_client;
    QString tel_client;
    QString client;
    QString produit;
    QString date_commande;
    QString adresse;
    QString date_prevue;
    QString statut;
    QString transporteur;
    int quantite;
    double montant;

public:
    Commande() {}
    Commande(QString id, QString numCli, QString telCli, QString cli,
             QString prod, int qte, QString dateC, QString adr,
             QString dateP, QString stat, QString transp, double mont);

    bool ajouter();
    bool supprimer(QString id);
    bool modifier(QString id);
    QSqlQueryModel* afficher();

    static void initialiserStockSiBesoin(); // NOUVELLE LIGNE ICI
    static bool verifierStock(const QString &produit, int quantite);
    static bool ajusterStock(const QString &produit, int delta);
    static bool recupererQuantite(const QString &idCommande, QString &produit, int &quantite);
};

#endif // COMMANDE_H