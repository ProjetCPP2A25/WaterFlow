#ifndef EMPLOYE_H
#define EMPLOYE_H

#include <QString>
#include <QDate>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QModelIndex>
#include <QRectF>

class QWidget;
class QPainter;
class FiltreEmployes;
namespace Ui { class MainWindow; }


// Classe unique du département EMPLOYÉ. Elle regroupe :
//   - les données d'un employé et leur CRUD (table EMPLOYE)
//   - le compte de connexion et la récupération du mot de passe (hachés en SHA-256)
//   - la session : connexion en 2 étapes, droits d'accès par département
//   - l'envoi d'e-mails (SMTP)
//   - la page « Personnel » du mainwindow.ui et les fenêtres de connexion
class Employe
{
    int id = 0;
    QString nom, prenom, poste, departement, telephone, mail, shift, statut;
    QDate dateEmbauche;
    QString zoneLivreur;                     // zone de travail (livreurs) : EMPLOYE.ZONE_LIVREUR
    QString motDePasse, question, reponse;   // en clair en mémoire seulement : hachés avant l'écriture en base
    QString m_erreur;

public:

    Employe() {}
    Employe(int id, QString nom, QString prenom, QString poste, QString departement,
            QDate dateEmbauche, QString telephone, QString mail, QString shift, QString statut);


    int getID() const { return id; }
    QString getNom() const { return nom; }
    QString getPrenom() const { return prenom; }
    QString getPoste() const { return poste; }
    QString getDepartement() const { return departement; }
    QDate getDateEmbauche() const { return dateEmbauche; }
    QString getTelephone() const { return telephone; }
    QString getMail() const { return mail; }
    QString getShift() const { return shift; }
    QString getStatut() const { return statut; }
    QString getMatricule() const;
    QString getZoneLivreur() const { return zoneLivreur; }
    QString getQuestion() const { return question; }


    void setID(int i) { id = i; }
    void setNom(QString n) { nom = n; }
    void setPrenom(QString p) { prenom = p; }
    void setPoste(QString p) { poste = p; }
    void setDepartement(QString d) { departement = d; }
    void setDateEmbauche(QDate d) { dateEmbauche = d; }
    void setTelephone(QString t) { telephone = t; }
    void setMail(QString m) { mail = m; }
    void setShift(QString s) { shift = s; }
    void setStatut(QString s) { statut = s; }
    void setZoneLivreur(QString z) { zoneLivreur = z; }
    void setMotDePasse(QString m) { motDePasse = m; }
    void setQuestion(QString q) { question = q; }
    void setReponse(QString r) { reponse = r; }

    // Fonctionnalités de base relatives à l'entité Employe (CRUD)
    bool ajouter();                   // Create
    QSqlQueryModel *afficher();       // Read
    bool modifier();                  // Update
    bool supprimer(int id);           // Delete

    // Utilitaires
    bool existeDeja() const;          // même nom + prénom pour un autre id
    static int prochainId();          // prochain identifiant libre (-1 si erreur)
    bool mailExisteDeja() const;      // même e-mail pour un autre id
    QString erreur() const { return m_erreur; }

    // Colonnes ajoutées à EMPLOYE par l'intégration (sans rien supprimer) : MOT_DE_PASSE,
    // QUESTION_SECURITE, REPONSE_SECURITE, ZONE_LIVREUR. Appelée au démarrage, avant la connexion.
    static bool preparerSchema(QString *erreur = nullptr);

    // ---- Compte de connexion + récupération du mot de passe : tout est dans la table EMPLOYE ----
    static QString hash(const QString &s);                 // SHA-256 hexadécimal
    static QString normaliserReponse(const QString &r);    // minuscules, sans espaces autour
    // Vérifie e-mail + mot de passe (employé non suspendu) et renvoie ses informations.
    static bool authentifier(const QString &mail, const QString &mdp,
                             QString *nomComplet = nullptr, QString *departement = nullptr,
                             QString *mailEnBase = nullptr, QString *poste = nullptr);
    enum class EtatCompte { Ok, MailInconnu, SansQuestion, ErreurBase };
    static EtatCompte questionDe(const QString &mail, QString &question);
    static bool reponseCorrecte(const QString &mail, const QString &reponse);
    static bool changerMotDePasse(const QString &mail, const QString &nouveau, QString *erreur = nullptr);

    // ---- E-mails (SMTP, SSL direct) : configuration dans smtp_config.h ----
    // true si le serveur a accepté le message ; sinon *erreur contient la raison.
    static bool envoyerMail(const QString &destinataire, const QString &sujet,
                            const QString &corps, QString *erreur = nullptr);

    // ---- Session de l'utilisateur connecté + droits d'accès par poste ----
    // 1. verifierIdentifiants() : e-mail + mot de passe
    // 2. envoyerCode() puis verifierCode() : code à 6 chiffres reçu par e-mail
    // Le compte « admin » (intégré, hors base) voit tout et n'a pas de code.
    static bool seConnecter();                              // ouvre la fenêtre de connexion ; true si connecté

    // Sections de l'application (une par département)
    enum Section { Aucune = 0, SecPersonnel = 1, SecEquipements = 2, SecProduction = 3,
                   SecCommandes = 4, SecLivraisons = 5 };

    enum class Resultat { Refuse, SansAcces, Ok };
    enum class ResultatCode { Valide, Incorrect, Expire, TropDEssais };

    static Resultat verifierIdentifiants(const QString &email, const QString &password);
    static bool codeRequis();                               // false pour le compte admin intégré
    static QString emailCode();                             // adresse qui reçoit le code
    static bool envoyerCode(QString *erreur = nullptr);     // génère un code et l'envoie par e-mail
    static ResultatCode verifierCode(const QString &code);  // ouvre la session si le code est bon
    static int essaisRestants();
    static void ouvrirSession();                            // ouvre directement la session (admin intégré)
    static void logout();

    static bool isLoggedIn();
    static bool isAdmin();
    static QString nomConnecte();                    // nom affiché
    static QString emailConnecte();
    static QString departementConnecte();                    // département de l'employé connecté
    static QString posteConnecte();                          // poste de l'employé connecté

    // Compatibilité avec le reste de l'application (historique, bordereaux) :
    static QString utilisateur();                           // nom affiché, « système » hors session

    // true si l'utilisateur connecté a le droit d'ouvrir cette section.
    static bool canAccess(int section);

    // Libellé d'une section (ex. SecPersonnel -> "Personnel").
    static QString nomSection(int section);

    // Section ouverte par un département (Aucune si aucun). Ex. "Production & stocks" -> SecProduction.
    static int sectionPourDepartement(const QString &departement);

    // Sections ouvertes à la connexion selon le POSTE (ex. Livreur -> Commandes, Livraisons).
    // Poste sans règle : la section de son département. Liste vide = aucun accès.
    static QList<int> sectionsAutorisees(const QString &poste, const QString &departement);

    // ---- Page « Personnel » ----
    // Relie la page aux widgets du mainwindow.ui (appelée par MainWindow après setupUi).
    void initialiser(Ui::MainWindow *ui);

private:
    void ajouterEmploye();
    void enregistrerEmploye();
    void supprimerEmploye();
    void selectionEmploye(const QModelIndex &index);
    void rechercher();
    void exporterAttestation();

    void actualiser();                 // recharge le modèle (afficher()) et rafraîchit la vue
    void configurerTable();
    void appliquerFiltres();
    void sauvegarder(bool creation);   // creation = true -> ajouter(), sinon modifier()
    void rafraichirPlanning();
    void rafraichirGraphique();
    void rafraichirIndicateurs();     // cartes KPI de l'en-tête
    void remplirFormulaire(int row);
    void viderFormulaire();
    bool lireFormulaire(Employe &e);   // contrôle de saisie + remplissage de l'objet
    int idSelectionne() const;
    bool employeSelectionne(Employe &e) const;
    void selectionnerParId(int id);
    void dessinerAttestation(QPainter &p, const QRectF &zone, int dpi,
                             const Employe &e, const QString &reference) const;

    QWidget *page = nullptr;           // page « Personnel » (appartient à MainWindow)
    QSqlQueryModel *m_model = nullptr; // modèle SQL (source)
    FiltreEmployes *m_filtre = nullptr;// recherche / filtre département / tri
    QString m_questionOrigine;         // question de l'employé chargé (vide = pas encore de compte)
    int m_editingId = -1;              // id de l'employé en cours de modification (-1 = nouveau)
    Ui::MainWindow *ui = nullptr;      // non possédé (appartient à MainWindow)
};

#endif // EMPLOYE_H
