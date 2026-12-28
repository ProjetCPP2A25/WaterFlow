#pragma once
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QByteArray>
#include <QList>
#include <QVector>
#include <QModelIndex>
#include <QSqlQueryModel>
#include <QSqlQuery>

namespace Ui { class MainWindow; }
class QChartView;
class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;
class QSerialPort;
class QTableView;
class QTimer;
class QWidget;
class CarteTournee;

// Colonnes renvoyées par Livraison::rechercher()
enum ColonneLivraison {
    COL_ID, COL_COMMANDE, COL_CLIENT, COL_LIVREUR, COL_ZONE, COL_DEPART, COL_STATUT,
    COL_ARRIVEE, COL_VEHICULE, COL_ADR_DEPART, COL_ADR_LIVRAISON, COL_ID_LIVREUR, COL_REELLE,
    NB_COLONNES_LIVRAISON
};

// Classe unique du département LIVRAISONS. Elle regroupe :
//   - les données d'une livraison et leur CRUD (table LIVRAISON)
//   - les métiers : recherche, tri, statistiques, PDF, attribution du livreur, tournées, ETA, alertes
//   - la traçabilité (table HISTORIQUE_LIVRAISON)
//   - le badge RFID du livreur et la liaison série avec l'Arduino
//   - la page « Livraisons » du mainwindow.ui
class Livraison
{
public:
    // ---- Structures de données ----
    // Élément d'une liste déroulante alimentée par un autre module (livreur, commande)
    struct ChoixListe {
        int id;
        QString libelle;
        QString extra;
    };

    // Statistiques du module (métier basique n° 4)
    struct StatsLivraison {
        struct ParLivreur { QString nom; int total = 0; int livrees = 0; int retards = 0; };

        int total = 0;
        QList<QPair<QString, int>> parStatut;     // dans l'ordre de Livraison::STATUTS
        QList<ParLivreur> parLivreur;
        int livrees = 0;
        int livreesALHeure = 0;                   // réelle <= prévue
        int livreesDansCible = 0;                 // commande -> livraison <= délai cible (48 h)
        double delaiMoyenHeures = -1;             // commande -> livraison réelle (moyenne)
        double dureeMoyenneMinutes = -1;          // départ prévu -> livraison réelle (moyenne)
    };

    // Résultat de l'attribution automatique du livreur (Livraison::attribuerLivreur)
    struct AttributionLivreur {
        int idEmploye = 0;                        // 0 : aucun livreur ne remplit les conditions
        QString nom;
        int enCours = 0;                          // livraisons actives (Planifiée, En cours, Retardée)
        int minutesJour = 0;                      // temps de conduite déjà planifié ce jour-là
        bool trouve() const { return idEmploye > 0; }
    };

    // Point géographique
    struct PointGeo
    {
        QString nom;
        double lat = 0.0;
        double lon = 0.0;
    };

    // Un arrêt de la tournée d'un livreur
    struct Etape
    {
        int idLivraison = 0;
        int idCommande = 0;
        QString client;
        QString adresse;
        QString zone;
        QString statut;
        PointGeo point;
        QDateTime departPrevu;
        QDateTime arriveePrevue;
        QDateTime livreeLe;          // date réelle (si livrée)

        // Résultats du calcul
        double kmDepuisPrecedent = 0.0;
        QDateTime eta;               // heure d'arrivée estimée (ou réelle si livrée)
        int retardMinutes = 0;       // > 0 : en retard sur l'heure prévue
        bool terminee() const { return statut == "Livrée" || statut == "Échouée"; }
    };

    // Résultat du passage d'une carte RFID
    struct ResultatBadge {
        enum Etat { Inconnue, PasLivreur, Absent, Occupe, Disponible };
        Etat etat = Inconnue;
        QString uid;
        int idEmploye = 0;
        QString nom;               // « Ali BEN SALAH »
        QString zone;
        QString statutEmploye;     // Actif / En congé / Suspendu
        int idLivraison = 0;       // livraison en cours (si Occupe)
        QString destination;       // adresse de la livraison en cours
        QString prochaine;         // prochaine livraison planifiée aujourd'hui (texte), si disponible

        QString libelleEtat() const;   // "DISPONIBLE", "OCCUPÉ", ...
        QString codeArduino() const;   // "OK", "OCC", "ABS", "INC"
    };

private:
    int id = 0;
    int idCommande = 0;
    int idEmploye = 0;
    QString livreur;
    QString vehicule, zone, adrDepart, adrLivraison, statut;
    QDateTime dateDepart, dateArrivee;
    QString erreurSql;

public:
    enum Tri { TriNumero, TriDepartRecent, TriDepartAncien, TriStatut, TriLivreur };

    static const QString POSTE_LIVREUR;
    static const QStringList STATUTS;          // Planifiée, En cours, Livrée, Retardée, Échouée
    static constexpr int DELAI_CIBLE_HEURES = 48;   // valeur de référence du cahier
    static constexpr int MAX_MINUTES_TRAVAIL_JOUR = 6 * 60;   // 6 h de conduite max par jour (sécurité)

    Livraison() {}
    Livraison(int id, int idCommande, int idEmploye, const QString &livreur, const QString &vehicule,
              const QString &zone, const QString &adrDepart, const QString &adrLivraison,
              const QDateTime &dateDepart, const QDateTime &dateArrivee, const QString &statut);

    QString getErreurSql() const       { return erreurSql; }
    int getId() const                  { return id; }
    int getIdCommande() const          { return idCommande; }
    int getIdEmploye() const           { return idEmploye; }
    QString getStatut() const          { return statut; }
    QString getLivreur() const         { return livreur; }
    QString getVehicule() const        { return vehicule; }
    QString getZone() const            { return zone; }
    QString getAdresseDepart() const   { return adrDepart; }
    QString getAdresseLivraison() const { return adrLivraison; }
    QDateTime getDateDepart() const    { return dateDepart; }
    QDateTime getDateArrivee() const   { return dateArrivee; }
    void affecterLivreur(int idLivreur, const QString &nom) { idEmploye = idLivreur; livreur = nom.trimmed(); }

    // Contrôle de saisie (règles métier) : chaîne vide si tout est correct
    QString verifier(bool creation = false) const;

    // CRUD
    bool ajouter();
    bool modifier();
    bool supprimer(int id);
    static QSqlQueryModel *rechercher(const QString &texte, const QString &statut,
                                      const QString &zone = QString(), Tri tri = TriNumero);

    // Changement de statut seul (suivi terrain / alerte ETA), commande synchronisée
    static bool changerStatut(int idLivraison, const QString &nouveauStatut, const QString &motif,
                              QString *erreur = nullptr);

    // Métier basique n° 4 : statistiques
    static StatsLivraison statistiques();

    // Métiers innovants : tournée d'un livreur pour un jour, et enregistrement de l'ordre optimisé
    static QVector<Etape> tournee(int idEmploye, const QDate &jour);
    static bool enregistrerItineraire(const QVector<Etape> &ordre, double km, QString *erreur = nullptr);
    static int nombreEnRetard();               // livraisons actives dont l'heure prévue est dépassée

    // Données des deux autres modules
    static QList<ChoixListe> listeLivreurs();                       // Personnel : livreurs actifs
    static QList<ChoixListe> listeCommandes(int idCommandeEnCours); // Commandes à livrer (+ celle en cours)
    static QString statutCommandePour(const QString &statutLivraison);

    // Attribution automatique (répartition de charge) : livreur actif, de la même zone, libre sur
    // le créneau, avec le moins de livraisons en cours et au plus 6 h de travail ce jour-là
    // (créneau compris). Une seule requête SQL : COUNT + GROUP BY + HAVING + ORDER BY.
    static AttributionLivreur attribuerLivreur(const QString &zone, const QDateTime &depart,
                                               const QDateTime &arrivee, QString *erreur = nullptr);
    // Minutes de livraison déjà planifiées pour un livreur un jour donné (hors livraison exclue)
    static int minutesTravailJour(int idEmploye, const QDate &jour, int idLivraisonExclue = 0);

    // ---- Référentiel géographique (Grand Tunis + principales villes desservies) ----
    static PointGeo depot();                                             // Dépôt WaterFlow
    static QStringList zones();                                          // zones proposées dans le formulaire
    static PointGeo localiser(const QString &adresse, const QString &zone);
    static double distanceKm(const PointGeo &a, const PointGeo &b);      // distance routière estimée

    // ---- Itinéraires et heure d'arrivée estimée (logique pure, sans SQL ni interface) ----
    static constexpr double VITESSE_MOYENNE_KMH = 35.0;  // circulation urbaine
    static constexpr int DUREE_ARRET_MIN = 10;           // déchargement chez le client
    static constexpr int TOLERANCE_RETARD_MIN = 15;      // au-delà : alerte

    static constexpr double KM_PAR_MINUTE_DE_RETARD = 0.5;   // pondération distance / ponctualité

    // Ordre de visite optimal des points (indices dans pts), départ du dépôt, sans retour.
    // Sans échéances : trajet le plus court. Avec échéances (heure promise au client) et heure
    // de départ : coût = km + 0.5 km par minute de retard -> trajet court ET ponctuel.
    static QVector<int> optimiserItineraire(const PointGeo &depart, const QVector<PointGeo> &pts,
                                  const QVector<QDateTime> &echeances = {},
                                  const QDateTime &heureDepart = QDateTime());

    // Longueur d'un parcours (km)
    static double longueurItineraire(const PointGeo &depart, const QVector<PointGeo> &pts, const QVector<int> &ordre);

    // Recalcule eta / retard / km de chaque étape (dans l'ordre donné).
    static void calculerEta(QVector<Etape> &etapes, const PointGeo &depart, const QDateTime &maintenant);

    // ---- Traçabilité : chaque action est enregistrée avec sa date et son auteur ----
    // Vérifie (lecture seule) que les objets SQL du module existent : tables, séquences, colonnes.
    // Rien n'est créé par l'application : le schéma vient des scripts sql/ (09_correction_livraison.sql).
    static bool verifierSchema(QString *erreur = nullptr);
    static bool historiqueDisponible();

    // Enregistre une action (à appeler dans la même transaction que la modification).
    static bool enregistrerHistorique(int idLivraison, const QString &action,
                            const QString &ancienStatut = QString(),
                            const QString &nouveauStatut = QString(),
                            const QString &details = QString());

    // Lecture : idLivraison = 0 -> toutes les livraisons ; texte = recherche libre
    static QSqlQueryModel *afficherHistorique(int idLivraison = 0, const QString &texte = QString());

    // ---- Badge RFID : chaque livreur a une carte (EMPLOYE.CARTE_RFID) ----
    // Vérifie (lecture seule) la colonne EMPLOYE.CARTE_RFID, la table POINTAGE_RFID et sa séquence.
    // Le schéma est créé par sql/08_badge_rfid.sql (ou 09_correction_livraison.sql), jamais par l'application.
    static bool verifierSchemaBadge(QString *erreur = nullptr);

    // "04 a1 b2 c3" -> "04A1B2C3"
    static QString normaliserUid(const QString &uid);

    // Identifie le livreur et enregistre le pointage
    static ResultatBadge scannerBadge(const QString &uid);

    // Associe une carte à un employé (une carte = un seul employé)
    static bool associerBadge(int idEmploye, const QString &uid, QString *erreur = nullptr);
    static bool retirerCarte(int idEmploye);

    // Livreurs actifs (pour la liste « associer la carte à »)
    static QList<ChoixListe> livreursBadge();

    // Livreurs badgés aujourd'hui et libres maintenant
    static QSqlQueryModel *livreursDisponibles();
    static int nombreDisponibles();

    // 30 derniers passages de carte
    static QSqlQueryModel *journalBadge();

    // ---- Arduino (lecteur RC522 + barrière) ----
    // Protocole (une ligne de texte terminée par '\n', 9600 bauds) :
    //   Arduino -> Qt : "PRET"                    l'Arduino a démarré
    //                   "UID:04A1B2C3"            une carte a été passée (UID en hexadécimal)
    //   Qt -> Arduino : "OK|Ali BEN SALAH|DISPONIBLE"      livreur disponible   -> la barrière (servo) se lève
    //                   "OCC|Ali BEN SALAH|LIVRAISON 12"   déjà en livraison    -> la barrière se lève
    //                   "ABS|Karim MEJRI|EN CONGE"         pas en service       -> la barrière reste fermée
    //                   "INC|CARTE INCONNUE|04A1B2C3"      carte non associée   -> la barrière reste fermée
    static QStringList portsDisponibles();     // "COM3", "COM5", ...
    static QString portArduinoDetecte();       // port d'une carte Arduino (ou clone CH340), sinon ""
    bool connecterArduino(const QString &nomPort);
    void deconnecterArduino();
    bool arduinoConnecte() const;
    QString portArduino() const;
    // Envoie la réponse à l'Arduino (barrière)
    void repondreArduino(const QString &code, const QString &ligne1, const QString &ligne2);

    // ---- Fond animé (camions, carte, gouttes d'eau), utilisé aussi par les autres pages ----
    enum FondAnime { FondClair, FondBandeau, FondSombre };
    static void animer(QWidget *cible, FondAnime fond);
    static bool animationActive();
    static void activerAnimation(bool actif);  // préférence mémorisée

    // ---- Page « Livraisons » ----
    // Relie la page aux widgets du mainwindow.ui (appelée par MainWindow après setupUi).
    void initialiser(Ui::MainWindow *ui);
    // Recharge livreurs, commandes, tableau, indicateurs (à chaque ouverture de la page).
    void rechargerListes();
    // Ré-applique les couleurs dessinées par le code après un changement de thème
    void appliquerTheme();

private:
    bool livreurOccupe();                     // chevauchement avec une autre livraison active
    bool commandeDejaPlanifiee();             // la commande a déjà une autre livraison active
    bool enregistrer(bool creation);          // INSERT ou UPDATE dans une transaction
    bool annuler(const QString &message);     // ROLLBACK + message d'erreur (renvoie toujours false)

    // Transforme une requête exécutée en modèle pour le QTableView (titres des colonnes)
    static QSqlQueryModel *creerModele(QSqlQuery &query);
    // Vrai si la requête COUNT(*) (paramètre :n) renvoie au moins une ligne
    static bool existe(const QString &sql, const QString &nom);

    static bool m_historiqueDisponible;            // table + séquence présentes (lu par historiqueDisponible())

    // ---- Actions de la page ----
    // CRUD
    void ajouterLivraison();
    void modifierLivraison();
    void supprimerLivraison();
    void nouvelleLivraison();
    void actualiser();
    void remplirFormulaire(const QModelIndex &index);
    void commandeChoisie(int index);
    void majEstimation();
    void proposerLivreur();                       // attribution automatique (aperçu dans le formulaire)
    // Métiers basiques
    void exporterBordereau();
    void exporterListe();
    void rafraichirStatistiques();
    // Métiers innovants
    void calculerTournee();
    void optimiserTournee();
    void validerTournee();
    void alerterClients();
    void tic();                                   // recalcul automatique (minuterie)
    // Traçabilité
    void actualiserHistorique();
    // Badge RFID (Arduino) : notification quand un livreur passe sa carte
    void livreurBadge(const ResultatBadge &r);
    // Petits slots de l'interface (au lieu de fonctions lambda dans connect)
    void livreurChoisiManuellement();
    void voirRetards();
    void ongletChange(int index);

    // ---- Onglet « Badge RFID » ----
    void creerOngletBadge();
    void actualiserBadge();                       // listes « disponibles » + journal
    void carteLue(const QString &uid);
    void connecterOuDeconnecterArduino();
    void rafraichirPorts();
    void etatArduino(bool connecte, const QString &message);
    void lireArduino();
    void erreurArduino();
    void associerCarte();
    void simulerBadge();
    void afficherResultatBadge(const ResultatBadge &r);
    void remplirLivreursBadge();
    static QString sansAccents(const QString &s); // l'écran LCD n'affiche pas les accents

    Livraison livraisonDepuisFormulaire(int id) const;
    int idSelectionne() const;
    QString valeur(int ligne, int colonne) const;
    QString celluleHtml(int ligne, int colonne) const;
    void afficherModele(QSqlQueryModel *nouveau);
    void viderFormulaire();
    void remplirCombos(int idCommandeEnCours, int idLivreurEnCours);
    void remplirComboTournee();
    bool prerequisOk();
    void rafraichirIndicateurs();
    void afficherTournee();
    void configurerApparence();

    Ui::MainWindow *ui = nullptr;                 // non possédé (appartient à MainWindow)
    QWidget *page = nullptr;                      // page « Livraisons » (appartient à MainWindow)
    QSqlQueryModel *model = nullptr;
    QSqlQueryModel *modelHistorique = nullptr;

    QChartView *chartStatut = nullptr;
    QChartView *chartLivreur = nullptr;
    CarteTournee *carte = nullptr;
    QTimer *minuterie = nullptr;
    QLabel *labelAttribution = nullptr;           // bandeau « Livreur attribué automatiquement »
    QWidget *pageBadge = nullptr;                 // onglet « Badge RFID »
    QLabel *toastBadge = nullptr;                 // notification affichée hors de l'onglet RFID

    QVector<Etape> m_tournee;                     // tournée affichée (ordre courant)
    double m_kmInitial = 0.0;                     // longueur avant optimisation
    bool m_tourneeOptimisee = false;

    // Onglet « Badge RFID » et Arduino
    QSerialPort *m_serie = nullptr;
    QByteArray m_tampon;
    QString dernierUid;

    QComboBox *comboPort = nullptr;
    QPushButton *btnConnexion = nullptr;
    QLabel *labelEtat = nullptr;

    QFrame *carteResultat = nullptr;
    QLabel *labelIcone = nullptr;
    QLabel *labelNom = nullptr;
    QLabel *labelStatut = nullptr;
    QLabel *labelDetail = nullptr;

    QComboBox *comboLivreur = nullptr;
    QPushButton *btnAssocier = nullptr;
    QLineEdit *editSimulation = nullptr;

    QLabel *labelNbDisponibles = nullptr;
    QTableView *tableDisponibles = nullptr;
    QTableView *tableJournal = nullptr;
    QTimer *retourAttente = nullptr;
};
