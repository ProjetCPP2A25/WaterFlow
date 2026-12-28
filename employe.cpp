// Département EMPLOYÉ : tout le code du département est dans ce fichier, dans la classe Employe.
//   1. CRUD et compte (table EMPLOYE)
//   2. Envoi d'e-mails (SMTP)
//   3. Session : connexion, code de vérification, droits d'accès
//   4. Fenêtres : connexion, code de vérification, mot de passe oublié
//   5. Page « Personnel » : tableau, fiche, planning, graphique, attestation PDF
#include "employe.h"
#include "ui_mainwindow.h"
#include "livraison.h"        // zones de livraison, fond animé
#include "smtp_config.h"      // identifiants de l'expéditeur : fichier local, jamais publié sur GitHub
#include <QApplication>
#include <QComboBox>
#include <QCryptographicHash>
#include <QDate>
#include <QDateEdit>
#include <QDateTime>
#include <QDebug>
#include <QDesktopServices>
#include <QDialog>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QLocale>
#include <QMessageBox>
#include <QPageLayout>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QPushButton>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QScrollArea>
#include <QSortFilterProxyModel>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QSslSocket>
#include <QStackedWidget>
#include <QStringList>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTableView>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QUrl>
#include <QVBoxLayout>
#include <QVariant>
#include <QWidget>

// ==========================================================================
// 1. CRUD et compte (table EMPLOYE)
// ==========================================================================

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
                           QString *nomComplet, QString *departement, QString *mailEnBase,
                           QString *poste)
{
    QSqlQuery query;
    query.prepare("SELECT prenom || ' ' || nom, departement, mail, poste FROM EMPLOYE "
                  "WHERE LOWER(TRIM(mail)) = LOWER(TRIM(:mail)) AND mot_de_passe = :mdp AND statut <> 'Suspendu'");
    query.bindValue(":mail", mail.trimmed());
    query.bindValue(":mdp", hash(mdp));
    if (query.exec() && query.next()) {
        if (nomComplet)  *nomComplet  = query.value(0).toString();
        if (departement) *departement = query.value(1).toString();
        if (mailEnBase)  *mailEnBase  = query.value(2).toString();
        if (poste)       *poste       = query.value(3).toString();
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

// ==========================================================================
// 2. Envoi d'e-mails (SMTP)
// ==========================================================================

namespace {

const int DELAI_MS = 15000;

// Lit une réponse SMTP (éventuellement sur plusieurs lignes) et compare son code à celui attendu.
bool lireReponse(QSslSocket &s, int attendu, QString &erreur)
{
    while (true) {
        while (!s.canReadLine()) {
            if (!s.waitForReadyRead(DELAI_MS)) {
                erreur = "Délai dépassé en attendant le serveur e-mail.";
                return false;
            }
        }
        const QString ligne = QString::fromUtf8(s.readLine()).trimmed();
        const bool derniere = ligne.size() < 4 || ligne.at(3) != QChar('-');
        if (!derniere) continue;
        if (ligne.left(3).toInt() != attendu) {
            erreur = "Réponse inattendue du serveur e-mail : " + ligne;
            return false;
        }
        return true;
    }
}

bool commande(QSslSocket &s, const QByteArray &cmd, int attendu, QString &erreur)
{
    s.write(cmd + "\r\n");
    if (!s.waitForBytesWritten(DELAI_MS)) {
        erreur = "Envoi impossible vers le serveur e-mail.";
        return false;
    }
    return lireReponse(s, attendu, erreur);
}

QByteArray base64Lignes(const QByteArray &data)
{
    const QByteArray b = data.toBase64();
    QByteArray out;
    for (int i = 0; i < b.size(); i += 76)
        out += b.mid(i, 76) + "\r\n";
    return out;
}

} // namespace

bool Employe::envoyerMail(const QString &destinataire, const QString &sujet, const QString &corps, QString *erreur)
{
    QString err;
    auto fin = [&](bool ok) { if (erreur) *erreur = err; return ok; };

    if (!SmtpConfig::estConfigure()) {
        err = "l'envoi d'e-mails n'est pas configuré (voir smtp_config.h).";
        return fin(false);
    }

    QSslSocket s;
    s.connectToHostEncrypted(SmtpConfig::hote, SmtpConfig::port);
    if (!s.waitForEncrypted(DELAI_MS)) {
        err = "connexion au serveur e-mail impossible : " + s.errorString();
        return fin(false);
    }
    const QByteArray from = SmtpConfig::utilisateur.toUtf8();
    const QByteArray to   = destinataire.trimmed().toUtf8();

    if (!lireReponse(s, 220, err)) return fin(false);
    if (!commande(s, "EHLO waterflow", 250, err)) return fin(false);
    if (!commande(s, "AUTH LOGIN", 334, err)) return fin(false);
    if (!commande(s, from.toBase64(), 334, err)) return fin(false);
    if (!commande(s, SmtpConfig::motDePasse.toUtf8().toBase64(), 235, err)) return fin(false);
    if (!commande(s, "MAIL FROM:<" + from + ">", 250, err)) return fin(false);
    if (!commande(s, "RCPT TO:<" + to + ">", 250, err)) return fin(false);
    if (!commande(s, "DATA", 354, err)) return fin(false);

    QByteArray msg;
    msg += "From: =?UTF-8?B?" + SmtpConfig::nomExpediteur.toUtf8().toBase64() + "?= <" + from + ">\r\n";
    msg += "To: <" + to + ">\r\n";
    msg += "Subject: =?UTF-8?B?" + sujet.toUtf8().toBase64() + "?=\r\n";
    msg += "Date: " + QLocale::c().toString(QDateTime::currentDateTimeUtc(), "ddd, dd MMM yyyy HH:mm:ss").toUtf8() + " +0000\r\n";
    msg += "MIME-Version: 1.0\r\n";
    msg += "Content-Type: text/plain; charset=UTF-8\r\n";
    msg += "Content-Transfer-Encoding: base64\r\n\r\n";
    msg += base64Lignes(corps.toUtf8());
    msg += ".";                       // fin de DATA (corps en base64 : aucune ligne ne commence par un point)
    if (!commande(s, msg, 250, err)) return fin(false);

    QString ignore;
    commande(s, "QUIT", 221, ignore);
    err.clear();
    return fin(true);
}

// ==========================================================================
// 3. Session : connexion, code de vérification, droits d'accès
// ==========================================================================

namespace {

struct Compte {
    QString email;          // identifiant de connexion (en minuscules)
    QString destCode;       // adresse qui reçoit le code de vérification (vide = pas de code)
    QString nom;            // nom affiché
    QString departement;    // département de l'employé
    QString poste;          // poste de l'employé : fixe les sections ouvertes
    bool admin = false;     // true = accès à toutes les sections
    QList<int> sections;    // sections autorisées (ignoré si admin)
};

// Compte administrateur intégré (n'existe pas dans la base) : sert à créer les premiers employés.
// Mot de passe par défaut : admin123.   Pour le changer :  echo -n "nouveau" | sha256sum
const char *ADMIN_EMAIL = "admin";
const char *ADMIN_HASH  = "240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9";

const int CODE_VALIDITE_MIN = 10;     // durée de validité du code
const int CODE_ESSAIS_MAX   = 3;      // essais avant de devoir demander un nouveau code

Compte s_attente;                     // identifiants validés, code pas encore saisi
bool   s_attenteOk = false;
Compte s_courant;                     // session ouverte
bool   s_ouverte = false;

QString s_code;                       // dernier code envoyé
QDateTime s_codeExpire;
int s_essais = 0;

// minuscules sans accents : « Équipements » -> « equipements »
QString simplifier(const QString &s)
{
    QString n = s.normalized(QString::NormalizationForm_D).toLower();
    QString r;
    for (const QChar &c : n)
        if (c.category() != QChar::Mark_NonSpacing) r += c;
    return r.trimmed();
}

} // namespace

int Employe::sectionPourDepartement(const QString &departement)
{
    const QString d = simplifier(departement);
    if (d.contains("personnel") || d.contains("ressources") || d == "rh") return SecPersonnel;
    if (d.contains("equip") || d.contains("maintenance"))                 return SecEquipements;
    if (d.contains("production") || d.contains("stock"))                  return SecProduction;
    if (d.contains("commande"))                                           return SecCommandes;
    if (d.contains("livraison") || d.contains("logistique"))              return SecLivraisons;
    return Aucune;
}

// Menus ouverts selon le poste. Pour donner des menus à un autre poste, ajouter une ligne ici.
QList<int> Employe::sectionsAutorisees(const QString &poste, const QString &departement)
{
    const QString p = simplifier(poste);
    if (p == "livreur")    return { SecCommandes, SecLivraisons };
    if (p == "technicien") return { SecPersonnel, SecLivraisons };

    // Poste sans règle : la section de son département
    const int section = sectionPourDepartement(departement);
    return section == Aucune ? QList<int>() : QList<int>{ section };
}

Employe::Resultat Employe::verifierIdentifiants(const QString &email, const QString &password)
{
    s_attenteOk = false;
    s_code.clear();
    const QString id = email.trimmed().toLower();

    if (id == ADMIN_EMAIL) {
        if (hash(password) != ADMIN_HASH) return Resultat::Refuse;
        s_attente = Compte{ id, QString(), "Administrateur", "Administration", "Administrateur", true, {} };
        s_attenteOk = true;
        return Resultat::Ok;
    }

    QString nom, departement, mailEnBase, poste;
    if (!Employe::authentifier(id, password, &nom, &departement, &mailEnBase, &poste))
        return Resultat::Refuse;

    const QList<int> sections = sectionsAutorisees(poste, departement);
    if (sections.isEmpty()) return Resultat::SansAcces;

    s_attente = Compte{ id, mailEnBase, nom, departement, poste, false, sections };
    s_attenteOk = true;
    return Resultat::Ok;
}

bool Employe::codeRequis()    { return s_attenteOk && !s_attente.destCode.isEmpty(); }
QString Employe::emailCode()  { return s_attente.destCode; }
int Employe::essaisRestants() { return qMax(0, CODE_ESSAIS_MAX - s_essais); }

bool Employe::envoyerCode(QString *erreur)
{
    if (!codeRequis()) { if (erreur) *erreur = "Aucune connexion en cours."; return false; }

    const QString code = QString::number(QRandomGenerator::securelySeeded().bounded(100000, 1000000));
    const QString corps =
        "Bonjour " + s_attente.nom + ",\n\n"
        "Votre code de vérification WaterFlow est :\n\n    " + code + "\n\n"
        "Il est valable " + QString::number(CODE_VALIDITE_MIN) + " minutes. "
        "Si vous n'êtes pas à l'origine de cette connexion, ignorez ce message et prévenez votre administrateur.\n\n"
        "WaterFlow";

    if (!Employe::envoyerMail(s_attente.destCode, "WaterFlow : votre code de vérification", corps, erreur))
        return false;

    s_code = code;
    s_codeExpire = QDateTime::currentDateTime().addSecs(CODE_VALIDITE_MIN * 60);
    s_essais = 0;
    return true;
}

Employe::ResultatCode Employe::verifierCode(const QString &code)
{
    if (!s_attenteOk || s_code.isEmpty()) return ResultatCode::Expire;
    if (QDateTime::currentDateTime() > s_codeExpire) { s_code.clear(); return ResultatCode::Expire; }

    if (code.trimmed() == s_code) {
        s_code.clear();
        ouvrirSession();
        return ResultatCode::Valide;
    }
    if (++s_essais >= CODE_ESSAIS_MAX) { s_code.clear(); return ResultatCode::TropDEssais; }
    return ResultatCode::Incorrect;
}

void Employe::ouvrirSession()
{
    if (!s_attenteOk) return;
    s_courant = s_attente;
    s_ouverte = true;
    s_attenteOk = false;
}

void Employe::logout()
{
    s_ouverte = false;
    s_attenteOk = false;
    s_code.clear();
    s_courant = Compte();
    s_attente = Compte();
}

bool Employe::isLoggedIn() { return s_ouverte; }
bool Employe::isAdmin()    { return s_ouverte && s_courant.admin; }
QString Employe::nomConnecte()     { return s_ouverte ? s_courant.nom   : QString(); }
QString Employe::emailConnecte()   { return s_ouverte ? s_courant.email : QString(); }
QString Employe::departementConnecte() { return s_ouverte ? s_courant.departement : QString(); }
QString Employe::posteConnecte()   { return s_ouverte ? s_courant.poste : QString(); }

QString Employe::utilisateur()
{
    return s_ouverte && !s_courant.nom.isEmpty() ? s_courant.nom : QStringLiteral("système");
}

bool Employe::canAccess(int section)
{
    if (!s_ouverte) return false;
    if (s_courant.admin) return true;
    return section != Aucune && s_courant.sections.contains(section);
}

QString Employe::nomSection(int section)
{
    static const QStringList noms = {
        "Tableau de bord", "Personnel", "Équipements", "Production & stocks", "Commandes", "Livraisons"
    };
    return noms.value(section);
}

// ==========================================================================
// 4. Fenêtres : connexion, code de vérification, mot de passe oublié
// ==========================================================================

namespace {

// Mise en page commune des petites fenêtres de connexion (code de vérification, mot de passe oublié) :
// bandeau bleu en haut (même charte que l'écran de connexion), formulaire en dessous.
// Renvoie le layout dans lequel placer le formulaire.
QVBoxLayout *preparerDialogueConnexion(QDialog *d, const QString &titre, const QString &sousTitre)
{
    d->setObjectName("loginDialog");
    auto *root = new QVBoxLayout(d);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *bandeau = new QFrame;
    bandeau->setObjectName("loginBrandPanel");
    bandeau->setFixedHeight(96);
    auto *lb = new QVBoxLayout(bandeau);
    lb->setContentsMargins(28, 16, 28, 16);
    lb->setSpacing(2);
    auto *t = new QLabel(titre);
    t->setObjectName("dialogBandeauTitre");
    auto *st = new QLabel(sousTitre);
    st->setObjectName("dialogBandeauSousTitre");
    st->setWordWrap(true);
    lb->addStretch();
    lb->addWidget(t);
    lb->addWidget(st);
    lb->addStretch();
    root->addWidget(bandeau);

    auto *corps = new QWidget;
    auto *form = new QVBoxLayout(corps);
    form->setContentsMargins(32, 22, 32, 22);
    form->setSpacing(10);
    root->addWidget(corps, 1);
    return form;
}

// Mot de passe oublié, en 3 étapes (module Personnel de Dhia ; tout est lu dans la table EMPLOYE) :
//   1. l'employé saisit son e-mail    -> on affiche SA question de sécurité
//   2. il répond                      -> réponse fausse : « Accès refusé » + e-mail d'alerte envoyé à son adresse
//   3. réponse correcte               -> il choisit un nouveau mot de passe
class RecuperationDialog : public QDialog {
public:
    explicit RecuperationDialog(QWidget *parent = nullptr, const QString &mailInitial = QString()) : QDialog(parent) {
        setWindowTitle("WaterFlow | Mot de passe oublié");
        setFixedSize(500, 420);
        auto *form = preparerDialogueConnexion(this, "Mot de passe oublié",
                                               "Récupération sécurisée par question de sécurité");
        pages = new QStackedWidget;
        form->addWidget(pages);

        // ---- étape 1 : e-mail
        auto *p1 = new QWidget; auto *l1 = new QVBoxLayout(p1); l1->setContentsMargins(0, 0, 0, 0); l1->setSpacing(10);
        auto *s1 = new QLabel("Saisissez l'adresse e-mail de votre compte WaterFlow."); s1->setObjectName("loginSub"); s1->setWordWrap(true);
        auto *e1 = new QLabel("Adresse e-mail"); e1->setObjectName("loginFieldLabel");
        mailEdit = new QLineEdit; mailEdit->setObjectName("loginUser");
        mailEdit->setPlaceholderText("prenom.nom@societe.com"); mailEdit->setText(mailInitial);
        auto *b1 = new QPushButton("Continuer   →"); b1->setObjectName("loginButton");
        err1 = new QLabel; err1->setObjectName("loginErreur"); err1->setWordWrap(true);
        l1->addWidget(s1); l1->addSpacing(4); l1->addWidget(e1); l1->addWidget(mailEdit);
        l1->addWidget(b1); l1->addWidget(err1); l1->addStretch();
        pages->addWidget(p1);

        // ---- étape 2 : question de sécurité
        auto *p2 = new QWidget; auto *l2 = new QVBoxLayout(p2); l2->setContentsMargins(0, 0, 0, 0); l2->setSpacing(10);
        auto *s2 = new QLabel("Répondez à votre question de sécurité."); s2->setObjectName("loginSub");
        questionLabel = new QLabel; questionLabel->setObjectName("loginQuestion"); questionLabel->setWordWrap(true);
        repEdit = new QLineEdit; repEdit->setObjectName("loginPass"); repEdit->setEchoMode(QLineEdit::Password);
        repEdit->setPlaceholderText("Votre réponse");
        auto *b2 = new QPushButton("Valider   →"); b2->setObjectName("loginButton");
        l2->addWidget(s2); l2->addWidget(questionLabel); l2->addWidget(repEdit);
        l2->addWidget(b2); l2->addStretch();
        pages->addWidget(p2);

        // ---- étape 3 : nouveau mot de passe
        auto *p3 = new QWidget; auto *l3 = new QVBoxLayout(p3); l3->setContentsMargins(0, 0, 0, 0); l3->setSpacing(10);
        auto *s3 = new QLabel("Choisissez un nouveau mot de passe (6 caractères minimum)."); s3->setObjectName("loginSub"); s3->setWordWrap(true);
        mdp1 = new QLineEdit; mdp1->setObjectName("loginPass"); mdp1->setEchoMode(QLineEdit::Password); mdp1->setPlaceholderText("Nouveau mot de passe");
        mdp2 = new QLineEdit; mdp2->setObjectName("loginPass"); mdp2->setEchoMode(QLineEdit::Password); mdp2->setPlaceholderText("Confirmer le mot de passe");
        auto *b3 = new QPushButton("Changer le mot de passe"); b3->setObjectName("loginButton");
        err3 = new QLabel; err3->setObjectName("loginErreur"); err3->setWordWrap(true);
        l3->addWidget(s3); l3->addWidget(mdp1); l3->addWidget(mdp2);
        l3->addWidget(b3); l3->addWidget(err3); l3->addStretch();
        pages->addWidget(p3);

        connect(b1, &QPushButton::clicked, this, [this] { etapeEmail(); });
        connect(mailEdit, &QLineEdit::returnPressed, this, [this] { etapeEmail(); });
        connect(b2, &QPushButton::clicked, this, [this] { etapeReponse(); });
        connect(repEdit, &QLineEdit::returnPressed, this, [this] { etapeReponse(); });
        connect(b3, &QPushButton::clicked, this, [this] { etapeMotDePasse(); });
        connect(mdp2, &QLineEdit::returnPressed, this, [this] { etapeMotDePasse(); });
    }

private:
    void etapeEmail() {
        const QString mail = mailEdit->text().trimmed();
        QString question;
        if (mail.isEmpty()) { err1->setText("Saisissez votre adresse e-mail."); return; }
        switch (Employe::questionDe(mail, question)) {
        case Employe::EtatCompte::Ok:
            break;
        case Employe::EtatCompte::MailInconnu:
            err1->setText("Aucun employé n'a cette adresse e-mail. Demandez au responsable du personnel "
                          "(ou au compte admin) de l'enregistrer dans votre fiche employé.");
            return;
        case Employe::EtatCompte::SansQuestion:
            err1->setText("Votre fiche n'a pas encore de question de sécurité. Demandez au responsable du "
                          "personnel (ou au compte admin) de la compléter dans le module Personnel.");
            return;
        case Employe::EtatCompte::ErreurBase:
            err1->setText("Lecture impossible dans la base (colonnes du compte absentes ?). "
                          "Exécutez sql/07_comptes_employes.sql puis réessayez.");
            return;
        }
        m_mail = mail;
        questionLabel->setText(question);
        repEdit->clear();
        pages->setCurrentIndex(1);
        repEdit->setFocus();
    }

    void etapeReponse() {
        if (repEdit->text().trimmed().isEmpty()) return;
        if (Employe::reponseCorrecte(m_mail, repEdit->text())) {
            pages->setCurrentIndex(2);
            mdp1->setFocus();
            return;
        }
        // Réponse fausse : accès refusé + notification à l'adresse e-mail de l'employé.
        QString erreurMail;
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool envoye = Employe::envoyerMail(m_mail,
            "WaterFlow : tentative de réinitialisation de votre mot de passe",
            "Bonjour,\n\n"
            "Une tentative de réinitialisation du mot de passe de votre compte WaterFlow a échoué le "
            + QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm")
            + " : la réponse à la question de sécurité était incorrecte.\n\n"
            "Si c'était vous, vous pouvez réessayer. Sinon, quelqu'un a peut-être essayé d'accéder à votre compte : "
            "prévenez votre administrateur.\n\nWaterFlow",
            &erreurMail);
        QApplication::restoreOverrideCursor();

        QString texte = "Désolé, accès refusé.\nLa réponse à la question de sécurité est incorrecte.";
        if (envoye) texte += "\n\nUne notification a été envoyée à l'adresse e-mail du compte.";
        else        texte += "\n\n(La notification e-mail n'a pas pu être envoyée : " + erreurMail + ")";
        QMessageBox::warning(this, "Accès refusé", texte);
        reject();
    }

    void etapeMotDePasse() {
        if (mdp1->text().size() < 6) { err3->setText("Le mot de passe doit contenir au moins 6 caractères."); return; }
        if (mdp1->text() != mdp2->text()) { err3->setText("Les deux mots de passe ne correspondent pas."); return; }
        QString e;
        if (!Employe::changerMotDePasse(m_mail, mdp1->text(), &e)) {
            err3->setText("Changement impossible. " + e);
            return;
        }
        QMessageBox::information(this, "Mot de passe modifié", "Votre mot de passe a été modifié. Vous pouvez vous connecter.");
        accept();
    }

    QStackedWidget *pages{};
    QLineEdit *mailEdit{}, *repEdit{}, *mdp1{}, *mdp2{};
    QLabel *questionLabel{}, *err1{}, *err3{};
    QString m_mail;
};

// Connexion commune à toute l'application (logique du module Personnel de Dhia, design WaterFlow) :
//   1. e-mail + mot de passe (table EMPLOYE ; le poste fixe les menus accessibles)
//   2. code à 6 chiffres envoyé par e-mail (VerificationDialog)
//   + « Mot de passe oublié ? » (RecuperationDialog, question de sécurité)
// Compte intégré : admin / admin123 (accès complet, sans code), pour créer les premiers employés.

// Étape 2 de la connexion : saisie du code à 6 chiffres reçu par e-mail.
class VerificationDialog : public QDialog {
public:
    explicit VerificationDialog(const QString &mailDestinataire, QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("WaterFlow | Vérification");
        setFixedSize(500, 400);
        auto *l = preparerDialogueConnexion(this, "Code de vérification", "Double authentification par e-mail");
        info = new QLabel; info->setObjectName("loginSub"); info->setWordWrap(true);
        info->setText("Un code à 6 chiffres vient d'être envoyé à <b>" + masquer(mailDestinataire).toHtmlEscaped()
                      + "</b>.<br>Saisissez-le pour terminer la connexion (valable 10 minutes).");
        code = new QLineEdit; code->setObjectName("loginCode");
        code->setMaxLength(6); code->setAlignment(Qt::AlignCenter);
        code->setPlaceholderText("••••••");
        code->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]{0,6}"), code));
        auto *ok = new QPushButton("Valider   →"); ok->setObjectName("loginButton");
        renvoyer = new QPushButton("Renvoyer le code"); renvoyer->setObjectName("loginLien");
        renvoyer->setCursor(Qt::PointingHandCursor);
        message = new QLabel; message->setObjectName("loginErreur"); message->setWordWrap(true);
        l->addWidget(info); l->addSpacing(4); l->addWidget(code);
        l->addWidget(ok); l->addWidget(renvoyer, 0, Qt::AlignLeft); l->addWidget(message); l->addStretch();

        connect(ok, &QPushButton::clicked, this, [this] { valider(); });
        connect(code, &QLineEdit::returnPressed, this, [this] { valider(); });
        connect(renvoyer, &QPushButton::clicked, this, [this] { renvoyerCode(); });
        code->setFocus();
    }

private:
    static QString masquer(const QString &mail) {          // exemple : d*****@gmail.com
        const int at = mail.indexOf('@');
        if (at <= 1) return mail;
        return mail.left(1) + QString(qMin(at - 1, 5), '*') + mail.mid(at);
    }

    void afficher(const QString &texte, bool succes) {
        message->setObjectName(succes ? "loginSucces" : "loginErreur");
        message->style()->unpolish(message);
        message->style()->polish(message);
        message->setText(texte);
    }

    void valider() {
        if (code->text().size() != 6) { afficher("Saisissez les 6 chiffres du code.", false); return; }
        switch (Employe::verifierCode(code->text())) {
        case Employe::ResultatCode::Valide:
            accept();
            break;
        case Employe::ResultatCode::Incorrect:
            afficher(QString("Code incorrect. Il vous reste %1 essai(s).").arg(Employe::essaisRestants()), false);
            code->selectAll();
            break;
        case Employe::ResultatCode::Expire:
            afficher("Ce code a expiré. Cliquez sur « Renvoyer le code ».", false);
            break;
        case Employe::ResultatCode::TropDEssais:
            afficher("Trop d'essais. Cliquez sur « Renvoyer le code » pour en recevoir un nouveau.", false);
            break;
        }
    }

    void renvoyerCode() {
        QString err;
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool ok = Employe::envoyerCode(&err);
        QApplication::restoreOverrideCursor();
        if (ok) { afficher("Un nouveau code vient d'être envoyé.", true); code->clear(); }
        else    afficher("Envoi impossible : " + err, false);
    }

    QLabel *info{}, *message{};
    QLineEdit *code{};
    QPushButton *renvoyer{};
};

class LoginDialog : public QDialog {
public:
    explicit LoginDialog(QWidget *parent=nullptr) : QDialog(parent) {
        setObjectName("loginDialog");
        setWindowTitle("WaterFlow | Connexion");
        setFixedSize(820, 500);
        auto *root = new QHBoxLayout(this);
        root->setContentsMargins(0,0,0,0);
        root->setSpacing(0);

        auto *brand = new QFrame;
        brand->setObjectName("loginBrandPanel");
        brand->setMinimumWidth(320);
        auto *brandLayout = new QVBoxLayout(brand);
        brandLayout->setContentsMargins(34,34,34,34);
        brandLayout->setSpacing(16);
        auto *mark = new QLabel("W");
        mark->setObjectName("loginMark");
        mark->setAlignment(Qt::AlignCenter);
        mark->setFixedSize(58,58);
        auto *word = new QLabel("WaterFlow");
        word->setObjectName("brandWord");
        auto *tag = new QLabel("SMART WATER FACTORY\nPERSONNEL · COMMANDES · LIVRAISONS");
        tag->setObjectName("brandTag");
        tag->setWordWrap(true);
        auto *decor = new QLabel("Pilotez votre usine,\nde l'embouteillage\njusqu'à la livraison.");
        decor->setStyleSheet("color:#D7EEF8;font-size:14pt;font-weight:600;");
        auto *bottom = new QLabel("WATERFLOW  •  v2.0  •  ÉQUIPE VENCORD");
        bottom->setStyleSheet("color:#8FC3DE;font-size:8pt;letter-spacing:1px;");
        brandLayout->addWidget(mark,0,Qt::AlignLeft);
        brandLayout->addSpacing(5);
        brandLayout->addWidget(word);
        brandLayout->addWidget(tag);
        brandLayout->addStretch();
        brandLayout->addWidget(decor);
        brandLayout->addStretch();
        brandLayout->addWidget(bottom);
        Livraison::animer(brand, Livraison::FondSombre);   // vagues et bulles animées
        root->addWidget(brand,4);

        auto *right = new QWidget;
        auto *form = new QVBoxLayout(right);
        form->setContentsMargins(48,42,48,34);
        form->setSpacing(12);
        auto *welcome = new QLabel("Bienvenue");
        welcome->setObjectName("loginTitle");
        auto *sub = new QLabel("Connectez-vous à votre espace de gestion.");
        sub->setObjectName("loginSub");
        auto *userLabel = new QLabel("Adresse e-mail");
        userLabel->setObjectName("loginFieldLabel");
        user = new QLineEdit;
        user->setObjectName("loginUser");
        user->setPlaceholderText("prenom.nom@societe.com  (ou admin)");
        user->setClearButtonEnabled(true);
        auto *passLabel = new QLabel("Mot de passe");
        passLabel->setObjectName("loginFieldLabel");
        pass = new QLineEdit;
        pass->setObjectName("loginPass");
        pass->setPlaceholderText("Saisir votre mot de passe");
        pass->setEchoMode(QLineEdit::Password);
        btn = new QPushButton("Se connecter   →");
        btn->setObjectName("loginButton");
        auto *oublie = new QPushButton("Mot de passe oublié ?");
        oublie->setObjectName("loginLien");
        oublie->setCursor(Qt::PointingHandCursor);
        error = new QLabel;
        error->setObjectName("loginErreur");
        error->setWordWrap(true);
        auto *hint = new QLabel("Accès sécurisé : un code de vérification est envoyé par e-mail.");
        hint->setObjectName("loginHint");
        form->addStretch(1);
        form->addWidget(welcome);
        form->addWidget(sub);
        form->addSpacing(17);
        form->addWidget(userLabel);
        form->addWidget(user);
        form->addWidget(passLabel);
        form->addWidget(pass);
        form->addSpacing(6);
        form->addWidget(btn);
        form->addWidget(oublie, 0, Qt::AlignLeft);
        form->addWidget(error);
        form->addStretch(1);
        form->addWidget(hint);
        root->addWidget(right,5);

        connect(btn,&QPushButton::clicked,this,[this]{ login(); });
        connect(pass,&QLineEdit::returnPressed,this,[this]{ login(); });
        connect(oublie,&QPushButton::clicked,this,[this]{
            RecuperationDialog d(this, user->text().trimmed());
            d.exec();
        });
    }
private:
    void login() {
        error->clear();
        const QString u=user->text().trimmed(), p=pass->text();
        if (u.isEmpty() || p.isEmpty()) { error->setText("Veuillez remplir les deux champs."); return; }

        // Étape 1 : e-mail + mot de passe (table EMPLOYE ; le poste fixe les menus accessibles)
        switch (Employe::verifierIdentifiants(u, p)) {
        case Employe::Resultat::Refuse:
            error->setText("E-mail ou mot de passe incorrect (ou compte suspendu).");
            return;
        case Employe::Resultat::SansAcces:
            error->setText("Ce compte n'est rattaché à aucun menu : vérifiez le poste et le département de l'employé.");
            return;
        case Employe::Resultat::Ok:
            break;
        }

        // Compte administrateur intégré : pas d'e-mail, donc pas de code
        if (!Employe::codeRequis()) { Employe::ouvrirSession(); accept(); return; }

        // Étape 2 : code de vérification envoyé par e-mail
        QString err;
        btn->setEnabled(false);
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool envoye = Employe::envoyerCode(&err);
        QApplication::restoreOverrideCursor();
        btn->setEnabled(true);
        if (!envoye) {
            Employe::logout();
            error->setText("Le code de vérification n'a pas pu être envoyé : " + err);
            return;
        }
        VerificationDialog dlg(Employe::emailCode(), this);
        if (dlg.exec() == QDialog::Accepted) accept();
        else { Employe::logout(); pass->clear(); }
    }
    QLineEdit *user{}, *pass{};
    QPushButton *btn{};
    QLabel *error{};
};

} // namespace

bool Employe::seConnecter()
{
    LoginDialog login;
    return login.exec() == QDialog::Accepted;
}

// ==========================================================================
// 5. Page « Personnel »
// ==========================================================================

namespace {

// ---------------------------------------------------------------------------
// Pastille colorée (planning)
// ---------------------------------------------------------------------------
static QWidget *pastille(const QString &texte, const QString &couleur) {
    auto *c=new QWidget; c->setStyleSheet("background:transparent;"); auto *l=new QHBoxLayout(c); l->setContentsMargins(4,4,4,4);
    auto *x=new QLabel(texte); x->setAlignment(Qt::AlignCenter); x->setStyleSheet(QString("background:%1;color:white;border-radius:4px;padding:2px 4px;font-weight:bold;font-size:8pt;").arg(couleur)); l->addWidget(x); return c;
}

// ---------------------------------------------------------------------------
// Délégué : dessine la colonne « Statut » sous forme de pastille colorée
// ---------------------------------------------------------------------------
class StatutDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override
    {
        const QString s = idx.data().toString();
        const QString col = s == "Suspendu" ? "#E74C3C" : s == "En congé" ? "#F39C12" : "#2ECC71";

        QStyleOptionViewItem o(opt);
        initStyleOption(&o, idx);
        o.text.clear();                                   // fond / sélection seulement
        const QStyle *st = opt.widget ? opt.widget->style() : QApplication::style();
        st->drawControl(QStyle::CE_ItemViewItem, &o, p, opt.widget);

        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        const QRect r = opt.rect.adjusted(6, 6, -6, -6);
        QFont f = opt.font;
        f.setBold(true);
        f.setPointSize(8);
        p->setFont(f);
        p->setPen(Qt::NoPen);
        p->setBrush(QColor(col));
        p->drawRoundedRect(r, 4, 4);
        p->setPen(Qt::white);
        p->drawText(r, Qt::AlignCenter, s);
        p->restore();
    }
};

// ---------------------------------------------------------------------------
// Petit graphique en barres dessiné à la main (aucun module supplémentaire requis)
class BarChart : public QWidget
{
public:
    explicit BarChart(QWidget *parent = nullptr);
    void setData(const QStringList &libelles, const QList<int> &valeurs);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QStringList m_libelles;
    QList<int> m_valeurs;
};

BarChart::BarChart(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(140);
    setProperty("fond", "transparent");           // laisse voir la carte derrière le graphique
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void BarChart::setData(const QStringList &libelles, const QList<int> &valeurs)
{
    m_libelles = libelles;
    m_valeurs = valeurs;
    update();
}

void BarChart::paintEvent(QPaintEvent *)
{
    if (m_valeurs.isEmpty())
        return;

    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int gauche = 30, haut = 20, droite = 6, bas = 22;
    const QRect zone(gauche, haut, width() - gauche - droite, height() - haut - bas);
    // Échelle adaptée aux valeurs (au moins 0-25, puis s'agrandit avec l'effectif)
    int valeurMax = 0;
    for (int v : m_valeurs)
        valeurMax = qMax(valeurMax, v);
    int maxi = qMax(25, ((valeurMax + 4) / 5) * 5);
    const int pas = (maxi <= 25) ? 5 : (((maxi / 5) + 4) / 5) * 5;
    maxi = ((maxi + pas - 1) / pas) * pas;

    QFont police = font();
    police.setPointSize(8);
    p.setFont(police);

    // Lignes de repère et graduations (0, 5, 10 ... 25)
    for (int v = 0; v <= maxi; v += pas) {
        const int y = zone.bottom() - zone.height() * v / maxi;
        p.setPen(QColor("#E3EDF3"));
        p.drawLine(zone.left(), y, zone.right(), y);
        p.setPen(QColor("#667788"));
        p.drawText(QRect(0, y - 8, gauche - 6, 16), Qt::AlignRight | Qt::AlignVCenter, QString::number(v));
    }

    // Barres
    const int n = m_valeurs.size();
    const int largeurCase = zone.width() / n;
    const int largeurBarre = int(largeurCase * 0.55);

    for (int i = 0; i < n; ++i) {
        const int h = zone.height() * m_valeurs[i] / maxi;
        const int x = zone.left() + i * largeurCase + (largeurCase - largeurBarre) / 2;
        const QRect barre(x, zone.bottom() - h, largeurBarre, h);
        p.fillRect(barre, QColor(i % 2 == 0 ? "#0A4D8C" : "#00B4D8"));

        p.setPen(palette().color(QPalette::WindowText));   // suit le thème jour / sombre
        QFont gras = police;
        gras.setBold(true);
        p.setFont(gras);
        p.drawText(QRect(barre.left() - 10, barre.top() - 16, largeurBarre + 20, 14), Qt::AlignCenter, QString::number(m_valeurs[i]));

        p.setFont(police);
        p.setPen(QColor("#667788"));
        p.drawText(QRect(zone.left() + i * largeurCase, zone.bottom() + 4, largeurCase, 16), Qt::AlignCenter, m_libelles.value(i));
    }
}

} // namespace

// ---------------------------------------------------------------------------
// Proxy : recherche (ID, nom, prénom, poste) + filtre par département
// ---------------------------------------------------------------------------
class FiltreEmployes : public QSortFilterProxyModel
{
public:
    using QSortFilterProxyModel::QSortFilterProxyModel;

    void setCritere(const QString &texte, const QString &departement)
    {
        m_texte = texte.trimmed();
        m_dep = departement;
        invalidateFilter();
    }

protected:
    bool filterAcceptsRow(int row, const QModelIndex &parent) const override
    {
        const QAbstractItemModel *m = sourceModel();
        if (!m)
            return true;
        // Filtre par département : on compare la SECTION (un ancien libellé « Logistique » est rangé
        // avec « Livraisons », « Maintenance » avec « Équipements », etc.)
        if (!m_dep.isEmpty()
            && Employe::sectionPourDepartement(m->index(row, 4, parent).data().toString())
                   != Employe::sectionPourDepartement(m_dep))
            return false;
        if (m_texte.isEmpty())
            return true;
        QString s;
        for (int c = 0; c < 4; ++c)
            s += m->index(row, c, parent).data().toString() + " ";
        return s.contains(m_texte, Qt::CaseInsensitive);
    }

private:
    QString m_texte, m_dep;
};

// Relie la page aux widgets du mainwindow.ui (appelée par MainWindow après setupUi)
void Employe::initialiser(Ui::MainWindow *u){
    ui=u;
    page=ui->pagePersonnel;
    ui->persBtnAjouter->setIcon(QApplication::style()->standardIcon(QStyle::SP_FileDialogNewFolder));
    ui->persBtnEnregistrer->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogSaveButton));
    ui->persBtnSupprimer->setIcon(QApplication::style()->standardIcon(QStyle::SP_TrashIcon));
    ui->persBtnExporter->setIcon(QApplication::style()->standardIcon(QStyle::SP_DialogSaveButton));

    // En-tête et indicateurs au même design que la page Livraisons (bandeau animé + cartes KPI)
    Livraison::animer(ui->persHero, Livraison::FondBandeau);
    const QList<QFrame *> cartes = {ui->persKpiTotal, ui->persKpiActifs, ui->persKpiConge,
                                    ui->persKpiLivreurs, ui->persKpiComptes};
    for (QFrame *f : cartes) {
        f->setProperty("role", "kpi");
        for (QLabel *l : f->findChildren<QLabel *>())
            l->setProperty("role", l->objectName().endsWith("Valeur") ? "kpiValeur" : "kpiTexte");
    }
    ui->persKpiActifs->setProperty("accent", "vert");
    ui->persKpiConge->setProperty("accent", "orange");
    ui->persKpiLivreurs->setProperty("accent", "cyan");
    for (QWidget *w : ui->pagePersonnel->findChildren<QWidget *>()) {   // propriétés posées après setupUi
        w->style()->unpolish(w);
        w->style()->polish(w);
    }

    // La fiche (identité + compte de connexion) défile dans sa carte : la fenêtre garde une hauteur
    // raisonnable sur un écran de portable ; les boutons Ajouter / Enregistrer / Supprimer restent visibles.
    {
        auto *defil = new QScrollArea;
        defil->setObjectName("persDefilFiche");
        defil->setWidgetResizable(true);
        defil->setFrameShape(QFrame::NoFrame);
        defil->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        auto *contenu = new QWidget;
        contenu->setProperty("fond", "transparent");
        auto *lc = new QVBoxLayout(contenu);
        lc->setContentsMargins(0, 0, 6, 0);
        const int pos = ui->persLayoutCardFiche->indexOf(ui->persGridFiche);
        ui->persLayoutCardFiche->removeItem(ui->persGridFiche);
        lc->addLayout(ui->persGridFiche);
        lc->addStretch();
        defil->setWidget(contenu);
        defil->viewport()->setProperty("fond", "transparent");
        defil->setStyleSheet("QScrollArea#persDefilFiche { background:transparent; }");
        ui->persLayoutCardFiche->insertWidget(pos, defil, 1);
        if (auto *esp = ui->persSpacerFiche) {           // l'espace vide est désormais dans la zone défilante
            ui->persLayoutCardFiche->removeItem(esp);
            delete esp;
        }
    }
    // Les questions sont longues : la liste ne doit pas élargir la fiche
    ui->persComboQuestion->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    ui->persComboQuestion->setMinimumContentsLength(14);
    ui->persComboZone->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    ui->persComboZone->setMinimumContentsLength(10);

    // Zone de travail : utilisée par l'attribution automatique des livraisons (postes « Livreur »)
    ui->persComboZone->addItem("— Aucune —", QString());
    for (const QString &z : Livraison::zones())
        ui->persComboZone->addItem(z, z);
    QObject::connect(ui->persComboPoste, &QComboBox::currentTextChanged, page, [this](const QString &poste) {
        const bool livreur = poste.trimmed().compare("Livreur", Qt::CaseInsensitive) == 0;
        ui->persComboZone->setEnabled(livreur);
        if (!livreur) ui->persComboZone->setCurrentIndex(0);
    });
    ui->persComboZone->setEnabled(false);

    // Vue (QTableView) <- proxy (recherche / tri) <- modèle SQL (afficher())
    m_filtre = new FiltreEmployes(page);
    m_filtre->setDynamicSortFilter(true);
    m_filtre->setSortCaseSensitivity(Qt::CaseInsensitive);
    ui->persTableEmployes->setModel(m_filtre);
    ui->persTableEmployes->setItemDelegateForColumn(6, new StatutDelegate(page));
    ui->persTableEmployes->setSelectionMode(QAbstractItemView::SingleSelection);

    QObject::connect(ui->persBtnAjouter,&QPushButton::clicked,page,[this]{ ajouterEmploye(); });
    QObject::connect(ui->persBtnEnregistrer,&QPushButton::clicked,page,[this]{ enregistrerEmploye(); });
    QObject::connect(ui->persBtnSupprimer,&QPushButton::clicked,page,[this]{ supprimerEmploye(); });
    QObject::connect(ui->persTableEmployes,&QTableView::clicked,page,[this](const QModelIndex &index){ selectionEmploye(index); });
    QObject::connect(ui->persLineEditRecherche,&QLineEdit::textChanged,page,[this]{ rechercher(); });
    QObject::connect(ui->persComboDepartement,QOverload<int>::of(&QComboBox::currentIndexChanged),page,[this]{ rechercher(); });
    QObject::connect(ui->persComboTri,QOverload<int>::of(&QComboBox::currentIndexChanged),page,[this]{ rechercher(); });
    QObject::connect(ui->persBtnExporter,&QPushButton::clicked,page,[this]{ exporterAttestation(); });

    actualiser();
    viderFormulaire();
}

// ---------------------------------------------------------------------------
// READ : recharge le modèle depuis la base via la classe Employe
// ---------------------------------------------------------------------------
void Employe::actualiser()
{
    QSqlQueryModel *nouveau = afficher();
    nouveau->setParent(page);             // libéré automatiquement avec le widget
    m_filtre->setSourceModel(nouveau);
    delete m_model;                       // l'ancien modèle n'est plus utilisé
    m_model = nouveau;

    if (m_model->lastError().isValid())
        QMessageBox::warning(page, "Base de données",
                             "Lecture des employés impossible :\n" + m_model->lastError().text());

    configurerTable();
    appliquerFiltres();
    rafraichirPlanning();
    rafraichirGraphique();
    rafraichirIndicateurs();
    ui->persLabelInfo->setText(QString("%1 · %2 employé(s)")
                                   .arg(Employe::utilisateur()).arg(m_model->rowCount()));
}

void Employe::rafraichirIndicateurs()
{
    int actifs = 0, absents = 0, livreurs = 0, comptes = 0;
    const int n = m_model ? m_model->rowCount() : 0;
    for (int r = 0; r < n; ++r) {
        const QString statut = m_model->index(r, 6).data().toString();
        if (statut == "Actif") ++actifs; else ++absents;
        if (m_model->index(r, 3).data().toString().trimmed().compare("Livreur", Qt::CaseInsensitive) == 0)
            ++livreurs;
        if (m_model->index(r, 13).data().toInt() == 1) ++comptes;
    }
    ui->persKpiTotalValeur->setText(QString::number(n));
    ui->persKpiActifsValeur->setText(QString::number(actifs));
    ui->persKpiCongeValeur->setText(QString::number(absents));
    ui->persKpiLivreursValeur->setText(QString::number(livreurs));
    ui->persKpiComptesValeur->setText(QString::number(comptes));
}

void Employe::configurerTable()
{
    auto *t = ui->persTableEmployes;
    if (!m_model || m_model->columnCount() < 14)
        return;                           // lecture impossible : pas de colonnes à configurer
    t->setColumnHidden(8, true);          // date d'embauche (formulaire)
    t->setColumnHidden(9, true);          // téléphone (formulaire)
    t->setColumnHidden(10, true);         // id_employe numérique
    t->setColumnHidden(11, true);         // question de sécurité (formulaire)
    t->setColumnHidden(12, true);         // zone du livreur (formulaire)
    t->setColumnHidden(13, true);         // compte de connexion créé (indicateurs)
    t->verticalHeader()->setDefaultSectionSize(34);

    auto *h = t->horizontalHeader();
    h->setStretchLastSection(false);
    h->setSectionResizeMode(QHeaderView::ResizeToContents);
    h->setSectionResizeMode(1, QHeaderView::Stretch);
    h->setSectionResizeMode(2, QHeaderView::Stretch);
    h->setSectionResizeMode(6, QHeaderView::Fixed);
    t->setColumnWidth(6, 92);
}

void Employe::appliquerFiltres()
{
    const QString dep = ui->persComboDepartement->currentIndex() == 0
                            ? QString() : ui->persComboDepartement->currentText();
    m_filtre->setCritere(ui->persLineEditRecherche->text(), dep);
    const bool zVersA = ui->persComboTri->currentText().contains("Z → A");
    m_filtre->sort(1, zVersA ? Qt::DescendingOrder : Qt::AscendingOrder);
}

void Employe::rechercher(){ appliquerFiltres(); }

void Employe::rafraichirPlanning(){
    auto*t=ui->persTablePlanning;
    if(!m_model){ t->setRowCount(0); return; }
    const int n=m_model->rowCount();
    t->setRowCount(n);
    t->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    t->horizontalHeader()->setSectionResizeMode(0,QHeaderView::ResizeToContents);
    for(int r=0;r<n;++r){
        const QString nom=m_model->index(r,1).data().toString();
        const QString prenom=m_model->index(r,2).data().toString();
        const QString shift=m_model->index(r,5).data().toString();
        const QString statut=m_model->index(r,6).data().toString();
        t->setItem(r,0,new QTableWidgetItem(prenom+" "+nom));
        for(int c=1;c<=5;++c){
            const QString s=statut=="Suspendu"||statut=="En congé"?"Absent":shift;
            const QString col=s=="Matin"?"#00B4D8":s=="Après-midi"?"#0A4D8C":s=="Nuit"?"#5D6D7E":"#E74C3C";
            t->setCellWidget(r,c,pastille(s,col));
        }
    }
}

void Employe::rafraichirGraphique(){
    while(auto*i=ui->persLayoutGraphique->takeAt(0)){delete i->widget();delete i;}
    // Une barre par département (= section du menu accessible)
    const QStringList labs={"Personnel","Équipements","Production","Commandes","Livraisons"};
    QList<int> vals;
    for(int sec=Employe::SecPersonnel;sec<=Employe::SecLivraisons;++sec){
        int n=0;
        for(int r=0;m_model && r<m_model->rowCount();++r)
            if(Employe::sectionPourDepartement(m_model->index(r,4).data().toString())==sec) n++;
        vals<<n;
    }
    auto*g=new BarChart; g->setData(labs,vals); ui->persLayoutGraphique->addWidget(g);
}

// ---------------------------------------------------------------------------
// Formulaire
// ---------------------------------------------------------------------------
void Employe::viderFormulaire(){
    m_editingId=-1;
    ui->persLineEditNom->clear(); ui->persLineEditPrenom->clear(); ui->persComboPoste->setCurrentIndex(0);
    ui->persLineEditTelephone->clear(); ui->persLineEditMail->clear();
    ui->persLineEditMotDePasse->clear(); ui->persLineEditReponse->clear();
    ui->persLineEditMotDePasse->setPlaceholderText("6 caractères minimum");
    ui->persLineEditReponse->setPlaceholderText("Réponse (non sensible à la casse)");
    ui->persComboQuestion->setCurrentIndex(0); m_questionOrigine.clear();
    ui->persComboZone->setCurrentIndex(0);
    ui->persDateEditEmbauche->setDate(QDate::currentDate());
    ui->persComboDepartementFiche->setCurrentIndex(0);
    ui->persComboShift->setCurrentIndex(0);
    ui->persComboStatut->setCurrentIndex(0);
    ui->persLabelTitreFiche->setText("Fiche employé — Nouveau");
    ui->persTableEmployes->clearSelection();
}

void Employe::remplirFormulaire(int row){
    const QAbstractItemModel *m=ui->persTableEmployes->model();
    if(!m || row<0 || row>=m->rowCount()) return;
    auto val=[&](int c){ return m->index(row,c).data(); };

    m_editingId=val(10).toInt();
    ui->persLineEditNom->setText(val(1).toString());
    ui->persLineEditPrenom->setText(val(2).toString());
    {   // poste inconnu de la liste (ancienne saisie libre) : on le garde affiché
        const QString poste=val(3).toString();
        if(!poste.isEmpty() && ui->persComboPoste->findText(poste)<0) ui->persComboPoste->addItem(poste);
        ui->persComboPoste->setCurrentText(poste);
    }
    {   // département hors liste (ancienne valeur) : on le garde affiché
        const QString dep=val(4).toString();
        if(!dep.isEmpty() && ui->persComboDepartementFiche->findText(dep)<0) ui->persComboDepartementFiche->addItem(dep);
        ui->persComboDepartementFiche->setCurrentText(dep);
    }
    {   // question de sécurité ; mot de passe et réponse ne sont jamais réaffichés (hachés en base)
        const QString q=val(11).toString();
        if(!q.isEmpty() && ui->persComboQuestion->findText(q)<0) ui->persComboQuestion->addItem(q);
        if(!q.isEmpty()) ui->persComboQuestion->setCurrentText(q); else ui->persComboQuestion->setCurrentIndex(0);
        m_questionOrigine=q;
        ui->persLineEditMotDePasse->clear(); ui->persLineEditReponse->clear();
        const bool compte=val(13).toInt()==1;
        ui->persLineEditMotDePasse->setPlaceholderText(compte?"Laisser vide pour ne pas changer":"Aucun compte : saisir un mot de passe");
        ui->persLineEditReponse->setPlaceholderText(compte?"Laisser vide pour ne pas changer":"Réponse obligatoire");
    }
    {   // zone du livreur
        const int i=ui->persComboZone->findData(val(12).toString());
        ui->persComboZone->setCurrentIndex(i>=0?i:0);
    }
    ui->persComboShift->setCurrentText(val(5).toString());
    ui->persComboStatut->setCurrentText(val(6).toString());
    ui->persLineEditMail->setText(val(7).toString());
    const QDate d=val(8).toDate();
    ui->persDateEditEmbauche->setDate(d.isValid()?d:QDate::currentDate());
    ui->persLineEditTelephone->setText(val(9).toString());
    ui->persLabelTitreFiche->setText("Fiche employé — "+val(0).toString());
}

void Employe::selectionEmploye(const QModelIndex &index){ remplirFormulaire(index.row()); }

int Employe::idSelectionne() const{
    const auto sel=ui->persTableEmployes->selectionModel()->selectedRows();
    if(sel.isEmpty()) return -1;
    const int id=ui->persTableEmployes->model()->index(sel.first().row(),10).data().toInt();
    return id>0?id:-1;
}

bool Employe::employeSelectionne(Employe &e) const{
    const auto sel=ui->persTableEmployes->selectionModel()->selectedRows();
    if(sel.isEmpty()) return false;
    const QAbstractItemModel *m=ui->persTableEmployes->model();
    const int row=sel.first().row();
    auto val=[&](int c){ return m->index(row,c).data(); };
    e=Employe(val(10).toInt(),val(1).toString(),val(2).toString(),val(3).toString(),val(4).toString(),
              val(8).toDate(),val(9).toString(),val(7).toString(),val(5).toString(),val(6).toString());
    return e.getID()>0;
}

void Employe::selectionnerParId(int id){
    const QAbstractItemModel *m=ui->persTableEmployes->model();
    for(int r=0;r<m->rowCount();++r){
        if(m->index(r,10).data().toInt()==id){
            ui->persTableEmployes->selectRow(r);
            ui->persTableEmployes->scrollTo(m->index(r,0));
            remplirFormulaire(r);
            return;
        }
    }
}

// Contrôle de saisie (en C++) puis remplissage de l'objet Employe
bool Employe::lireFormulaire(Employe &e){
    const QString nom=ui->persLineEditNom->text().trimmed(), prenom=ui->persLineEditPrenom->text().trimmed();
    if(nom.isEmpty()||prenom.isEmpty()){
        QMessageBox::warning(page,"Données manquantes","Le nom et le prénom sont obligatoires.");
        return false;
    }
    // Le nom et le prénom ne contiennent que des lettres, espaces, apostrophes ou tirets
    static const QRegularExpression reNom("^\\p{L}[\\p{L} '-]*$");
    if(!reNom.match(nom).hasMatch() || !reNom.match(prenom).hasMatch()){
        QMessageBox::warning(page,"Nom invalide","Le nom et le prénom ne doivent contenir que des lettres (espaces, apostrophes et tirets acceptés).");
        return false;
    }
    static const QRegularExpression reTel("^\\+?[0-9\\s.()-]+$");
    const QString tel=ui->persLineEditTelephone->text().trimmed();
    if(!tel.isEmpty()){
        int chiffres=0; for(const QChar &c:tel) if(c.isDigit()) ++chiffres;
        if(!reTel.match(tel).hasMatch()||chiffres<8||chiffres>15){
            QMessageBox::warning(page,"Téléphone invalide","Le téléphone doit contenir de 8 à 15 chiffres (ex. 71 123 456 ou +216 71 123 456).");
            ui->persLineEditTelephone->setFocus();
            return false;
        }
    }
    static const QRegularExpression reMail("^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}$");
    const QString mail=ui->persLineEditMail->text().trimmed();
    if(mail.isEmpty() || !reMail.match(mail).hasMatch()){
        QMessageBox::warning(page,"E-mail invalide","L'e-mail est obligatoire : c'est l'identifiant de connexion et l'adresse qui reçoit le code de vérification (ex. prenom.nom@societe.com).");
        ui->persLineEditMail->setFocus();
        return false;
    }
    // Compte + question de sécurité : obligatoires à la création, optionnels à la modification (vide = inchangé).
    // Un employé existant sans compte (créé avant l'intégration) doit en recevoir un à sa prochaine modification.
    const bool creation=(m_editingId<0);
    const bool sansCompte=!creation && m_questionOrigine.isEmpty();
    const QString mdp=ui->persLineEditMotDePasse->text();
    const QString rep=ui->persLineEditReponse->text().trimmed();
    const QString question=ui->persComboQuestion->currentText();
    if((creation||sansCompte||!mdp.isEmpty()) && mdp.size()<6){
        QMessageBox::warning(page,"Mot de passe invalide","Le mot de passe doit contenir au moins 6 caractères.");
        ui->persLineEditMotDePasse->setFocus();
        return false;
    }
    if((creation || sansCompte || question!=m_questionOrigine) && rep.isEmpty()){
        QMessageBox::warning(page,"Question de sécurité","L'employé doit répondre à la question de sécurité (elle sert à récupérer son mot de passe).");
        ui->persLineEditReponse->setFocus();
        return false;
    }
    if(Employe::sectionsAutorisees(ui->persComboPoste->currentText(),ui->persComboDepartementFiche->currentText()).isEmpty()){
        QMessageBox::warning(page,"Département","Ce département n'ouvre aucun menu : l'employé ne pourra pas se connecter.\n"
                             "Choisissez Personnel, Équipements, Production & stocks, Commandes ou Livraisons.");
        return false;
    }
    if(ui->persDateEditEmbauche->date()>QDate::currentDate()){
        QMessageBox::warning(page,"Date invalide","La date d'embauche ne peut pas être dans le futur.");
        return false;
    }
    e.setNom(nom);
    e.setPrenom(prenom);
    e.setPoste(ui->persComboPoste->currentText().trimmed());
    e.setDepartement(ui->persComboDepartementFiche->currentText());
    e.setDateEmbauche(ui->persDateEditEmbauche->date());
    e.setTelephone(tel);
    e.setMail(mail);
    e.setShift(ui->persComboShift->currentText());
    e.setStatut(ui->persComboStatut->currentText());
    e.setZoneLivreur(ui->persComboZone->isEnabled() ? ui->persComboZone->currentData().toString() : QString());
    e.setMotDePasse(mdp);
    e.setQuestion(question);
    e.setReponse(rep);
    return true;
}

// ---------------------------------------------------------------------------
// CREATE / UPDATE : le bouton ne contient AUCUNE requête, il appelle la classe Employe
// ---------------------------------------------------------------------------
void Employe::sauvegarder(bool creation){
    Employe E;                                  // instancier un objet de la classe Employe
    if(!lireFormulaire(E)) return;
    if(!creation) E.setID(m_editingId);

    if(E.existeDeja()){
        QMessageBox::warning(page,"Doublon",QString("%1 %2 existe déjà.").arg(E.getNom(),E.getPrenom()));
        return;
    }
    if(E.mailExisteDeja()){
        QMessageBox::warning(page,"Doublon","Cette adresse e-mail est déjà utilisée par un autre employé.");
        return;
    }

    const bool test = creation ? E.ajouter() : E.modifier();

    if(test){
        ui->persLineEditRecherche->clear();
        ui->persComboDepartement->setCurrentIndex(0);
        actualiser();                           // Refresh : afficher() -> setModel
        selectionnerParId(E.getID());
        QMessageBox::information(page,"OK",creation?"Ajout effectué.":"Modification effectuée.");
    } else {
        QMessageBox::critical(page,"Not OK",
            QString(creation?"Ajout non effectué.":"Modification non effectuée.")+"\n"+E.erreur());
    }
}

void Employe::ajouterEmploye(){
    // Un employé est sélectionné -> on prépare une fiche vierge ; sinon on ajoute.
    if(m_editingId>=0 || (ui->persLineEditNom->text().trimmed().isEmpty() && ui->persLineEditPrenom->text().trimmed().isEmpty())){
        viderFormulaire();
        ui->persLineEditNom->setFocus();
        return;
    }
    sauvegarder(true);
}

void Employe::enregistrerEmploye(){
    sauvegarder(m_editingId<0);                 // modifier() si un employé est sélectionné, sinon ajouter()
}

// ---------------------------------------------------------------------------
// DELETE
// ---------------------------------------------------------------------------
void Employe::supprimerEmploye(){
    Employe cible;
    if(!employeSelectionne(cible)){
        QMessageBox::information(page,"Sélection","Sélectionnez un employé à supprimer.");
        return;
    }
    QMessageBox box(QMessageBox::Question,"Confirmation",
        QString("Supprimer définitivement %1 %2 (%3) ?\nCette action est irréversible.").arg(cible.getPrenom(),cible.getNom(),cible.getMatricule()),
        QMessageBox::NoButton,page);
    QPushButton *oui=box.addButton("Supprimer",QMessageBox::AcceptRole);
    QPushButton *non=box.addButton("Annuler",QMessageBox::RejectRole);
    box.setDefaultButton(non);
    box.exec();
    if(box.clickedButton()!=oui) return;

    const bool test=supprimer(cible.getID());   // appel de la méthode supprimer() via la classe Employe
    if(test){
        viderFormulaire();
        actualiser();                                // Refresh
        QMessageBox::information(page,"OK","Suppression effectuée.");
    } else {
        QMessageBox::critical(page,"Not OK","Suppression non effectuée.\n"+erreur());
    }
}

// Dessine l'attestation directement avec QPainter (aucun HTML).
void Employe::dessinerAttestation(QPainter &p, const QRectF &zone, int dpi,
                                    const Employe &e, const QString &reference) const
{
    const double mm = dpi / 25.4;
    double y = zone.top();
    const QColor bleu("#0A4D8C"), gris("#5B6B7B"), noir("#222222");

    // Écrit un paragraphe (retour à la ligne automatique) puis descend de « apres » millimètres.
    auto bloc = [&](const QString &texte, int pt, bool gras, const QColor &couleur, int align, double apres) {
        QFont f("Arial", pt);
        f.setBold(gras);
        p.setFont(f);
        p.setPen(couleur);
        QRectF utilise;
        p.drawText(QRectF(zone.left(), y, zone.width(), zone.bottom() - y),
                   align | Qt::TextWordWrap, texte, &utilise);
        y += utilise.height() + apres * mm;
    };

    const QString nomComplet = e.getPrenom() + " " + e.getNom().toUpper();
    const QDate embauche = e.getDateEmbauche();

    bloc("WaterFlow", 20, true, bleu, Qt::AlignLeft, 1);
    bloc("Service des Ressources Humaines", 11, false, gris, Qt::AlignLeft, 3);

    p.setPen(QPen(bleu, 0.4 * mm));
    p.drawLine(QPointF(zone.left(), y), QPointF(zone.right(), y));
    y += 6 * mm;

    bloc("Réf. : " + reference, 11, false, noir, Qt::AlignRight, 18);
    bloc("ATTESTATION DE PRÉSENCE", 22, true, bleu, Qt::AlignHCenter, 20);

    bloc("Je soussigné(e), responsable des Ressources Humaines de la société WaterFlow, "
         "atteste par la présente que :", 12, false, noir, Qt::AlignLeft, 8);
    bloc(nomComplet, 16, true, noir, Qt::AlignHCenter, 8);

    QString ligne = "matricule " + e.getMatricule() + ", occupe le poste de " + e.getPoste()
                    + " au sein du département " + e.getDepartement();
    if (embauche.isValid())
        ligne += ", et fait partie de notre personnel depuis le " + embauche.toString("dd/MM/yyyy");
    ligne += ".";
    bloc(ligne, 12, false, noir, Qt::AlignLeft, 6);

    ligne = "L'intéressé(e) est actuellement en activité et présent(e) à son poste";
    if (!e.getShift().isEmpty())
        ligne += ", affecté(e) au shift " + e.getShift().toLower();
    ligne += ".";
    bloc(ligne, 12, false, noir, Qt::AlignLeft, 6);

    bloc("Cette attestation est délivrée à l'intéressé(e) pour servir et valoir ce que de droit.",
         12, false, noir, Qt::AlignLeft, 22);

    bloc("Fait à ______________________, le " + QDate::currentDate().toString("dd/MM/yyyy"),
         12, false, noir, Qt::AlignLeft, 12);

    bloc("Le Responsable des Ressources Humaines", 12, false, noir, Qt::AlignRight, 22);
    bloc("Signature et cachet", 11, false, gris, Qt::AlignRight, 0);
}

void Employe::exporterAttestation(){
    Employe e;
    if(!employeSelectionne(e)){
        QMessageBox::information(page,"Attestation de présence","Sélectionnez d'abord un employé dans la liste pour générer son attestation de présence.");
        return;
    }
    if(e.getStatut()!="Actif"){
        QMessageBox::warning(page,"Attestation de présence",
            QString("%1 %2 est actuellement « %3 » : une attestation de présence ne peut être délivrée que pour un employé au statut « Actif ».")
                .arg(e.getPrenom(),e.getNom(),e.getStatut()));
        return;
    }

    QString idSansTiret=e.getMatricule(); idSansTiret.remove('-');
    const QString reference=QString("ATT-%1-%2").arg(idSansTiret,QDate::currentDate().toString("yyyyMMdd"));
    const QString suggestion=QDir::homePath()+"/attestation_presence_"+e.getNom().simplified().replace(' ','_')+"_"+e.getPrenom().simplified().replace(' ','_')+".pdf";
    QString chemin=QFileDialog::getSaveFileName(page,"Enregistrer l'attestation de présence",suggestion,"Documents PDF (*.pdf)");
    if(chemin.isEmpty()) return;                        // annulé
    if(!chemin.endsWith(".pdf",Qt::CaseInsensitive)) chemin+=".pdf";

    {   // vérifie qu'on peut écrire à cet endroit avant de générer le document
        QFile test(chemin);
        if(!test.open(QIODevice::WriteOnly)){
            QMessageBox::critical(page,"Attestation de présence","Impossible d'écrire dans ce fichier (est-il ouvert dans un autre programme ?) :\n"+QDir::toNativeSeparators(chemin));
            return;
        }
    }

    {
        QPdfWriter writer(chemin);
        writer.setPageSize(QPageSize(QPageSize::A4));
        writer.setPageOrientation(QPageLayout::Portrait);
        writer.setPageMargins(QMarginsF(20,20,20,20),QPageLayout::Millimeter);
        writer.setTitle("Attestation de présence - "+e.getPrenom()+" "+e.getNom());
        writer.setCreator("WaterFlow");

        QPainter painter(&writer);
        dessinerAttestation(painter,QRectF(0,0,writer.width(),writer.height()),writer.resolution(),e,reference);
        painter.end();
    }                                                   // le fichier est finalisé ici

    if(QFileInfo(chemin).size()<=0){
        QMessageBox::critical(page,"Attestation de présence","La création du PDF a échoué :\n"+QDir::toNativeSeparators(chemin));
        return;
    }

    QMessageBox box(QMessageBox::Information,"Attestation de présence",
                    QString("L'attestation de présence a été créée :\n%1").arg(QDir::toNativeSeparators(chemin)),
                    QMessageBox::NoButton,page);
    QPushButton *ouvrir=box.addButton("Ouvrir le PDF",QMessageBox::AcceptRole);
    box.addButton("Fermer",QMessageBox::RejectRole);
    box.exec();
    if(box.clickedButton()==ouvrir) QDesktopServices::openUrl(QUrl::fromLocalFile(chemin));
}
