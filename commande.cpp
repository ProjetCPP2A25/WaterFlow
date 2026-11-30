#include "commande.h"
#include "connection.h"
#include <QSqlRecord>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>

Commande::Commande(QString id, QString numCli, QString telCli, QString cli,
                   QString prod, int qte, QString dateC, QString adr,
                   QString dateP, QString stat, QString transp, double mont)
{
    id_commande   = id;
    numero_client = numCli;
    tel_client    = telCli;
    client        = cli;
    produit       = prod;
    quantite      = qte;
    date_commande = dateC;
    adresse       = adr;
    date_prevue   = dateP;
    statut        = stat;
    transporteur  = transp;
    montant       = mont;
}

// On garde la fonction mais elle ne fera rien de bloquant
void Commande::initialiserStockSiBesoin()
{
    // Laissons tomber la création automatique qui pose problème
}

bool Commande::verifierStock(const QString &produit, int quantite)
{
    QSqlQuery q(Connection::createInstance().getDatabase());
    q.prepare("SELECT QUANTITE_DISPO FROM STOCK WHERE NOM_PRODUIT = :p");
    q.bindValue(":p", produit);

    // Si la requête échoue (table inexistante), on laisse passer pour ne pas bloquer
    if(!q.exec()) {
        return true;
    }
    // Si le produit n'est pas trouvé, on laisse passer pour ne pas bloquer
    if(!q.next()) {
        return true;
    }

    // Si le produit existe, on vérifie la quantité
    return q.value(0).toInt() >= quantite;
}

bool Commande::ajusterStock(const QString &produit, int delta)
{
    QSqlQuery q(Connection::createInstance().getDatabase());
    q.prepare("UPDATE STOCK SET QUANTITE_DISPO = QUANTITE_DISPO + :d WHERE NOM_PRODUIT = :p");
    q.bindValue(":d", delta);
    q.bindValue(":p", produit);
    return q.exec();
}

bool Commande::recupererQuantite(const QString &idCommande, QString &produit, int &quantite)
{
    QSqlQuery q(Connection::createInstance().getDatabase());
    q.prepare("SELECT PRODUIT, QUANTITE FROM COMMANDE WHERE ID_COMMANDE = :id");
    q.bindValue(":id", idCommande);
    if(!q.exec() || !q.next()) return false;
    produit  = q.value(0).toString();
    quantite = q.value(1).toInt();
    return true;
}

bool Commande::ajouter()
{
    QSqlDatabase &db = Connection::createInstance().getDatabase();

    // 1. Vérification du stock (ne bloquera plus si la table n'existe pas)
    if(!verifierStock(produit, quantite)) return false;

    if(!db.transaction()) return false;
    QSqlQuery query(db);

    query.prepare("INSERT INTO COMMANDE (ID_COMMANDE, NUMERO_CLIENT, TEL_CLIENT, CLIENT, PRODUIT, QUANTITE, DATE_COMMANDE, ADRESSE, DATE_PREVUE, STATUT, TRANSPORTEUR, MONTANT) "
                  "VALUES (:id, :numCli, :telCli, :client, :produit, :qte, :dateCmd, :adresse, :datePrev, :statut, :transporteur, :montant)");
    query.bindValue(":id", id_commande);
    query.bindValue(":numCli", numero_client);
    query.bindValue(":telCli", tel_client);
    query.bindValue(":client", client);
    query.bindValue(":produit", produit);
    query.bindValue(":qte", quantite);
    query.bindValue(":dateCmd", date_commande);
    query.bindValue(":adresse", adresse);
    query.bindValue(":datePrev", date_prevue);
    query.bindValue(":statut", statut);
    query.bindValue(":transporteur", transporteur);
    query.bindValue(":montant", montant);

    if(!query.exec()) {
        qDebug() << "Erreur Insert Commande:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // 2. Décrémentation du stock (si la table existe, elle se fera)
    ajusterStock(produit, -quantite);

    return db.commit();
}

bool Commande::supprimer(QString id)
{
    QSqlDatabase &db = Connection::createInstance().getDatabase();
    QString produit; int qte = 0;
    if(!recupererQuantite(id, produit, qte)) return false;

    if(!db.transaction()) return false;
    QSqlQuery query(db);
    query.prepare("DELETE FROM COMMANDE WHERE ID_COMMANDE = :id");
    query.bindValue(":id", id);

    if(!query.exec()) { db.rollback(); return false; }

    // Restitution du stock
    ajusterStock(produit, qte);

    return db.commit();
}

bool Commande::modifier(QString id)
{
    QSqlDatabase &db = Connection::createInstance().getDatabase();
    QString ancienProduit; int ancienneQte = 0;
    if(!recupererQuantite(id, ancienProduit, ancienneQte)) return false;

    int delta = ancienneQte - quantite;

    if(ancienProduit != produit) {
        if(!db.transaction()) return false;
        ajusterStock(ancienProduit, ancienneQte);
        if(verifierStock(produit, quantite)) {
            ajusterStock(produit, -quantite);
        }
    } else {
        if(delta != 0) {
            if(!db.transaction()) return false;
            ajusterStock(produit, delta);
        } else {
            if(!db.transaction()) return false;
        }
    }

    QSqlQuery query(db);
    query.prepare("UPDATE COMMANDE SET NUMERO_CLIENT=:numCli, TEL_CLIENT=:telCli, CLIENT=:client, PRODUIT=:produit, QUANTITE=:qte, DATE_COMMANDE=:dateCmd, ADRESSE=:adresse, DATE_PREVUE=:datePrev, STATUT=:statut, TRANSPORTEUR=:transporteur, MONTANT=:montant WHERE ID_COMMANDE=:id");
    query.bindValue(":numCli", numero_client);
    query.bindValue(":telCli", tel_client);
    query.bindValue(":client", client);
    query.bindValue(":produit", produit);
    query.bindValue(":qte", quantite);
    query.bindValue(":dateCmd", date_commande);
    query.bindValue(":adresse", adresse);
    query.bindValue(":datePrev", date_prevue);
    query.bindValue(":statut", statut);
    query.bindValue(":transporteur", transporteur);
    query.bindValue(":montant", montant);
    query.bindValue(":id", id);

    if(!query.exec()) { db.rollback(); return false; }
    return db.commit();
}

QSqlQueryModel* Commande::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    // On retire le LEFT JOIN sur STOCK pour éviter que le tableau ne crashe si la table n'existe pas
    model->setQuery("SELECT ID_COMMANDE, NUMERO_CLIENT, TEL_CLIENT, CLIENT, PRODUIT, QUANTITE, "
                    "DATE_COMMANDE, ADRESSE, DATE_PREVUE, STATUT, TRANSPORTEUR, MONTANT "
                    "FROM COMMANDE ORDER BY DATE_COMMANDE DESC",
                    Connection::createInstance().getDatabase());
    return model;
}