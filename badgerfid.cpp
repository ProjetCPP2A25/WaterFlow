#include "badgerfid.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QRegularExpression>
#include <QDebug>

namespace
{
bool existe(const QString &sql, const QString &nom)
{
    QSqlQuery q;
    q.prepare(sql);
    q.bindValue(":n", nom);
    return q.exec() && q.next() && q.value(0).toInt() > 0;
}

bool executer(const QString &ddl, QString *erreur)
{
    QSqlQuery q;
    if (q.exec(ddl)) return true;
    if (erreur) *erreur = q.lastError().text();
    qDebug() << "BadgeRfid::preparerSchema" << ddl.left(60) << q.lastError().text();
    return false;
}

// Livreur occupé = livraison « En cours », ou planifiée/retardée dont le créneau couvre l'instant présent
const char *const kLivraisonActuelle =
    " FROM LIVRAISON L WHERE L.ID_EMPLOYE = :id"
    "   AND (L.STATUT = 'En cours'"
    "        OR (L.STATUT IN ('Planifiée', 'Retardée')"
    "            AND L.DATE_DEPART_PREVUE <= SYSTIMESTAMP AND L.DATE_LIVRAISON_PREVUE >= SYSTIMESTAMP))";

void journaliser(const ResultatBadge &r)
{
    QSqlQuery q;
    q.prepare("INSERT INTO POINTAGE_RFID (ID_POINTAGE, UID_CARTE, ID_EMPLOYE, RESULTAT) "
              "VALUES (SEQ_POINTAGE_RFID.NEXTVAL, :uid, :emp, :res)");
    q.bindValue(":uid", r.uid);
    q.bindValue(":emp", r.idEmploye > 0 ? QVariant(r.idEmploye) : QVariant(QMetaType(QMetaType::Int)));
    q.bindValue(":res", r.libelleEtat());
    if (!q.exec()) qDebug() << "Pointage RFID non enregistré :" << q.lastError().text();
}
} // namespace

// ------------------------------------------------------------------------------ ResultatBadge
QString ResultatBadge::libelleEtat() const
{
    switch (etat) {
    case Disponible: return "DISPONIBLE";
    case Occupe:     return "OCCUPÉ";
    case Absent:     return statutEmploye.isEmpty() ? "ABSENT" : statutEmploye.toUpper();
    case PasLivreur: return "PAS LIVREUR";
    default:         return "CARTE INCONNUE";
    }
}

QString ResultatBadge::codeArduino() const
{
    switch (etat) {
    case Disponible: return "OK";
    case Occupe:     return "OCC";
    case Absent:
    case PasLivreur: return "ABS";
    default:         return "INC";
    }
}

// ------------------------------------------------------------------------------ Schéma
bool BadgeRfid::preparerSchema(QString *erreur)
{
    bool ok = true;
    if (!existe("SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'EMPLOYE' AND COLUMN_NAME = :n",
                "CARTE_RFID"))
        ok &= executer("ALTER TABLE EMPLOYE ADD (CARTE_RFID VARCHAR2(20))", erreur);

    // Une carte ne peut appartenir qu'à un seul employé
    if (!existe("SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = :n", "UQ_EMPLOYE_CARTE_RFID"))
        executer("CREATE UNIQUE INDEX UQ_EMPLOYE_CARTE_RFID ON EMPLOYE (CARTE_RFID)", nullptr);

    if (!existe("SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = :n", "SEQ_POINTAGE_RFID"))
        ok &= executer("CREATE SEQUENCE SEQ_POINTAGE_RFID START WITH 1 INCREMENT BY 1 NOCACHE", erreur);

    if (!existe("SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = :n", "POINTAGE_RFID"))
        ok &= executer("CREATE TABLE POINTAGE_RFID ("
                       " ID_POINTAGE NUMBER CONSTRAINT PK_POINTAGE_RFID PRIMARY KEY,"
                       " UID_CARTE   VARCHAR2(20) NOT NULL,"
                       " ID_EMPLOYE  NUMBER CONSTRAINT FK_POINTAGE_EMPLOYE REFERENCES EMPLOYE (ID_EMPLOYE) ON DELETE SET NULL,"
                       " DATE_SCAN   TIMESTAMP DEFAULT SYSTIMESTAMP NOT NULL,"
                       " RESULTAT    VARCHAR2(30))", erreur);

    if (!existe("SELECT COUNT(*) FROM USER_INDEXES WHERE INDEX_NAME = :n", "IDX_POINTAGE_RFID_DATE"))
        executer("CREATE INDEX IDX_POINTAGE_RFID_DATE ON POINTAGE_RFID (DATE_SCAN, ID_EMPLOYE)", nullptr);
    return ok;
}

QString BadgeRfid::normaliserUid(const QString &uid)
{
    QString r = uid.toUpper();
    r.remove(QRegularExpression("[^0-9A-F]"));
    return r.left(20);
}

// ------------------------------------------------------------------------------ Scan d'une carte
ResultatBadge BadgeRfid::scanner(const QString &uidBrut)
{
    ResultatBadge r;
    r.uid = normaliserUid(uidBrut);
    if (r.uid.isEmpty()) return r;

    // 1. Qui possède cette carte ?
    QSqlQuery q;
    q.prepare("SELECT ID_EMPLOYE, PRENOM || ' ' || NOM, POSTE, STATUT, ZONE_LIVREUR "
              "FROM EMPLOYE WHERE CARTE_RFID = :uid");
    q.bindValue(":uid", r.uid);
    if (!q.exec() || !q.next()) {
        r.etat = ResultatBadge::Inconnue;
        journaliser(r);
        return r;
    }
    r.idEmploye = q.value(0).toInt();
    r.nom = q.value(1).toString();
    const QString poste = q.value(2).toString().trimmed().toLower();
    r.statutEmploye = q.value(3).toString();
    r.zone = q.value(4).toString();

    // 2. Est-ce un livreur en service ?
    if (poste != "livreur") {
        r.etat = ResultatBadge::PasLivreur;
    } else if (r.statutEmploye != "Actif") {
        r.etat = ResultatBadge::Absent;
    } else {
        // 3. A-t-il une livraison en ce moment ?
        QSqlQuery l;
        l.prepare(QString("SELECT L.ID_LIVRAISON, L.ADRESSE_LIVRAISON") + kLivraisonActuelle
                  + " ORDER BY L.DATE_DEPART_PREVUE");
        l.bindValue(":id", r.idEmploye);
        if (l.exec() && l.next()) {
            r.etat = ResultatBadge::Occupe;
            r.idLivraison = l.value(0).toInt();
            r.destination = l.value(1).toString();
        } else {
            r.etat = ResultatBadge::Disponible;
            // Prochaine livraison planifiée aujourd'hui (information pour le livreur)
            QSqlQuery p;
            p.prepare("SELECT ID_LIVRAISON, TO_CHAR(DATE_DEPART_PREVUE, 'HH24:MI'), ADRESSE_LIVRAISON "
                      "FROM LIVRAISON WHERE ID_EMPLOYE = :id AND STATUT IN ('Planifiée', 'Retardée') "
                      "AND DATE_DEPART_PREVUE > SYSTIMESTAMP AND DATE_DEPART_PREVUE < TRUNC(SYSDATE) + 1 "
                      "ORDER BY DATE_DEPART_PREVUE");
            p.bindValue(":id", r.idEmploye);
            if (p.exec() && p.next())
                r.prochaine = QString("n° %1 à %2 → %3").arg(p.value(0).toString(), p.value(1).toString(),
                                                              p.value(2).toString());
        }
    }
    journaliser(r);
    return r;
}

// ------------------------------------------------------------------------------ Association carte <-> livreur
bool BadgeRfid::associer(int idEmploye, const QString &uidBrut, QString *erreur)
{
    const QString uid = normaliserUid(uidBrut);
    if (uid.isEmpty() || idEmploye <= 0) {
        if (erreur) *erreur = "Carte ou livreur invalide.";
        return false;
    }
    // La carte est retirée à son ancien propriétaire éventuel
    QSqlQuery retrait;
    retrait.prepare("UPDATE EMPLOYE SET CARTE_RFID = NULL WHERE CARTE_RFID = :uid AND ID_EMPLOYE <> :id");
    retrait.bindValue(":uid", uid);
    retrait.bindValue(":id", idEmploye);
    retrait.exec();

    QSqlQuery q;
    q.prepare("UPDATE EMPLOYE SET CARTE_RFID = :uid WHERE ID_EMPLOYE = :id");
    q.bindValue(":uid", uid);
    q.bindValue(":id", idEmploye);
    if (!q.exec() || q.numRowsAffected() == 0) {
        if (erreur) *erreur = q.lastError().text().isEmpty() ? "Employé introuvable." : q.lastError().text();
        return false;
    }
    return true;
}

bool BadgeRfid::retirerCarte(int idEmploye)
{
    QSqlQuery q;
    q.prepare("UPDATE EMPLOYE SET CARTE_RFID = NULL WHERE ID_EMPLOYE = :id");
    q.bindValue(":id", idEmploye);
    return q.exec();
}

QList<ChoixListe> BadgeRfid::livreurs()
{
    QList<ChoixListe> liste;
    QSqlQuery q("SELECT ID_EMPLOYE, PRENOM || ' ' || NOM, NVL(CARTE_RFID, '') FROM EMPLOYE "
                "WHERE LOWER(TRIM(POSTE)) = 'livreur' ORDER BY NOM, PRENOM");
    while (q.next())
        liste.append({q.value(0).toInt(), q.value(1).toString(), q.value(2).toString()});
    return liste;
}

// ------------------------------------------------------------------------------ Listes affichées
namespace
{
// Livreurs actifs, badgés aujourd'hui, sans livraison en cours maintenant
const char *const kDisponibles =
    " FROM EMPLOYE E"
    " WHERE LOWER(TRIM(E.POSTE)) = 'livreur' AND E.STATUT = 'Actif'"
    "   AND EXISTS (SELECT 1 FROM POINTAGE_RFID P WHERE P.ID_EMPLOYE = E.ID_EMPLOYE"
    "               AND P.DATE_SCAN >= TRUNC(SYSDATE))"
    "   AND NOT EXISTS (SELECT 1 FROM LIVRAISON L WHERE L.ID_EMPLOYE = E.ID_EMPLOYE"
    "       AND (L.STATUT = 'En cours' OR (L.STATUT IN ('Planifiée', 'Retardée')"
    "            AND L.DATE_DEPART_PREVUE <= SYSTIMESTAMP AND L.DATE_LIVRAISON_PREVUE >= SYSTIMESTAMP)))";
}

QSqlQueryModel *BadgeRfid::livreursDisponibles()
{
    auto *m = new QSqlQueryModel;
    m->setQuery(QString(
        "SELECT E.ID_EMPLOYE AS \"N°\", E.PRENOM || ' ' || E.NOM AS \"Livreur\","
        "       NVL(E.ZONE_LIVREUR, '—') AS \"Zone\","
        "       (SELECT TO_CHAR(MAX(P.DATE_SCAN), 'HH24:MI') FROM POINTAGE_RFID P"
        "         WHERE P.ID_EMPLOYE = E.ID_EMPLOYE AND P.DATE_SCAN >= TRUNC(SYSDATE)) AS \"Badgé à\","
        "       (SELECT COUNT(*) FROM LIVRAISON L WHERE L.ID_EMPLOYE = E.ID_EMPLOYE"
        "         AND L.STATUT IN ('Planifiée', 'Retardée')"
        "         AND L.DATE_DEPART_PREVUE >= SYSTIMESTAMP AND L.DATE_DEPART_PREVUE < TRUNC(SYSDATE) + 1)"
        "         AS \"Livraisons restantes\"")
        + kDisponibles + " ORDER BY 5, 2");
    if (m->lastError().isValid()) qDebug() << "livreursDisponibles :" << m->lastError().text();
    return m;
}

int BadgeRfid::nombreDisponibles()
{
    QSqlQuery q(QString("SELECT COUNT(*)") + kDisponibles);
    return q.next() ? q.value(0).toInt() : 0;
}

QSqlQueryModel *BadgeRfid::journal()
{
    auto *m = new QSqlQueryModel;
    m->setQuery("SELECT * FROM ("
                " SELECT TO_CHAR(P.DATE_SCAN, 'DD/MM HH24:MI:SS') AS \"Heure\", P.UID_CARTE AS \"Carte\","
                "        CASE WHEN E.ID_EMPLOYE IS NULL THEN '—' ELSE E.PRENOM || ' ' || E.NOM END AS \"Employé\", P.RESULTAT AS \"Résultat\""
                " FROM POINTAGE_RFID P LEFT JOIN EMPLOYE E ON E.ID_EMPLOYE = P.ID_EMPLOYE"
                " ORDER BY P.DATE_SCAN DESC) WHERE ROWNUM <= 30");
    if (m->lastError().isValid()) qDebug() << "journal RFID :" << m->lastError().text();
    return m;
}
