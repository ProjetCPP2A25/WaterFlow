#include "equipement.h"
#include "connection.h"
#include <QDate>
#include <QSqlRecord>
#include <QTextStream>

static bool fail(const QSqlQuery &q, QString *erreur) {
    if (erreur) *erreur = q.lastError().text();
    return false;
}
bool Equipement::initialiser(QString *erreur) {
    QSqlQuery q(Connection::database());
    if (!q.exec(R"SQL(CREATE TABLE IF NOT EXISTS equipements (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
    nom TEXT NOT NULL DEFAULT '',
    type TEXT NOT NULL DEFAULT '',
    zone TEXT NOT NULL DEFAULT '',
    mise_service TEXT NOT NULL DEFAULT '',
    frequence INTEGER NOT NULL DEFAULT 30 CHECK(frequence > 0),
    derniere_maintenance TEXT NOT NULL DEFAULT '',
    etat TEXT NOT NULL DEFAULT '',
    responsable TEXT NOT NULL DEFAULT ''
    ))SQL")) return fail(q, erreur);
    if (!q.exec(R"SQL(CREATE TABLE IF NOT EXISTS journal (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        entite_id INTEGER NOT NULL, action TEXT NOT NULL,
        jour TEXT NOT NULL, commentaire TEXT NOT NULL DEFAULT ''
    ))SQL")) return fail(q, erreur);
    return true;
}
bool Equipement::ajouter(QString *erreur) const {
    QSqlQuery q(Connection::database());
    q.prepare("INSERT INTO equipements (nom, type, zone, mise_service, frequence, derniere_maintenance, etat, responsable) VALUES (:nom, :type, :zone, :mise_service, :frequence, :derniere_maintenance, :etat, :responsable)");
    q.bindValue(":nom", nom);
    q.bindValue(":type", type);
    q.bindValue(":zone", zone);
    q.bindValue(":mise_service", mise_service);
    q.bindValue(":frequence", frequence);
    q.bindValue(":derniere_maintenance", derniere_maintenance);
    q.bindValue(":etat", etat);
    q.bindValue(":responsable", responsable);
    if (!q.exec()) return fail(q, erreur);
    return true;
}
bool Equipement::modifier(QString *erreur) const {
    if (id < 0) {if (erreur) *erreur = "ID invalide"; return false;}
    QSqlQuery q(Connection::database());
    q.prepare("UPDATE equipements SET nom=:nom, type=:type, zone=:zone, mise_service=:mise_service, frequence=:frequence, derniere_maintenance=:derniere_maintenance, etat=:etat, responsable=:responsable WHERE id=:id");
    q.bindValue(":nom", nom);
    q.bindValue(":type", type);
    q.bindValue(":zone", zone);
    q.bindValue(":mise_service", mise_service);
    q.bindValue(":frequence", frequence);
    q.bindValue(":derniere_maintenance", derniere_maintenance);
    q.bindValue(":etat", etat);
    q.bindValue(":responsable", responsable);
    q.bindValue(":id", id);
    if (!q.exec()) return fail(q, erreur);
    return q.numRowsAffected() > 0;
}
bool Equipement::supprimer(int id, QString *erreur) {
    QSqlQuery q(Connection::database());
    q.prepare("DELETE FROM equipements WHERE id=:id");
    q.bindValue(":id", id);
    if (!q.exec()) return fail(q, erreur);
    return q.numRowsAffected() > 0;
}
bool Equipement::trouver(int id, Equipement *sortie, QString *erreur) {
    if (!sortie) return false;
    QSqlQuery q(Connection::database());
    q.prepare("SELECT * FROM equipements WHERE id=:id");
    q.bindValue(":id", id);
    if (!q.exec()) return fail(q, erreur);
    if (!q.next()) { if (erreur) *erreur = "Enregistrement introuvable"; return false; }
    sortie->id = id;
    sortie->nom = q.value(q.record().indexOf("nom"));
    sortie->type = q.value(q.record().indexOf("type"));
    sortie->zone = q.value(q.record().indexOf("zone"));
    sortie->mise_service = q.value(q.record().indexOf("mise_service"));
    sortie->frequence = q.value(q.record().indexOf("frequence"));
    sortie->derniere_maintenance = q.value(q.record().indexOf("derniere_maintenance"));
    sortie->etat = q.value(q.record().indexOf("etat"));
    sortie->responsable = q.value(q.record().indexOf("responsable"));
    return true;
}
QSqlQueryModel *Equipement::afficher(QObject *parent, const QString &recherche, const QString &statut) {
    auto *model = new QSqlQueryModel(parent);
    QSqlQuery q(Connection::database());
    QStringList conditions;
    if (!recherche.trimmed().isEmpty()) conditions << "( " + QStringList{"CAST(nom AS TEXT) LIKE :search","CAST(type AS TEXT) LIKE :search","CAST(zone AS TEXT) LIKE :search","CAST(mise_service AS TEXT) LIKE :search","CAST(frequence AS TEXT) LIKE :search","CAST(derniere_maintenance AS TEXT) LIKE :search","CAST(etat AS TEXT) LIKE :search","CAST(responsable AS TEXT) LIKE :search"}.join(" OR ") + " )";
    if (!statut.isEmpty()) conditions << "etat = :statut";
    QString statement = "SELECT id, nom, type, zone, mise_service, frequence, derniere_maintenance, etat, responsable FROM equipements";
    if (!conditions.isEmpty()) statement += " WHERE " + conditions.join(" AND ");
    statement += " ORDER BY id DESC";
    q.prepare(statement);
    if (!recherche.trimmed().isEmpty()) q.bindValue(":search", "%" + recherche.trimmed() + "%");
    if (!statut.isEmpty()) q.bindValue(":statut", statut);
    if (!q.exec()) {model->setQuery(q); return model;}
    model->setQuery(std::move(q));
    return model;
}
bool Equipement::journaliser(int id, const QString &action, const QString &commentaire, QString *erreur) {
    QSqlQuery q(Connection::database());
    q.prepare("INSERT INTO journal(entite_id,action,jour,commentaire) VALUES(:id,:action,:jour,:commentaire)");
    q.bindValue(":id", id);
    q.bindValue(":action", action);
    q.bindValue(":jour", QDate::currentDate().toString(Qt::ISODate));
    q.bindValue(":commentaire", commentaire);
    if (!q.exec()) return fail(q, erreur);
    return true;
}
QVariantMap Equipement::indicateurs() {
    QVariantMap r; QSqlQuery q(Connection::database());
    q.exec("SELECT COUNT(*), SUM(CASE WHEN etat='En service' THEN 1 ELSE 0 END), SUM(CASE WHEN etat IN ('En panne','Hors service') THEN 1 ELSE 0 END) FROM equipements");
    if (q.next()) { r["total"]=q.value(0);r["active"]=q.value(1);r["alert"]=q.value(2); }
    int due=0; q.exec("SELECT derniere_maintenance, frequence FROM equipements");
    while(q.next()) { QDate next=QDate::fromString(q.value(0).toString(),Qt::ISODate).addDays(q.value(1).toInt()); if(next.isValid() && next <= QDate::currentDate().addDays(7))due++; }
    r["due"]=due;return r;
}
QString Equipement::analyse() {
    QString h="<h3>Maintenance préventive : échéances</h3><table width='100%' cellspacing='12'><tr><th align='left'>Équipement</th><th align='left'>Prochain contrôle</th><th align='left'>Situation</th></tr>";
    QSqlQuery q(Connection::database());q.exec("SELECT id,nom,derniere_maintenance,frequence FROM equipements ORDER BY nom");
    while(q.next()) { const QDate date=QDate::fromString(q.value(2).toString(),Qt::ISODate).addDays(q.value(3).toInt());
        int days=QDate::currentDate().daysTo(date); QString st=days<0?"En retard":days<=7?"À planifier":"À jour";
        h+="<tr><td>"+q.value(1).toString().toHtmlEscaped()+"</td><td>"+date.toString("dd/MM/yyyy")+"</td><td>"+st+"</td></tr>";
    }
    h+="</table><hr><h3>Incidents enregistrés / indice indicatif</h3>";
    q.exec("SELECT e.nom,COUNT(j.id) FROM equipements e LEFT JOIN journal j ON e.id=j.entite_id AND j.action='PANNE' GROUP BY e.id ORDER BY COUNT(j.id) DESC");
    while(q.next()) h+="<p>"+q.value(0).toString().toHtmlEscaped()+" — "+q.value(1).toString()+" panne(s) | score indicatif : "+QString::number(100.0/(1+q.value(1).toDouble()),'f',1)+"</p>";
    return h+"<p><i>Le score n'est pas un MTBF : calcul MTBF nécessite les heures de fonctionnement.</i></p>";
}
