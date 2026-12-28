// Test d'intégration : Personnel -> Commandes -> Livraisons, via les vraies classes et ODBC.
#include <QCoreApplication>
#include <QSqlQuery>
#include <QDebug>
#include "../connection.h"
#include "../commande.h"
#include "../employe.h"
#include "../livraison.h"

using PointGeo = Livraison::PointGeo;
using Etape = Livraison::Etape;
using ChoixListe = Livraison::ChoixListe;
using AttributionLivreur = Livraison::AttributionLivreur;

static int echecs = 0;
static void verifier(bool ok, const QString &msg) {
    qInfo().noquote() << (ok ? "  OK    " : "  ECHEC ") + msg;
    if (!ok) ++echecs;
}
static QString val(const QString &sql) {
    QSqlQuery q; q.exec(sql); return q.next() ? q.value(0).toString() : QString("<aucun>");
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    verifier(Connection::createInstance().createConnection(), "Connexion Oracle");
    verifier(Livraison::verifierSchema(), "schéma (SEQ_LIVRAISON, ID_COMMANDE, HISTORIQUE_LIVRAISON, ORDRE_TOURNEE, ZONE_LIVREUR)");

    qInfo() << "0) Itinéraire / ETA (logique pure)";
    verifier(Livraison::localiser("Tunis, Lac 2", "").nom == "Lac 2", "géolocalisation par adresse (Lac 2)");
    verifier(Livraison::localiser("adresse inconnue", "Ariana").nom == "Ariana", "repli sur la zone (Ariana)");
    {
        const QVector<PointGeo> pts = {Livraison::localiser("La Marsa", ""), Livraison::localiser("Mégrine", ""),
                                       Livraison::localiser("Ariana", ""), Livraison::localiser("Ezzahra", "")};
        const QVector<int> naif = {0, 1, 2, 3};
        const QVector<int> opt = Livraison::optimiserItineraire(Livraison::depot(), pts);
        const double kn = Livraison::longueurItineraire(Livraison::depot(), pts, naif), ko = Livraison::longueurItineraire(Livraison::depot(), pts, opt);
        verifier(opt.size() == 4 && ko <= kn, QString("optimisation : %1 km -> %2 km").arg(kn, 0, 'f', 1).arg(ko, 0, 'f', 1));
        QVector<Etape> et(2);
        const QDateTime t0(QDate::currentDate(), QTime(8, 0));
        et[0].point = pts[0]; et[0].statut = "Livrée"; et[0].livreeLe = t0.addSecs(3600); et[0].departPrevu = t0;
        et[0].arriveePrevue = t0.addSecs(1800);
        et[1].point = pts[2]; et[1].statut = "En cours"; et[1].departPrevu = t0; et[1].arriveePrevue = t0.addSecs(7200);
        Livraison::calculerEta(et, Livraison::depot(), t0.addSecs(3700));
        verifier(et[0].eta == et[0].livreeLe && et[0].retardMinutes == 30, "ETA d'un arrêt livré = heure réelle (+30 min)");
        verifier(et[1].eta > t0.addSecs(3700), "ETA de l'arrêt suivant recalculée après l'heure actuelle");
    }

    qInfo() << "1) Personnel : nouveau livreur";
    Employe e(0, "TESTEUR", "Livreur", "Livreur", "Logistique", QDate(2025, 1, 1),
              "22 000 000", "testeur@waterflow.tn", "Matin", "Actif");
    verifier(e.ajouter(), "Employe::ajouter (poste Livreur) " + e.erreur());
    bool trouve = false;
    for (const ChoixListe &c : Livraison::listeLivreurs()) if (c.id == e.getID()) trouve = true;
    verifier(trouve, "le livreur apparaît dans la liste des livreurs");
    bool congeVisible = false;
    for (const ChoixListe &c : Livraison::listeLivreurs()) if (c.id == 6) congeVisible = true;
    verifier(!congeVisible, "le livreur en congé (id 6) n'apparaît pas");

    qInfo() << "2) Commandes : nouvelle commande « guiza »";
    Commande c(0, "guiza", "maryoul", 10, QDate::currentDate(), "Tunis, Bardo",
               QDate::currentDate().addDays(2), "En attente", 150.5);
    verifier(c.ajouter(), "Commande::ajouter " + c.erreur());
    trouve = false;
    for (const ChoixListe &x : Livraison::listeCommandes(0)) if (x.id == c.getId()) trouve = true;
    verifier(trouve, "la commande apparaît dans la liste des commandes à livrer");
    Commande ca(0, "Test accents", "Bonbonne 19L", 5, QDate::currentDate(), "Sfax",
                QDate::currentDate().addDays(1), "En préparation", 50);
    verifier(ca.ajouter(), "statut accentué « En préparation » accepté " + ca.erreur());

    qInfo() << "3) Livraisons : création";
    const QDateTime dep(QDate::currentDate().addDays(1), QTime(8, 0));
    Livraison L(0, c.getId(), e.getID(), "Livreur Testeur", "999 TUN 0001", "Tunis Nord",
                "Dépôt WaterFlow", "Tunis, Bardo", dep, dep.addSecs(3 * 3600), "Planifiée");
    verifier(L.verifier().isEmpty(), "contrôle de saisie " + L.verifier());
    verifier(L.ajouter(), "Livraison::ajouter (statut Planifiée) " + L.getErreurSql());
    const QString id = QString::number(L.getId()), idc = QString::number(c.getId());
    verifier(val("SELECT ID_COMMANDE FROM LIVRAISON WHERE ID_LIVRAISON=" + id) == idc,
             "clé étrangère LIVRAISON.ID_COMMANDE renseignée");
    verifier(val("SELECT STATUT FROM COMMANDE WHERE ID_COMMANDE=" + idc) == "En préparation",
             "commande passée « En préparation »");
    verifier(val("SELECT TRANSPORTEUR_ASSIGNE FROM COMMANDE WHERE ID_COMMANDE=" + idc) == "Livreur Testeur",
             "transporteur de la commande = livreur");
    trouve = false;
    for (const ChoixListe &x : Livraison::listeCommandes(0)) if (x.id == c.getId()) trouve = true;
    verifier(!trouve, "la commande n'est plus proposée pour une autre livraison");

    qInfo() << "4) Règles métier";
    Livraison L2(0, 3, e.getID(), "Livreur Testeur", "999 TUN 0001", "Ariana", "Dépôt", "Ariana",
                 dep.addSecs(3600), dep.addSecs(5 * 3600), "Planifiée");
    verifier(!L2.ajouter(), "créneau qui chevauche refusé : " + L2.getErreurSql());
    verifier(!c.supprimer(c.getId()), "commande liée à une livraison non supprimable : " + c.erreur());

    qInfo() << "4 bis) Attribution automatique du livreur (zone, charge, 6 h max)";
    {
        const QString zt = "Zone Test Attribution";
        QSqlQuery u;
        u.prepare("UPDATE EMPLOYE SET ZONE_LIVREUR = :z WHERE ID_EMPLOYE = :e");
        u.bindValue(":z", zt); u.bindValue(":e", e.getID());
        verifier(u.exec(), "zone du livreur testeur renseignée (EMPLOYE.ZONE_LIVREUR)");

        // Le testeur a déjà la livraison L (3 h, demain 08:00-11:00, « Planifiée »)
        const QDateTime apres(dep.date(), QTime(12, 0));
        AttributionLivreur a = Livraison::attribuerLivreur(zt, apres, apres.addSecs(3 * 3600));
        verifier(a.idEmploye == e.getID() && a.enCours == 1 && a.minutesJour == 180,
                 QString("seul livreur de la zone choisi (1 en cours, 3 h ce jour) -> %1").arg(a.nom));
        a = Livraison::attribuerLivreur(zt, apres, apres.addSecs(4 * 3600));
        verifier(!a.trouve(), "3 h + 4 h > 6 h : aucun livreur proposé");
        a = Livraison::attribuerLivreur(zt, dep.addSecs(3600), dep.addSecs(2 * 3600));
        verifier(!a.trouve(), "créneau qui chevauche : livreur non disponible");
        a = Livraison::attribuerLivreur("Zone sans livreur", apres, apres.addSecs(3600));
        verifier(!a.trouve(), "autre zone : aucun livreur proposé");

        Livraison trop(0, ca.getId(), e.getID(), "Livreur Testeur", "999 TUN 0001", zt, "Dépôt", "Sfax",
                       apres, apres.addSecs(4 * 3600), "Planifiée");
        verifier(!trop.ajouter(), "enregistrement refusé au-delà de 6 h : " + trop.getErreurSql());

        Employe e2(0, "TESTEUR2", "Livreur", "Livreur", "Logistique", QDate(2025, 1, 1),
                   "22 000 001", "testeur2@waterflow.tn", "Matin", "Actif");
        verifier(e2.ajouter(), "second livreur " + e2.erreur());
        u.bindValue(":z", zt); u.bindValue(":e", e2.getID());
        u.exec();
        a = Livraison::attribuerLivreur(zt, apres, apres.addSecs(3600));
        verifier(a.idEmploye == e2.getID() && a.enCours == 0,
                 "répartition de charge : le livreur sans livraison en cours est choisi");
        verifier(e2.supprimer(e2.getID()), "suppression du second livreur " + e2.erreur());
    }

    qInfo() << "5) Livraisons : modification -> Livrée";
    Livraison L3(L.getId(), c.getId(), e.getID(), "Livreur Testeur", "999 TUN 0001", "Tunis Nord",
                 "Dépôt WaterFlow", "Tunis, Bardo", dep, dep.addSecs(3 * 3600), "Livrée");
    verifier(L3.modifier(), "Livraison::modifier " + L3.getErreurSql());
    verifier(val("SELECT STATUT FROM COMMANDE WHERE ID_COMMANDE=" + idc) == "Livrée", "commande passée « Livrée »");
    verifier(val("SELECT COUNT(*) FROM LIVRAISON WHERE ID_LIVRAISON=" + id + " AND DATE_LIVRAISON_REELLE IS NOT NULL") == "1",
             "date de livraison réelle remplie");
    Livraison L4(L.getId(), c.getId(), e.getID(), "Livreur Testeur", "999 TUN 0001", "Tunis Nord",
                 "Dépôt WaterFlow", "Tunis, Bardo", dep, dep.addSecs(3 * 3600), "Échouée");
    verifier(L4.modifier(), "statut « Échouée » accepté " + L4.getErreurSql());
    verifier(val("SELECT STATUT FROM COMMANDE WHERE ID_COMMANDE=" + idc) == "En attente", "commande repassée « En attente »");
    trouve = false;
    for (const ChoixListe &x : Livraison::listeCommandes(0)) if (x.id == c.getId()) trouve = true;
    verifier(trouve, "après échec, la commande peut être replanifiée");
    verifier(val("SELECT COUNT(*) FROM HISTORIQUE_LIVRAISON WHERE ID_LIVRAISON=" + id).toInt() >= 3,
             "historique : création + changements de statut tracés");
    verifier(Livraison::statistiques().total >= 1, "statistiques calculées");
    verifier(Livraison::tournee(e.getID(), dep.date()).size() == 1, "tournée du livreur pour le jour");

    qInfo() << "6) Lecture (tableau Livraisons)";
    QSqlQueryModel *m = Livraison::rechercher("testeur", "");
    verifier(m->rowCount() == 1 && m->index(0, 2).data().toString() == "guiza",
             "recherche par livreur -> 1 ligne, client guiza");
    delete m;

    qInfo() << "7) Nettoyage";
    Livraison tmp;
    verifier(tmp.supprimer(L.getId()), "Livraison::supprimer " + tmp.getErreurSql());
    verifier(val("SELECT COUNT(*) FROM LIVRAISON WHERE ID_LIVRAISON=" + id) == "0", "livraison supprimée");
    verifier(c.supprimer(c.getId()), "Commande::supprimer (plus liée) " + c.erreur());
    verifier(ca.supprimer(ca.getId()), "suppression commande accents");
    verifier(e.supprimer(e.getID()), "Employe::supprimer " + e.erreur());
    { QSqlQuery q; q.exec("DELETE FROM HISTORIQUE_LIVRAISON WHERE ID_LIVRAISON=" + id); }  // données de test

    qInfo().noquote() << QString("\n%1 échec(s)").arg(echecs);
    return echecs ? 1 : 0;
}
