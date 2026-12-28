// Département LIVRAISONS : tout le code du département est dans ce fichier, dans la classe Livraison.
//   1. CRUD, recherche, statistiques, attribution du livreur (table LIVRAISON)
//   2. Traçabilité (table HISTORIQUE_LIVRAISON)
//   3. Itinéraires et heure d'arrivée estimée (ETA)
//   4. Badge RFID du livreur (table POINTAGE_RFID)
//   5. Arduino : liaison série avec le lecteur RC522 et la barrière
//   6. Dessins : pastille de statut, carte de la tournée, fond animé
//   7. Onglet « Badge RFID »
//   8. Page « Livraisons » : formulaire, tableau, tournées, graphiques, PDF
#include "livraison.h"
#include "commande.h"
#include "employe.h"
#include "theme.h"
#include "ui_mainwindow.h"
#include <QSerialPort>
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QColor>
#include <QComboBox>
#include <QDateTime>
#include <QDebug>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QLocale>
#include <QMessageBox>
#include <QObject>
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QPointF>
#include <QPointer>
#include <QPrinter>
#include <QPushButton>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSerialPortInfo>
#include <QSettings>
#include <QSignalBlocker>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QStackedWidget>
#include <QString>
#include <QStringList>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTabBar>
#include <QTableView>
#include <QTextDocument>
#include <QTimer>
#include <QVBoxLayout>
#include <QVariant>
#include <QVector>
#include <QWidget>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QValueAxis>
#include <QtMath>
#include <algorithm>
#include <cmath>
#include <limits>
#include <numeric>
#include <utility>

// Raccourcis : structures de données de la classe (évite d'écrire Livraison:: partout)
using PointGeo = Livraison::PointGeo;
using Etape = Livraison::Etape;
using ChoixListe = Livraison::ChoixListe;
using StatsLivraison = Livraison::StatsLivraison;
using AttributionLivreur = Livraison::AttributionLivreur;
using ResultatBadge = Livraison::ResultatBadge;

// ==========================================================================
// 1. CRUD, recherche, statistiques, attribution du livreur
// ==========================================================================

const QString Livraison::POSTE_LIVREUR = "Livreur";
const QStringList Livraison::STATUTS = {"Planifiée", "En cours", "Livrée", "Retardée", "Échouée"};

// Colonnes : voir enum ColonneLivraison (livraison.h)
static const QString SELECT_BASE =
    "SELECT L.ID_LIVRAISON, L.ID_COMMANDE, C.CLIENT, "
    "TRIM(E.PRENOM || ' ' || E.NOM), L.ZONE_GEOGRAPHIQUE, "
    "TO_CHAR(L.DATE_DEPART_PREVUE, 'DD/MM/YYYY HH24:MI'), L.STATUT, "
    "TO_CHAR(L.DATE_LIVRAISON_PREVUE, 'DD/MM/YYYY HH24:MI'), "
    "L.VEHICULE, L.ADRESSE_DEPART, L.ADRESSE_LIVRAISON, L.ID_EMPLOYE, "
    "TO_CHAR(L.DATE_LIVRAISON_REELLE, 'DD/MM/YYYY HH24:MI') "
    "FROM LIVRAISON L "
    "LEFT JOIN EMPLOYE E ON E.ID_EMPLOYE = L.ID_EMPLOYE "
    "LEFT JOIN COMMANDE C ON C.ID_COMMANDE = L.ID_COMMANDE";

// Ordre « métier » des statuts : les urgences d'abord
static const QString ORDRE_STATUT =
    "DECODE(L.STATUT, 'Retardée', 1, 'En cours', 2, 'Planifiée', 3, 'Échouée', 4, 'Livrée', 5, 6)";

// Modèle d'affichage : le QTableView lit directement le résultat de la requête
QSqlQueryModel *Livraison::creerModele(QSqlQuery &query)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery(std::move(query));
    while (model->canFetchMore()) model->fetchMore();
    const QStringList titres = {"N°", "Commande", "Client", "Livreur", "Zone", "Départ prévu", "Statut",
                                "Livraison prévue", "Véhicule", "Adresse départ", "Adresse livraison",
                                "ID livreur", "Livrée le"};
    for (int i = 0; i < titres.size(); ++i)
        model->setHeaderData(i, Qt::Horizontal, titres[i]);
    return model;
}

Livraison::Livraison(int id, int idCommande, int idEmploye, const QString &livreur, const QString &vehicule,
                     const QString &zone, const QString &adrDepart, const QString &adrLivraison,
                     const QDateTime &dateDepart, const QDateTime &dateArrivee, const QString &statut)
    : id(id), idCommande(idCommande), idEmploye(idEmploye), livreur(livreur.trimmed()),
      vehicule(vehicule.trimmed().toUpper()), zone(zone), adrDepart(adrDepart.trimmed()),
      adrLivraison(adrLivraison.trimmed()), statut(statut),
      dateDepart(dateDepart), dateArrivee(dateArrivee)
{
}

// Statut de la commande qui découle du statut de sa livraison
QString Livraison::statutCommandePour(const QString &s)
{
    if (s == "Planifiée") return "En préparation";
    if (s == "En cours" || s == "Retardée") return "Expédiée";
    if (s == "Livrée") return "Livrée";
    return "En attente";                                   // Échouée : la commande est à relivrer
}

// ---------- CONTRÔLE DE SAISIE ----------
QString Livraison::verifier(bool creation) const
{
    // Immatriculation tunisienne : « 123 TUN 4567 » ou « RS 123456 »
    static const QRegularExpression reImmat("^(\\d{1,3}\\s?TUN\\s?\\d{1,4}|RS\\s?\\d{1,6})$");

    if (idEmploye <= 0)
        return "Choisissez un livreur (employé au poste « " + POSTE_LIVREUR + " » dans Personnel).";
    if (idCommande <= 0)
        return "Choisissez une commande à livrer.";
    if (vehicule.isEmpty())
        return "Saisissez l'immatriculation du véhicule.";
    if (!reImmat.match(vehicule).hasMatch())
        return "Immatriculation invalide : format attendu « 123 TUN 4567 » ou « RS 123456 ».";
    if (adrDepart.isEmpty() || adrDepart.size() > 200)
        return "Saisissez l'adresse de départ (200 caractères maximum).";
    if (adrLivraison.isEmpty() || adrLivraison.size() > 200)
        return "Saisissez l'adresse de livraison (200 caractères maximum).";
    if (!STATUTS.contains(statut))
        return "Statut de livraison inconnu.";
    if (!dateDepart.isValid() || !dateArrivee.isValid() || dateArrivee <= dateDepart)
        return "L'heure de livraison prévue doit être postérieure au départ.";
    if (dateDepart.secsTo(dateArrivee) > 24 * 3600)
        return "Une livraison ne peut pas durer plus de 24 heures.";
    if (creation && statut == "Planifiée" && dateDepart < QDateTime::currentDateTime().addSecs(-300))
        return "Le départ d'une nouvelle livraison planifiée ne peut pas être dans le passé.";
    if (creation && statut == "Livrée")
        return "Une nouvelle livraison ne peut pas être créée directement au statut « Livrée ».";
    return QString();
}

// Un livreur ne peut pas avoir deux livraisons actives qui se chevauchent
bool Livraison::livreurOccupe()
{
    if (statut == "Livrée" || statut == "Échouée") return false;
    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM LIVRAISON WHERE ID_EMPLOYE = :e AND ID_LIVRAISON <> :id "
              "AND STATUT IN ('Planifiée', 'En cours', 'Retardée') "
              "AND DATE_DEPART_PREVUE < :fin AND DATE_LIVRAISON_PREVUE > :debut");
    q.bindValue(":e", idEmploye);
    q.bindValue(":id", id);
    q.bindValue(":fin", dateArrivee);
    q.bindValue(":debut", dateDepart);
    return q.exec() && q.next() && q.value(0).toInt() > 0;
}

// Une commande n'a qu'une seule livraison « vivante » (les livraisons échouées ne comptent pas)
bool Livraison::commandeDejaPlanifiee()
{
    if (statut == "Échouée") return false;
    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM LIVRAISON "
              "WHERE ID_COMMANDE = :c AND ID_LIVRAISON <> :id AND STATUT <> 'Échouée'");
    q.bindValue(":c", idCommande);
    q.bindValue(":id", id);
    return q.exec() && q.next() && q.value(0).toInt() > 0;
}

// ---------- CREATE / UPDATE (transaction : LIVRAISON + COMMANDE + HISTORIQUE) ----------
bool Livraison::enregistrer(bool creation)
{
    erreurSql.clear();
    if (livreurOccupe()) {
        erreurSql = livreur + " a déjà une livraison active sur ce créneau.";
        return false;
    }
    if (commandeDejaPlanifiee()) {
        erreurSql = QString("La commande n° %1 a déjà une livraison en cours.").arg(idCommande);
        return false;
    }
    // Limitation des heures de travail (risque d'accident) : 6 h de conduite max par jour
    if (statut == "Planifiée" || statut == "En cours" || statut == "Retardée") {
        const int deja = minutesTravailJour(idEmploye, dateDepart.date(), id);
        const int duree = int(dateDepart.secsTo(dateArrivee) / 60);
        if (deja + duree > MAX_MINUTES_TRAVAIL_JOUR) {
            erreurSql = QString("%1 dépasserait %2 h de travail le %3 (%4 déjà planifiées + %5 pour cette "
                                "livraison).")
                            .arg(livreur).arg(MAX_MINUTES_TRAVAIL_JOUR / 60)
                            .arg(dateDepart.date().toString("dd/MM/yyyy"))
                            .arg(QString("%1h%2").arg(deja / 60).arg(deja % 60, 2, 10, QChar('0')))
                            .arg(QString("%1h%2").arg(duree / 60).arg(duree % 60, 2, 10, QChar('0')));
            return false;
        }
    }

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.transaction()) {
        erreurSql = "Transaction impossible : " + db.lastError().text();
        return false;
    }
    QSqlQuery q;

    int ancienneCommande = 0;
    QString ancienStatut;
    if (creation) {
        // Identifiant fourni par la séquence Oracle : unique même si deux postes ajoutent en même temps
        if (!q.exec("SELECT SEQ_LIVRAISON.NEXTVAL FROM DUAL") || !q.next()) {
            id = 0;
            return annuler("Génération de l'identifiant (séquence SEQ_LIVRAISON) : " + q.lastError().text());
        }
        id = q.value(0).toInt();
        q.prepare("INSERT INTO LIVRAISON (ID_LIVRAISON, ID_COMMANDE, ID_EMPLOYE, VEHICULE, "
                  "ZONE_GEOGRAPHIQUE, ADRESSE_DEPART, ADRESSE_LIVRAISON, DATE_DEPART_PREVUE, "
                  "DATE_LIVRAISON_PREVUE, STATUT, DATE_LIVRAISON_REELLE) "
                  "VALUES (:id, :cmd, :emp, :vehicule, :zone, :adrdep, :adrliv, :ddep, :darr, :statut, "
                  "CASE WHEN :st2 = 'Livrée' THEN SYSTIMESTAMP END)");
    } else {
        q.prepare("SELECT ID_COMMANDE, STATUT FROM LIVRAISON WHERE ID_LIVRAISON = :id");
        q.bindValue(":id", id);
        if (q.exec() && q.next()) {
            ancienneCommande = q.value(0).toInt();
            ancienStatut = q.value(1).toString();
        }

        q.prepare("UPDATE LIVRAISON SET ID_COMMANDE = :cmd, ID_EMPLOYE = :emp, "
                  "VEHICULE = :vehicule, ZONE_GEOGRAPHIQUE = :zone, ADRESSE_DEPART = :adrdep, "
                  "ADRESSE_LIVRAISON = :adrliv, DATE_DEPART_PREVUE = :ddep, "
                  "DATE_LIVRAISON_PREVUE = :darr, STATUT = :statut, "
                  "DATE_LIVRAISON_REELLE = CASE WHEN :st2 = 'Livrée' "
                  "THEN NVL(DATE_LIVRAISON_REELLE, SYSTIMESTAMP) END "
                  "WHERE ID_LIVRAISON = :id");
    }
    q.bindValue(":id", id);
    q.bindValue(":cmd", idCommande);
    q.bindValue(":emp", idEmploye);
    q.bindValue(":vehicule", vehicule);
    q.bindValue(":zone", zone);
    q.bindValue(":adrdep", adrDepart);
    q.bindValue(":adrliv", adrLivraison);
    q.bindValue(":ddep", dateDepart);
    q.bindValue(":darr", dateArrivee);
    q.bindValue(":statut", statut);
    q.bindValue(":st2", statut);
    if (!q.exec()) {
        if (creation) id = 0;
        return annuler((creation ? "Ajout de la livraison : " : "Modification de la livraison : ")
                       + q.lastError().text());
    }
    if (!creation && q.numRowsAffected() == 0)
        return annuler("Livraison introuvable.");

    // Changement de commande : l'ancienne n'est plus livrée par cette livraison -> « En attente »
    // (le lien lui-même est la colonne LIVRAISON.ID_COMMANDE, déjà mise à jour ci-dessus)
    if (ancienneCommande > 0 && ancienneCommande != idCommande
        && !Commande::mettreAJourLivraison(ancienneCommande, "En attente", QString()))
        return annuler(QString("Mise à jour de l'ancienne commande n° %1 impossible.").arg(ancienneCommande));

    // La commande suit sa livraison : statut + transporteur assigné (vide si échec)
    if (!Commande::mettreAJourLivraison(idCommande, statutCommandePour(statut),
                                        statut == "Échouée" ? QString() : livreur))
        return annuler("Mise à jour de la commande impossible.");

    // Traçabilité
    if (creation) {
        Livraison::enregistrerHistorique(id, "Création", QString(), statut,
            QString("Commande n° %1, livreur %2, véhicule %3, départ %4")
                .arg(idCommande).arg(livreur, vehicule, dateDepart.toString("dd/MM/yyyy HH:mm")));
    } else if (ancienStatut != statut) {
        Livraison::enregistrerHistorique(id, "Changement de statut", ancienStatut, statut,
            QString("Commande n° %1 -> « %2 »").arg(idCommande).arg(statutCommandePour(statut)));
    } else {
        Livraison::enregistrerHistorique(id, "Modification", ancienStatut, statut,
            QString("Livreur %1, véhicule %2, départ %3, arrivée %4")
                .arg(livreur, vehicule, dateDepart.toString("dd/MM/yyyy HH:mm"),
                     dateArrivee.toString("dd/MM/yyyy HH:mm")));
    }

    if (!db.commit()) {
        if (creation) id = 0;
        return annuler(db.lastError().text());
    }
    return true;
}

// Annule la transaction en cours et mémorise le message (lu par l'interface avec getErreurSql())
bool Livraison::annuler(const QString &message)
{
    erreurSql = message;
    qDebug() << "Livraison :" << message;
    QSqlDatabase::database().rollback();
    return false;
}

bool Livraison::ajouter()  { return enregistrer(true); }
bool Livraison::modifier() { return enregistrer(false); }

// ---------- DELETE ----------
bool Livraison::supprimer(int idLiv)
{
    erreurSql.clear();
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q;

    int idCmd = 0;
    QString st, client;
    q.prepare("SELECT L.ID_COMMANDE, L.STATUT, C.CLIENT FROM LIVRAISON L "
              "LEFT JOIN COMMANDE C ON C.ID_COMMANDE = L.ID_COMMANDE WHERE L.ID_LIVRAISON = :id");
    q.bindValue(":id", idLiv);
    if (!q.exec() || !q.next()) {
        erreurSql = "Livraison introuvable.";
        return false;
    }
    idCmd = q.value(0).toInt();
    st = q.value(1).toString();
    client = q.value(2).toString();

    db.transaction();

    q.prepare("DELETE FROM LIVRAISON WHERE ID_LIVRAISON = :id");
    q.bindValue(":id", idLiv);
    if (!q.exec() || q.numRowsAffected() == 0)
        return annuler("Suppression de la livraison : " + q.lastError().text());

    // Commande non livrée : elle redevient « En attente », sans transporteur
    if (idCmd > 0 && st != "Livrée" && !Commande::mettreAJourLivraison(idCmd, "En attente", QString()))
        return annuler(QString("Mise à jour de la commande n° %1 impossible.").arg(idCmd));

    Livraison::enregistrerHistorique(idLiv, "Suppression", st, QString(),
                                     QString("Commande n° %1 (%2)").arg(idCmd).arg(client));
    if (!db.commit()) return annuler(db.lastError().text());
    return true;
}

// ---------- CHANGEMENT DE STATUT (suivi terrain / alerte ETA) ----------
bool Livraison::changerStatut(int idLiv, const QString &nouveau, const QString &motif, QString *erreur)
{
    QSqlDatabase db = QSqlDatabase::database();
    QSqlQuery q;
    q.prepare("SELECT L.STATUT, L.ID_COMMANDE, TRIM(E.PRENOM || ' ' || E.NOM) FROM LIVRAISON L "
              "LEFT JOIN EMPLOYE E ON E.ID_EMPLOYE = L.ID_EMPLOYE WHERE L.ID_LIVRAISON = :id");
    q.bindValue(":id", idLiv);
    if (!q.exec() || !q.next()) {
        if (erreur) *erreur = "Livraison introuvable.";
        return false;
    }
    const QString ancien = q.value(0).toString();
    const int idCmd = q.value(1).toInt();
    const QString chauffeur = q.value(2).toString();
    if (ancien == nouveau) return true;

    db.transaction();
    q.prepare("UPDATE LIVRAISON SET STATUT = :s, DATE_LIVRAISON_REELLE = CASE WHEN :s2 = 'Livrée' "
              "THEN NVL(DATE_LIVRAISON_REELLE, SYSTIMESTAMP) END WHERE ID_LIVRAISON = :id");
    q.bindValue(":s", nouveau);
    q.bindValue(":s2", nouveau);
    q.bindValue(":id", idLiv);
    bool ok = q.exec();
    if (ok && idCmd > 0)
        ok = Commande::mettreAJourLivraison(idCmd, statutCommandePour(nouveau),
                                            nouveau == "Échouée" ? QString() : chauffeur);
    if (ok)
        Livraison::enregistrerHistorique(idLiv, "Changement de statut", ancien, nouveau, motif);
    if (!ok || !db.commit()) {
        if (erreur) *erreur = q.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

// ---------- RECHERCHE + FILTRES + TRI (métiers basiques 1 et 2) ----------
QSqlQueryModel *Livraison::rechercher(const QString &texte, const QString &statutFiltre,
                                      const QString &zoneFiltre, Tri tri)
{
    const QString t = texte.trimmed();
    const bool filtreStatut = !statutFiltre.isEmpty() && STATUTS.contains(statutFiltre);
    const bool filtreZone = !zoneFiltre.isEmpty() && !zoneFiltre.startsWith("Toutes");

    QStringList conditions;
    if (!t.isEmpty())
        conditions << "(LOWER(E.PRENOM || ' ' || E.NOM) LIKE :t1 "
                      "OR LOWER(L.ZONE_GEOGRAPHIQUE) LIKE :t3 OR LOWER(C.CLIENT) LIKE :t4 "
                      "OR LOWER(L.VEHICULE) LIKE :t5 OR TO_CHAR(L.ID_LIVRAISON) = :t6)";
    if (filtreStatut)
        conditions << "L.STATUT = :statut";
    if (filtreZone)
        conditions << "L.ZONE_GEOGRAPHIQUE = :zone";

    QString sql = SELECT_BASE;
    if (!conditions.isEmpty())
        sql += " WHERE " + conditions.join(" AND ");
    switch (tri) {
    case TriDepartRecent: sql += " ORDER BY L.DATE_DEPART_PREVUE DESC, L.ID_LIVRAISON"; break;
    case TriDepartAncien: sql += " ORDER BY L.DATE_DEPART_PREVUE ASC, L.ID_LIVRAISON"; break;
    case TriStatut:       sql += " ORDER BY " + ORDRE_STATUT + ", L.DATE_DEPART_PREVUE"; break;
    case TriLivreur:      sql += " ORDER BY 4, L.DATE_DEPART_PREVUE"; break;
    default:              sql += " ORDER BY L.ID_LIVRAISON"; break;
    }

    QSqlQuery query;
    query.prepare(sql);
    if (!t.isEmpty()) {
        const QString motif = "%" + t.toLower() + "%";
        query.bindValue(":t1", motif);
        query.bindValue(":t3", motif);
        query.bindValue(":t4", motif);
        query.bindValue(":t5", motif);
        query.bindValue(":t6", t);
    }
    if (filtreStatut) query.bindValue(":statut", statutFiltre);
    if (filtreZone) query.bindValue(":zone", zoneFiltre);

    if (!query.exec())
        qDebug() << "Livraison::rechercher :" << query.lastError().text();
    return creerModele(query);
}

// ---------- STATISTIQUES (métier basique 4) ----------
StatsLivraison Livraison::statistiques()
{
    StatsLivraison s;
    QSqlQuery q;

    QHash<QString, int> parStatut;
    if (q.exec("SELECT STATUT, COUNT(*) FROM LIVRAISON GROUP BY STATUT"))
        while (q.next()) {
            parStatut[q.value(0).toString()] = q.value(1).toInt();
            s.total += q.value(1).toInt();
        }
    for (const QString &st : STATUTS)
        s.parStatut.append({st, parStatut.value(st)});

    if (q.exec("SELECT NVL(TRIM(E.PRENOM || ' ' || E.NOM), 'Livreur supprimé'), COUNT(*), "
               "SUM(CASE WHEN L.STATUT = 'Livrée' THEN 1 ELSE 0 END), "
               "SUM(CASE WHEN L.STATUT = 'Retardée' OR (L.STATUT = 'Livrée' "
               "AND L.DATE_LIVRAISON_REELLE > L.DATE_LIVRAISON_PREVUE) THEN 1 ELSE 0 END) "
               "FROM LIVRAISON L LEFT JOIN EMPLOYE E ON E.ID_EMPLOYE = L.ID_EMPLOYE "
               "GROUP BY NVL(TRIM(E.PRENOM || ' ' || E.NOM), 'Livreur supprimé') ORDER BY 2 DESC, 1"))
        while (q.next())
            s.parLivreur.append({q.value(0).toString(), q.value(1).toInt(), q.value(2).toInt(), q.value(3).toInt()});

    // Délais : CAST en DATE -> la différence est un nombre de jours
    if (q.exec(QString("SELECT COUNT(*), "
               "SUM(CASE WHEN L.DATE_LIVRAISON_REELLE <= L.DATE_LIVRAISON_PREVUE THEN 1 ELSE 0 END), "
               "SUM(CASE WHEN (CAST(L.DATE_LIVRAISON_REELLE AS DATE) - CAST(C.DATE_COMMANDE AS DATE)) * 24 <= %1 "
               "THEN 1 ELSE 0 END), "
               "AVG((CAST(L.DATE_LIVRAISON_REELLE AS DATE) - CAST(C.DATE_COMMANDE AS DATE)) * 24), "
               "AVG(CASE WHEN L.DATE_LIVRAISON_REELLE >= L.DATE_DEPART_PREVUE THEN "
               "(CAST(L.DATE_LIVRAISON_REELLE AS DATE) - CAST(L.DATE_DEPART_PREVUE AS DATE)) * 1440 END) "
               "FROM LIVRAISON L LEFT JOIN COMMANDE C ON C.ID_COMMANDE = L.ID_COMMANDE "
               "WHERE L.STATUT = 'Livrée' AND L.DATE_LIVRAISON_REELLE IS NOT NULL").arg(DELAI_CIBLE_HEURES))
        && q.next()) {
        s.livrees = q.value(0).toInt();
        s.livreesALHeure = q.value(1).toInt();
        s.livreesDansCible = q.value(2).toInt();
        if (!q.value(3).isNull()) s.delaiMoyenHeures = q.value(3).toDouble();
        if (!q.value(4).isNull()) s.dureeMoyenneMinutes = q.value(4).toDouble();
    } else {
        qDebug() << "Livraison::statistiques" << q.lastError().text();
    }
    return s;
}

int Livraison::nombreEnRetard()
{
    QSqlQuery q;
    if (q.exec("SELECT COUNT(*) FROM LIVRAISON WHERE STATUT IN ('Planifiée', 'En cours', 'Retardée') "
               "AND DATE_LIVRAISON_PREVUE < SYSTIMESTAMP") && q.next())
        return q.value(0).toInt();
    return 0;
}

// ---------- TOURNÉE D'UN LIVREUR (métiers innovants) ----------
QVector<Etape> Livraison::tournee(int idEmploye, const QDate &jour)
{
    QVector<Etape> etapes;
    QSqlQuery q;
    q.prepare("SELECT L.ID_LIVRAISON, L.ID_COMMANDE, C.CLIENT, L.ADRESSE_LIVRAISON, L.ZONE_GEOGRAPHIQUE, "
              "L.STATUT, L.DATE_DEPART_PREVUE, L.DATE_LIVRAISON_PREVUE, L.DATE_LIVRAISON_REELLE "
              "FROM LIVRAISON L LEFT JOIN COMMANDE C ON C.ID_COMMANDE = L.ID_COMMANDE "
              "WHERE L.ID_EMPLOYE = :e AND L.DATE_DEPART_PREVUE >= :debut AND L.DATE_DEPART_PREVUE < :fin "
              "ORDER BY L.ORDRE_TOURNEE NULLS LAST, L.DATE_DEPART_PREVUE, L.ID_LIVRAISON");
    q.bindValue(":e", idEmploye);
    q.bindValue(":debut", QDateTime(jour, QTime(0, 0)));
    q.bindValue(":fin", QDateTime(jour.addDays(1), QTime(0, 0)));
    if (!q.exec()) {
        qDebug() << "Livraison::tournee" << q.lastError().text();
        return etapes;
    }
    while (q.next()) {
        Etape e;
        e.idLivraison = q.value(0).toInt();
        e.idCommande = q.value(1).toInt();
        e.client = q.value(2).toString();
        e.adresse = q.value(3).toString();
        e.zone = q.value(4).toString();
        e.statut = q.value(5).toString();
        e.departPrevu = q.value(6).toDateTime();
        e.arriveePrevue = q.value(7).toDateTime();
        e.livreeLe = q.value(8).toDateTime();
        e.point = Livraison::localiser(e.adresse, e.zone);
        etapes.append(e);
    }
    return etapes;
}

bool Livraison::enregistrerItineraire(const QVector<Etape> &ordre, double km, QString *erreur)
{
    QStringList noms = {Livraison::depot().nom};
    for (const Etape &e : ordre) noms << e.point.nom;
    const QString trajet = noms.join(" → ") + QString(" (%1 km)").arg(km, 0, 'f', 1);

    QSqlDatabase db = QSqlDatabase::database();
    db.transaction();
    QSqlQuery q;
    for (int i = 0; i < ordre.size(); ++i) {
        q.prepare("UPDATE LIVRAISON SET ORDRE_TOURNEE = :o, ITINERAIRE = :it WHERE ID_LIVRAISON = :id");
        q.bindValue(":o", i + 1);
        q.bindValue(":it", QString("Étape %1/%2 — %3").arg(i + 1).arg(ordre.size()).arg(trajet).left(500));
        q.bindValue(":id", ordre[i].idLivraison);
        if (!q.exec()) {
            if (erreur) *erreur = q.lastError().text();
            db.rollback();
            return false;
        }
        Livraison::enregistrerHistorique(ordre[i].idLivraison, "Itinéraire optimisé", QString(), QString(),
                                         QString("Étape %1/%2 : %3").arg(i + 1).arg(ordre.size()).arg(trajet));
    }
    if (!db.commit()) {
        if (erreur) *erreur = db.lastError().text();
        db.rollback();
        return false;
    }
    return true;
}

// ---------- Données venant du module Personnel ----------
QList<ChoixListe> Livraison::listeLivreurs()
{
    QList<ChoixListe> l;
    QSqlQuery q;
    // extra = « téléphone - zone » : affiché à côté du nom dans la liste déroulante des livreurs
    q.prepare("SELECT ID_EMPLOYE, PRENOM || ' ' || NOM, "
              "       TELEPHONE || ' - ' || NVL(ZONE_LIVREUR, 'sans zone') FROM EMPLOYE "
              "WHERE LOWER(TRIM(POSTE)) = LOWER(:poste) AND STATUT = 'Actif' ORDER BY NOM, PRENOM");
    q.bindValue(":poste", POSTE_LIVREUR);
    if (!q.exec()) qDebug() << "listeLivreurs :" << q.lastError().text();
    while (q.next())
        l.append({q.value(0).toInt(), q.value(1).toString(), q.value(2).toString()});
    return l;
}

// ---------- Données venant du module Commandes ----------
// Commandes ni livrées ni annulées, sans livraison active (une livraison échouée libère
// la commande pour une nouvelle tentative), + celle de la livraison en cours d'édition.
QList<ChoixListe> Livraison::listeCommandes(int idCommandeEnCours)
{
    QList<ChoixListe> l;
    QSqlQuery q;
    q.prepare("SELECT C.ID_COMMANDE, C.CLIENT, C.ADRESSE_LIVRAISON FROM COMMANDE C "
              "WHERE (C.STATUT NOT IN ('Livrée', 'Annulée') "
              "       AND NOT EXISTS (SELECT 1 FROM LIVRAISON L "
              "                       WHERE L.ID_COMMANDE = C.ID_COMMANDE AND L.STATUT <> 'Échouée')) "
              "   OR C.ID_COMMANDE = :enCours "
              "ORDER BY C.ID_COMMANDE");
    q.bindValue(":enCours", idCommandeEnCours);
    if (!q.exec()) qDebug() << "listeCommandes :" << q.lastError().text();
    while (q.next())
        l.append({q.value(0).toInt(),
                  QString("n° %1 — %2").arg(q.value(0).toString(), q.value(1).toString()),
                  q.value(2).toString()});
    return l;
}

// ---------- ATTRIBUTION AUTOMATIQUE DU LIVREUR (répartition de charge) ----------
// Durée d'une livraison en minutes (CAST en DATE -> la différence est un nombre de jours)
static const QString DUREE_MIN =
    "ROUND((CAST(L.DATE_LIVRAISON_PREVUE AS DATE) - CAST(L.DATE_DEPART_PREVUE AS DATE)) * 1440)";

int Livraison::minutesTravailJour(int idEmp, const QDate &jour, int idLivraisonExclue)
{
    QSqlQuery q;
    q.prepare("SELECT NVL(SUM(" + DUREE_MIN + "), 0) FROM LIVRAISON L "
              "WHERE L.ID_EMPLOYE = :e AND L.ID_LIVRAISON <> :id AND L.STATUT <> 'Échouée' "
              "AND L.DATE_DEPART_PREVUE >= :debut AND L.DATE_DEPART_PREVUE < :fin");
    q.bindValue(":e", idEmp);
    q.bindValue(":id", idLivraisonExclue);
    q.bindValue(":debut", QDateTime(jour, QTime(0, 0)));
    q.bindValue(":fin", QDateTime(jour.addDays(1), QTime(0, 0)));
    if (!q.exec() || !q.next()) {
        qDebug() << "Livraison::minutesTravailJour" << q.lastError().text();
        return 0;
    }
    return q.value(0).toInt();
}

// Règles (dans l'ordre du cahier) :
//  1. disponible  : employé « Livreur », statut Actif, aucune livraison active qui chevauche le créneau
//  2. même zone   : EMPLOYE.ZONE_LIVREUR = zone de la livraison
//                   (si la zone du livreur n'est pas renseignée : il a déjà livré dans cette zone)
//  3. 6 h max     : minutes déjà planifiées ce jour-là + durée de la nouvelle livraison <= 360 (HAVING)
//  4. charge      : le moins de livraisons en cours (COUNT ... GROUP BY ... ORDER BY), puis le moins
//                   d'heures dans la journée, puis le plus petit identifiant (résultat stable)
AttributionLivreur Livraison::attribuerLivreur(const QString &zone, const QDateTime &depart,
                                               const QDateTime &arrivee, QString *erreur)
{
    AttributionLivreur a;
    const QString minutesDuJour =
        "NVL(SUM(CASE WHEN L.DATE_DEPART_PREVUE >= %1 AND L.DATE_DEPART_PREVUE < %2 THEN "
        + DUREE_MIN + " END), 0)";

    QSqlQuery q;
    q.prepare(
        "SELECT E.ID_EMPLOYE, E.PRENOM || ' ' || E.NOM AS LIVREUR, "
        "       COUNT(CASE WHEN L.STATUT IN ('Planifiée', 'En cours', 'Retardée') THEN 1 END) AS NB_EN_COURS, "
        "       " + minutesDuJour.arg(":jour1", ":lendemain1") + " AS MINUTES_JOUR "
        "FROM EMPLOYE E "
        "LEFT JOIN LIVRAISON L ON L.ID_EMPLOYE = E.ID_EMPLOYE AND L.STATUT <> 'Échouée' "
        "WHERE LOWER(TRIM(E.POSTE)) = LOWER(:poste) AND E.STATUT = 'Actif' "
        "  AND (E.ZONE_LIVREUR = :zone1 "
        "       OR (E.ZONE_LIVREUR IS NULL AND EXISTS (SELECT 1 FROM LIVRAISON Z "
        "            WHERE Z.ID_EMPLOYE = E.ID_EMPLOYE AND Z.ZONE_GEOGRAPHIQUE = :zone2))) "
        "  AND NOT EXISTS (SELECT 1 FROM LIVRAISON O WHERE O.ID_EMPLOYE = E.ID_EMPLOYE "
        "       AND O.STATUT IN ('Planifiée', 'En cours', 'Retardée') "
        "       AND O.DATE_DEPART_PREVUE < :fin AND O.DATE_LIVRAISON_PREVUE > :debut) "
        "GROUP BY E.ID_EMPLOYE, E.PRENOM, E.NOM "
        "HAVING " + minutesDuJour.arg(":jour2", ":lendemain2") + " + :duree <= :max "
        "ORDER BY NB_EN_COURS ASC, MINUTES_JOUR ASC, E.ID_EMPLOYE ASC");

    const QDateTime jour(depart.date(), QTime(0, 0)), lendemain = jour.addDays(1);
    q.bindValue(":jour1", jour);
    q.bindValue(":lendemain1", lendemain);
    q.bindValue(":poste", POSTE_LIVREUR);
    q.bindValue(":zone1", zone);
    q.bindValue(":zone2", zone);
    q.bindValue(":fin", arrivee);
    q.bindValue(":debut", depart);
    q.bindValue(":jour2", jour);
    q.bindValue(":lendemain2", lendemain);
    q.bindValue(":duree", int(depart.secsTo(arrivee) / 60));
    q.bindValue(":max", MAX_MINUTES_TRAVAIL_JOUR);

    if (!q.exec()) {
        if (erreur) *erreur = "Attribution automatique impossible : " + q.lastError().text();
        qDebug() << "Livraison::attribuerLivreur" << q.lastError().text();
        return a;
    }
    if (q.next()) {                                    // 1re ligne = livreur le moins chargé
        a.idEmploye = q.value(0).toInt();
        a.nom = q.value(1).toString();
        a.enCours = q.value(2).toInt();
        a.minutesJour = q.value(3).toInt();
    } else if (erreur) {
        *erreur = QString("Aucun livreur ne remplit toutes les conditions pour la zone « %1 » "
                          "le %2 :\n• employé au poste « %3 », statut Actif, affecté à cette zone ;\n"
                          "• libre sur le créneau %4 – %5 ;\n"
                          "• au plus %6 h de travail ce jour-là, cette livraison comprise.")
                      .arg(zone, depart.date().toString("dd/MM/yyyy"), POSTE_LIVREUR,
                           depart.toString("HH:mm"), arrivee.toString("HH:mm"))
                      .arg(MAX_MINUTES_TRAVAIL_JOUR / 60);
    }
    return a;
}

// ==========================================================================
// 2. Traçabilité
// ==========================================================================

// Attribut statique : partagé par toute l'application (une seule vérification au démarrage)
bool Livraison::m_historiqueDisponible = false;

bool Livraison::existe(const QString &sql, const QString &nom)
{
    QSqlQuery q;
    q.prepare(sql);
    q.bindValue(":n", nom);
    return q.exec() && q.next() && q.value(0).toInt() > 0;
}

// Vérifie (sans rien créer) que les objets SQL du module existent.
// Le schéma est défini UNIQUEMENT par les scripts sql/ : l'application ne fait que du DML.
bool Livraison::verifierSchema(QString *erreur)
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

    m_historiqueDisponible = !manquants.contains("table HISTORIQUE_LIVRAISON")
                   && !manquants.contains("séquence SEQ_HISTORIQUE_LIVRAISON");
    if (!manquants.isEmpty() && erreur)
        *erreur = "Objets absents : " + manquants.join(", ") + ". Exécutez sql/09_correction_livraison.sql.";
    return manquants.isEmpty();
}

bool Livraison::historiqueDisponible()
{
    return m_historiqueDisponible;
}

bool Livraison::enregistrerHistorique(int idLivraison, const QString &action, const QString &ancienStatut,
                                      const QString &nouveauStatut, const QString &details)
{
    if (!m_historiqueDisponible) return true;          // traçabilité indisponible : on ne bloque pas le métier
    QSqlQuery q;
    q.prepare("INSERT INTO HISTORIQUE_LIVRAISON (ID_HISTORIQUE, ID_LIVRAISON, UTILISATEUR, ACTION, "
              "ANCIEN_STATUT, NOUVEAU_STATUT, DETAILS) "
              "VALUES (SEQ_HISTORIQUE_LIVRAISON.NEXTVAL, :id, :u, :a, :ancien, :nouveau, :d)");
    q.bindValue(":id", idLivraison);
    q.bindValue(":u", Employe::utilisateur());
    q.bindValue(":a", action);
    q.bindValue(":ancien", ancienStatut.isEmpty() ? QVariant() : QVariant(ancienStatut));
    q.bindValue(":nouveau", nouveauStatut.isEmpty() ? QVariant() : QVariant(nouveauStatut));
    q.bindValue(":d", details.left(400));
    if (!q.exec()) {
        qDebug() << "Livraison::enregistrerHistorique" << q.lastError().text();
        return false;
    }
    return true;
}

QSqlQueryModel *Livraison::afficherHistorique(int idLivraison, const QString &texte)
{
    QSqlQueryModel *model = new QSqlQueryModel();
    if (!m_historiqueDisponible) return model;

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
    if (!q.exec()) qDebug() << "Livraison::afficherHistorique" << q.lastError().text();
    model->setQuery(std::move(q));
    while (model->canFetchMore()) model->fetchMore();

    const QStringList titres = {"Date", "Livraison", "Action", "Ancien statut", "Nouveau statut",
                                "Utilisateur", "Détails"};
    for (int i = 0; i < titres.size(); ++i)
        model->setHeaderData(i, Qt::Horizontal, titres[i]);
    return model;
}

// ==========================================================================
// 3. Itinéraires et heure d'arrivée estimée (ETA)
// ==========================================================================

namespace {

struct Lieu { const char *nom; double lat, lon; };

// Coordonnées approximatives (centre de la localité)
const Lieu LIEUX[] = {
    {"Lac 2", 36.8460, 10.2720},       {"Lac 1", 36.8330, 10.2330},
    {"Tunis Centre", 36.8008, 10.1800}, {"Tunis Nord", 36.8450, 10.2000},
    {"Belvédère", 36.8170, 10.1720},    {"Menzah", 36.8400, 10.1700},
    {"Ennasr", 36.8590, 10.1650},       {"Bardo", 36.8092, 10.1406},
    {"Ariana", 36.8625, 10.1956},       {"Soukra", 36.8740, 10.2490},
    {"Raoued", 36.9300, 10.1800},       {"La Marsa", 36.8782, 10.3247},
    {"Marsa", 36.8782, 10.3247},        {"Carthage", 36.8528, 10.3233},
    {"La Goulette", 36.8181, 10.3050},  {"Kram", 36.8333, 10.3167},
    {"Ben Arous", 36.7531, 10.2189},    {"Mégrine", 36.7686, 10.2339},
    {"Ezzahra", 36.7439, 10.3083},      {"Hammam Lif", 36.7300, 10.3400},
    {"Mornag", 36.6800, 10.2900},       {"Manouba", 36.8101, 10.0956},
    {"Nabeul", 36.4561, 10.7376},       {"Bizerte", 37.2744, 9.8739},
    {"Sousse", 35.8256, 10.6084},       {"Monastir", 35.7643, 10.8113},
    {"Sfax", 34.7406, 10.7603},         {"Tunis", 36.8008, 10.1800},
};

QString normaliser(const QString &s)
{
    QString d = s.normalized(QString::NormalizationForm_D).toLower();
    QString r;
    r.reserve(d.size());
    for (const QChar c : d)
        if (c.category() != QChar::Mark_NonSpacing)
            r += c;
    return r;
}

const PointGeo *chercher(const QString &texte)
{
    static QVector<PointGeo> lieux;
    if (lieux.isEmpty()) {
        for (const Lieu &l : LIEUX)
            lieux.append({QString::fromUtf8(l.nom), l.lat, l.lon});
        // les noms les plus longs d'abord : « Lac 2 » avant « Tunis », « La Marsa » avant « Marsa »
        std::stable_sort(lieux.begin(), lieux.end(),
                         [](const PointGeo &a, const PointGeo &b) { return a.nom.size() > b.nom.size(); });
    }
    const QString t = normaliser(texte);
    if (t.isEmpty()) return nullptr;
    for (const PointGeo &p : lieux)
        if (t.contains(normaliser(p.nom)))
            return &p;
    return nullptr;
}

} // namespace

// ---------- Référentiel géographique ----------
PointGeo Livraison::depot()
{
    return {QStringLiteral("Dépôt WaterFlow"), 36.7435, 10.2320};   // zone industrielle Ben Arous
}

QStringList Livraison::zones()
{
    return {"Tunis Centre", "Tunis Nord", "Ariana", "La Marsa", "Ben Arous", "Manouba",
            "Nabeul", "Bizerte", "Sousse", "Sfax"};
}

PointGeo Livraison::localiser(const QString &adresse, const QString &zone)
{
    if (const PointGeo *p = chercher(adresse)) return *p;
    if (const PointGeo *p = chercher(zone)) return *p;
    return depot();
}

double Livraison::distanceKm(const PointGeo &a, const PointGeo &b)
{
    // Haversine (vol d'oiseau) x 1.3 : coefficient moyen de détour routier
    constexpr double R = 6371.0;
    const double dLat = qDegreesToRadians(b.lat - a.lat);
    const double dLon = qDegreesToRadians(b.lon - a.lon);
    const double h = qSin(dLat / 2) * qSin(dLat / 2)
                     + qCos(qDegreesToRadians(a.lat)) * qCos(qDegreesToRadians(b.lat))
                       * qSin(dLon / 2) * qSin(dLon / 2);
    return 2 * R * qAsin(qMin(1.0, qSqrt(h))) * 1.3;
}

// ---------- Tournée la plus courte et ETA ----------
double Livraison::longueurItineraire(const PointGeo &depart, const QVector<PointGeo> &pts, const QVector<int> &ordre)
{
    double total = 0.0;
    PointGeo courant = depart;
    for (int i : ordre) {
        total += Livraison::distanceKm(courant, pts[i]);
        courant = pts[i];
    }
    return total;
}

QVector<int> Livraison::optimiserItineraire(const PointGeo &depart, const QVector<PointGeo> &pts,
                                  const QVector<QDateTime> &echeances, const QDateTime &heureDepart)
{
    const int n = pts.size();
    QVector<int> ordre(n);
    std::iota(ordre.begin(), ordre.end(), 0);
    if (n <= 1) return ordre;

    const bool avecEcheances = echeances.size() == n && heureDepart.isValid();
    // Coût d'un ordre de passage : distance, + pénalité de retard si les échéances sont connues
    auto cout = [&](const QVector<int> &o) {
        double km = 0.0, retardMin = 0.0, minutes = 0.0;
        PointGeo courant = depart;
        for (int i : o) {
            const double d = Livraison::distanceKm(courant, pts[i]);
            km += d;
            minutes += d / VITESSE_MOYENNE_KMH * 60.0;
            if (avecEcheances && echeances[i].isValid()) {
                const double ecart = heureDepart.secsTo(echeances[i]) / 60.0;
                if (minutes > ecart) retardMin += minutes - ecart;
            }
            minutes += DUREE_ARRET_MIN;
            courant = pts[i];
        }
        return km + KM_PAR_MINUTE_DE_RETARD * retardMin;
    };

    // Petite tournée : on essaie toutes les permutations -> solution exacte
    if (n <= 8) {
        QVector<int> essai = ordre, meilleur = ordre;
        double best = std::numeric_limits<double>::max();
        do {
            const double c = cout(essai);
            if (c < best - 1e-9) { best = c; meilleur = essai; }
        } while (std::next_permutation(essai.begin(), essai.end()));
        return meilleur;
    }

    // Grande tournée : plus proche voisin...
    QVector<bool> vu(n, false);
    PointGeo courant = depart;
    for (int k = 0; k < n; ++k) {
        int choix = -1;
        double dmin = std::numeric_limits<double>::max();
        for (int i = 0; i < n; ++i) {
            if (vu[i]) continue;
            const double d = Livraison::distanceKm(courant, pts[i]);
            if (d < dmin) { dmin = d; choix = i; }
        }
        vu[choix] = true;
        ordre[k] = choix;
        courant = pts[choix];
    }
    // ... puis amélioration 2-opt (inversion de segments tant que le coût baisse)
    double coutActuel = cout(ordre);
    bool ameliore = true;
    while (ameliore) {
        ameliore = false;
        for (int i = 0; i < n - 1; ++i)
            for (int j = i + 1; j < n; ++j) {
                QVector<int> candidat = ordre;
                std::reverse(candidat.begin() + i, candidat.begin() + j + 1);
                const double c = cout(candidat);
                if (c < coutActuel - 1e-9) {
                    ordre = candidat;
                    coutActuel = c;
                    ameliore = true;
                }
            }
    }
    return ordre;
}

void Livraison::calculerEta(QVector<Etape> &etapes, const PointGeo &depart, const QDateTime &maintenant)
{
    if (etapes.isEmpty()) return;

    // Début de tournée = premier départ prévu
    QDateTime curseur = etapes.first().departPrevu;
    for (const Etape &e : etapes)
        if (e.departPrevu.isValid() && (!curseur.isValid() || e.departPrevu < curseur))
            curseur = e.departPrevu;
    if (!curseur.isValid()) curseur = maintenant;

    PointGeo position = depart;
    for (Etape &e : etapes) {
        e.kmDepuisPrecedent = Livraison::distanceKm(position, e.point);

        if (e.statut == "Livrée" && e.livreeLe.isValid()) {
            // Avancement réel : la tournée repart de ce client, à l'heure réelle
            e.eta = e.livreeLe;
            curseur = e.livreeLe.addSecs(DUREE_ARRET_MIN * 60);
        } else if (e.statut == "Échouée") {
            e.eta = QDateTime();                      // arrêt abandonné : pas d'ETA
            continue;                                 // le camion ne s'y est pas arrêté
        } else {
            if (curseur < maintenant) curseur = maintenant;   // on ne remonte pas le temps
            const qint64 trajetSec = qRound64(e.kmDepuisPrecedent / VITESSE_MOYENNE_KMH * 3600.0);
            e.eta = curseur.addSecs(trajetSec);
            curseur = e.eta.addSecs(DUREE_ARRET_MIN * 60);
        }
        e.retardMinutes = (e.eta.isValid() && e.arriveePrevue.isValid())
                              ? int(e.arriveePrevue.secsTo(e.eta) / 60) : 0;
        position = e.point;
    }
}

// ==========================================================================
// 4. Badge RFID du livreur
// ==========================================================================

namespace {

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

// Livreurs actifs, badgés aujourd'hui, sans livraison en cours maintenant
const char *const kDisponibles =
    " FROM EMPLOYE E"
    " WHERE LOWER(TRIM(E.POSTE)) = 'livreur' AND E.STATUT = 'Actif'"
    "   AND EXISTS (SELECT 1 FROM POINTAGE_RFID P WHERE P.ID_EMPLOYE = E.ID_EMPLOYE"
    "               AND P.DATE_SCAN >= TRUNC(SYSDATE))"
    "   AND NOT EXISTS (SELECT 1 FROM LIVRAISON L WHERE L.ID_EMPLOYE = E.ID_EMPLOYE"
    "       AND (L.STATUT = 'En cours' OR (L.STATUT IN ('Planifiée', 'Retardée')"
    "            AND L.DATE_DEPART_PREVUE <= SYSTIMESTAMP AND L.DATE_LIVRAISON_PREVUE >= SYSTIMESTAMP)))";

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
// Vérifie (sans rien créer) la colonne EMPLOYE.CARTE_RFID et la table POINTAGE_RFID
bool Livraison::verifierSchemaBadge(QString *erreur)
{
    QStringList manquants;
    if (!existe("SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'EMPLOYE' AND COLUMN_NAME = :n",
                "CARTE_RFID"))
        manquants << "colonne EMPLOYE.CARTE_RFID";
    if (!existe("SELECT COUNT(*) FROM USER_TABLES WHERE TABLE_NAME = :n", "POINTAGE_RFID"))
        manquants << "table POINTAGE_RFID";
    if (!existe("SELECT COUNT(*) FROM USER_SEQUENCES WHERE SEQUENCE_NAME = :n", "SEQ_POINTAGE_RFID"))
        manquants << "séquence SEQ_POINTAGE_RFID";
    if (!manquants.isEmpty() && erreur)
        *erreur = "Objets absents : " + manquants.join(", ");
    return manquants.isEmpty();
}

QString Livraison::normaliserUid(const QString &uid)
{
    QString r = uid.toUpper();
    r.remove(QRegularExpression("[^0-9A-F]"));
    return r.left(20);
}

// ------------------------------------------------------------------------------ Scan d'une carte
ResultatBadge Livraison::scannerBadge(const QString &uidBrut)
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
bool Livraison::associerBadge(int idEmploye, const QString &uidBrut, QString *erreur)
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

bool Livraison::retirerCarte(int idEmploye)
{
    QSqlQuery q;
    q.prepare("UPDATE EMPLOYE SET CARTE_RFID = NULL WHERE ID_EMPLOYE = :id");
    q.bindValue(":id", idEmploye);
    return q.exec();
}

QList<ChoixListe> Livraison::livreursBadge()
{
    QList<ChoixListe> liste;
    QSqlQuery q("SELECT ID_EMPLOYE, PRENOM || ' ' || NOM, NVL(CARTE_RFID, '') FROM EMPLOYE "
                "WHERE LOWER(TRIM(POSTE)) = 'livreur' ORDER BY NOM, PRENOM");
    while (q.next())
        liste.append({q.value(0).toInt(), q.value(1).toString(), q.value(2).toString()});
    return liste;
}

// ------------------------------------------------------------------------------ Listes affichées
QSqlQueryModel *Livraison::livreursDisponibles()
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

int Livraison::nombreDisponibles()
{
    QSqlQuery q(QString("SELECT COUNT(*)") + kDisponibles);
    return q.next() ? q.value(0).toInt() : 0;
}

QSqlQueryModel *Livraison::journalBadge()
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

// ==========================================================================
// 5. Arduino : liaison série (lecteur RC522 + barrière)
// ==========================================================================

QStringList Livraison::portsDisponibles()
{
    QStringList noms;
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &p : ports)
        noms << p.portName();
    return noms;
}

QString Livraison::portArduinoDetecte()
{
    const auto ports = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &p : ports) {
        if (!p.hasVendorIdentifier()) continue;
        const quint16 vid = p.vendorIdentifier();
        // 0x2341 / 0x2A03 : Arduino officiel ; 0x1A86 : clone CH340 ; 0x0403 : FTDI ; 0x10C4 : CP210x
        if (vid == 0x2341 || vid == 0x2A03 || vid == 0x1A86 || vid == 0x0403 || vid == 0x10C4)
            return p.portName();
    }
    return QString();
}

bool Livraison::connecterArduino(const QString &nomPort)
{
    deconnecterArduino();
    if (nomPort.isEmpty()) {
        etatArduino(false, "Aucun port choisi");
        return false;
    }
    m_serie->setPortName(nomPort);
    m_serie->setBaudRate(QSerialPort::Baud9600);
    m_serie->setDataBits(QSerialPort::Data8);
    m_serie->setParity(QSerialPort::NoParity);
    m_serie->setStopBits(QSerialPort::OneStop);
    m_serie->setFlowControl(QSerialPort::NoFlowControl);
    if (!m_serie->open(QIODevice::ReadWrite)) {
        etatArduino(false, "Ouverture de " + nomPort + " impossible : " + m_serie->errorString()
                                   + "\n(fermez le moniteur série de l'IDE Arduino)");
        return false;
    }
    m_tampon.clear();
    etatArduino(true, "Connecté à " + nomPort);
    return true;
}

void Livraison::deconnecterArduino()
{
    if (arduinoConnecte()) {
        m_serie->close();
        etatArduino(false, "Déconnecté");
    }
}

bool Livraison::arduinoConnecte() const
{
    return m_serie && m_serie->isOpen();
}

QString Livraison::portArduino() const
{
    return arduinoConnecte() ? m_serie->portName() : QString();
}

// Lecture ligne par ligne (les données série arrivent par morceaux)
void Livraison::lireArduino()
{
    m_tampon += m_serie->readAll();
    int fin;
    while ((fin = m_tampon.indexOf('\n')) >= 0) {
        const QString ligne = QString::fromLatin1(m_tampon.left(fin)).trimmed();
        m_tampon.remove(0, fin + 1);
        if (ligne.startsWith("UID:")) {
            const QString uid = ligne.mid(4).trimmed();
            if (!uid.isEmpty()) carteLue(uid);
        } else if (!ligne.isEmpty()) {
            qDebug() << "Arduino :" << ligne;          // "PRET" ou messages de diagnostic
        }
    }
    if (m_tampon.size() > 1024) m_tampon.clear();     // protection : ligne sans fin
}

void Livraison::erreurArduino()
{
    // Câble USB débranché pendant l'utilisation
    const QSerialPort::SerialPortError e = m_serie->error();
    if (e == QSerialPort::ResourceError || e == QSerialPort::PermissionError) {
        const QString msg = "Arduino débranché (" + m_serie->errorString() + ")";
        m_serie->close();
        etatArduino(false, msg);
    }
}

QString Livraison::sansAccents(const QString &s)
{
    QString r;
    const QString decompose = s.normalized(QString::NormalizationForm_D);
    for (QChar c : decompose)
        if (c.unicode() < 128) r += c;
    return r;
}

void Livraison::repondreArduino(const QString &code, const QString &ligne1, const QString &ligne2)
{
    if (!arduinoConnecte()) return;
    const QString msg = code + "|" + sansAccents(ligne1).left(16) + "|" + sansAccents(ligne2).left(16) + "\n";
    m_serie->write(msg.toLatin1());
}

// ==========================================================================
// 6. Dessins : pastille de statut, carte de la tournée, fond animé
// ==========================================================================

namespace {

// Petites classes imposées par Qt (redéfinition de paint / paintEvent / eventFilter), internes à ce fichier.

// Vue : dessine la colonne « Statut » d'un tableau sous forme de pastille colorée.
// Héritage : on dérive de QStyledItemDelegate et on redéfinit (polymorphisme) paint() et sizeHint().
class PastilleStatutDelegate : public QStyledItemDelegate
{
public:
    explicit PastilleStatutDelegate(QObject *parent = nullptr);

    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
    QSize sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;

    // Couleur d'un statut selon la charte graphique du cahier (utilisée aussi par les graphiques et les PDF)
    static QColor couleurStatut(const QString &statut);
};

PastilleStatutDelegate::PastilleStatutDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}

QColor PastilleStatutDelegate::couleurStatut(const QString &statut)
{
    if (statut == "Planifiée") return Theme::sombre() ? QColor("#3D8BD9") : QColor("#0A4D8C");   // bleu éclairci la nuit
    if (statut == "En cours")  return QColor("#00B4D8");
    if (statut == "Livrée")    return QColor("#2ECC71");
    if (statut == "Retardée")  return QColor("#F39C12");
    if (statut == "Échouée")   return QColor("#E74C3C");
    return QColor("#7F8C8D");
}

void PastilleStatutDelegate::paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    // 1. Fond normal de la cellule (sélection, survol), sans le texte
    QStyleOptionViewItem o(opt);
    initStyleOption(&o, idx);
    const QString texte = o.text;
    o.text.clear();
    const QStyle *st = opt.widget ? opt.widget->style() : QApplication::style();
    st->drawControl(QStyle::CE_ItemViewItem, &o, p, opt.widget);
    if (texte.isEmpty()) return;

    // 2. Pastille arrondie + point + texte du statut
    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    QFont f = opt.font;
    f.setBold(true);
    f.setPointSizeF(8.5);
    p->setFont(f);
    const int largeur = p->fontMetrics().horizontalAdvance(texte) + 22;
    const QRect r(opt.rect.left() + 6, opt.rect.center().y() - 11, largeur, 22);
    const QColor couleur = couleurStatut(texte);
    QColor fond = couleur;
    fond.setAlpha(38);
    p->setPen(Qt::NoPen);
    p->setBrush(fond);
    p->drawRoundedRect(r, 11, 11);
    p->setBrush(couleur);
    p->drawEllipse(QPoint(r.left() + 10, r.center().y() + 1), 3, 3);
    p->setPen(Theme::sombre() ? couleur.lighter(150) : couleur.darker(115));
    p->drawText(r.adjusted(16, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft, texte);
    p->restore();
}

QSize PastilleStatutDelegate::sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    const QSize s = QStyledItemDelegate::sizeHint(opt, idx);
    return QSize(s.width() + 34, qMax(s.height(), 34));
}

// Fond animé sur le thème du projet (logistique de livraison d'eau), aux couleurs de la charte :
//   - camions-citernes WaterFlow qui roulent sur une route (roues qui tournent, phares) ;
//   - carte : itinéraires en pointillés qui défilent, colis qui circulent d'un client à l'autre,
//     repères de livraison qui « pulsent » aux couleurs des statuts (planifiée, en cours, livrée, retard) ;
//   - gouttes d'eau qui flottent.
// S'installe comme filtre d'événements derrière un widget existant (aucun changement de mise en page).
//   Clair   : fond de page (carte discrète, sans route)
//   Bandeau : en-tête bleu de la page Livraisons (carte + route + camions)
//   Sombre  : barre latérale / écran de connexion (carte + route + camions)
// Pause automatique quand le widget est caché ; désactivable (préférence mémorisée).
class AnimationLivraison : public QObject
{
public:
    enum Theme { Clair, Bandeau, Sombre };
    AnimationLivraison(QWidget *cible, Theme theme);

    static bool active();
    static void setActive(bool actif);

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override;

private:
    struct Goutte { double x, vitesse, taille, phase, depart; };
    struct Repere { QPointF pos; int statut; double phase; };
    struct Camion { double vitesse, echelle, decalage; int voie; bool versDroite; bool citerne; };

    void dessiner(QPainter &p);
    void dessinerCarte(QPainter &p, double w, double h, double t);
    void dessinerRoute(QPainter &p, double w, double h, double t);
    void dessinerCamion(QPainter &p, double x, double yRoute, double s, bool versDroite, bool citerne,
                        double t) const;
    void tic();

    QWidget *m_cible;
    Theme m_theme;
    QTimer *m_timer;
    QElapsedTimer m_horloge;
    QVector<Goutte> m_gouttes;
    QVector<Repere> m_reperes;
    QVector<Camion> m_camions;
};

// Charte graphique du cahier de spécification
const QColor BLEU("#0A4D8C"), BLEU_NUIT("#073763"), CYAN("#00B4D8"), BLEU_CLAIR("#E6F4FA"),
             VERT("#2ECC71"), ORANGE("#F39C12"), ROUGE("#E74C3C");

QColor alpha(QColor c, int a) { c.setAlpha(a); return c; }

QList<QPointer<AnimationLivraison>> &toutes()
{
    static QList<QPointer<AnimationLivraison>> liste;
    return liste;
}
bool g_lu = false, g_actif = true;

double hasard() { return QRandomGenerator::global()->bounded(10000) / 10000.0; }

// ------------------------------------------------------------------ préférence
bool AnimationLivraison::active()
{
    if (!g_lu) {
        g_actif = QSettings("WaterFlow", "Interface").value("animation", true).toBool();
        g_lu = true;
    }
    return g_actif;
}

void AnimationLivraison::setActive(bool actif)
{
    g_actif = actif;
    g_lu = true;
    QSettings("WaterFlow", "Interface").setValue("animation", actif);
    for (const auto &a : toutes())
        if (a) a->m_cible->update();
}

// ------------------------------------------------------------------ construction
AnimationLivraison::AnimationLivraison(QWidget *cible, Theme theme)
    : QObject(cible), m_cible(cible), m_theme(theme), m_timer(new QTimer(this))
{
    toutes().append(this);

    // Gouttes d'eau
    const int nGouttes = theme == Clair ? 16 : theme == Bandeau ? 10 : 12;
    for (int i = 0; i < nGouttes; ++i)
        m_gouttes.append({hasard(), 0.02 + hasard() * 0.04, 3.0 + hasard() * 5.0, hasard() * 6.283, hasard()});

    // Repères de livraison (positions relatives) : la tournée part du dépôt (à gauche)
    // positions relatives à la zone de carte (voir zoneCarte)
    const QList<QPointF> pos = theme == Clair
        ? QList<QPointF>{{0.10, 0.18}, {0.30, 0.10}, {0.48, 0.30}, {0.70, 0.14}, {0.90, 0.30},
                         {0.82, 0.62}, {0.55, 0.72}, {0.25, 0.60}}
        : QList<QPointF>{{0.18, 0.25}, {0.36, 0.80}, {0.54, 0.20}, {0.72, 0.78}, {0.90, 0.30}};
    for (int i = 0; i < pos.size(); ++i)
        m_reperes.append({pos[i], i % 4, hasard()});

    // Camions (route : Bandeau et Sombre seulement)
    if (theme != Clair) {
        m_camions = {{70, 1.00, 0.00, 1, true, true},
                     {55, 0.90, 0.55, 1, true, false},
                     {45, 0.80, 0.25, 0, false, true}};
    }

    m_cible->installEventFilter(this);
    m_horloge.start();
    connect(m_timer, &QTimer::timeout, this, &AnimationLivraison::tic);
    m_timer->start(40);                                        // 25 images par seconde
}

void AnimationLivraison::tic()
{
    if (!active() || !m_cible->isVisible() || m_cible->window()->isMinimized()) return;
    m_cible->update();
}

bool AnimationLivraison::eventFilter(QObject *obj, QEvent *ev)
{
    if (obj == m_cible && ev->type() == QEvent::Paint) {
        QPainter p(m_cible);
        p.setClipRegion(static_cast<QPaintEvent *>(ev)->region());
        dessiner(p);
        return true;     // on remplace le fond : les widgets enfants se dessinent par-dessus
    }
    return QObject::eventFilter(obj, ev);
}

// ------------------------------------------------------------------ dessin
void AnimationLivraison::dessiner(QPainter &p)
{
    const QRectF r = m_cible->rect();
    const double w = r.width(), h = r.height();
    const double t = active() ? m_horloge.elapsed() / 1000.0 : 0.0;
    p.setRenderHint(QPainter::Antialiasing);
    if (m_theme == Bandeau) {
        QPainterPath arrondi;
        arrondi.addRoundedRect(r, 14, 14);
        p.setClipPath(arrondi, Qt::IntersectClip);
    }

    // 1. Dégradé de fond aux couleurs de la charte
    QLinearGradient fond(0, 0, w, h);
    if (m_theme == Clair && ::Theme::sombre()) {          // page en mode sombre
        fond.setColorAt(0, QColor("#0B1724"));
        fond.setColorAt(1, QColor("#0F2C45"));
    } else if (m_theme == Clair) {
        fond.setColorAt(0, QColor("#F7FCFE"));
        fond.setColorAt(1, BLEU_CLAIR);
    } else if (m_theme == Bandeau) {
        fond.setColorAt(0, BLEU);
        fond.setColorAt(0.65, QColor("#0B6FA8"));
        fond.setColorAt(1, CYAN);
    } else {
        fond = QLinearGradient(0, 0, 0, h);
        fond.setColorAt(0, QColor("#0B5596"));
        fond.setColorAt(1, BLEU_NUIT);
    }
    p.fillRect(r, fond);

    // 2. Halo lumineux qui dérive (profondeur)
    {
        const QPointF c(w * (0.65 + 0.18 * qSin(t * 0.25)), h * (0.35 + 0.15 * qCos(t * 0.31)));
        QRadialGradient g(c, qMax(w, h) * 0.55);
        g.setColorAt(0, m_theme == Clair ? alpha(CYAN, 40) : alpha(QColor(Qt::white), 30));
        g.setColorAt(1, alpha(CYAN, 0));
        p.fillRect(r, g);
    }

    // 3. Carte : grille, itinéraires, colis, repères
    dessinerCarte(p, w, h, t);

    // 4. Gouttes d'eau qui flottent vers le haut
    p.setPen(Qt::NoPen);
    for (const Goutte &g : m_gouttes) {
        const double y = (1.0 - std::fmod(g.depart + t * g.vitesse, 1.15)) * h;
        const double x = g.x * w + 14 * qSin(t * 0.8 + g.phase);
        const double s = g.taille;
        QPainterPath goutte;
        goutte.moveTo(x, y - s * 1.9);
        goutte.cubicTo(x + s * 0.4, y - s * 1.1, x + s, y - s * 0.4, x + s, y + s * 0.1);
        goutte.cubicTo(x + s, y + s * 0.75, x + s * 0.55, y + s * 1.1, x, y + s * 1.1);
        goutte.cubicTo(x - s * 0.55, y + s * 1.1, x - s, y + s * 0.75, x - s, y + s * 0.1);
        goutte.cubicTo(x - s, y - s * 0.4, x - s * 0.4, y - s * 1.1, x, y - s * 1.9);
        QLinearGradient lg(x, y - s * 2, x, y + s);
        lg.setColorAt(0, m_theme == Clair ? alpha(CYAN, 90) : alpha(QColor(Qt::white), 120));
        lg.setColorAt(1, m_theme == Clair ? alpha(BLEU, 50) : alpha(CYAN, 70));
        p.setBrush(lg);
        p.drawPath(goutte);
    }

    // 5. Route et camions-citernes
    if (m_theme != Clair) dessinerRoute(p, w, h, t);
}

void AnimationLivraison::dessinerCarte(QPainter &p, double w, double h, double t)
{
    const bool pageClaire = m_theme == Clair;             // fond de page (pas de route)
    const bool clair = pageClaire && !::Theme::sombre();    // couleurs « jour »

    // Grille de carte discrète
    if (pageClaire) {
        p.setPen(QPen(clair ? alpha(BLEU, 12) : alpha(CYAN, 14), 1));
        for (double x = 0; x < w; x += 56) p.drawLine(QPointF(x, 0), QPointF(x, h));
        for (double y = 0; y < h; y += 56) p.drawLine(QPointF(0, y), QPointF(w, y));
    }

    // Zone de la carte : on évite les textes (titre, horloge, menu, slogan)
    QRectF zone(0, 0, w, h);
    if (m_theme == Bandeau)    zone = QRectF(w * 0.42, 14, w * 0.38, h - 52);
    else if (m_theme == Sombre) zone = h > 700 ? QRectF(w * 0.06, h * 0.33, w * 0.88, h * 0.40)    // barre latérale
                                               : QRectF(w * 0.06, h * 0.75, w * 0.88, h * 0.13);   // connexion

    // Itinéraire : dépôt -> repères, courbes lissées
    QVector<QPointF> pts;
    pts << (pageClaire ? QPointF(w * 0.04, h * 0.40) : QPointF(zone.left(), zone.center().y()));
    for (const Repere &rp : m_reperes)
        pts << QPointF(zone.left() + rp.pos.x() * zone.width(), zone.top() + rp.pos.y() * zone.height());

    QPainterPath chemin(pts.first());
    for (int i = 1; i < pts.size(); ++i) {
        const QPointF a = pts[i - 1], b = pts[i];
        const double dx = (b.x() - a.x()) * 0.5;
        chemin.cubicTo(QPointF(a.x() + dx, a.y()), QPointF(b.x() - dx, b.y()), b);
    }
    // trait de fond + pointillés qui défilent (flux de livraison)
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(clair ? alpha(CYAN, 22) : alpha(QColor(Qt::white), 35), clair ? 6 : 5,
                  Qt::SolidLine, Qt::RoundCap));
    p.drawPath(chemin);
    QPen tirets(clair ? alpha(BLEU, 45) : alpha(QColor(Qt::white), 150), 2, Qt::CustomDashLine, Qt::RoundCap);
    tirets.setDashPattern({4, 5});
    tirets.setDashOffset(-t * 12);
    p.setPen(tirets);
    p.drawPath(chemin);

    // Colis qui circulent sur l'itinéraire
    for (int k = 0; k < 3; ++k) {
        const double f = std::fmod(t * 0.035 + k / 3.0, 1.0);
        const QPointF c = chemin.pointAtPercent(f);
        const double ang = -chemin.angleAtPercent(f);
        p.save();
        p.translate(c);
        p.rotate(ang);
        p.setPen(Qt::NoPen);
        p.setBrush(alpha(QColor(Qt::black), 30));
        p.drawRoundedRect(QRectF(-5, -3, 12, 10), 2, 2);
        p.setBrush(clair ? alpha(CYAN, 150) : QColor(Qt::white));
        p.drawRoundedRect(QRectF(-6, -5, 12, 10), 2, 2);
        p.setPen(QPen(clair ? QColor(Qt::white) : CYAN, 1.4));
        p.drawLine(QPointF(0, -5), QPointF(0, 5));
        p.restore();
    }

    // Dépôt (usine WaterFlow)
    {
        const QPointF d = pts.first();
        p.setPen(Qt::NoPen);
        p.setBrush(clair ? alpha(BLEU, 160) : QColor(Qt::white));
        p.drawRoundedRect(QRectF(d.x() - 9, d.y() - 9, 18, 18), 4, 4);
        p.setBrush(clair ? QColor(Qt::white) : BLEU);
        QPainterPath g;                                   // petite goutte dans le dépôt
        g.moveTo(d.x(), d.y() - 6);
        g.cubicTo(d.x() + 4, d.y() - 1, d.x() + 4, d.y() + 5, d.x(), d.y() + 5);
        g.cubicTo(d.x() - 4, d.y() + 5, d.x() - 4, d.y() - 1, d.x(), d.y() - 6);
        p.drawPath(g);
    }

    // Repères de livraison qui pulsent (couleurs des statuts)
    const QList<QColor> statuts = {clair ? BLEU : QColor(Qt::white), CYAN, VERT, ORANGE};
    for (int i = 0; i < m_reperes.size(); ++i) {
        const QPointF c = pts[i + 1];
        const QColor col = statuts[m_reperes[i].statut];
        const double cycle = std::fmod(t / 2.4 + m_reperes[i].phase, 1.0);
        // onde
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(alpha(col, int((clair ? 90 : 150) * (1 - cycle))), 2));
        p.drawEllipse(c, 5 + 20 * cycle, (5 + 20 * cycle) * 0.55);
        // marqueur (épingle)
        const double s = clair ? 9 : 8;
        QPainterPath epingle;
        epingle.moveTo(c);
        epingle.cubicTo(c + QPointF(-s * 0.3, -s * 0.9), c + QPointF(-s, -s * 1.3), c + QPointF(-s, -s * 1.9));
        epingle.arcTo(QRectF(c.x() - s, c.y() - s * 2.9, s * 2, s * 2), 180, -180);
        epingle.cubicTo(c + QPointF(s, -s * 1.3), c + QPointF(s * 0.3, -s * 0.9), c);
        p.setPen(Qt::NoPen);
        p.setBrush(alpha(QColor(Qt::black), 35));
        p.drawEllipse(c, s * 0.6, s * 0.25);
        p.setBrush(clair ? alpha(col, 120) : col);
        p.drawPath(epingle);
        p.setBrush(m_theme == Clair ? QColor(Qt::white) : (col == QColor(Qt::white) ? BLEU : QColor(Qt::white)));
        p.drawEllipse(c + QPointF(0, -s * 1.9), s * 0.38, s * 0.38);
    }
}

void AnimationLivraison::dessinerRoute(QPainter &p, double w, double h, double t)
{
    // Position de la route : bas du bandeau / de l'écran de connexion ; plus haut dans la barre latérale
    const double yRoute = m_theme == Bandeau ? h - 13 : (h > 700 ? h - 290 : h - 16);
    const double echelle = m_theme == Bandeau ? 0.42 : (h > 700 ? 0.33 : 0.48);

    // Chaussée + ligne centrale
    p.setPen(Qt::NoPen);
    p.setBrush(alpha(BLEU_NUIT, m_theme == Bandeau ? 110 : 140));
    p.drawRect(QRectF(0, yRoute - 13, w, 26));
    p.setBrush(alpha(CYAN, 120));
    p.drawRect(QRectF(0, yRoute - 13, w, 1.5));
    p.drawRect(QRectF(0, yRoute + 11.5, w, 1.5));
    QPen ligne(alpha(QColor(Qt::white), 150), 1.5, Qt::CustomDashLine);
    ligne.setDashPattern({8, 8});
    p.setPen(ligne);
    p.drawLine(QPointF(0, yRoute), QPointF(w, yRoute));

    // Camions : voie du fond (vers la gauche) puis voie de devant (vers la droite)
    for (int voie = 0; voie < 2; ++voie)
        for (const Camion &c : m_camions) {
            if (c.voie != voie) continue;
            const double s = echelle * c.echelle;
            const double longueur = 115 * s;
            const double parcours = w + longueur * 2 + 60;
            const double d = std::fmod(c.decalage * parcours + t * c.vitesse, parcours);
            const double y = voie == 0 ? yRoute - 2 : yRoute + 11;
            const double x = c.versDroite ? d - longueur - 30 : w + longueur + 30 - d;
            dessinerCamion(p, x, y, s, c.versDroite, c.citerne, t * c.vitesse);
        }
}

void AnimationLivraison::dessinerCamion(QPainter &p, double x, double yRoute, double s, bool versDroite,
                                        bool citerne, double distance) const
{
    p.save();
    p.translate(x, yRoute);
    p.scale(versDroite ? s : -s, s);
    p.setPen(Qt::NoPen);

    // Ombre
    p.setBrush(alpha(QColor(Qt::black), 45));
    p.drawEllipse(QPointF(56, 1), 60, 4);

    // Faisceau des phares
    QLinearGradient faisceau(112, -20, 190, -20);
    faisceau.setColorAt(0, QColor(255, 240, 180, 90));
    faisceau.setColorAt(1, QColor(255, 240, 180, 0));
    p.setBrush(faisceau);
    p.drawPolygon(QPolygonF({QPointF(112, -22), QPointF(190, -34), QPointF(190, -6), QPointF(112, -17)}));

    // Châssis
    p.setBrush(BLEU_NUIT);
    p.drawRoundedRect(QRectF(0, -16, 114, 8), 2, 2);

    // Citerne (ou caisse) aux couleurs WaterFlow
    if (citerne) {
        QLinearGradient g(0, -48, 0, -16);
        g.setColorAt(0, QColor("#4FD6EE"));
        g.setColorAt(1, CYAN.darker(115));
        p.setBrush(g);
        p.drawRoundedRect(QRectF(2, -48, 76, 32), 15, 15);
        p.setBrush(alpha(QColor(Qt::white), 70));
        p.drawRoundedRect(QRectF(8, -44, 64, 5), 2.5, 2.5);
    } else {
        p.setBrush(QColor("#F4FAFD"));
        p.drawRoundedRect(QRectF(2, -52, 76, 36), 4, 4);
        p.setBrush(CYAN);
        p.drawRect(QRectF(2, -24, 76, 4));
    }
    // Logo goutte
    p.setBrush(citerne ? QColor(Qt::white) : BLEU);
    QPainterPath goutte;
    goutte.moveTo(24, -42);
    goutte.cubicTo(30, -34, 31, -28, 24, -25);
    goutte.cubicTo(17, -28, 18, -34, 24, -42);
    p.drawPath(goutte);
    if (s >= 0.3) {
        QFont f("Segoe UI", 9, QFont::Bold);
        p.setFont(f);
        p.setPen(citerne ? QColor(Qt::white) : BLEU);
        if (!versDroite) {                                   // texte lisible même camion retourné
            p.save();
            p.translate(56, -33);
            p.scale(-1, 1);
            p.drawText(QRectF(-24, -8, 48, 16), Qt::AlignCenter, "WaterFlow");
            p.restore();
        } else {
            p.drawText(QRectF(32, -41, 48, 16), Qt::AlignCenter, "WaterFlow");
        }
        p.setPen(Qt::NoPen);
    }

    // Cabine
    QPainterPath cabine;
    cabine.moveTo(80, -16);
    cabine.lineTo(80, -42);
    cabine.quadTo(80, -46, 85, -46);
    cabine.lineTo(100, -46);
    cabine.quadTo(104, -46, 106, -42);
    cabine.lineTo(113, -28);
    cabine.lineTo(114, -16);
    cabine.closeSubpath();
    p.setBrush(m_theme == Clair ? BLEU : QColor(Qt::white));
    p.drawPath(cabine);
    p.setBrush(m_theme == Clair ? QColor("#BFEFFA") : BLEU.lighter(140));
    p.drawPolygon(QPolygonF({QPointF(90, -42), QPointF(101, -42), QPointF(108, -30), QPointF(90, -30)}));
    p.setBrush(QColor("#FFE08A"));
    p.drawEllipse(QPointF(111, -21), 2.6, 2.6);
    p.setBrush(ROUGE);
    p.drawRect(QRectF(0, -18, 3, 4));                         // feu arrière

    // Roues qui tournent
    const double angle = distance / (8 * s) * 57.3;
    for (double rx : {22.0, 62.0, 98.0}) {
        p.setBrush(QColor("#14324A"));
        p.drawEllipse(QPointF(rx, -7), 8.5, 8.5);
        p.setBrush(QColor("#D6E9F2"));
        p.drawEllipse(QPointF(rx, -7), 4, 4);
        p.save();
        p.translate(rx, -7);
        p.rotate(angle);
        p.setPen(QPen(QColor("#14324A"), 1.4));
        p.drawLine(QPointF(-4, 0), QPointF(4, 0));
        p.drawLine(QPointF(0, -4), QPointF(0, 4));
        p.restore();
        p.setPen(Qt::NoPen);
    }
    p.restore();
}

} // namespace

void Livraison::animer(QWidget *cible, FondAnime fond)
{
    new AnimationLivraison(cible, AnimationLivraison::Theme(fond));   // détruite avec le widget cible
}

bool Livraison::animationActive()               { return AnimationLivraison::active(); }
void Livraison::activerAnimation(bool actif)    { AnimationLivraison::setActive(actif); }

QColor couleurArret(const Etape &e)
{
    if (e.statut == "Livrée") return QColor("#2ECC71");
    if (e.statut == "Échouée") return QColor("#E74C3C");
    if (e.retardMinutes > Livraison::TOLERANCE_RETARD_MIN || e.statut == "Retardée") return QColor("#F39C12");
    if (e.statut == "En cours") return QColor("#00B4D8");
    return Theme::sombre() ? QColor("#3D8BD9") : QColor("#0A4D8C");
}
// Coordonnées GPS -> point en pixels dans le widget (projection équirectangulaire)
QPointF projeter(const PointGeo &g, const QPointF &centre, double latMilieu, double lonMilieu,
                 double kx, double echelle)
{
    return QPointF(centre.x() + (g.lon - lonMilieu) * kx * echelle,
                   centre.y() - (g.lat - latMilieu) * echelle);
}

// Vue : schéma de la tournée (dépôt + arrêts numérotés reliés dans l'ordre de passage)
class CarteTournee : public QWidget
{
public:
    explicit CarteTournee(QWidget *parent = nullptr);
    void setTournee(const PointGeo &depot, const QVector<Etape> &etapes);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    PointGeo m_depot;
    QVector<Etape> m_etapes;
};

CarteTournee::CarteTournee(QWidget *parent) : QWidget(parent)
{
    setMinimumSize(320, 260);
    setProperty("fond", "transparent");           // coins arrondis : laisse voir la page derrière
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void CarteTournee::setTournee(const PointGeo &depot, const QVector<Etape> &etapes)
{
    m_depot = depot;
    m_etapes = etapes;
    update();
}

void CarteTournee::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const QRectF cadre = rect().adjusted(1, 1, -1, -1);
    const bool nuit = Theme::sombre();
    const QColor texte = nuit ? QColor("#E3F1F8") : QColor("#14324A");
    const QColor titre = nuit ? QColor("#5CC8EE") : QColor("#0A4D8C");
    p.setPen(QPen(nuit ? QColor("#24405A") : QColor("#D6E9F2"), 1));
    p.setBrush(nuit ? QColor(19, 38, 58, 215) : QColor(244, 250, 253, 215));   // légèrement translucide : le fond animé transparaît
    p.drawRoundedRect(cadre, 12, 12);

    if (m_etapes.isEmpty()) {
        p.setPen(nuit ? QColor("#8FB0C6") : QColor("#6B8193"));
        p.drawText(cadre, Qt::AlignCenter, "Choisissez un livreur et une date\npuis cliquez sur « Calculer la tournée »");
        return;
    }

    // Emprise géographique -> projection équirectangulaire adaptée au widget
    QVector<PointGeo> tous = {m_depot};
    for (const Etape &e : m_etapes) tous << e.point;
    double minLat = 90, maxLat = -90, minLon = 180, maxLon = -180;
    for (const PointGeo &g : tous) {
        minLat = qMin(minLat, g.lat); maxLat = qMax(maxLat, g.lat);
        minLon = qMin(minLon, g.lon); maxLon = qMax(maxLon, g.lon);
    }
    const double kx = qCos(qDegreesToRadians((minLat + maxLat) / 2));
    const double w = qMax((maxLon - minLon) * kx, 0.01), h = qMax(maxLat - minLat, 0.01);
    const QRectF zone = cadre.adjusted(110, 56, -110, -56);
    const double echelle = qMin(zone.width() / w, zone.height() / h);
    const QPointF centre = zone.center();
    const double latMilieu = (minLat + maxLat) / 2, lonMilieu = (minLon + maxLon) / 2;

    // Trajet
    QPainterPath chemin(projeter(m_depot, centre, latMilieu, lonMilieu, kx, echelle));
    for (const Etape &e : m_etapes)
        if (e.statut != "Échouée") chemin.lineTo(projeter(e.point, centre, latMilieu, lonMilieu, kx, echelle));
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor("#00B4D8"), 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPath(chemin);

    // Dépôt
    const QPointF d = projeter(m_depot, centre, latMilieu, lonMilieu, kx, echelle);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#0A4D8C"));
    p.drawRoundedRect(QRectF(d.x() - 11, d.y() - 11, 22, 22), 5, 5);
    p.setPen(Qt::white);
    QFont f = font();
    f.setBold(true);
    f.setPointSize(8);
    p.setFont(f);
    p.drawText(QRectF(d.x() - 11, d.y() - 11, 22, 22), Qt::AlignCenter, "D");
    p.setPen(titre);
    p.drawText(QRectF(d.x() + 14, d.y() - 8, 140, 16), Qt::AlignLeft | Qt::AlignVCenter, m_depot.nom);

    // Arrêts numérotés (plusieurs arrêts au même endroit : léger décalage)
    QVector<QPointF> places;
    for (int i = 0; i < m_etapes.size(); ++i) {
        const Etape &e = m_etapes[i];
        const QPointF position = projeter(e.point, centre, latMilieu, lonMilieu, kx, echelle);
        QPointF c = position;
        int doublons = 0;
        for (const QPointF &q : places) if (QLineF(q, position).length() < 4) ++doublons;
        places << position;
        c += QPointF(doublons * 16, -doublons * 10);

        p.setPen(QPen(Qt::white, 2));
        p.setBrush(couleurArret(e));
        p.drawEllipse(c, 12, 12);
        p.setPen(Qt::white);
        p.drawText(QRectF(c.x() - 12, c.y() - 12, 24, 24), Qt::AlignCenter, QString::number(i + 1));
        p.setPen(texte);
        p.drawText(QRectF(c.x() - 80, c.y() - 30, 160, 16), Qt::AlignCenter,
                   e.point.nom + (e.client.isEmpty() ? QString() : " · " + e.client));
    }

    // Légende
    const QList<QPair<QString, QColor>> legende = {
        {"Planifiée", QColor("#0A4D8C")}, {"En cours", QColor("#00B4D8")},
        {"Retard", QColor("#F39C12")},    {"Livrée", QColor("#2ECC71")}, {"Échouée", QColor("#E74C3C")}};
    double x = cadre.left() + 12;
    f.setBold(false);
    p.setFont(f);
    for (const QPair<QString, QColor> &l : legende) {
        p.setPen(Qt::NoPen);
        p.setBrush(l.second);
        p.drawEllipse(QPointF(x + 5, cadre.top() + 16), 5, 5);
        p.setPen(nuit ? QColor("#8FB0C6") : QColor("#4B6275"));
        p.drawText(QPointF(x + 14, cadre.top() + 20), l.first);
        x += 22 + p.fontMetrics().horizontalAdvance(l.first);
    }
}

// ==========================================================================
// 7. Onglet « Badge RFID »
// ==========================================================================

namespace {

QFrame *nouvelleCarte(QWidget *parent)
{
    auto *f = new QFrame(parent);
    f->setProperty("role", "carte");
    return f;
}

QLabel *titreSection(const QString &texte, QWidget *parent)
{
    auto *l = new QLabel(texte, parent);
    l->setStyleSheet("font-size:12pt; font-weight:800;");
    return l;
}

void remplacerModele(QTableView *vue, QSqlQueryModel *nouveau)
{
    QAbstractItemModel *ancien = vue->model();
    vue->setModel(nouveau);
    delete ancien;
    vue->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    vue->horizontalHeader()->setStretchLastSection(true);
}

QTableView *nouvelleTable(QWidget *parent)
{
    auto *t = new QTableView(parent);
    t->setEditTriggers(QAbstractItemView::NoEditTriggers);
    t->setSelectionBehavior(QAbstractItemView::SelectRows);
    t->setAlternatingRowColors(true);
    t->verticalHeader()->hide();
    t->verticalHeader()->setDefaultSectionSize(32);
    return t;
}

} // namespace

// Construit l'onglet « Badge RFID » (lecteur RC522 + Arduino relié en USB)
void Livraison::creerOngletBadge()
{
    pageBadge = new QWidget(ui->livTabsLivraison);
    QString erreur;
    if (!Livraison::verifierSchemaBadge(&erreur))
        qWarning() << "Badge RFID : schéma incomplet :" << erreur << "(exécuter sql/09_correction_livraison.sql)";

    m_serie = new QSerialPort(pageBadge);
    QObject::connect(m_serie, &QSerialPort::readyRead, pageBadge, [this] { lireArduino(); });
    QObject::connect(m_serie, &QSerialPort::errorOccurred, pageBadge, [this] { erreurArduino(); });

    auto *racine = new QVBoxLayout(pageBadge);
    racine->setContentsMargins(12, 12, 12, 12);
    racine->setSpacing(12);

    // ---------------------------------------------------------------- 1. Connexion Arduino
    auto *carteConnexion = nouvelleCarte(pageBadge);
    auto *lc = new QHBoxLayout(carteConnexion);
    lc->setContentsMargins(14, 10, 14, 10);
    lc->addWidget(new QLabel("<b>Lecteur RFID (Arduino)</b>  Port :", carteConnexion));
    comboPort = new QComboBox(carteConnexion);
    comboPort->setMinimumWidth(110);
    lc->addWidget(comboPort);
    auto *btnPorts = new QPushButton("Actualiser", carteConnexion);
    btnPorts->setProperty("variante", "clair");
    btnPorts->setIcon(QApplication::style()->standardIcon(QStyle::SP_BrowserReload));
    lc->addWidget(btnPorts);
    btnConnexion = new QPushButton("Connecter", carteConnexion);
    lc->addWidget(btnConnexion);
    labelEtat = new QLabel(carteConnexion);
    lc->addWidget(labelEtat, 1);
    racine->addWidget(carteConnexion);

    // ---------------------------------------------------------------- 2. Résultat du dernier badge
    carteResultat = nouvelleCarte(pageBadge);
    carteResultat->setMinimumHeight(130);
    auto *lr = new QHBoxLayout(carteResultat);
    lr->setContentsMargins(20, 14, 20, 14);
    lr->setSpacing(20);
    labelIcone = new QLabel(carteResultat);
    labelIcone->setFixedSize(86, 86);
    labelIcone->setAlignment(Qt::AlignCenter);
    lr->addWidget(labelIcone);
    auto *textes = new QVBoxLayout;
    labelNom = new QLabel(carteResultat);
    labelNom->setStyleSheet("font-size:18pt; font-weight:800;");
    labelStatut = new QLabel(carteResultat);
    labelDetail = new QLabel(carteResultat);
    labelDetail->setWordWrap(true);
    textes->addWidget(labelNom);
    textes->addWidget(labelStatut);
    textes->addWidget(labelDetail);
    textes->addStretch();
    lr->addLayout(textes, 1);
    racine->addWidget(carteResultat);

    // ---------------------------------------------------------------- 3. Associer / simuler
    auto *carteOutils = nouvelleCarte(pageBadge);
    auto *lo = new QGridLayout(carteOutils);
    lo->setContentsMargins(14, 10, 14, 10);
    lo->addWidget(new QLabel("Associer la dernière carte lue au livreur :", carteOutils), 0, 0);
    comboLivreur = new QComboBox(carteOutils);
    comboLivreur->setMinimumWidth(240);
    lo->addWidget(comboLivreur, 0, 1);
    btnAssocier = new QPushButton("Associer la carte", carteOutils);
    btnAssocier->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogApplyButton));
    btnAssocier->setEnabled(false);
    lo->addWidget(btnAssocier, 0, 2);

    lo->addWidget(new QLabel("Test sans Arduino — UID de la carte :", carteOutils), 1, 0);
    editSimulation = new QLineEdit(carteOutils);
    editSimulation->setPlaceholderText("ex. 04A1B2C3");
    lo->addWidget(editSimulation, 1, 1);
    auto *btnSimuler = new QPushButton("Simuler le badge", carteOutils);
    btnSimuler->setProperty("variante", "clair");
    lo->addWidget(btnSimuler, 1, 2);
    lo->setColumnStretch(3, 1);
    racine->addWidget(carteOutils);

    // ---------------------------------------------------------------- 4. Listes
    auto *listes = new QHBoxLayout;
    listes->setSpacing(12);

    auto *carteDispo = nouvelleCarte(pageBadge);
    auto *ld = new QVBoxLayout(carteDispo);
    auto *enTeteDispo = new QHBoxLayout;
    enTeteDispo->addWidget(titreSection("Livreurs disponibles maintenant", carteDispo));
    enTeteDispo->addStretch();
    labelNbDisponibles = new QLabel(carteDispo);
    labelNbDisponibles->setStyleSheet("background:#2ECC71; color:white; font-weight:800; "
                                      "border-radius:10px; padding:3px 10px;");
    enTeteDispo->addWidget(labelNbDisponibles);
    ld->addLayout(enTeteDispo);
    auto *aide = new QLabel("Livreurs actifs ayant badgé aujourd'hui et sans livraison en cours.", carteDispo);
    aide->setStyleSheet("font-size:9pt;");
    ld->addWidget(aide);
    tableDisponibles = nouvelleTable(carteDispo);
    ld->addWidget(tableDisponibles);
    listes->addWidget(carteDispo, 3);

    auto *carteJournal = nouvelleCarte(pageBadge);
    auto *lj = new QVBoxLayout(carteJournal);
    lj->addWidget(titreSection("Derniers passages de carte", carteJournal));
    tableJournal = nouvelleTable(carteJournal);
    lj->addWidget(tableJournal);
    listes->addWidget(carteJournal, 2);

    racine->addLayout(listes, 1);

    // ---------------------------------------------------------------- Signaux
    QObject::connect(btnPorts, &QPushButton::clicked, pageBadge, [this] { rafraichirPorts(); });
    QObject::connect(btnConnexion, &QPushButton::clicked, pageBadge, [this] { connecterOuDeconnecterArduino(); });
    QObject::connect(btnAssocier, &QPushButton::clicked, pageBadge, [this] { associerCarte(); });
    QObject::connect(btnSimuler, &QPushButton::clicked, pageBadge, [this] { simulerBadge(); });
    QObject::connect(editSimulation, &QLineEdit::returnPressed, pageBadge, [this] { simulerBadge(); });

    // Après 15 s sans badge, la carte de résultat revient à « En attente »
    retourAttente = new QTimer(pageBadge);
    retourAttente->setSingleShot(true);
    retourAttente->setInterval(15000);
    QObject::connect(retourAttente, &QTimer::timeout, pageBadge, [this] {
        ResultatBadge vide;
        vide.uid.clear();
        afficherResultatBadge(vide);
    });

    afficherResultatBadge(ResultatBadge());
    remplirLivreursBadge();
    actualiserBadge();

    // Connexion automatique si une carte Arduino est branchée
    rafraichirPorts();
    const QString detecte = Livraison::portArduinoDetecte();
    if (!detecte.isEmpty()) connecterArduino(detecte);
    else etatArduino(false, "Arduino non détecté — branchez-le puis « Actualiser »");
}

// ====================================================================== Connexion
void Livraison::rafraichirPorts()
{
    const QString courant = comboPort->currentText();
    comboPort->clear();
    comboPort->addItems(Livraison::portsDisponibles());
    const QString detecte = Livraison::portArduinoDetecte();
    const int i = comboPort->findText(arduinoConnecte() ? portArduino()
                                      : (!detecte.isEmpty() ? detecte : courant));
    if (i >= 0) comboPort->setCurrentIndex(i);
}

void Livraison::connecterOuDeconnecterArduino()
{
    if (arduinoConnecte()) deconnecterArduino();
    else connecterArduino(comboPort->currentText());
}

void Livraison::etatArduino(bool connecte, const QString &message)
{
    btnConnexion->setText(connecte ? "Déconnecter" : "Connecter");
    btnConnexion->setProperty("variante", connecte ? "danger" : QVariant());
    btnConnexion->style()->unpolish(btnConnexion);
    btnConnexion->style()->polish(btnConnexion);
    labelEtat->setText(QString("<span style='color:%1; font-size:14pt'>●</span> %2")
                           .arg(connecte ? "#2ECC71" : "#E74C3C", message.toHtmlEscaped()));
    if (!connecte && message.contains('\n'))
        QMessageBox::warning(pageBadge, "Arduino", message);
}

// ====================================================================== Lecture d'une carte
void Livraison::carteLue(const QString &uid)
{
    const ResultatBadge r = Livraison::scannerBadge(uid);
    dernierUid = r.uid;

    // Réponse à l'Arduino : LED / buzzer / écran LCD
    QString ligne2 = r.libelleEtat();
    if (r.etat == ResultatBadge::Occupe) ligne2 = QString("LIVRAISON %1").arg(r.idLivraison);
    repondreArduino(r.codeArduino(), r.etat == ResultatBadge::Inconnue ? "CARTE INCONNUE" : r.nom,
                      r.etat == ResultatBadge::Inconnue ? r.uid : ligne2);

    afficherResultatBadge(r);
    actualiserBadge();
    livreurBadge(r);
}

void Livraison::simulerBadge()
{
    const QString uid = Livraison::normaliserUid(editSimulation->text());
    if (uid.isEmpty()) {
        QMessageBox::information(pageBadge, "Simulation", "Saisissez l'UID d'une carte (chiffres et lettres A à F).");
        return;
    }
    carteLue(uid);
}

void Livraison::afficherResultatBadge(const ResultatBadge &r)
{
    QString couleur = "#5B6B7B", icone = "⌁", statut, detail;
    if (r.uid.isEmpty()) {
        labelNom->setText("En attente d'un badge…");
        statut = "Passez la carte du livreur sur le lecteur RFID";
    } else {
        switch (r.etat) {
        case ResultatBadge::Disponible:
            couleur = "#2ECC71"; icone = "✔";
            statut = "DISPONIBLE";
            detail = "Zone : " + (r.zone.isEmpty() ? QString("non renseignée") : r.zone)
                     + (r.prochaine.isEmpty() ? QString(" — aucune autre livraison prévue aujourd'hui")
                                              : " — prochaine livraison " + r.prochaine);
            break;
        case ResultatBadge::Occupe:
            couleur = "#F39C12"; icone = "⏱";
            statut = "OCCUPÉ — en livraison";
            detail = QString("Livraison n° %1 vers %2").arg(r.idLivraison).arg(r.destination);
            break;
        case ResultatBadge::Absent:
            couleur = "#E74C3C"; icone = "✖";
            statut = "NON DISPONIBLE — " + r.statutEmploye;
            detail = "Ce livreur n'est pas en service (module Personnel).";
            break;
        case ResultatBadge::PasLivreur:
            couleur = "#E74C3C"; icone = "✖";
            statut = "Cet employé n'est pas livreur";
            break;
        default:
            couleur = "#E74C3C"; icone = "?";
            statut = "CARTE INCONNUE";
            detail = "UID " + r.uid + " — choisissez un livreur ci-dessous puis « Associer la carte ».";
            break;
        }
        labelNom->setText(r.etat == ResultatBadge::Inconnue ? "Carte " + r.uid : r.nom);
        detail = QDateTime::currentDateTime().toString("HH:mm:ss") + "  ·  " + detail;
        retourAttente->start();
    }
    labelIcone->setText(icone);
    labelIcone->setStyleSheet(QString("background:%1; color:white; border-radius:43px; font-size:34pt; "
                                      "font-weight:800;").arg(couleur));
    labelStatut->setText(statut);
    labelStatut->setStyleSheet(QString("color:%1; font-size:14pt; font-weight:800;").arg(couleur));
    labelDetail->setText(detail);
    carteResultat->setStyleSheet(QString("QFrame[role=\"carte\"] { border-left:6px solid %1; }").arg(couleur));

    btnAssocier->setEnabled(!dernierUid.isEmpty());
    btnAssocier->setText(dernierUid.isEmpty() ? "Associer la carte" : "Associer la carte " + dernierUid);
}

// ====================================================================== Association
void Livraison::remplirLivreursBadge()
{
    const int courant = comboLivreur->currentData().toInt();
    comboLivreur->clear();
    const auto liste = Livraison::livreursBadge();
    for (const ChoixListe &c : liste)
        comboLivreur->addItem(c.libelle + (c.extra.isEmpty() ? "  (sans carte)" : "  [" + c.extra + "]"), c.id);
    const int i = comboLivreur->findData(courant);
    if (i >= 0) comboLivreur->setCurrentIndex(i);
}

void Livraison::associerCarte()
{
    const int id = comboLivreur->currentData().toInt();
    if (dernierUid.isEmpty() || id <= 0) return;
    if (QMessageBox::question(pageBadge, "Badge RFID",
            QString("Associer la carte %1 à %2 ?\n(une carte déjà associée à un autre employé lui sera retirée)")
                .arg(dernierUid, comboLivreur->currentText())) != QMessageBox::Yes)
        return;
    QString erreur;
    if (!Livraison::associerBadge(id, dernierUid, &erreur)) {
        QMessageBox::warning(pageBadge, "Badge RFID", "Association impossible :\n" + erreur);
        return;
    }
    remplirLivreursBadge();
    carteLue(dernierUid);                      // on rejoue le badge : le livreur est reconnu
}

void Livraison::actualiserBadge()
{
    remplacerModele(tableDisponibles, Livraison::livreursDisponibles());
    remplacerModele(tableJournal, Livraison::journalBadge());
    labelNbDisponibles->setText(QString::number(Livraison::nombreDisponibles()) + " disponible(s)");
}

// ==========================================================================
// 8. Page « Livraisons »
// ==========================================================================

// ---------- Fonctions utilitaires (visibles seulement dans ce fichier : mot-clé static) ----------
static const QString FORMAT_DATE = "dd/MM/yyyy HH:mm";

static QColor couleurStatut(const QString &statut)
{
    return PastilleStatutDelegate::couleurStatut(statut);
}

// Couleurs des graphiques Qt Charts selon le thème jour / sombre
static void styliserGraphique(QChart *c)
{
    const bool nuit = Theme::sombre();
    const QColor texte = nuit ? QColor("#E3F1F8") : QColor("#14324A");
    const QColor grille = nuit ? QColor("#24405A") : QColor("#D6E9F2");
    c->setBackgroundBrush(nuit ? QColor("#13263A") : QColor(Qt::white));
    c->setTitleBrush(texte);
    c->legend()->setLabelColor(texte);
    for (QAbstractAxis *axe : c->axes()) {
        axe->setLabelsColor(texte);
        axe->setGridLineColor(grille);
        axe->setLinePenColor(grille);
    }
}

static QString duree(double minutes)
{
    if (minutes < 0) return "—";
    if (minutes < 60) return QString("%1 min").arg(qRound(minutes));
    const int h = int(minutes / 60);
    const int m = qRound(minutes - h * 60);
    return m ? QString("%1 h %2").arg(h).arg(m, 2, 10, QChar('0')) : QString("%1 h").arg(h);
}

static QString pourcentage(int n, int total)
{
    return total > 0 ? QString("%1 %").arg(qRound(100.0 * n / total)) : QString("—");
}

static QString enteteHtml(const QString &titre)
{
    return "<table width='100%' cellspacing='0' cellpadding='0'><tr>"
           "<td><span style='font-size:20pt;font-weight:bold;color:#0A4D8C'>WaterFlow</span><br>"
           "<span style='color:#00B4D8;font-size:9pt'>Smart Water Factory — Logistique de livraison</span></td>"
           "<td align='right' style='color:#5B6B7B;font-size:9pt'>Édité le "
           + QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm") + "<br>par "
           + Employe::utilisateur().toHtmlEscaped() + "</td></tr></table>"
           "<hr style='border:0;border-top:2px solid #0A4D8C'>"
           "<h2 style='color:#0A4D8C;margin:8px 0'>" + titre + "</h2>";
}

static void imprimerPdf(const QString &html, const QString &fichier, QPageLayout::Orientation orientation)
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fichier);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageOrientation(orientation);
    printer.setPageMargins(QMarginsF(14, 14, 14, 14), QPageLayout::Millimeter);
    QTextDocument doc;
    doc.setDefaultFont(QFont("Segoe UI", 9));
    doc.setHtml(html);
    doc.print(&printer);
}

// Une ligne « libellé | valeur » du tableau du bordereau PDF
static QString ligneBordereau(const QString &libelle, const QString &valeur)
{
    return "<tr><td width='32%' style='background:#E6F4FA;color:#0A4D8C;font-weight:bold;padding:6px'>" + libelle
           + "</td><td style='padding:6px;border-bottom:1px solid #E6F4FA'>" + valeur + "</td></tr>";
}

// Relie la page aux widgets du mainwindow.ui (appelée par MainWindow après setupUi)
void Livraison::initialiser(Ui::MainWindow *u)
{
    ui = u;
    page = ui->pageLivraisons;

    // Objets SQL du module : vérifiés seulement (le schéma est créé par les scripts sql/)
    QString erreurSchema;
    if (!Livraison::verifierSchema(&erreurSchema))
        qWarning() << "Schéma Livraisons incomplet :" << erreurSchema;

    configurerApparence();

    // Zones (référentiel géographique)
    ui->livComboZone->addItems(Livraison::zones());
    ui->livComboZone->setCurrentIndex(0);

    // Bandeau bien visible sous le formulaire : livreur choisi automatiquement par l'application
    labelAttribution = new QLabel(ui->livLabelAide->parentWidget());
    labelAttribution->setWordWrap(true);
    labelAttribution->setTextFormat(Qt::RichText);
    labelAttribution->setStyleSheet("QLabel { background:#0E3B4F; color:#FFFFFF; border:1px solid #00B4D8; "
                                    "border-radius:8px; padding:8px 10px; font-size:10pt; }");
    ui->livLayoutDetails->insertWidget(ui->livLayoutDetails->indexOf(ui->livLabelAide), labelAttribution);
    ui->livComboFiltreZone->addItem("Toutes les zones");
    ui->livComboFiltreZone->addItems(Livraison::zones());

    // Tableau principal
    ui->livTableView->setItemDelegateForColumn(COL_STATUT, new PastilleStatutDelegate(ui->livTableView));
    ui->livTableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->livTableView->verticalHeader()->setDefaultSectionSize(38);
    ui->livTableHistorique->verticalHeader()->setDefaultSectionSize(32);
    ui->livTableHistorique->setItemDelegateForColumn(4, new PastilleStatutDelegate(ui->livTableHistorique));

    // Graphiques (Qt Charts)
    chartStatut = new QChartView;
    chartStatut->setRenderHint(QPainter::Antialiasing);
    ui->livLayoutChartStatut->addWidget(chartStatut);
    chartLivreur = new QChartView;
    chartLivreur->setRenderHint(QPainter::Antialiasing);
    ui->livLayoutChartLivreur->addWidget(chartLivreur);

    // Tournée
    carte = new CarteTournee;
    ui->livLayoutCarte->addWidget(carte);
    ui->livDateTournee->setDate(QDate::currentDate());
    ui->livTableTournee->setColumnCount(8);
    ui->livTableTournee->setHorizontalHeaderLabels({"Ordre", "N°", "Client", "Destination", "Km",
                                                 "Arrivée prévue", "ETA", "Écart"});
    ui->livTableTournee->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->livTableTournee->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui->livTableTournee->verticalHeader()->setDefaultSectionSize(34);

    // Badge RFID : onglet du scénario Arduino (lecteur RC522 relié en USB)
    creerOngletBadge();
    ui->livTabsLivraison->addTab(pageBadge, QApplication::style()->standardIcon(QStyle::SP_DriveNetIcon),
                                 "Badge RFID");
    pageBadge->setProperty("fond", "transparent");    // même fond animé que les autres onglets
    pageBadge->style()->unpolish(pageBadge);
    pageBadge->style()->polish(pageBadge);

    viderFormulaire();
    rechargerListes();
    actualiserHistorique();

    // CRUD
    QObject::connect(ui->livBtnNouveau,    &QPushButton::clicked, page, [this] { nouvelleLivraison(); });
    QObject::connect(ui->livBtnAjouter,    &QPushButton::clicked, page, [this] { ajouterLivraison(); });
    QObject::connect(ui->livBtnModifier,   &QPushButton::clicked, page, [this] { modifierLivraison(); });
    QObject::connect(ui->livBtnSupprimer,  &QPushButton::clicked, page, [this] { supprimerLivraison(); });
    QObject::connect(ui->livBtnPdf,        &QPushButton::clicked, page, [this] { exporterBordereau(); });
    QObject::connect(ui->livBtnExporterListe, &QPushButton::clicked, page, [this] { exporterListe(); });
    QObject::connect(ui->livTableView,     &QTableView::clicked, page, [this](const QModelIndex &index) { remplirFormulaire(index); });
    QObject::connect(ui->livComboCommande, &QComboBox::currentIndexChanged, page, [this](int index) { commandeChoisie(index); });
    // Livreur : liste déroulante de tous les livreurs actifs de Personnel (base Oracle).
    // L'application en propose un automatiquement ; si l'utilisateur en choisit un lui-même, on garde son choix.
    ui->livComboChauffeur->setMaxVisibleItems(8);      // liste défilante au-delà de 8 livreurs
    QObject::connect(ui->livComboChauffeur, &QComboBox::activated, page, [this] { livreurChoisiManuellement(); });
    QObject::connect(ui->livDateTimeEditArrivee, &QDateTimeEdit::dateTimeChanged, page, [this] { proposerLivreur(); });
    // Recherche / filtres / tri : mise à jour immédiate
    QObject::connect(ui->livLineEditRecherche, &QLineEdit::textChanged, page, [this] { actualiser(); });
    QObject::connect(ui->livComboFiltreStatut, &QComboBox::currentIndexChanged, page, [this] { actualiser(); });
    QObject::connect(ui->livComboFiltreZone,   &QComboBox::currentIndexChanged, page, [this] { actualiser(); });
    QObject::connect(ui->livComboTri,          &QComboBox::currentIndexChanged, page, [this] { actualiser(); });
    // Estimation du trajet dans le formulaire
    QObject::connect(ui->livLineEditArrivee, &QLineEdit::textChanged, page, [this] { majEstimation(); });
    QObject::connect(ui->livComboZone, &QComboBox::currentIndexChanged, page, [this] { majEstimation(); });
    QObject::connect(ui->livDateTimeEditDepart, &QDateTimeEdit::dateTimeChanged, page, [this] { majEstimation(); });
    // Bandeau d'alerte
    QObject::connect(ui->livBtnVoirRetards, &QPushButton::clicked, page, [this] { voirRetards(); });
    // Onglets
    QObject::connect(ui->livTabsLivraison, &QTabWidget::currentChanged, page, [this](int index) { ongletChange(index); });
    // Tournées & ETA
    QObject::connect(ui->livBtnCalculerTournee, &QPushButton::clicked, page, [this] { calculerTournee(); });
    QObject::connect(ui->livBtnOptimiser, &QPushButton::clicked, page, [this] { optimiserTournee(); });
    QObject::connect(ui->livBtnEnregistrerItineraire, &QPushButton::clicked, page, [this] { validerTournee(); });
    QObject::connect(ui->livBtnAlerterClients, &QPushButton::clicked, page, [this] { alerterClients(); });
    QObject::connect(ui->livComboTourneeLivreur, &QComboBox::currentIndexChanged, page, [this] { calculerTournee(); });
    QObject::connect(ui->livDateTournee, &QDateEdit::dateChanged, page, [this] { calculerTournee(); });
    // Traçabilité
    QObject::connect(ui->livLineEditHistorique, &QLineEdit::textChanged, page, [this] { actualiserHistorique(); });
    QObject::connect(ui->livCheckHistoriqueSelection, &QCheckBox::toggled, page, [this] { actualiserHistorique(); });
    QObject::connect(ui->livBtnActualiserHistorique, &QPushButton::clicked, page, [this] { actualiserHistorique(); });

    // Suivi en temps réel : recalcul de l'ETA et des alertes chaque minute
    minuterie = new QTimer(page);
    minuterie->setInterval(60 * 1000);
    QObject::connect(minuterie, &QTimer::timeout, page, [this] { tic(); });
    minuterie->start();
    tic();
}

// L'utilisateur choisit lui-même un livreur dans la liste (création) : on garde son choix
void Livraison::livreurChoisiManuellement()
{
    if (idSelectionne() >= 0) return;                  // modification : choix libre, déjà géré
    ui->livComboChauffeur->setProperty("manuel", true);
    proposerLivreur();
}

// Bouton « Voir » du bandeau d'alerte : affiche les livraisons triées par urgence
void Livraison::voirRetards()
{
    ui->livTabsLivraison->setCurrentWidget(ui->livTabPlanification);
    ui->livComboTri->setCurrentIndex(Livraison::TriStatut);
}

// Changement d'onglet : on ne recharge que l'onglet affiché
void Livraison::ongletChange(int)
{
    QWidget *onglet = ui->livTabsLivraison->currentWidget();
    if (onglet == ui->livTabStatistiques) rafraichirStatistiques();
    if (onglet == ui->livTabTracabilite) actualiserHistorique();
    if (onglet == pageBadge) actualiserBadge();
}

void Livraison::configurerApparence()
{
    const QList<QFrame *> cartes = {ui->livKpiTotal, ui->livKpiEnCours, ui->livKpiRetard, ui->livKpiLivrees, ui->livKpiPonctualite,
                                    ui->livStatDelai, ui->livStatDuree, ui->livStatCible, ui->livStatPonctualite};
    for (QFrame *f : cartes) {
        f->setProperty("role", "kpi");
        const QList<QLabel *> labels = f->findChildren<QLabel *>();
        for (QLabel *l : labels)
            l->setProperty("role", l->objectName().endsWith("Valeur") ? "kpiValeur" : "kpiTexte");
    }
    ui->livKpiRetard->setProperty("accent", "orange");
    ui->livKpiLivrees->setProperty("accent", "vert");
    ui->livKpiEnCours->setProperty("accent", "cyan");
    for (QFrame *f : {ui->livCardChartStatut, ui->livCardChartLivreur, ui->livCardCarte})
        f->setProperty("role", "carte");

    ui->livBtnSupprimer->setProperty("variante", "danger");
    ui->livBtnPdf->setProperty("variante", "sombre");
    ui->livBtnExporterListe->setProperty("variante", "sombre");
    ui->livBtnAlerterClients->setProperty("variante", "alerte");
    ui->livBtnNouveau->setProperty("variante", "clair");

    const QStyle *st = QApplication::style();
    ui->livBtnNouveau->setIcon(st->standardIcon(QStyle::SP_FileIcon));
    ui->livBtnAjouter->setIcon(st->standardIcon(QStyle::SP_DialogApplyButton));
    ui->livBtnModifier->setIcon(st->standardIcon(QStyle::SP_DialogSaveButton));
    ui->livBtnSupprimer->setIcon(st->standardIcon(QStyle::SP_TrashIcon));
    ui->livBtnPdf->setIcon(st->standardIcon(QStyle::SP_FileDialogDetailedView));
    ui->livBtnExporterListe->setIcon(st->standardIcon(QStyle::SP_FileDialogDetailedView));
    ui->livBtnOptimiser->setIcon(st->standardIcon(QStyle::SP_BrowserReload));
    ui->livBtnAlerterClients->setIcon(st->standardIcon(QStyle::SP_MessageBoxWarning));
    ui->livFrameAlerteRetard->hide();

    // Fond animé « eau » visible derrière les onglets : conteneurs rendus transparents
    animer(page, FondClair);                              // carte discrète
    animer(ui->livHeroLivraison, FondBandeau);            // en-tête : route + camions
    QList<QWidget *> transparents = {ui->livTabsLivraison, ui->livTabsLivraison->tabBar(), ui->livTabPlanification,
                                     ui->livTabStatistiques, ui->livTabTournee, ui->livTabTracabilite};
    QStackedWidget *pile = ui->livTabsLivraison->findChild<QStackedWidget *>();
    if (pile) transparents << pile;
    // Page défilante : la zone de défilement laisse voir le fond animé
    transparents << ui->livScroll << ui->livScroll->viewport() << ui->livScrollContenu;
    for (QWidget *w : transparents) w->setProperty("fond", "transparent");

    // Les propriétés dynamiques ci-dessus sont lues par la feuille de style : on la réapplique
    for (QWidget *w : page->findChildren<QWidget *>()) {
        w->style()->unpolish(w);
        w->style()->polish(w);
    }
}

void Livraison::appliquerTheme()
{
    rafraichirStatistiques();
    carte->update();
    page->update();
}

void Livraison::rechargerListes()
{
    remplirCombos(ui->livComboCommande->currentData().toInt(), ui->livComboChauffeur->currentData().toInt());
    remplirComboTournee();
    actualiser();
    rafraichirIndicateurs();
    majEstimation();                                   // livreur attribué selon les données à jour
}

// Livreurs = employés actifs au poste « Livreur » ; commandes = à livrer.
void Livraison::remplirCombos(int idCommandeEnCours, int idLivreurEnCours)
{
    const QSignalBlocker b1(ui->livComboCommande), b2(ui->livComboChauffeur);

    ui->livComboChauffeur->clear();
    for (const ChoixListe &c : Livraison::listeLivreurs())
        ui->livComboChauffeur->addItem(c.extra.isEmpty() ? c.libelle : c.libelle + "  (" + c.extra + ")", c.id);

    ui->livComboCommande->clear();
    for (const ChoixListe &c : Livraison::listeCommandes(idCommandeEnCours)) {
        ui->livComboCommande->addItem(c.libelle, c.id);
        ui->livComboCommande->setItemData(ui->livComboCommande->count() - 1, c.extra, Qt::UserRole + 1);
    }

    int i = ui->livComboChauffeur->findData(idLivreurEnCours);
    ui->livComboChauffeur->setCurrentIndex(i >= 0 ? i : (ui->livComboChauffeur->count() ? 0 : -1));
    i = ui->livComboCommande->findData(idCommandeEnCours);
    ui->livComboCommande->setCurrentIndex(i >= 0 ? i : (ui->livComboCommande->count() ? 0 : -1));

    ui->livComboChauffeur->setPlaceholderText("Aucun livreur : ajoutez-en dans Personnel");
    ui->livComboCommande->setPlaceholderText("Aucune commande à livrer");
}

void Livraison::remplirComboTournee()
{
    const int courant = ui->livComboTourneeLivreur->currentData().toInt();
    const QSignalBlocker b(ui->livComboTourneeLivreur);
    ui->livComboTourneeLivreur->clear();
    for (const ChoixListe &c : Livraison::listeLivreurs())
        ui->livComboTourneeLivreur->addItem(c.libelle, c.id);
    const int i = ui->livComboTourneeLivreur->findData(courant);
    if (i >= 0) ui->livComboTourneeLivreur->setCurrentIndex(i);
}

// Choix d'une commande : propose son adresse de livraison
void Livraison::commandeChoisie(int index)
{
    if (index < 0) return;
    const QString adr = ui->livComboCommande->itemData(index, Qt::UserRole + 1).toString();
    if (!adr.isEmpty() && idSelectionne() < 0) {
        ui->livLineEditArrivee->setText(adr);
        // zone déduite de l'adresse quand elle est connue
        const PointGeo p = Livraison::localiser(adr, QString());
        for (const QString &z : Livraison::zones())
            if (Livraison::localiser(z, QString()).nom == p.nom || adr.contains(z, Qt::CaseInsensitive)) {
                ui->livComboZone->setCurrentText(z);
                break;
            }
    }
}

// Estimation du trajet dépôt -> client (aide à la saisie de l'heure d'arrivée)
void Livraison::majEstimation()
{
    const PointGeo dest = Livraison::localiser(ui->livLineEditArrivee->text(), ui->livComboZone->currentText());
    const double km = Livraison::distanceKm(Livraison::depot(), dest);
    const int minutes = qRound(km / Livraison::VITESSE_MOYENNE_KMH * 60.0);
    ui->livLabelEstimation->setText(QString("≈ %1 km · %2 de trajet").arg(km, 0, 'f', 1).arg(duree(minutes)));

    // Nouvelle livraison : on propose une arrivée cohérente (trajet + 30 min de marge)
    if (idSelectionne() < 0) {
        const QDateTime depart = ui->livDateTimeEditDepart->dateTime();
        if (ui->livDateTimeEditArrivee->dateTime() < depart.addSecs(minutes * 60))
            ui->livDateTimeEditArrivee->setDateTime(depart.addSecs((minutes + 30) * 60));
        proposerLivreur();
    }
}

// Nouvelle livraison : le livreur n'est pas choisi à la main, il est attribué automatiquement.
// On affiche dès la saisie celui que l'application retiendra (zone + créneau du formulaire).
void Livraison::proposerLivreur()
{
    if (!ui || !labelAttribution) return;
    if (idSelectionne() >= 0) {                        // modification : pas d'attribution automatique
        labelAttribution->hide();
        return;
    }
    labelAttribution->show();
    if (ui->livComboChauffeur->property("manuel").toBool() && ui->livComboChauffeur->currentIndex() >= 0) {
        labelAttribution->setText(QString("👤 <b>Livreur choisi : %1</b><br>"
                                          "Contrôlé à l'enregistrement : libre sur ce créneau et 6 h max par jour. "
                                          "Cliquez sur « Nouveau » pour revenir à l'attribution automatique.")
            .arg(ui->livComboChauffeur->currentText().toHtmlEscaped()));
        return;
    }
    const QString zone = ui->livComboZone->currentText();
    const QDateTime depart = ui->livDateTimeEditDepart->dateTime();
    const QDateTime arrivee = ui->livDateTimeEditArrivee->dateTime();
    if (zone.isEmpty()) {
        labelAttribution->setText("🚚 <b>Livreur automatique :</b> choisissez d'abord une <b>Zone</b>.");
        return;
    }
    if (!depart.isValid() || arrivee <= depart) {
        labelAttribution->setText("🚚 <b>Livreur automatique :</b> l'arrivée prévue doit être après le départ prévu.");
        return;
    }

    const AttributionLivreur choix = Livraison::attribuerLivreur(zone, depart, arrivee);
    if (choix.trouve()) {
        const QSignalBlocker b(ui->livComboChauffeur);
        const int i = ui->livComboChauffeur->findData(choix.idEmploye);
        if (i >= 0) ui->livComboChauffeur->setCurrentIndex(i);
        labelAttribution->setText(QString("🚚 <b>Livreur attribué automatiquement : %1</b><br>"
                                          "Zone %2 · %3 livraison(s) en cours · %4 déjà prévues le %5 "
                                          "(max %6 h)")
            .arg(choix.nom.toHtmlEscaped(), zone.toHtmlEscaped()).arg(choix.enCours)
            .arg(duree(choix.minutesJour), depart.date().toString("dd/MM"))
            .arg(Livraison::MAX_MINUTES_TRAVAIL_JOUR / 60));
    } else {
        labelAttribution->setText(QString("⚠️ <b>Aucun livreur disponible</b> en zone %1 sur ce créneau "
                                          "(livreur de la zone, libre, et 6 h max par jour). "
                                          "Changez la zone ou l'heure, ou <b>choisissez un livreur dans la liste</b>.")
            .arg(zone.toHtmlEscaped()));
    }
}

// Une livraison n'est possible que si Personnel et Commandes ont fourni les données
bool Livraison::prerequisOk()
{
    if (ui->livComboChauffeur->count() == 0) {
        QMessageBox::warning(page, "Livreur manquant",
            "Aucun livreur disponible.\n\nDans Personnel, ajoutez un employé au poste « "
            + Livraison::POSTE_LIVREUR + " » avec le statut « Actif ».");
        return false;
    }
    if (ui->livComboCommande->count() == 0) {
        QMessageBox::warning(page, "Commande manquante",
            "Aucune commande à livrer.\n\nDans Commandes, ajoutez une commande "
            "(statut autre que « Livrée » ou « Annulée »).");
        return false;
    }
    return true;
}

void Livraison::afficherModele(QSqlQueryModel *nouveau)
{
    QSqlQueryModel *ancien = model;
    QItemSelectionModel *ancienneSelection = ui->livTableView->selectionModel();

    model = nouveau;
    model->setParent(page);
    ui->livTableView->setModel(model);
    for (int c = COL_VEHICULE; c < NB_COLONNES_LIVRAISON; ++c)
        ui->livTableView->setColumnHidden(c, true);
    ui->livTableView->setColumnHidden(COL_ZONE, true);          // visible dans le formulaire et filtrable
    QHeaderView *h = ui->livTableView->horizontalHeader();
    if (model->columnCount() > COL_CLIENT) {                    // lecture échouée : aucune colonne
        h->setSectionResizeMode(QHeaderView::ResizeToContents);
        h->setSectionResizeMode(COL_CLIENT, QHeaderView::Stretch);
    }

    delete ancienneSelection;
    delete ancien;
}

QString Livraison::valeur(int ligne, int colonne) const
{
    return model ? model->data(model->index(ligne, colonne)).toString() : QString();
}

// Valeur prête pour le HTML du PDF : « — » si vide, caractères spéciaux échappés
QString Livraison::celluleHtml(int ligne, int colonne) const
{
    const QString v = valeur(ligne, colonne);
    return v.isEmpty() ? QString("—") : v.toHtmlEscaped();
}

void Livraison::actualiser()
{
    afficherModele(Livraison::rechercher(ui->livLineEditRecherche->text(), ui->livComboFiltreStatut->currentText(),
                                         ui->livComboFiltreZone->currentText(),
                                         Livraison::Tri(ui->livComboTri->currentIndex())));
    ui->livGroupDetails->setTitle("Nouvelle livraison");
    ui->livComboChauffeur->setEnabled(true);           // création : proposé automatiquement, modifiable
}

void Livraison::viderFormulaire()
{
    ui->livLineEditVehicule->clear();
    ui->livLineEditDepart->setText(Livraison::depot().nom);
    ui->livLineEditArrivee->clear();
    const QDateTime debut(QDate::currentDate().addDays(1), QTime(8, 0));
    ui->livDateTimeEditDepart->setDateTime(debut);
    ui->livDateTimeEditArrivee->setDateTime(debut.addSecs(3 * 3600));
    ui->livComboStatut->setCurrentIndex(0);
    ui->livTableView->clearSelection();
    ui->livTableView->setCurrentIndex(QModelIndex());
    ui->livGroupDetails->setTitle("Nouvelle livraison");
    ui->livBtnAjouter->setEnabled(true);
    ui->livComboChauffeur->setEnabled(true);           // proposé automatiquement, mais modifiable
    ui->livComboChauffeur->setProperty("manuel", false);
    ui->livComboChauffeur->setToolTip("Proposé automatiquement (même zone, disponible, le moins de livraisons "
                                      "en cours, 6 h max par jour). Vous pouvez choisir un autre livreur.");
    commandeChoisie(ui->livComboCommande->currentIndex());
    majEstimation();
}

void Livraison::nouvelleLivraison()
{
    viderFormulaire();
    remplirCombos(0, 0);
    commandeChoisie(ui->livComboCommande->currentIndex());
    majEstimation();                                   // affiche le livreur attribué automatiquement
    ui->livLineEditVehicule->setFocus();
}

Livraison Livraison::livraisonDepuisFormulaire(int id) const
{
    QString livreur = ui->livComboChauffeur->currentText();
    const int p = livreur.indexOf("  (");
    if (p > 0) livreur.truncate(p);                    // retire le téléphone affiché
    return Livraison(id,
                     ui->livComboCommande->currentData().toInt(),
                     ui->livComboChauffeur->currentData().toInt(),
                     livreur,
                     ui->livLineEditVehicule->text(),
                     ui->livComboZone->currentText(),
                     ui->livLineEditDepart->text(),
                     ui->livLineEditArrivee->text(),
                     ui->livDateTimeEditDepart->dateTime(),
                     ui->livDateTimeEditArrivee->dateTime(),
                     ui->livComboStatut->currentText());
}

int Livraison::idSelectionne() const
{
    if (!model) return -1;
    const QModelIndex idx = ui->livTableView->currentIndex();
    if (!idx.isValid()) return -1;
    return valeur(idx.row(), COL_ID).toInt();
}

// ---------- AJOUTER (Create) ----------
void Livraison::ajouterLivraison()
{
    if (!prerequisOk()) return;
    if (idSelectionne() >= 0) {
        QMessageBox::information(page, "Planifier",
            "Une livraison existante est sélectionnée.\nCliquez sur « Nouveau » pour en planifier une autre, "
            "ou sur « Enregistrer » pour modifier celle-ci.");
        return;
    }
    Livraison L = livraisonDepuisFormulaire(0);
    const QString erreur = L.verifier(true);
    if (!erreur.isEmpty()) {
        QMessageBox::warning(page, "Contrôle de saisie", erreur);
        return;
    }

    // Livreur choisi à la main dans la liste : on le garde (créneau et 6 h max vérifiés par L.ajouter())
    if (ui->livComboChauffeur->property("manuel").toBool()) {
        if (L.ajouter()) {
            const QString nom = L.getLivreur();
            viderFormulaire();
            remplirCombos(0, 0);
            majEstimation();
            actualiser();
            rafraichirIndicateurs();
            QMessageBox::information(page, "Livraison planifiée",
                QString("La livraison n° %1 a été planifiée.\nLa commande liée est passée « %2 ».\n\n"
                        "Livreur choisi : %3")
                    .arg(L.getId()).arg(Livraison::statutCommandePour(L.getStatut()), nom));
        } else {
            QMessageBox::critical(page, "Échec", "La livraison n'a pas été enregistrée.\n\n" + L.getErreurSql());
        }
        return;
    }

    // Attribution automatique : l'application choisit elle-même le livreur
    QString raison;
    const AttributionLivreur choix = Livraison::attribuerLivreur(ui->livComboZone->currentText(),
        ui->livDateTimeEditDepart->dateTime(), ui->livDateTimeEditArrivee->dateTime(), &raison);
    if (!choix.trouve()) {
        QMessageBox::warning(page, "Aucun livreur disponible",
            raison + "\n\nVous pouvez aussi choisir vous-même un livreur dans la liste « Livreur ».");
        return;
    }
    L.affecterLivreur(choix.idEmploye, choix.nom);
    const int i = ui->livComboChauffeur->findData(choix.idEmploye);
    if (i >= 0) ui->livComboChauffeur->setCurrentIndex(i);

    const int minutesTotal = choix.minutesJour
        + int(ui->livDateTimeEditDepart->dateTime().secsTo(ui->livDateTimeEditArrivee->dateTime()) / 60);
    if (L.ajouter()) {
        viderFormulaire();
        remplirCombos(0, 0);
        majEstimation();                               // nouveau livreur proposé pour la suite
        actualiser();
        rafraichirIndicateurs();
        QMessageBox::information(page, "Livraison planifiée",
            QString("La livraison n° %1 a été planifiée.\nLa commande liée est passée « %2 ».\n\n"
                    "Livreur attribué automatiquement : %3\n"
                    "• même zone, libre sur ce créneau ;\n"
                    "• %4 livraison(s) en cours avant celle-ci (le moins chargé) ;\n"
                    "• %5 de travail ce jour-là avec cette livraison (maximum %6 h).")
                .arg(L.getId()).arg(Livraison::statutCommandePour(L.getStatut()), choix.nom)
                .arg(choix.enCours).arg(duree(minutesTotal))
                .arg(Livraison::MAX_MINUTES_TRAVAIL_JOUR / 60));
    } else {
        QMessageBox::critical(page, "Échec", "La livraison n'a pas été enregistrée.\n\n" + L.getErreurSql());
    }
}

// ---------- MODIFIER (Update) ----------
void Livraison::modifierLivraison()
{
    const int id = idSelectionne();
    if (id < 0) {                                      // aucune livraison sélectionnée : c'est une nouvelle
        ajouterLivraison();
        return;
    }
    Livraison L = livraisonDepuisFormulaire(id);
    const QString erreur = L.verifier();
    if (!erreur.isEmpty()) {
        QMessageBox::warning(page, "Contrôle de saisie", erreur);
        return;
    }
    if (L.modifier()) {
        remplirCombos(L.getIdCommande(), L.getIdEmploye());
        actualiser();
        rafraichirIndicateurs();
        if (!m_tournee.isEmpty()) calculerTournee();
        QMessageBox::information(page, "Modification enregistrée",
            QString("La livraison n° %1 a été mise à jour.").arg(id));
    } else {
        QMessageBox::critical(page, "Échec", "La modification n'a pas été enregistrée.\n\n" + L.getErreurSql());
    }
}

// ---------- SUPPRIMER (Delete) ----------
void Livraison::supprimerLivraison()
{
    const int id = idSelectionne();
    if (id < 0) {
        QMessageBox::warning(page, "Sélection requise", "Sélectionnez une livraison dans le tableau.");
        return;
    }
    QMessageBox box(QMessageBox::Question, "Confirmer la suppression",
        QString("Supprimer définitivement la livraison n° %1 ?\n\n"
                "Sa commande redeviendra « En attente » si elle n'a pas été livrée.\n"
                "La suppression reste visible dans l'onglet Traçabilité.").arg(id),
        QMessageBox::NoButton, page);
    QPushButton *oui = box.addButton("Supprimer", QMessageBox::AcceptRole);
    box.setDefaultButton(box.addButton("Annuler", QMessageBox::RejectRole));
    box.exec();
    if (box.clickedButton() != oui) return;

    if (supprimer(id)) {
        viderFormulaire();
        remplirCombos(0, 0);
        actualiser();
        rafraichirIndicateurs();
        QMessageBox::information(page, "Suppression", QString("La livraison n° %1 a été supprimée.").arg(id));
    } else {
        QMessageBox::critical(page, "Échec", "Suppression non effectuée.\n\n" + getErreurSql());
    }
}

// ---------- CLIC SUR UNE LIGNE : remplit le formulaire ----------
void Livraison::remplirFormulaire(const QModelIndex &index)
{
    if (!index.isValid()) return;
    const int r = index.row();

    remplirCombos(valeur(r, COL_COMMANDE).toInt(), valeur(r, COL_ID_LIVREUR).toInt());
    if (ui->livComboChauffeur->findData(valeur(r, COL_ID_LIVREUR).toInt()) < 0 && !valeur(r, COL_LIVREUR).isEmpty()) {
        // livreur devenu inactif : on l'affiche quand même pour ne pas perdre l'information
        ui->livComboChauffeur->addItem(valeur(r, COL_LIVREUR) + "  (inactif)", valeur(r, COL_ID_LIVREUR).toInt());
        ui->livComboChauffeur->setCurrentIndex(ui->livComboChauffeur->count() - 1);
    }
    if (ui->livComboZone->findText(valeur(r, COL_ZONE)) < 0 && !valeur(r, COL_ZONE).isEmpty())
        ui->livComboZone->addItem(valeur(r, COL_ZONE));
    ui->livComboZone->setCurrentText(valeur(r, COL_ZONE));
    ui->livComboStatut->setCurrentText(valeur(r, COL_STATUT));
    ui->livLineEditVehicule->setText(valeur(r, COL_VEHICULE));
    ui->livLineEditDepart->setText(valeur(r, COL_ADR_DEPART));
    ui->livLineEditArrivee->setText(valeur(r, COL_ADR_LIVRAISON));
    ui->livDateTimeEditDepart->setDateTime(QDateTime::fromString(valeur(r, COL_DEPART), FORMAT_DATE));
    ui->livDateTimeEditArrivee->setDateTime(QDateTime::fromString(valeur(r, COL_ARRIVEE), FORMAT_DATE));
    ui->livGroupDetails->setTitle(QString("Livraison n° %1 — %2").arg(valeur(r, COL_ID), valeur(r, COL_CLIENT)));
    ui->livComboChauffeur->setEnabled(true);           // réaffectation manuelle possible (6 h max contrôlées)
    ui->livComboChauffeur->setToolTip(QString());
    if (labelAttribution) labelAttribution->hide();
    majEstimation();
    if (ui->livCheckHistoriqueSelection->isChecked()) actualiserHistorique();
}

// ---------- INDICATEURS + BANDEAU D'ALERTE ----------
void Livraison::rafraichirIndicateurs()
{
    const StatsLivraison s = Livraison::statistiques();
    int planifEnCours = 0, retardees = 0, livrees = 0;
    for (const QPair<QString, int> &p : s.parStatut) {
        if (p.first == "Planifiée" || p.first == "En cours") planifEnCours += p.second;
        if (p.first == "Retardée") retardees = p.second;
        if (p.first == "Livrée") livrees = p.second;
    }
    const int depassees = Livraison::nombreEnRetard();
    ui->livKpiTotalValeur->setText(QString::number(s.total));
    ui->livKpiEnCoursValeur->setText(QString::number(planifEnCours));
    ui->livKpiRetardValeur->setText(QString::number(qMax(retardees, depassees)));
    ui->livKpiLivreesValeur->setText(QString::number(livrees));
    ui->livKpiPonctualiteValeur->setText(pourcentage(s.livreesALHeure, s.livrees));

    if (depassees > 0) {
        ui->livLabelAlerteRetard->setText(QString("<b>Alerte retard :</b> %1 livraison(s) active(s) ont dépassé "
                                               "leur heure de livraison prévue.").arg(depassees));
        ui->livFrameAlerteRetard->show();
    } else {
        ui->livFrameAlerteRetard->hide();
    }
}

// ---------- STATISTIQUES (Qt Charts) ----------
void Livraison::rafraichirStatistiques()
{
    const StatsLivraison s = Livraison::statistiques();

    ui->livStatDelaiValeur->setText(s.delaiMoyenHeures < 0 ? "—" : duree(s.delaiMoyenHeures * 60));
    ui->livStatDureeValeur->setText(duree(s.dureeMoyenneMinutes));
    ui->livStatCibleValeur->setText(pourcentage(s.livreesDansCible, s.livrees));
    ui->livStatPonctualiteValeur->setText(pourcentage(s.livreesALHeure, s.livrees));

    // Répartition par statut (anneau)
    QPieSeries *pie = new QPieSeries;
    pie->setHoleSize(0.45);
    pie->setPieSize(0.62);
    for (const QPair<QString, int> &p : s.parStatut) {
        if (p.second == 0) continue;
        QPieSlice *slice = pie->append(QString("%1 (%2)").arg(p.first).arg(p.second), p.second);
        slice->setColor(couleurStatut(p.first));
        slice->setBorderColor(Qt::white);
        slice->setLabelVisible(true);
        slice->setLabelPosition(QPieSlice::LabelOutside);
        slice->setLabelColor(Theme::sombre() ? QColor("#E3F1F8") : QColor("#14324A"));
    }
    QChart *c1 = new QChart;
    c1->addSeries(pie);
    c1->setTitle(QString("Livraisons par statut — %1 au total").arg(s.total));
    c1->setTitleFont(QFont("Segoe UI", 10, QFont::Bold));
    c1->legend()->setAlignment(Qt::AlignBottom);
    styliserGraphique(c1);
    c1->setBackgroundRoundness(10);
    QChart *ancien1 = chartStatut->chart();
    chartStatut->setChart(c1);
    delete ancien1;

    // Par transporteur (barres groupées)
    QBarSet *total = new QBarSet("Total");
    QBarSet *livr = new QBarSet("Livrées");
    QBarSet *ret = new QBarSet("En retard");
    total->setColor(Theme::sombre() ? QColor("#3D8BD9") : QColor("#0A4D8C"));
    livr->setColor(QColor("#2ECC71"));
    ret->setColor(QColor("#F39C12"));
    QStringList noms;
    int maxi = 1;
    for (const StatsLivraison::ParLivreur &l : s.parLivreur) {
        noms << l.nom;
        *total << l.total;
        *livr << l.livrees;
        *ret << l.retards;
        maxi = qMax(maxi, l.total);
    }
    QBarSeries *bars = new QBarSeries;
    bars->append(total);
    bars->append(livr);
    bars->append(ret);
    bars->setLabelsVisible(true);
    QChart *c2 = new QChart;
    c2->addSeries(bars);
    c2->setTitle("Livraisons par transporteur");
    c2->setTitleFont(QFont("Segoe UI", 10, QFont::Bold));
    QBarCategoryAxis *axeX = new QBarCategoryAxis;
    axeX->append(noms);
    QValueAxis *axeY = new QValueAxis;
    axeY->setRange(0, maxi + 1);
    axeY->setTickCount(qMin(maxi + 2, 8));
    axeY->setLabelFormat("%d");
    c2->addAxis(axeX, Qt::AlignBottom);
    c2->addAxis(axeY, Qt::AlignLeft);
    bars->attachAxis(axeX);
    bars->attachAxis(axeY);
    c2->legend()->setAlignment(Qt::AlignBottom);
    styliserGraphique(c2);
    c2->setBackgroundRoundness(10);
    QChart *ancien2 = chartLivreur->chart();
    chartLivreur->setChart(c2);
    delete ancien2;
}

// ---------- TOURNÉE : chargement + ETA ----------
void Livraison::calculerTournee()
{
    const int idLivreur = ui->livComboTourneeLivreur->currentData().toInt();
    m_tournee = idLivreur > 0 ? Livraison::tournee(idLivreur, ui->livDateTournee->date()) : QVector<Etape>();
    m_tourneeOptimisee = false;

    QVector<PointGeo> pts;
    QVector<int> ordre;
    for (int i = 0; i < m_tournee.size(); ++i) { pts << m_tournee[i].point; ordre << i; }
    m_kmInitial = Livraison::longueurItineraire(Livraison::depot(), pts, ordre);

    Livraison::calculerEta(m_tournee, Livraison::depot(), QDateTime::currentDateTime());
    afficherTournee();
}

void Livraison::optimiserTournee()
{
    if (m_tournee.size() < 2) {
        QMessageBox::information(page, "Optimisation",
            "Il faut au moins deux livraisons dans la tournée pour optimiser l'ordre de passage.");
        return;
    }
    // Les arrêts terminés et celui en cours (le camion y roule déjà) gardent leur place ;
    // on optimise les arrêts restants à partir du dernier point atteint.
    QVector<Etape> faits, restants;
    for (const Etape &e : m_tournee) {
        if (e.terminee() || e.statut == "En cours") faits << e;
        else restants << e;
    }
    PointGeo depart = Livraison::depot();
    for (const Etape &e : faits) if (e.statut != "Échouée") depart = e.point;
    if (restants.size() < 2) {
        QMessageBox::information(page, "Optimisation",
            "Il reste moins de deux arrêts à planifier : l'ordre de passage est déjà optimal.");
        return;
    }

    // Heure à laquelle le camion repart du dernier point atteint (ETA courante)
    Livraison::calculerEta(m_tournee, Livraison::depot(), QDateTime::currentDateTime());
    QDateTime heureDepart = QDateTime::currentDateTime();
    for (const Etape &e : m_tournee)
        if ((e.terminee() || e.statut == "En cours") && e.eta.isValid())
            heureDepart = qMax(heureDepart, e.eta.addSecs(Livraison::DUREE_ARRET_MIN * 60));

    QVector<PointGeo> pts;
    QVector<QDateTime> echeances;
    for (const Etape &e : restants) { pts << e.point; echeances << e.arriveePrevue; }
    const QVector<int> ordre = Livraison::optimiserItineraire(depart, pts, echeances, heureDepart);

    QVector<Etape> resultat = faits;
    for (int i : ordre) resultat << restants[i];
    m_tournee = resultat;
    m_tourneeOptimisee = true;
    Livraison::calculerEta(m_tournee, Livraison::depot(), QDateTime::currentDateTime());
    afficherTournee();
}

void Livraison::afficherTournee()
{
    QTableWidget *t = ui->livTableTournee;
    t->setRowCount(m_tournee.size());
    double km = 0;
    int retards = 0;
    for (int i = 0; i < m_tournee.size(); ++i) {
        const Etape &e = m_tournee[i];
        km += e.statut == "Échouée" ? 0 : e.kmDepuisPrecedent;
        const bool enRetard = !e.terminee() && e.retardMinutes > Livraison::TOLERANCE_RETARD_MIN;
        if (enRetard) ++retards;

        QString ecart;
        if (!e.eta.isValid()) ecart = "—";
        else if (e.retardMinutes > 0) ecart = "+" + duree(e.retardMinutes);
        else ecart = "à l'heure";

        const QStringList cellules = {
            QString::number(i + 1), QString::number(e.idLivraison),
            e.client.isEmpty() ? "—" : e.client, e.point.nom,
            QString::number(e.kmDepuisPrecedent, 'f', 1),
            e.arriveePrevue.toString("HH:mm"),
            e.eta.isValid() ? e.eta.toString("HH:mm") + (e.statut == "Livrée" ? " (réelle)" : "") : "—",
            e.statut == "Livrée" || e.statut == "Échouée" ? e.statut : ecart};
        for (int c = 0; c < cellules.size(); ++c) {
            QTableWidgetItem *item = new QTableWidgetItem(cellules[c]);
            item->setToolTip(e.adresse + " — statut : " + e.statut);
            if (c == 7) {
                item->setForeground(e.statut == "Échouée" ? QColor("#E74C3C")
                                    : enRetard ? QColor("#D35400")
                                    : QColor("#1E9E58"));
                QFont f = item->font();
                f.setBold(true);
                item->setFont(f);
            }
            t->setItem(i, c, item);
        }
    }

    if (m_tournee.isEmpty()) {
        ui->livLabelResumeTournee->setText(ui->livComboTourneeLivreur->count()
            ? "Aucune livraison prévue pour ce livreur ce jour-là."
            : "Aucun livreur actif : ajoutez un employé au poste « Livreur » dans Personnel.");
    } else {
        QString resume = QString("<b>%1 arrêt(s)</b> · <b>%2 km</b> depuis le dépôt · fin estimée <b>%3</b>")
                             .arg(m_tournee.size()).arg(km, 0, 'f', 1)
                             .arg(m_tournee.last().eta.isValid() ? m_tournee.last().eta.toString("HH:mm") : "—");
        if (m_tourneeOptimisee && m_kmInitial > 0.05) {
            const double gain = m_kmInitial - km;
            resume += gain >= 0.1
                ? QString(" · <span style='color:#1E9E58'><b>itinéraire optimisé : %1 km économisés (%2 %)</b></span>")
                      .arg(gain, 0, 'f', 1).arg(qRound(100.0 * gain / m_kmInitial))
                : QString(" · <span style='color:#1E9E58'><b>itinéraire optimisé : priorité aux heures promises "
                          "(%1 km)</b></span>").arg(km, 0, 'f', 1);
        }
        if (retards > 0)
            resume += QString(" · <span style='color:#D35400'><b>⚠ %1 arrêt(s) en retard</b></span>").arg(retards);
        resume += QString("<br><span style='color:#6B8193'>ETA recalculée automatiquement chaque minute "
                          "(vitesse moyenne %1 km/h, %2 min par arrêt) — dernier calcul à %3</span>")
                      .arg(Livraison::VITESSE_MOYENNE_KMH).arg(Livraison::DUREE_ARRET_MIN)
                      .arg(QTime::currentTime().toString("HH:mm"));
        ui->livLabelResumeTournee->setText(resume);
    }
    ui->livBtnEnregistrerItineraire->setEnabled(!m_tournee.isEmpty());
    ui->livBtnOptimiser->setEnabled(m_tournee.size() >= 2);
    ui->livBtnAlerterClients->setEnabled(retards > 0);
    carte->setTournee(Livraison::depot(), m_tournee);
}

void Livraison::validerTournee()
{
    if (m_tournee.isEmpty()) return;
    double km = 0;
    for (const Etape &e : m_tournee) km += e.statut == "Échouée" ? 0 : e.kmDepuisPrecedent;
    QString erreur;
    if (Livraison::enregistrerItineraire(m_tournee, km, &erreur)) {
        QMessageBox::information(page, "Tournée validée",
            QString("L'ordre de passage (%1 arrêts, %2 km) est enregistré pour %3.")
                .arg(m_tournee.size()).arg(km, 0, 'f', 1).arg(ui->livComboTourneeLivreur->currentText()));
        actualiserHistorique();
    } else {
        QMessageBox::critical(page, "Échec", "Itinéraire non enregistré.\n\n" + erreur);
    }
}

// Alerte client : passage au statut « Retardée » + message prêt à envoyer + traçabilité
void Livraison::alerterClients()
{
    QVector<Etape> enRetard;
    for (const Etape &e : m_tournee)
        if (!e.terminee() && e.retardMinutes > Livraison::TOLERANCE_RETARD_MIN) enRetard << e;
    if (enRetard.isEmpty()) return;

    QStringList messages;
    for (const Etape &e : enRetard)
        messages << QString("Livraison n° %1 — %2\n"
                            "Bonjour, votre livraison WaterFlow (commande n° %3) prévue à %4 arrivera "
                            "avec environ %5 de retard. Nouvelle heure estimée : %6. Merci de votre compréhension.")
                        .arg(e.idLivraison).arg(e.client).arg(e.idCommande)
                        .arg(e.arriveePrevue.toString("HH:mm"), duree(e.retardMinutes), e.eta.toString("HH:mm"));

    QDialog dlg(page);
    dlg.setWindowTitle("Alerte retard — clients concernés");
    dlg.resize(620, 420);
    QVBoxLayout *lay = new QVBoxLayout(&dlg);
    QLabel *info = new QLabel(QString("<b>%1 client(s)</b> vont être prévenus. Les livraisons passeront au statut "
                                    "« Retardée » et l'alerte sera enregistrée dans la traçabilité.").arg(enRetard.size()));
    info->setWordWrap(true);
    lay->addWidget(info);
    QPlainTextEdit *texte = new QPlainTextEdit(messages.join("\n\n"));
    lay->addWidget(texte);
    QDialogButtonBox *boutons = new QDialogButtonBox;
    boutons->addButton("Confirmer et copier les messages", QDialogButtonBox::AcceptRole);
    boutons->addButton("Annuler", QDialogButtonBox::RejectRole);
    lay->addWidget(boutons);
    QObject::connect(boutons, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(boutons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    if (dlg.exec() != QDialog::Accepted) return;

    QApplication::clipboard()->setText(texte->toPlainText());
    int ok = 0;
    for (const Etape &e : enRetard) {
        const QString motif = QString("Alerte client : retard estimé %1, ETA %2")
                                  .arg(duree(e.retardMinutes), e.eta.toString("dd/MM HH:mm"));
        if (e.statut == "Retardée") {
            Livraison::enregistrerHistorique(e.idLivraison, "Alerte client", e.statut, e.statut, motif);
            ++ok;
        } else if (Livraison::changerStatut(e.idLivraison, "Retardée", motif)) {
            ++ok;
        }
    }
    actualiser();
    rafraichirIndicateurs();
    calculerTournee();
    QMessageBox::information(page, "Alerte envoyée",
        QString("%1 livraison(s) signalée(s) en retard.\nLes messages clients sont copiés dans le presse-papiers.")
            .arg(ok));
}

// Suivi en temps réel : horloge, bandeau, ETA
void Livraison::tic()
{
    ui->livLabelHorloge->setText(QLocale(QLocale::French).toString(QDateTime::currentDateTime(), "dddd d MMMM yyyy · HH:mm"));
    rafraichirIndicateurs();
    if (!m_tournee.isEmpty()) {
        Livraison::calculerEta(m_tournee, Livraison::depot(), QDateTime::currentDateTime());
        afficherTournee();
    }
}

// ---------- TRAÇABILITÉ ----------
void Livraison::actualiserHistorique()
{
    if (!Livraison::historiqueDisponible()) {
        ui->livLineEditHistorique->setPlaceholderText("Traçabilité indisponible : table HISTORIQUE_LIVRAISON absente "
                                                   "(exécuter sql/04_livraison_avance.sql)");
        return;
    }
    const int id = ui->livCheckHistoriqueSelection->isChecked() ? qMax(0, idSelectionne()) : 0;
    QSqlQueryModel *nouveau = Livraison::afficherHistorique(id, ui->livLineEditHistorique->text());
    nouveau->setParent(page);
    QItemSelectionModel *ancienneSel = ui->livTableHistorique->selectionModel();
    ui->livTableHistorique->setModel(nouveau);
    delete ancienneSel;
    delete modelHistorique;
    modelHistorique = nouveau;
    ui->livTableHistorique->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->livTableHistorique->horizontalHeader()->setStretchLastSection(true);
}

// ---------- BORDEREAU PDF ----------
void Livraison::exporterBordereau()
{
    const int r = ui->livTableView->currentIndex().row();
    if (r < 0 || !model) {
        QMessageBox::warning(page, "Sélection requise", "Sélectionnez une livraison dans le tableau.");
        return;
    }

    QString fichier = QFileDialog::getSaveFileName(page, "Enregistrer le bordereau",
                                                   "bordereau_livraison_" + valeur(r, COL_ID) + ".pdf", "PDF (*.pdf)");
    if (fichier.isEmpty()) return;
    if (!fichier.endsWith(".pdf", Qt::CaseInsensitive)) fichier += ".pdf";

    const PointGeo dest = Livraison::localiser(valeur(r, COL_ADR_LIVRAISON), valeur(r, COL_ZONE));
    const double km = Livraison::distanceKm(Livraison::depot(), dest);
    const QString html = enteteHtml("Bordereau de livraison n° " + celluleHtml(r, COL_ID))
        + "<p>Statut : <b style='color:" + couleurStatut(valeur(r, COL_STATUT)).name() + "'>" + celluleHtml(r, COL_STATUT) + "</b></p>"
        + "<table width='100%' cellspacing='0' cellpadding='0' style='border:1px solid #CFE6F1'>"
        + ligneBordereau("Commande", "n° " + celluleHtml(r, COL_COMMANDE)) + ligneBordereau("Client", celluleHtml(r, COL_CLIENT))
        + ligneBordereau("Livreur", celluleHtml(r, COL_LIVREUR)) + ligneBordereau("Véhicule", celluleHtml(r, COL_VEHICULE))
        + ligneBordereau("Zone", celluleHtml(r, COL_ZONE)) + ligneBordereau("Adresse de départ", celluleHtml(r, COL_ADR_DEPART))
        + ligneBordereau("Adresse de livraison", celluleHtml(r, COL_ADR_LIVRAISON))
        + ligneBordereau("Distance estimée", QString("%1 km").arg(km, 0, 'f', 1))
        + ligneBordereau("Départ prévu", celluleHtml(r, COL_DEPART)) + ligneBordereau("Livraison prévue", celluleHtml(r, COL_ARRIVEE))
        + ligneBordereau("Livrée le", celluleHtml(r, COL_REELLE)) + "</table>"
        + "<br><br><table width='100%' cellspacing='0' cellpadding='10'><tr>"
          "<td width='50%' style='border:1px solid #CFE6F1;height:90px;vertical-align:top'><b>Signature du livreur</b></td>"
          "<td width='50%' style='border:1px solid #CFE6F1;height:90px;vertical-align:top'><b>Signature et cachet du client</b></td>"
          "</tr></table><p style='color:#7F8C8D;font-size:8pt'>Document généré par WaterFlow. "
          "Toute réserve doit être notée sur ce bordereau au moment de la réception.</p>";
    imprimerPdf(html, fichier, QPageLayout::Portrait);
    Livraison::enregistrerHistorique(valeur(r, COL_ID).toInt(), "Bordereau PDF", QString(), QString(), fichier);
    QMessageBox::information(page, "PDF", "Bordereau enregistré :\n" + QDir::toNativeSeparators(fichier));
}

// ---------- LISTE PDF (filtres appliqués) ----------
void Livraison::exporterListe()
{
    if (!model || model->rowCount() == 0) {
        QMessageBox::information(page, "Export", "Aucune livraison à exporter avec les filtres actuels.");
        return;
    }
    QString fichier = QFileDialog::getSaveFileName(page, "Exporter la liste des livraisons",
        "livraisons_" + QDate::currentDate().toString("yyyyMMdd") + ".pdf", "PDF (*.pdf)");
    if (fichier.isEmpty()) return;
    if (!fichier.endsWith(".pdf", Qt::CaseInsensitive)) fichier += ".pdf";

    QString filtres = "Statut : " + ui->livComboFiltreStatut->currentText() + " · Zone : "
                      + ui->livComboFiltreZone->currentText() + " · " + ui->livComboTri->currentText();
    if (!ui->livLineEditRecherche->text().trimmed().isEmpty())
        filtres += " · Recherche : « " + ui->livLineEditRecherche->text().trimmed() + " »";

    const QList<int> colonnes = {COL_ID, COL_COMMANDE, COL_CLIENT, COL_LIVREUR, COL_VEHICULE, COL_ZONE,
                                 COL_DEPART, COL_ARRIVEE, COL_STATUT};
    QString html = enteteHtml(QString("Liste des livraisons (%1)").arg(model->rowCount()))
                   + "<p style='color:#5B6B7B'>" + filtres.toHtmlEscaped() + "</p>"
                   + "<table width='100%' cellspacing='0' cellpadding='5' style='border-collapse:collapse'><tr>";
    for (int c : colonnes)
        html += "<th style='background:#0A4D8C;color:white;text-align:left'>"
                + model->headerData(c, Qt::Horizontal).toString().toHtmlEscaped() + "</th>";
    html += "</tr>";
    for (int r = 0; r < model->rowCount(); ++r) {
        html += QString("<tr style='background:%1'>").arg(r % 2 ? "#E6F4FA" : "#FFFFFF");
        for (int c : colonnes) {
            const QString v = valeur(r, c).toHtmlEscaped();
            html += c == COL_STATUT
                ? "<td style='color:" + couleurStatut(valeur(r, c)).name() + ";font-weight:bold'>" + v + "</td>"
                : "<td>" + v + "</td>";
        }
        html += "</tr>";
    }
    html += "</table>";
    imprimerPdf(html, fichier, QPageLayout::Landscape);
    QMessageBox::information(page, "PDF", "Liste exportée :\n" + QDir::toNativeSeparators(fichier));
}

// =====================================================================================
// Badge RFID : un livreur a passé sa carte sur le lecteur Arduino.
// Si l'utilisateur n'est pas sur l'onglet « Badge RFID », une notification s'affiche 5 s.
void Livraison::livreurBadge(const ResultatBadge &r)
{
    if (ui->livTabsLivraison->currentWidget() == pageBadge && page->isVisible()) return;

    QWidget *fenetre = page->window();
    if (!toastBadge) {
        toastBadge = new QLabel(fenetre);
        toastBadge->setTextFormat(Qt::RichText);
        toastBadge->setAttribute(Qt::WA_TransparentForMouseEvents);
    }
    QString couleur = "#E74C3C";
    if (r.etat == ResultatBadge::Disponible) couleur = "#2ECC71";
    else if (r.etat == ResultatBadge::Occupe) couleur = "#F39C12";
    const QString qui = r.etat == ResultatBadge::Inconnue ? "Carte " + r.uid : r.nom;
    toastBadge->setText("<b>Badge RFID</b><br>" + qui.toHtmlEscaped() + " — <b>" + r.libelleEtat() + "</b>");
    toastBadge->setStyleSheet(QString("QLabel { background:%1; color:white; border-radius:10px; "
                                      "padding:10px 16px; font-size:11pt; }").arg(couleur));
    toastBadge->adjustSize();
    toastBadge->move(fenetre->width() - toastBadge->width() - 24, 24);
    toastBadge->raise();
    toastBadge->show();
    QTimer::singleShot(5000, toastBadge, &QLabel::hide);
}
