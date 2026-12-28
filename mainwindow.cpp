#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "connection.h"
#include "commande.h"
#include "livraisons.h"
#include "personnel.h"
#include "session.h"
#include "animationlivraison.h"
#include "theme.h"
#include "employe.h"
#include "livraison.h"
#include <QRegularExpression>
#include <QTimer>
#include <QLocale>
#include <QDateTime>
#include <QDate>
#include <QDebug>
#include <QCheckBox>
#include <QMessageBox>
#include <QStatusBar>
#include <QStyle>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QScrollArea>
#include <QListWidget>
#include <QGroupBox>
#include <QFrame>
#include <QIntValidator>
#include <QDoubleValidator>
#include <QKeySequence>
#include <QColor>
#include <QItemSelectionModel>
#include <QByteArray>
#include <QSerialPort>
#include <memory>

// Colonnes du modèle renvoyé par Commande::afficher()
enum ColCmd {
    C_ID,
    C_CLIENT,
    C_PRODUITS,
    C_QTE,
    C_DATE,
    C_ADRESSE,
    C_PREVUE,
    C_STATUT,
    C_MONTANT,
    C_TRANSP
};

// ----------------------------------------------------------------
// CONSTRUCTEUR
// ----------------------------------------------------------------

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    resize(1400, 900);

    // Connexion Arduino
    int resultatArduino = arduino.connect_arduino();

    labelColisDetectes = new QLabel("📦  Colis détectés : 0", this);

    labelColisDetectes->setObjectName("labelColisDetectes");
    labelColisDetectes->setAlignment(Qt::AlignCenter);
    labelColisDetectes->setMinimumHeight(36);
    labelColisDetectes->setMinimumWidth(210);
    labelColisDetectes->setContentsMargins(12, 4, 12, 4);

    labelColisDetectes->setStyleSheet(
        "QLabel {"
        " background-color: #D9F1FF;"
        " color: #075985;"
        " border: 1px solid #38BDF8;"
        " border-radius: 8px;"
        " font-size: 15px;"
        " font-weight: bold;"
        " padding: 5px 12px;"
        "}"
        );

    statusBar()->addPermanentWidget(labelColisDetectes);

    if (resultatArduino == 0) {
        qDebug() << "Arduino connecté sur"
                 << arduino.getarduino_port_name();

        connect(arduino.getserial(), &QSerialPort::readyRead,
                this, &MainWindow::lireDonneesArduino);
    } else {
        qDebug() << "Arduino non connecté. Code :"
                 << resultatArduino;
    }

    // Connexion à la base de données
    Connection::createInstance().createConnection();

    // Page Commandes
    configurerPageCommandes();

    // Pages Personnel et Livraisons
    pagePersonnel = ui->pagePersonnel;
    pagePersonnel->initialiser(ui);

    pageLivraisons = ui->pageLivraisons;
    pageLivraisons->initialiser(ui);

    // Tableau de bord
    configurerTableauDeBord();

    // Icônes de la barre latérale
    const QList<QStyle::StandardPixmap> icones = {
        QStyle::SP_ComputerIcon,
        QStyle::SP_FileDialogContentsView,
        QStyle::SP_ArrowRight,
        QStyle::SP_DirHomeIcon
    };

    for (int i = 0; i < ui->listWidget->count() && i < icones.size(); ++i) {
        ui->listWidget->item(i)->setIcon(style()->standardIcon(icones[i]));
        ui->listWidget->item(i)->setSizeHint(QSize(0, 46));
    }

    // Utilisateur connecté
    ui->appUtilisateur->setText(
        "Connecté : " + Session::utilisateur()
        + (Session::isAdmin()
               ? "\nAccès complet (toutes les sections)"
               : "\nDépartement : " + Session::departement())
        );

    appliquerAcces();

    // Fond animé de la barre latérale
    new AnimationLivraison(ui->appSidebar, AnimationLivraison::Sombre);

    auto *anim = new QCheckBox("Fond animé");
    anim->setObjectName("toggleAnimation");
    anim->setChecked(AnimationLivraison::active());
    anim->setCursor(Qt::PointingHandCursor);

    connect(anim, &QCheckBox::toggled,
            this, [](bool on) {
                AnimationLivraison::setActive(on);
            });

    ui->layoutSidebar->insertWidget(
        ui->layoutSidebar->indexOf(ui->appUtilisateur), anim
        );

    // Bouton mode jour / mode sombre
    btnTheme = new QPushButton;
    btnTheme->setObjectName("btnTheme");
    btnTheme->setCursor(Qt::PointingHandCursor);
    btnTheme->setToolTip("Basculer entre le mode jour et le mode sombre");

    btnTheme->setText(
        Theme::sombre() ? "☀  Mode jour" : "🌙  Mode sombre"
        );

    connect(btnTheme, &QPushButton::clicked,
            this, &MainWindow::basculerTheme);

    ui->layoutSidebar->insertWidget(
        ui->layoutSidebar->indexOf(anim), btnTheme
        );

    // Bouton déconnexion
    auto *btnDeconnexion = new QPushButton("⏻  Se déconnecter");
    btnDeconnexion->setObjectName("btnDeconnexion");
    btnDeconnexion->setCursor(Qt::PointingHandCursor);
    btnDeconnexion->setShortcut(QKeySequence("Ctrl+Shift+Q"));
    btnDeconnexion->setToolTip(
        "Fermer la session et revenir à l'écran de connexion (Ctrl+Maj+Q)"
        );

    connect(btnDeconnexion, &QPushButton::clicked,
            this, &MainWindow::deconnecter);

    ui->layoutSidebar->addWidget(btnDeconnexion);

    // Barre de statut
    statusBar()->showMessage(
        "Base Oracle connectée · schéma "
        + Connection::createInstance().getDatabase().userName().toUpper()
        );

    // Navigation entre les pages
    connect(ui->listWidget, &QListWidget::currentRowChanged,
            this, &MainWindow::changerPage);

    if (premierePageAutorisee() >= 0) {
        ui->listWidget->setCurrentRow(premierePageAutorisee());
    } else {
        auto *vide = new QLabel(
            "<h2>Bienvenue "
            + Session::utilisateur().toHtmlEscaped()
            + "</h2><p>La section « "
            + Session::departement().toHtmlEscaped()
            + " » n'est pas encore disponible dans cette version de WaterFlow.</p>"
            );

        vide->setAlignment(Qt::AlignCenter);
        vide->setWordWrap(true);

        if (QLayout *l = ui->stackedWidget->parentWidget()->layout()) {
            delete l->replaceWidget(ui->stackedWidget, vide);
        }

        ui->stackedWidget->hide();
    }
}

// ----------------------------------------------------------------
// DESTRUCTEUR
// ----------------------------------------------------------------

MainWindow::~MainWindow()
{
    delete ui;
}

// ----------------------------------------------------------------
// COMMUNICATION AVEC ARDUINO
// ----------------------------------------------------------------

void MainWindow::envoyerSignalArduino(char signal)
{
    if (arduino.isConnected()) {
        arduino.write_to_arduino(QByteArray(1, signal));

        qDebug() << "Signal envoyé à Arduino :" << signal;
    } else {
        qDebug() << "Arduino non connecté. Signal non envoyé :" << signal;
    }
}

// ----------------------------------------------------------------
// LECTURE DES DÉTECTIONS DU CAPTEUR IR
// ----------------------------------------------------------------


void MainWindow::lireDonneesArduino()
{
    if (!arduino.isConnected())
        return;

    bufferArduino += arduino.read_from_arduino();

    while (bufferArduino.contains('\n')) {

        int position = bufferArduino.indexOf('\n');

        QByteArray ligne = bufferArduino.left(position).trimmed();
        bufferArduino.remove(0, position + 1);

        QString message = QString::fromUtf8(ligne).trimmed();

        if (message.isEmpty())
            continue;

        qDebug() << "Message Arduino reçu :" << message;

        // Reconnaître : Nombre de colis : 1
        // ou : Nombre total de colis : 1
        // ou : COLIS:1
        QRegularExpression regex(
            "(?:Nombre\\s+(?:(?:total\\s+)?de\\s+)?colis\\s*:|COLIS\\s*:)\\s*(\\d+)",
            QRegularExpression::CaseInsensitiveOption
            );

        QRegularExpressionMatch match = regex.match(message);

        if (match.hasMatch()) {

            nombreColisDetectes = match.captured(1).toInt();

            if (labelColisDetectes) {
                labelColisDetectes->setText(
                    QString("📦 Colis détectés : %1")
                        .arg(nombreColisDetectes)
                    );
            }

            qDebug() << "Total des colis :" << nombreColisDetectes;
        }
    }
}


// ----------------------------------------------------------------
// THEME
// ----------------------------------------------------------------

void MainWindow::basculerTheme()
{
    Theme::appliquer(!Theme::sombre());

    btnTheme->setText(
        Theme::sombre() ? "☀  Mode jour" : "🌙  Mode sombre"
        );

    pageLivraisons->appliquerTheme();
}

// ----------------------------------------------------------------
// DECONNEXION
// ----------------------------------------------------------------

void MainWindow::deconnecter()
{
    QMessageBox box(
        QMessageBox::Question,
        "Déconnexion",
        QString("Fermer la session de %1 ?").arg(Session::utilisateur()),
        QMessageBox::NoButton,
        this
        );

    QPushButton *oui = box.addButton(
        "Se déconnecter", QMessageBox::AcceptRole
        );

    box.setDefaultButton(
        box.addButton("Annuler", QMessageBox::RejectRole)
        );

    box.exec();

    if (box.clickedButton() != oui)
        return;

    hide();

    QCoreApplication::exit(CODE_DECONNEXION);
}

// ----------------------------------------------------------------
// ACCÈS PAR DÉPARTEMENT
// ----------------------------------------------------------------

int MainWindow::sectionDePage(int page)
{
    switch (page) {
    case PageCommandes:
        return Session::SecCommandes;

    case PageLivraisons:
        return Session::SecLivraisons;

    case PagePersonnel:
        return Session::SecPersonnel;

    default:
        return Session::Aucune;
    }
}

bool MainWindow::pageAutorisee(int page) const
{
    if (Session::isAdmin())
        return true;

    const int section = sectionDePage(page);

    return section != Session::Aucune
           && Session::canAccess(section);
}

int MainWindow::premierePageAutorisee() const
{
    for (int p = 0; p < ui->listWidget->count(); ++p) {
        if (pageAutorisee(p))
            return p;
    }

    return -1;
}

void MainWindow::appliquerAcces()
{
    for (int p = 0; p < ui->listWidget->count(); ++p) {
        ui->listWidget->item(p)->setHidden(!pageAutorisee(p));
    }
}

// ----------------------------------------------------------------
// CHANGEMENT DE PAGE
// ----------------------------------------------------------------

void MainWindow::changerPage(int row)
{
    if (row < 0)
        return;

    if (!pageAutorisee(row)) {
        QMessageBox::warning(
            this,
            "Accès refusé",
            "Votre département n'a pas accès à cette section."
            );

        ui->listWidget->setCurrentRow(premierePageAutorisee());
        return;
    }

    ui->stackedWidget->setCurrentIndex(row);

    switch (row) {
    case PageTableauBord:
        rafraichirTableauDeBord();
        break;

    case PageCommandes:
        chargerDonnees();
        break;

    case PageLivraisons:
        pageLivraisons->rechargerListes();
        break;

    default:
        break;
    }
}

// ----------------------------------------------------------------
// CONFIGURATION PAGE COMMANDES
// ----------------------------------------------------------------

void MainWindow::configurerPageCommandes()
{    tableViewCommandes       = ui->cmdTableView;
    lineEdit_id              = ui->cmdLineEditId;
    lineEdit_client          = ui->cmdLineEditClient;
    lineEdit_produit         = ui->cmdLineEditProduit;
    lineEdit_quantite        = ui->cmdLineEditQuantite;
    dateEdit_commande        = ui->cmdDateEditCommande;
    lineEdit_adresse         = ui->cmdLineEditAdresse;
    dateEdit_prevue          = ui->cmdDateEditPrevue;
    comboBox_statut          = ui->cmdComboStatut;
    lineEdit_transporteur    = ui->cmdLineEditTransporteur;
    lineEdit_montant         = ui->cmdLineEditMontant;
    pushButton_ajouter       = ui->cmdBtnAjouter;
    pushButton_modifier      = ui->cmdBtnModifier;
    pushButton_supprimer     = ui->cmdBtnSupprimer;
    pushButton_vider         = ui->cmdBtnVider;
    pushButton_majStatutAuto = ui->cmdBtnVerifierRetards;
    pushButton_exportCSV     = ui->cmdBtnExporterCsv;
    pushButton_trierDate     = ui->cmdBtnTrierDate;
    tableWidget_alertes      = ui->cmdTableAlertes;
    label_caTotal            = ui->cmdLabelCaTotal;
    label_statsDetails       = ui->cmdLabelStats;
    lineEdit_recherche       = ui->cmdLineEditRecherche;
    comboBox_filtreStatut    = ui->cmdComboFiltreStatut;

    // Contrôle de saisie
    lineEdit_quantite->setValidator(
        new QIntValidator(1, 1000000, this)
        );

    auto *valMontant = new QDoubleValidator(0, 1e9, 3, this);
    valMontant->setNotation(QDoubleValidator::StandardNotation);
    valMontant->setLocale(QLocale::c());

    lineEdit_montant->setValidator(valMontant);

    dateEdit_commande->setDate(QDate::currentDate());
    dateEdit_prevue->setDate(QDate::currentDate().addDays(5));

    tableWidget_alertes->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
        );

    // Connexion des boutons
    connect(pushButton_ajouter, &QPushButton::clicked,
            this, &MainWindow::ajouterCommande);

    connect(pushButton_modifier, &QPushButton::clicked,
            this, &MainWindow::modifierCommande);

    connect(pushButton_supprimer, &QPushButton::clicked,
            this, &MainWindow::supprimerCommande);

    connect(pushButton_vider, &QPushButton::clicked,
            this, &MainWindow::viderFormulaireCommande);

    connect(pushButton_trierDate, &QPushButton::clicked,
            this, &MainWindow::trierParDate);

    connect(pushButton_exportCSV, &QPushButton::clicked,
            this, &MainWindow::exporterCsv);

    connect(pushButton_majStatutAuto, &QPushButton::clicked,
            this, &MainWindow::verifierRetards);

    connect(lineEdit_recherche, &QLineEdit::textChanged,
            this, &MainWindow::chargerDonnees);

    connect(comboBox_filtreStatut, &QComboBox::currentIndexChanged,
            this, &MainWindow::chargerDonnees);

    connect(tableViewCommandes, &QTableView::clicked,
            this, &MainWindow::selectionCommande);
}

// ----------------------------------------------------------------
// TABLEAU DE BORD
// ----------------------------------------------------------------

void MainWindow::configurerTableauDeBord()
{
    new AnimationLivraison(
        ui->pageTableauBord, AnimationLivraison::Clair
        );

    new AnimationLivraison(
        ui->dashHero, AnimationLivraison::Bandeau
        );

    // Réapplication du style des cartes
    for (QWidget *w : ui->pageTableauBord->findChildren<QWidget *>()) {
        w->style()->unpolish(w);
        w->style()->polish(w);
    }

    // Boutons de navigation
    connect(ui->dashCartePersonnelBouton, &QPushButton::clicked,
            this, [this] {
                ui->listWidget->setCurrentRow(PagePersonnel);
            });

    connect(ui->dashCarteCommandesBouton, &QPushButton::clicked,
            this, [this] {
                ui->listWidget->setCurrentRow(PageCommandes);
            });

    connect(ui->dashCarteLivraisonsBouton, &QPushButton::clicked,
            this, [this] {
                ui->listWidget->setCurrentRow(PageLivraisons);
            });

    // Horloge et actualisation automatique
    auto *minuterie = new QTimer(this);

    connect(minuterie, &QTimer::timeout, this, [this] {
        ui->dashLabelHorloge->setText(
            QLocale(QLocale::French).toString(
                QDateTime::currentDateTime(),
                "dddd dd MMMM yyyy · HH:mm:ss"
                )
            );

        if (ui->stackedWidget->currentIndex() == PageTableauBord)
            rafraichirTableauDeBord();
    });

    minuterie->start(1000);

    rafraichirTableauDeBord();
}

// ----------------------------------------------------------------
// ACTUALISATION TABLEAU DE BORD
// ----------------------------------------------------------------

void MainWindow::rafraichirTableauDeBord()
{
    QStringList alertes;

    // --- PERSONNEL
    Employe e;
    std::unique_ptr<QSqlQueryModel> mp(e.afficher());

    int actifs = 0;
    int absents = 0;
    int livreurs = 0;

    for (int r = 0; r < mp->rowCount(); ++r) {
        const QString statut = mp->index(r, 6).data().toString();
        const QString poste = mp->index(r, 3).data().toString();

        if (statut == "Actif") {
            ++actifs;

            if (poste.compare("Livreur", Qt::CaseInsensitive) == 0)
                ++livreurs;
        } else {
            ++absents;

            alertes << QString(
                           "👤  %1 %2 est « %3 »|#5E7A8F"
                           ).arg(
                               mp->index(r, 2).data().toString(),
                               mp->index(r, 1).data().toString(),
                               statut
                               );
        }
    }

    ui->dashPersEffectifValeur->setText(
        QString::number(mp->rowCount())
        );

    ui->dashPersActifsValeur->setText(QString::number(actifs));
    ui->dashPersAbsentsValeur->setText(QString::number(absents));
    ui->dashPersLivreursValeur->setText(QString::number(livreurs));

    // --- COMMANDES
    std::unique_ptr<QSqlQueryModel> mc(Commande::afficher());

    int attente = 0;
    int grosses = 0;
    double ca = 0.0;

    for (int r = 0; r < mc->rowCount(); ++r) {
        const QString statut =
            mc->index(r, C_STATUT).data().toString();

        if (statut == "En attente")
            ++attente;

        if (statut != "Annulée")
            ca += mc->index(r, C_MONTANT).data().toDouble();

        if (mc->index(r, C_QTE).data().toInt() > 200) {
            ++grosses;

            alertes << QString(
                           "📦  Commande n° %1 (%2) : quantité élevée, %3 unités|#F39C12"
                           ).arg(
                               mc->index(r, C_ID).data().toString(),
                               mc->index(r, C_CLIENT).data().toString(),
                               mc->index(r, C_QTE).data().toString()
                               );
        }
    }

    if (attente > 0) {
        alertes.prepend(
            QString("🕑  %1 commande(s) en attente de livraison|#0A4D8C")
                .arg(attente)
            );
    }

    ui->dashCmdTotalValeur->setText(
        QString::number(mc->rowCount())
        );

    ui->dashCmdAttenteValeur->setText(QString::number(attente));

    ui->dashCmdCaValeur->setText(
        QLocale(QLocale::French).toString(ca, 'f', 0)
        );

    ui->dashCmdAlertesValeur->setText(QString::number(grosses));

    // --- LIVRAISONS
    const StatsLivraison s = Livraison::statistiques();

    int actives = 0;
    int retardees = 0;

    for (const auto &p : s.parStatut) {
        if (p.first == "Planifiée" || p.first == "En cours")
            actives += p.second;

        if (p.first == "Retardée")
            retardees = p.second;
    }

    const int depassees = Livraison::nombreEnRetard();

    ui->dashLivTotalValeur->setText(QString::number(s.total));
    ui->dashLivActivesValeur->setText(QString::number(actives));

    ui->dashLivRetardsValeur->setText(
        QString::number(qMax(retardees, depassees))
        );

    ui->dashLivPonctualiteValeur->setText(
        s.livrees
            ? QString("%1 %").arg(
                  qRound(100.0 * s.livreesALHeure / s.livrees)
                  )
            : QString("—")
        );

    // --- SIGNAL ARDUINO POUR LES RETARDS
    static bool retardArduinoActif = false;

    if (depassees > 0 && !retardArduinoActif) {
        envoyerSignalArduino('R');
        retardArduinoActif = true;
    } else if (depassees == 0 && retardArduinoActif) {
        envoyerSignalArduino('N');
        retardArduinoActif = false;
    }

    if (depassees > 0) {
        alertes.prepend(
            QString(
                "🚚  %1 livraison(s) active(s) ont dépassé l'heure prévue|#E74C3C"
                ).arg(depassees)
            );
    }

    // --- LISTE DES ALERTES
    ui->dashListeAlertes->clear();

    if (alertes.isEmpty())
        alertes << "✅  Aucune alerte : tout est sous contrôle|#2ECC71";

    for (const QString &a : alertes) {
        const QStringList p = a.split('|');

        auto *item = new QListWidgetItem(p.value(0));

        item->setForeground(
            QColor(
                Theme::sombre() && p.value(1) == "#0A4D8C"
                    ? "#5CC8EE"
                    : p.value(1)
                )
            );

        item->setSizeHint(QSize(0, 34));
        ui->dashListeAlertes->addItem(item);
    }
}

// ----------------------------------------------------------------
// VALEUR D'UNE CELLULE
// ----------------------------------------------------------------

QString MainWindow::valeur(int row, int col) const
{
    return model
               ? model->index(row, col).data().toString()
               : QString();
}

// ----------------------------------------------------------------
// CHARGEMENT DES COMMANDES
// ----------------------------------------------------------------

void MainWindow::chargerDonnees()
{
    QSqlQueryModel *nouveau = Commande::afficher(
        lineEdit_recherche->text(),
        comboBox_filtreStatut->currentText(),
        triDate
        );

    nouveau->setParent(this);

    QItemSelectionModel *ancienneSel =
        tableViewCommandes->selectionModel();

    tableViewCommandes->setModel(nouveau);

    delete ancienneSel;
    delete model;

    model = nouveau;

    auto *h = tableViewCommandes->horizontalHeader();

    h->setSectionResizeMode(QHeaderView::ResizeToContents);
    h->setSectionResizeMode(C_CLIENT, QHeaderView::Stretch);
    h->setSectionResizeMode(C_ADRESSE, QHeaderView::Stretch);

    calculerStatistiques();
    detecterCommandesInhabituelles();
}

// ----------------------------------------------------------------
// LECTURE DU FORMULAIRE
// ----------------------------------------------------------------

bool MainWindow::lireFormulaire(Commande &c, int id)
{
    const QString client = lineEdit_client->text().trimmed();
    const QString produits = lineEdit_produit->text().trimmed();

    bool okQ = false;
    bool okM = false;

    const int qte = lineEdit_quantite->text().toInt(&okQ);

    const double montant =
        lineEdit_montant->text().replace(',', '.').toDouble(&okM);

    if (client.isEmpty()
        || produits.isEmpty()
        || lineEdit_adresse->text().trimmed().isEmpty()) {

        QMessageBox::warning(
            this,
            "Erreur de saisie",
            "Client, produits et adresse de livraison sont obligatoires."
            );

        return false;
    }

    if (!okQ || qte <= 0) {
        QMessageBox::warning(
            this,
            "Erreur de saisie",
            "La quantité doit être un entier positif."
            );

        return false;
    }

    if (!okM || montant < 0) {
        QMessageBox::warning(
            this,
            "Erreur de saisie",
            "Le montant doit être un nombre positif."
            );

        return false;
    }

    if (dateEdit_prevue->date() < dateEdit_commande->date()) {
        QMessageBox::warning(
            this,
            "Erreur de saisie",
            "La date prévisionnelle doit être après la date de commande."
            );

        return false;
    }

    c = Commande(
        QString::number(id),
        client,
        produits,
        qte,
        dateEdit_commande->date(),
        lineEdit_adresse->text(),
        dateEdit_prevue->date(),
        comboBox_statut->currentText(),
        montant,
        lineEdit_transporteur->text()
        );

    return true;
}

// ----------------------------------------------------------------
// AJOUTER COMMANDE
// ----------------------------------------------------------------

void MainWindow::ajouterCommande()
{
    Commande c;

    if (!lireFormulaire(c, 0))
        return;

    if (c.ajouter()) {
        envoyerSignalArduino('A');

        chargerDonnees();
        viderFormulaireCommande();

        QMessageBox::information(
            this,
            "Succès",
            QString("Commande n° %1 ajoutée !").arg(c.getId())
            );
    } else {
        envoyerSignalArduino('E');

        QMessageBox::critical(
            this,
            "Erreur",
            "Impossible d'ajouter.\n" + c.erreur()
            );
    }
}

// ----------------------------------------------------------------
// MODIFIER COMMANDE
// ----------------------------------------------------------------

void MainWindow::modifierCommande()
{
    const int id = lineEdit_id->text().toInt();

    if (id <= 0) {
        QMessageBox::warning(
            this,
            "Sélection requise",
            "Veuillez sélectionner une commande."
            );

        return;
    }

    Commande c;

    if (!lireFormulaire(c, id))
        return;

    if (c.modifier()) {
        envoyerSignalArduino('A');

        chargerDonnees();

        QMessageBox::information(
            this,
            "Succès",
            "Commande modifiée !"
            );
    } else {
        envoyerSignalArduino('E');

        QMessageBox::critical(
            this,
            "Erreur",
            "Impossible de modifier.\n" + c.erreur()
            );
    }
}

// ----------------------------------------------------------------
// SUPPRIMER COMMANDE
// ----------------------------------------------------------------

void MainWindow::supprimerCommande()
{
    const int id = lineEdit_id->text().toInt();

    if (id <= 0) {
        QMessageBox::warning(
            this,
            "Sélection requise",
            "Veuillez sélectionner une commande."
            );

        return;
    }

    if (QMessageBox::question(
            this,
            "Confirmation",
            QString("Supprimer la commande n° %1 ?").arg(id),
            QMessageBox::Yes | QMessageBox::No
            ) != QMessageBox::Yes) {

        return;
    }

    Commande c;

    if (c.supprimer(id)) {
        envoyerSignalArduino('A');

        chargerDonnees();
        viderFormulaireCommande();

        QMessageBox::information(
            this,
            "Supprimé",
            "Commande supprimée."
            );
    } else {
        envoyerSignalArduino('E');

        QMessageBox::critical(
            this,
            "Erreur",
            "Impossible de supprimer.\n" + c.erreur()
            );
    }
}

// ----------------------------------------------------------------
// VIDER FORMULAIRE
// ----------------------------------------------------------------

void MainWindow::viderFormulaireCommande()
{
    lineEdit_id->clear();
    lineEdit_client->clear();
    lineEdit_produit->clear();
    lineEdit_quantite->clear();
    lineEdit_adresse->clear();
    lineEdit_montant->clear();
    lineEdit_transporteur->clear();

    dateEdit_commande->setDate(QDate::currentDate());
    dateEdit_prevue->setDate(QDate::currentDate().addDays(5));

    comboBox_statut->setCurrentIndex(0);

    tableViewCommandes->clearSelection();
    tableViewCommandes->setCurrentIndex(QModelIndex());
}

// ----------------------------------------------------------------
// SÉLECTION COMMANDE
// ----------------------------------------------------------------

void MainWindow::selectionCommande(const QModelIndex &index)
{
    if (!index.isValid())
        return;

    const int r = index.row();

    lineEdit_id->setText(valeur(r, C_ID));
    lineEdit_client->setText(valeur(r, C_CLIENT));
    lineEdit_produit->setText(valeur(r, C_PRODUITS));
    lineEdit_quantite->setText(valeur(r, C_QTE));

    dateEdit_commande->setDate(
        QDate::fromString(valeur(r, C_DATE), "yyyy-MM-dd")
        );

    lineEdit_adresse->setText(valeur(r, C_ADRESSE));

    dateEdit_prevue->setDate(
        QDate::fromString(valeur(r, C_PREVUE), "yyyy-MM-dd")
        );

    comboBox_statut->setCurrentText(valeur(r, C_STATUT));
    lineEdit_montant->setText(valeur(r, C_MONTANT));
    lineEdit_transporteur->setText(valeur(r, C_TRANSP));
}

// ----------------------------------------------------------------
// TRI PAR DATE
// ----------------------------------------------------------------

void MainWindow::trierParDate()
{
    triDate = !triDate;

    pushButton_trierDate->setText(
        triDate ? "Trier par ID" : "Trier par Date"
        );

    chargerDonnees();
}

// ----------------------------------------------------------------
// EXPORT CSV
// ----------------------------------------------------------------

void MainWindow::exporterCsv()
{
    QString filename = QFileDialog::getSaveFileName(
        this,
        "Exporter en CSV",
        "commandes.csv",
        "CSV Files (*.csv)"
        );

    if (filename.isEmpty())
        return;

    QFile file(filename);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(
            this,
            "Erreur",
            "Impossible d'écrire le fichier."
            );

        return;
    }

    if (!model)
        return;

    QTextStream out(&file);

    out << QChar(0xFEFF);

    out << "ID;Client;Produits;Qte;DateCmd;Adresse;"
           "DatePrev;Statut;Montant;Transporteur\n";

    for (int i = 0; i < model->rowCount(); ++i) {
        QStringList rowData;

        for (int j = 0; j <= C_TRANSP; ++j) {
            rowData << valeur(i, j).replace(';', ',');
        }

        out << rowData.join(";") << "\n";
    }

    QMessageBox::information(
        this,
        "Export Réussi",
        "Fichier CSV exporté !"
        );
}

// ----------------------------------------------------------------
// VÉRIFICATION DES RETARDS DES COMMANDES
// ----------------------------------------------------------------

void MainWindow::verifierRetards()
{
    int retardCount = 0;

    const QDate aujourdhui = QDate::currentDate();

    if (!model)
        return;

    for (int i = 0; i < model->rowCount(); ++i) {
        const QString statut = valeur(i, C_STATUT);

        const QDate datePrev = QDate::fromString(
            valeur(i, C_PREVUE),
            "yyyy-MM-dd"
            );

        if (statut != "Livrée"
            && statut != "Annulée"
            && datePrev.isValid()
            && datePrev < aujourdhui) {

            retardCount++;
        }
    }

    QMessageBox::information(
        this,
        "Suivi",
        QString("%1 commande(s) active(s) en retard.").arg(retardCount)
        );
}

// ----------------------------------------------------------------
// CALCUL DES STATISTIQUES
// ----------------------------------------------------------------

void MainWindow::calculerStatistiques()
{
    if (!model)
        return;

    double caTotal = 0.0;

    int attente = 0;
    int preparation = 0;
    int expediee = 0;
    int livree = 0;

    for (int i = 0; i < model->rowCount(); ++i) {
        const QString statut = valeur(i, C_STATUT);

        if (statut != "Annulée")
            caTotal += model->index(i, C_MONTANT).data().toDouble();

        if (statut == "En attente") {
            attente++;
        } else if (statut == "En préparation") {
            preparation++;
        } else if (statut == "Expédiée") {
            expediee++;
        } else if (statut == "Livrée") {
            livree++;
        }
    }

    label_caTotal->setText(
        QString("Chiffre d'Affaires Total : %1 TND")
            .arg(caTotal, 0, 'f', 2)
        );

    label_statsDetails->setText(
        QString(
            "En attente: %1 | En préparation: %2 | Expédiées: %3 | Livrées: %4"
            ).arg(attente)
            .arg(preparation)
            .arg(expediee)
            .arg(livree)
        );
}

// ----------------------------------------------------------------
// DÉTECTION DES COMMANDES INHABITUELLES
// ----------------------------------------------------------------

void MainWindow::detecterCommandesInhabituelles()
{
    if (!model)
        return;

    tableWidget_alertes->setRowCount(0);

    for (int i = 0; i < model->rowCount(); ++i) {
        if (model->index(i, C_QTE).data().toInt() > 200) {
            const int row = tableWidget_alertes->rowCount();

            tableWidget_alertes->insertRow(row);

            tableWidget_alertes->setItem(
                row, 0,
                new QTableWidgetItem(valeur(i, C_ID))
                );

            tableWidget_alertes->setItem(
                row, 1,
                new QTableWidgetItem(valeur(i, C_CLIENT))
                );

            tableWidget_alertes->setItem(
                row, 2,
                new QTableWidgetItem(
                    "Quantité élevée (> 200 unités)"
                    )
                );
        }
    }
}