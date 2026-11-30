#include "employe.h"
#include <QSqlError>
#include <QVariant>
#include <QCryptographicHash>
#include <QDebug>

namespace {
// Valeur NULL explicite pour une colonne texte (champ vide = NULL en base)
QVariant texteOuNull(const QString &s)
{
    return s.trimmed().isEmpty() ? QVariant(QMetaType::fromType<QString>()) : QVariant(s);
}
} // namespace

Employe::Employe(int id, QString nom, QString prenom, QString poste, QString departement,
                 QDate dateEmbauche, QString telephone, QString mail, QString shift, QString statut)
{
    this->id = id;
    this->nom = nom;
    this->prenom = prenom;
    this->poste = poste;
    this->departement = departement;
    this->dateEmbauche = dateEmbauche;
    this->telephone = telephone;
    this->mail = mail;
    this->shift = shift;
    this->statut = statut;
}

QString Employe::getMatricule() const
{
    return QString("EMP-%1").arg(id, 3, 10, QChar('0'));
}

int Employe::prochainId()
{
    QSqlQuery query;
    if (query.exec("SELECT NVL(MAX(id_employe), 0) + 1 FROM EMPLOYE") && query.next())
        return query.value(0).toInt();
    return -1;
}

// ---------------------------------------------------------------- CREATE
bool Employe::ajouter()
{
    m_erreur.clear();

    const bool idGenere = (id <= 0);
    if (idGenere) {
        id = prochainId();
        if (id <= 0) {
            id = 0;
            m_erreur = "Impossible de générer l'identifiant de l'employé.";
            return false;
        }
    }

    QSqlQuery query;
    query.prepare("INSERT INTO EMPLOYE "
                  "(id_employe, nom, prenom, poste, departement, date_embauche, "
                  "telephone, mail, shift, statut, zone_livreur, "
                  "mot_de_passe, question_securite, reponse_securite) "
                  "VALUES (:id, :nom, :prenom, :poste, :departement, :date_embauche, "
                  ":telephone, :mail, :shift, :statut, :zone, :mdp, :question, :reponse)");

    // Création des variables liées
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":poste", poste);
    query.bindValue(":departement", departement);
    query.bindValue(":date_embauche", QVariant(dateEmbauche));
    query.bindValue(":telephone", telephone);
    query.bindValue(":mail", mail);
    query.bindValue(":shift", shift);
    query.bindValue(":statut", statut);
    query.bindValue(":zone", texteOuNull(zoneLivreur));
    // Pas de mot de passe saisi (ex. test d'intégration) : NULL, le compte ne peut pas se connecter.
    query.bindValue(":mdp", motDePasse.isEmpty() ? texteOuNull(QString()) : QVariant(hash(motDePasse)));
    query.bindValue(":question", texteOuNull(question));
    query.bindValue(":reponse", reponse.trimmed().isEmpty() ? texteOuNull(QString())
                                                           : QVariant(hash(normaliserReponse(reponse))));

    if (!query.exec()) {
        m_erreur = query.lastError().text();
        if (idGenere)
            id = 0;
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- READ
QSqlQueryModel *Employe::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();

    // Colonnes 0..7 : affichées ; 8..13 : utilisées par le formulaire (masquées dans la vue).
    model->setQuery(
        "SELECT 'EMP-' || CASE WHEN id_employe < 1000 "
        "THEN LPAD(TO_CHAR(id_employe), 3, '0') ELSE TO_CHAR(id_employe) END AS matricule, "
        "nom, prenom, poste, departement, shift, statut, mail, "
        "date_embauche, telephone, id_employe, question_securite, zone_livreur, "
        "CASE WHEN mot_de_passe IS NULL THEN 0 ELSE 1 END AS compte_actif "
        "FROM EMPLOYE ORDER BY id_employe");

    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Poste"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Département"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Shift"));
    model->setHeaderData(6, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(7, Qt::Horizontal, QObject::tr("E-mail"));
    model->setHeaderData(8, Qt::Horizontal, QObject::tr("Date d'embauche"));
    model->setHeaderData(9, Qt::Horizontal, QObject::tr("Téléphone"));
    model->setHeaderData(10, Qt::Horizontal, QObject::tr("N° interne"));
    model->setHeaderData(11, Qt::Horizontal, QObject::tr("Question de sécurité"));
    model->setHeaderData(12, Qt::Horizontal, QObject::tr("Zone"));
    model->setHeaderData(13, Qt::Horizontal, QObject::tr("Compte"));

    // Charge toutes les lignes (certains pilotes ODBC les livrent par paquets).
    while (model->canFetchMore())
        model->fetchMore();

    return model;
}

// ---------------------------------------------------------------- UPDATE
bool Employe::modifier()
{
    m_erreur.clear();

    // Le mot de passe et la réponse ne sont mis à jour que s'ils sont saisis (les hachés ne sont jamais réaffichés).
    QString sql = "UPDATE EMPLOYE SET nom = :nom, prenom = :prenom, poste = :poste, "
                  "departement = :departement, date_embauche = :date_embauche, "
                  "telephone = :telephone, mail = :mail, shift = :shift, statut = :statut, "
                  "zone_livreur = :zone, question_securite = :question";
    if (!motDePasse.isEmpty()) sql += ", mot_de_passe = :mdp";
    if (!reponse.trimmed().isEmpty()) sql += ", reponse_securite = :reponse";
    sql += " WHERE id_employe = :id";

    QSqlQuery query;
    query.prepare(sql);

    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":poste", poste);
    query.bindValue(":departement", departement);
    query.bindValue(":date_embauche", QVariant(dateEmbauche));
    query.bindValue(":telephone", telephone);
    query.bindValue(":mail", mail);
    query.bindValue(":shift", shift);
    query.bindValue(":statut", statut);
    query.bindValue(":zone", texteOuNull(zoneLivreur));
    query.bindValue(":question", texteOuNull(question));
    if (!motDePasse.isEmpty()) query.bindValue(":mdp", hash(motDePasse));
    if (!reponse.trimmed().isEmpty()) query.bindValue(":reponse", hash(normaliserReponse(reponse)));
    query.bindValue(":id", id);

    if (!query.exec()) {
        m_erreur = query.lastError().text();
        return false;
    }
    if (query.numRowsAffected() == 0) {
        m_erreur = "Aucun employé correspondant n'a été trouvé dans la base.";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- DELETE
bool Employe::supprimer(int id)
{
    m_erreur.clear();

    QSqlQuery query;
    // Un employé référencé par des livraisons ou des maintenances ne peut pas être supprimé
    // (clés étrangères) : message clair plutôt que l'erreur Oracle ORA-02292.
    query.prepare("SELECT (SELECT COUNT(*) FROM LIVRAISON WHERE ID_EMPLOYE = :id1), "
                  "(SELECT COUNT(*) FROM MANT WHERE ID_EMPLOYE = :id2) FROM DUAL");
    query.bindValue(":id1", id);
    query.bindValue(":id2", id);
    if (query.exec() && query.next() && (query.value(0).toInt() > 0 || query.value(1).toInt() > 0)) {
        m_erreur = QString("Cet employé est lié à %1 livraison(s) et %2 maintenance(s).\n"
                           "Passez-le plutôt au statut « Suspendu » pour conserver l'historique.")
                       .arg(query.value(0).toInt()).arg(query.value(1).toInt());
        return false;
    }

    query.prepare("DELETE FROM EMPLOYE WHERE id_employe = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        m_erreur = query.lastError().text();
        return false;
    }
    if (query.numRowsAffected() == 0) {
        m_erreur = "Aucun employé correspondant n'a été trouvé dans la base.";
        return false;
    }
    return true;
}

// ---------------------------------------------------------------- Utilitaire
bool Employe::existeDeja() const
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM EMPLOYE "
                  "WHERE LOWER(nom) = LOWER(:nom) AND LOWER(prenom) = LOWER(:prenom) "
                  "AND id_employe <> :id");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":id", id);

    if (query.exec() && query.next())
        return query.value(0).toInt() > 0;
    return false;
}

bool Employe::mailExisteDeja() const
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE LOWER(TRIM(mail)) = LOWER(TRIM(:mail)) AND id_employe <> :id");
    query.bindValue(":mail", mail);
    query.bindValue(":id", id);
    if (query.exec() && query.next())
        return query.value(0).toInt() > 0;
    return false;
}

// ---------------------------------------------------------------- Schéma (intégration Personnel)
bool Employe::preparerSchema(QString *erreur)
{
    struct Colonne { const char *nom; const char *type; };
    const Colonne colonnes[] = {
        {"MOT_DE_PASSE",      "VARCHAR2(64)"},     // SHA-256 du mot de passe (jamais en clair)
        {"QUESTION_SECURITE", "VARCHAR2(200)"},
        {"REPONSE_SECURITE",  "VARCHAR2(64)"},     // SHA-256 de la réponse
        {"ZONE_LIVREUR",      "VARCHAR2(100)"},    // attribution automatique des livraisons
    };
    bool ok = true;
    for (const Colonne &c : colonnes) {
        QSqlQuery q;
        q.prepare("SELECT COUNT(*) FROM USER_TAB_COLUMNS WHERE TABLE_NAME = 'EMPLOYE' AND COLUMN_NAME = :n");
        q.bindValue(":n", QString(c.nom));
        if (!q.exec() || !q.next()) { ok = false; continue; }
        if (q.value(0).toInt() > 0) continue;
        QSqlQuery alter;
        if (!alter.exec(QString("ALTER TABLE EMPLOYE ADD (%1 %2)").arg(c.nom, c.type))) {
            ok = false;
            if (erreur) *erreur = alter.lastError().text();
            qDebug() << "Employe::preparerSchema" << c.nom << alter.lastError().text();
        }
    }
    return ok;
}

// ---------------------------------------------------------------- Connexion / récupération du mot de passe
QString Employe::hash(const QString &s)
{
    return QString(QCryptographicHash::hash(s.toUtf8(), QCryptographicHash::Sha256).toHex());
}

QString Employe::normaliserReponse(const QString &r)
{
    return r.trimmed().toLower();
}

bool Employe::authentifier(const QString &mail, const QString &mdp,
                           QString *nomComplet, QString *departement, QString *mailEnBase)
{
    QSqlQuery query;
    query.prepare("SELECT prenom || ' ' || nom, departement, mail FROM EMPLOYE "
                  "WHERE LOWER(TRIM(mail)) = LOWER(TRIM(:mail)) AND mot_de_passe = :mdp AND statut <> 'Suspendu'");
    query.bindValue(":mail", mail.trimmed());
    query.bindValue(":mdp", hash(mdp));
    if (query.exec() && query.next()) {
        if (nomComplet)  *nomComplet  = query.value(0).toString();
        if (departement) *departement = query.value(1).toString();
        if (mailEnBase)  *mailEnBase  = query.value(2).toString();
        return true;
    }
    return false;
}

Employe::EtatCompte Employe::questionDe(const QString &mail, QString &question)
{
    QSqlQuery query;
    query.prepare("SELECT question_securite, reponse_securite FROM EMPLOYE "
                  "WHERE LOWER(TRIM(mail)) = LOWER(TRIM(:mail))");
    query.bindValue(":mail", mail.trimmed());
    if (!query.exec()) {
        qDebug() << "Employe::questionDe" << query.lastError().text();
        return EtatCompte::ErreurBase;
    }
    if (!query.next())
        return EtatCompte::MailInconnu;              // aucun employé avec cette adresse
    question = query.value(0).toString();
    if (question.trimmed().isEmpty() || query.value(1).toString().isEmpty())
        return EtatCompte::SansQuestion;             // employé sans compte complet (créé avant l'intégration)
    return EtatCompte::Ok;
}

bool Employe::reponseCorrecte(const QString &mail, const QString &reponse)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE LOWER(TRIM(mail)) = LOWER(TRIM(:mail)) AND reponse_securite = :rep");
    query.bindValue(":mail", mail.trimmed());
    query.bindValue(":rep", hash(normaliserReponse(reponse)));
    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

bool Employe::changerMotDePasse(const QString &mail, const QString &nouveau, QString *erreur)
{
    QSqlQuery query;
    query.prepare("UPDATE EMPLOYE SET mot_de_passe = :mdp WHERE LOWER(TRIM(mail)) = LOWER(TRIM(:mail))");
    query.bindValue(":mdp", hash(nouveau));
    query.bindValue(":mail", mail.trimmed());
    if (!query.exec()) {
        if (erreur) *erreur = query.lastError().text();
        return false;
    }
    return query.numRowsAffected() > 0;
}
