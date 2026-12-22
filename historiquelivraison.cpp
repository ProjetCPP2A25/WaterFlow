#include "historiquelivraison.h"
#include "session.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QStringList>
#include <QDebug>
#include <utility>          // std::move (Qt 6 : setQuery prend la requête par déplacement)

// Attribut statique : partagé par toute l'application (une seule vérification au démarrage)
bool HistoriqueLivraison::m_disponible = false;

bool HistoriqueLivraison::existe(const QString &sql, const QString &nom)
{
    QSqlQuery q;
    q.prepare(sql);
    q.bindValue(":n", nom);
    return q.exec() && q.next() && q.value(0).toInt() > 0;
}

// Vérifie (sans rien créer) que les objets SQL du module existent.
// Le schéma est défini UNIQUEMENT par les scripts sql/ : l'application ne fait que du DML.
bool HistoriqueLivraison::verifierSchema(QString *erreur)
{
    QStringList manquants;
    if (!existe("SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = :n", "HISTORIQUE_LIVRAISON"))
        manquants << "table HISTORIQUE_LIVRAISON";
    if (!existe("SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = :n", "SEQ_HISTORIQUE_LIVRAISON"))
        manquants << "séquence SEQ_HISTORIQUE_LIVRAISON";
    if (!existe("SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = :n", "SEQ_LIVRAISON"))
        manquants << "séquence SEQ_LIVRAISON";
    if (!existe("SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'LIVRAISON' AND COLUMN_NAME = :n",
                "ID_COMMANDE"))
        manquants << "colonne LIVRAISON.ID_COMMANDE";
    if (!existe("SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'LIVRAISON' AND COLUMN_NAME = :n",
                "ORDRE_TOURNEE"))
        manquants << "colonne LIVRAISON.ORDRE_TOURNEE";
    if (!existe("SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'EMPLOYE' AND COLUMN_NAME = :n",
                "ZONE_LIVREUR"))
        manquants << "colonne EMPLOYE.ZONE_LIVREUR";

    m_disponible = !manquants.contains("table HISTORIQUE_LIVRAISON")
                   && !manquants.contains("séquence SEQ_HISTORIQUE_LIVRAISON");
    if (!manquants.isEmpty() && erreur)
        *erreur = "Objets absents : " + manquants.join(", ") + ". Exécutez sql/09_correction_livraison.sql.";
    return manquants.isEmpty();
}

bool HistoriqueLivraison::disponible()
{
    return m_disponible;
}

bool HistoriqueLivraison::enregistrer(int idLivraison, const QString &action, const QString &ancienStatut,
                                      const QString &nouveauStatut, const QString &details)
{
    if (!m_disponible) return true;          // traçabilité indisponible : on ne bloque pas le métier
    QSqlQuery q;
    q.prepare("INSERT INTO HISTORIQUE_LIVRAISON (ID_HISTORIQUE, ID_LIVRAISON, UTILISATEUR, ACTION, "
              "ANCIEN_STATUT, NOUVEAU_STATUT, DETAILS) "
              "VALUES (SEQ_HISTORIQUE_LIVRAISON.NEXTVAL, :id, :u, :a, :ancien, :nouveau, :d)");
    q.bindValue(":id", idLivraison);
    q.bindValue(":u", Session::utilisateur());
    q.bindValue(":a", action);
    q.bindValue(":ancien", ancienStatut.isEmpty() ? QVariant() : QVariant(ancienStatut));
    q.bindValue(":nouveau", nouveauStatut.isEmpty() ? QVariant() : QVariant(nouveauStatut));
    q.bindValue(":d", details.left(400));
    if (!q.exec()) {
        qDebug() << "HistoriqueLivraison::enregistrer" << q.lastError().text();
        return false;
    }
    return true;
}

QSqlQueryModel *HistoriqueLivraison::afficher(int idLivraison, const QString &texte)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    if (!m_disponible) return model;

    QString sql = "SELECT TO_CHAR(DATE_ACTION, 'DD/MM/YYYY HH24:MI:SS'), ID_LIVRAISON, ACTION, "
                  "ANCIEN_STATUT, NOUVEAU_STATUT, UTILISATEUR, DETAILS "
                  "FROM HISTORIQUE_LIVRAISON WHERE 1 = 1";
    const QString t = texte.trimmed().toLower();
    if (idLivraison > 0) sql += " AND ID_LIVRAISON = :id";
    if (!t.isEmpty())
        sql += " AND (LOWER(ACTION) LIKE :t1 OR LOWER(DETAILS) LIKE :t2 OR LOWER(UTILISATEUR) LIKE :t3 "
               "OR TO_CHAR(ID_LIVRAISON) = :t4)";
    sql += " ORDER BY DATE_ACTION DESC, ID_HISTORIQUE DESC";

    QSqlQuery q;
    q.prepare(sql);
    if (idLivraison > 0) q.bindValue(":id", idLivraison);
    if (!t.isEmpty()) {
        const QString motif = "%" + t + "%";
        q.bindValue(":t1", motif); q.bindValue(":t2", motif); q.bindValue(":t3", motif);
        q.bindValue(":t4", t);
    }
    if (!q.exec()) qDebug() << "HistoriqueLivraison::afficher" << q.lastError().text();
    model->setQuery(std::move(q));
    while (model->canFetchMore()) model->fetchMore();

    const QStringList titres = {"Date", "Livraison", "Action", "Ancien statut", "Nouveau statut",
                                "Utilisateur", "Détails"};
    for (int i = 0; i < titres.size(); ++i)
        model->setHeaderData(i, Qt::Horizontal, titres[i]);
    return model;
}
