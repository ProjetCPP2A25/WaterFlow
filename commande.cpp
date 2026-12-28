
#include "commande.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QStringList>
#include <QVariant>
#include <QDebug>
#include <QUuid>

// ============================================================
// CONSTRUCTEUR
// ============================================================

Commande::Commande(
    const QString &id,
    const QString &client,
    const QString &produits,
    int quantite,
    const QDate &dateCommande,
    const QString &adresse,
    const QDate &datePrevue,
    const QString &statut,
    double montant,
    const QString &transporteur,
    int idProduit,
    const QString &telephoneClient
    )
    : id(id),
    client(client.trimmed()),
    produits(produits.trimmed()),
    adresse(adresse.trimmed()),
    statut(statut),
    transporteur(transporteur.trimmed()),
    telephoneClient(telephoneClient.trimmed()),
    quantite(quantite),
    idProduit(idProduit),
    dateCommande(dateCommande),
    datePrevue(datePrevue),
    montant(montant)
{
}

// ============================================================
// GENERER UN IDENTIFIANT
// ============================================================

QString Commande::prochainId()
{
    return "CMD-" + QUuid::createUuid()
    .toString(QUuid::WithoutBraces)
        .toUpper();
}

// ============================================================
// AJOUTER
// ============================================================

bool Commande::ajouter()
{
    m_erreur.clear();

    if (id.trimmed().isEmpty())
        id = prochainId();

    QSqlQuery q;

    q.prepare(
        "INSERT INTO COMMANDE "
        "(ID_COMMANDE, CLIENT, PRODUIT, QUANTITE, DATE_COMMANDE, "
        "ADRESSE, DATE_PREVUE, STATUT, MONTANT, TRANSPORTEUR, TEL_CLIENT) "
        "VALUES "
        "(:id, :client, :produit, :qte, :dcmd, "
        ":adresse, :dprev, :statut, :montant, :transp, :tel)"
        );

    q.bindValue(":id", id);
    q.bindValue(":client", client);
    q.bindValue(":produit", produits);
    q.bindValue(":qte", quantite);
    q.bindValue(":dcmd", dateCommande.toString("yyyy-MM-dd"));
    q.bindValue(":adresse", adresse);
    q.bindValue(":dprev", datePrevue.toString("yyyy-MM-dd"));
    q.bindValue(":statut", statut);
    q.bindValue(":montant", montant);
    q.bindValue(":transp", transporteur);
    q.bindValue(":tel", telephoneClient);

    if (!q.exec()) {
        m_erreur = q.lastError().text();
        qDebug() << "Erreur ajout commande :" << m_erreur;
        return false;
    }

    return true;
}

// ============================================================
// MODIFIER
// ============================================================

bool Commande::modifier()
{
    m_erreur.clear();

    QSqlQuery q;

    q.prepare(
        "SELECT L.ID_LIVRAISON, C.STATUT "
        "FROM COMMANDE C "
        "JOIN REGROUPE R ON R.ID_COMMANDE = C.ID_COMMANDE "
        "JOIN LIVRAISON L ON L.ID_LIVRAISON = R.ID_LIVRAISON "
        "WHERE C.ID_COMMANDE = :id "
        "AND L.STATUT <> 'Échouée'"
        );

    q.bindValue(":id", id);

    if (q.exec() && q.next() && q.value(1).toString() != statut) {
        m_erreur = QString(
                       "Le statut de cette commande est géré par la livraison n° %1. "
                       "Modifiez-le depuis le module Livraisons."
                       ).arg(q.value(0).toString());

        return false;
    }

    q.prepare(
        "UPDATE COMMANDE SET "
        "CLIENT = :client, "
        "PRODUIT = :produit, "
        "QUANTITE = :qte, "
        "DATE_COMMANDE = :dcmd, "
        "ADRESSE = :adresse, "
        "DATE_PREVUE = :dprev, "
        "STATUT = :statut, "
        "MONTANT = :montant, "
        "TRANSPORTEUR = :transp, "
        "TEL_CLIENT = :tel "
        "WHERE ID_COMMANDE = :id"
        );

    q.bindValue(":client", client);
    q.bindValue(":produit", produits);
    q.bindValue(":qte", quantite);
    q.bindValue(":dcmd", dateCommande.toString("yyyy-MM-dd"));
    q.bindValue(":adresse", adresse);
    q.bindValue(":dprev", datePrevue.toString("yyyy-MM-dd"));
    q.bindValue(":statut", statut);
    q.bindValue(":montant", montant);
    q.bindValue(":transp", transporteur);
    q.bindValue(":tel", telephoneClient);
    q.bindValue(":id", id);

    if (!q.exec()) {
        m_erreur = q.lastError().text();
        qDebug() << "Erreur modification commande :" << m_erreur;
        return false;
    }

    if (q.numRowsAffected() == 0) {
        m_erreur = "Commande introuvable.";
        return false;
    }

    return true;
}

// ============================================================
// SUPPRIMER
// ============================================================

bool Commande::supprimer(const QString &idCommande)
{
    m_erreur.clear();

    QSqlQuery q;

    q.prepare(
        "SELECT COUNT(*) "
        "FROM REGROUPE R "
        "JOIN LIVRAISON L ON L.ID_LIVRAISON = R.ID_LIVRAISON "
        "WHERE R.ID_COMMANDE = :id"
        );

    q.bindValue(":id", idCommande);

    if (!q.exec()) {
        m_erreur = q.lastError().text();
        return false;
    }

    if (q.next() && q.value(0).toInt() > 0) {
        m_erreur =
            "Cette commande est liée à une livraison : "
            "supprimez d'abord la livraison.";
        return false;
    }

    q.prepare("DELETE FROM REGROUPE WHERE ID_COMMANDE = :id");
    q.bindValue(":id", idCommande);

    if (!q.exec()) {
        m_erreur = q.lastError().text();
        return false;
    }

    q.prepare("DELETE FROM COMMANDE WHERE ID_COMMANDE = :id");
    q.bindValue(":id", idCommande);

    if (!q.exec()) {
        m_erreur = q.lastError().text();
        return false;
    }

    if (q.numRowsAffected() == 0) {
        m_erreur = "Commande introuvable.";
        return false;
    }

    return true;
}

// ============================================================
// AFFICHER
// ============================================================

QSqlQueryModel *Commande::afficher(
    const QString &texte,
    const QString &statut,
    bool triDateDesc
    )
{
    QString sql =
        "SELECT ID_COMMANDE, CLIENT, PRODUIT, QUANTITE, "
        "DATE_COMMANDE, ADRESSE, DATE_PREVUE, "
        "STATUT, MONTANT, TRANSPORTEUR, TEL_CLIENT "
        "FROM COMMANDE";

    QStringList conditions;

    QString t = texte.trimmed().toLower();

    bool filtreStatut =
        !statut.isEmpty() && statut != "Tous les statuts";

    if (!t.isEmpty()) {
        conditions << (
            "(LOWER(CLIENT) LIKE :t1 "
            "OR LOWER(PRODUIT) LIKE :t2 "
            "OR LOWER(ADRESSE) LIKE :t3 "
            "OR LOWER(ID_COMMANDE) LIKE :t4 "
            "OR LOWER(TEL_CLIENT) LIKE :t5)"
            );
    }

    if (filtreStatut)
        conditions << "STATUT = :statut";

    if (!conditions.isEmpty())
        sql += " WHERE " + conditions.join(" AND ");

    if (triDateDesc) {
        sql +=
            " ORDER BY CASE "
            "WHEN REGEXP_LIKE(DATE_COMMANDE, "
            "'^[0-9]{4}-[0-9]{2}-[0-9]{2}$') "
            "THEN TO_DATE(DATE_COMMANDE, 'YYYY-MM-DD') "
            "WHEN REGEXP_LIKE(DATE_COMMANDE, "
            "'^[0-9]{2}/[0-9]{2}/[0-9]{4}$') "
            "THEN TO_DATE(DATE_COMMANDE, 'DD/MM/YYYY') "
            "ELSE NULL END DESC";
    } else {
        sql += " ORDER BY ID_COMMANDE";
    }

    QSqlQuery q;
    q.prepare(sql);

    if (!t.isEmpty()) {
        QString motif = "%" + t + "%";

        q.bindValue(":t1", motif);
        q.bindValue(":t2", motif);
        q.bindValue(":t3", motif);
        q.bindValue(":t4", motif);
        q.bindValue(":t5", motif);
    }

    if (filtreStatut)
        q.bindValue(":statut", statut);

    auto *model = new QSqlQueryModel();

    if (!q.exec()) {
        qDebug() << "Erreur affichage commandes :"
                 << q.lastError().text();

        model->setQuery(
            "SELECT ID_COMMANDE FROM COMMANDE WHERE 1 = 0"
            );

        return model;
    }

    model->setQuery(std::move(q));

    while (model->canFetchMore())
        model->fetchMore();

    QStringList titres = {
        "ID",
        "Client",
        "Produit",
        "Quantité",
        "Date commande",
        "Adresse",
        "Date prévue",
        "Statut",
        "Montant",
        "Transporteur",
        "Téléphone client"
    };

    for (int i = 0; i < titres.size(); ++i)
        model->setHeaderData(i, Qt::Horizontal, titres[i]);

    return model;
}

// ============================================================
// MISE A JOUR APRES LIVRAISON
// ============================================================

bool Commande::mettreAJourLivraison(
    const QString &idCommande,
    const QString &statutCmd,
    const QString &transp
    )
{
    QSqlQuery q;

    if (statutCmd.isEmpty()) {
        q.prepare(
            "UPDATE COMMANDE "
            "SET TRANSPORTEUR = :t "
            "WHERE ID_COMMANDE = :id"
            );
    } else {
        q.prepare(
            "UPDATE COMMANDE "
            "SET TRANSPORTEUR = :t, STATUT = :s "
            "WHERE ID_COMMANDE = :id"
            );

        q.bindValue(":s", statutCmd);
    }

    q.bindValue(":t", transp);
    q.bindValue(":id", idCommande);

    if (!q.exec()) {
        qDebug() << "Erreur mise à jour livraison :"
                 << q.lastError().text();
        return false;
    }

    return true;
}
