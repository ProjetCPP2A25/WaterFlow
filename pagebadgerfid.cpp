#include "pagebadgerfid.h"
#include "arduinorfid.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTableView>
#include <QHeaderView>
#include <QFrame>
#include <QTimer>
#include <QMessageBox>
#include <QApplication>
#include <QStyle>
#include <QDateTime>
#include <QDebug>

namespace
{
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

PageBadgeRfid::PageBadgeRfid(QWidget *parent) : QWidget(parent)
{
    QString erreur;
    if (!BadgeRfid::verifierSchema(&erreur))
        qWarning() << "Badge RFID : schéma incomplet :" << erreur << "(exécuter sql/09_correction_livraison.sql)";

    arduino = new ArduinoRfid(this);
    connect(arduino, &ArduinoRfid::carteLue, this, &PageBadgeRfid::carteLue);
    connect(arduino, &ArduinoRfid::etatChange, this, &PageBadgeRfid::etatArduino);

    auto *racine = new QVBoxLayout(this);
    racine->setContentsMargins(12, 12, 12, 12);
    racine->setSpacing(12);

    // ---------------------------------------------------------------- 1. Connexion Arduino
    auto *carteConnexion = nouvelleCarte(this);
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
    carteResultat = nouvelleCarte(this);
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
    auto *carteOutils = nouvelleCarte(this);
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

    auto *carteDispo = nouvelleCarte(this);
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

    auto *carteJournal = nouvelleCarte(this);
    auto *lj = new QVBoxLayout(carteJournal);
    lj->addWidget(titreSection("Derniers passages de carte", carteJournal));
    tableJournal = nouvelleTable(carteJournal);
    lj->addWidget(tableJournal);
    listes->addWidget(carteJournal, 2);

    racine->addLayout(listes, 1);

    // ---------------------------------------------------------------- Signaux
    connect(btnPorts, &QPushButton::clicked, this, &PageBadgeRfid::rafraichirPorts);
    connect(btnConnexion, &QPushButton::clicked, this, &PageBadgeRfid::connecterOuDeconnecter);
    connect(btnAssocier, &QPushButton::clicked, this, &PageBadgeRfid::associerCarte);
    connect(btnSimuler, &QPushButton::clicked, this, &PageBadgeRfid::simuler);
    connect(editSimulation, &QLineEdit::returnPressed, this, &PageBadgeRfid::simuler);

    // Après 15 s sans badge, la carte de résultat revient à « En attente »
    retourAttente = new QTimer(this);
    retourAttente->setSingleShot(true);
    retourAttente->setInterval(15000);
    connect(retourAttente, &QTimer::timeout, this, [this] {
        ResultatBadge vide;
        vide.uid.clear();
        afficherResultat(vide);
    });

    afficherResultat(ResultatBadge());
    remplirLivreurs();
    actualiser();

    // Connexion automatique si une carte Arduino est branchée
    rafraichirPorts();
    const QString detecte = ArduinoRfid::portArduinoDetecte();
    if (!detecte.isEmpty()) arduino->connecter(detecte);
    else etatArduino(false, "Arduino non détecté — branchez-le puis « Actualiser »");
}

// ====================================================================== Connexion
void PageBadgeRfid::rafraichirPorts()
{
    const QString courant = comboPort->currentText();
    comboPort->clear();
    comboPort->addItems(ArduinoRfid::portsDisponibles());
    const QString detecte = ArduinoRfid::portArduinoDetecte();
    const int i = comboPort->findText(arduino->estConnecte() ? arduino->port()
                                      : (!detecte.isEmpty() ? detecte : courant));
    if (i >= 0) comboPort->setCurrentIndex(i);
}

void PageBadgeRfid::connecterOuDeconnecter()
{
    if (arduino->estConnecte()) arduino->deconnecter();
    else arduino->connecter(comboPort->currentText());
}

void PageBadgeRfid::etatArduino(bool connecte, const QString &message)
{
    btnConnexion->setText(connecte ? "Déconnecter" : "Connecter");
    btnConnexion->setProperty("variante", connecte ? "danger" : QVariant());
    btnConnexion->style()->unpolish(btnConnexion);
    btnConnexion->style()->polish(btnConnexion);
    labelEtat->setText(QString("<span style='color:%1; font-size:14pt'>●</span> %2")
                           .arg(connecte ? "#2ECC71" : "#E74C3C", message.toHtmlEscaped()));
    if (!connecte && message.contains('\n'))
        QMessageBox::warning(this, "Arduino", message);
}

// ====================================================================== Lecture d'une carte
void PageBadgeRfid::carteLue(const QString &uid)
{
    const ResultatBadge r = BadgeRfid::scanner(uid);
    dernierUid = r.uid;

    // Réponse à l'Arduino : LED / buzzer / écran LCD
    QString ligne2 = r.libelleEtat();
    if (r.etat == ResultatBadge::Occupe) ligne2 = QString("LIVRAISON %1").arg(r.idLivraison);
    arduino->repondre(r.codeArduino(), r.etat == ResultatBadge::Inconnue ? "CARTE INCONNUE" : r.nom,
                      r.etat == ResultatBadge::Inconnue ? r.uid : ligne2);

    afficherResultat(r);
    actualiser();
    emit livreurBadge(r);
}

void PageBadgeRfid::simuler()
{
    const QString uid = BadgeRfid::normaliserUid(editSimulation->text());
    if (uid.isEmpty()) {
        QMessageBox::information(this, "Simulation", "Saisissez l'UID d'une carte (chiffres et lettres A à F).");
        return;
    }
    carteLue(uid);
}

void PageBadgeRfid::afficherResultat(const ResultatBadge &r)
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
void PageBadgeRfid::remplirLivreurs()
{
    const int courant = comboLivreur->currentData().toInt();
    comboLivreur->clear();
    const auto liste = BadgeRfid::livreurs();
    for (const ChoixListe &c : liste)
        comboLivreur->addItem(c.libelle + (c.extra.isEmpty() ? "  (sans carte)" : "  [" + c.extra + "]"), c.id);
    const int i = comboLivreur->findData(courant);
    if (i >= 0) comboLivreur->setCurrentIndex(i);
}

void PageBadgeRfid::associerCarte()
{
    const int id = comboLivreur->currentData().toInt();
    if (dernierUid.isEmpty() || id <= 0) return;
    if (QMessageBox::question(this, "Badge RFID",
            QString("Associer la carte %1 à %2 ?\n(une carte déjà associée à un autre employé lui sera retirée)")
                .arg(dernierUid, comboLivreur->currentText())) != QMessageBox::Yes)
        return;
    QString erreur;
    if (!BadgeRfid::associer(id, dernierUid, &erreur)) {
        QMessageBox::warning(this, "Badge RFID", "Association impossible :\n" + erreur);
        return;
    }
    remplirLivreurs();
    carteLue(dernierUid);                      // on rejoue le badge : le livreur est reconnu
}

void PageBadgeRfid::actualiser()
{
    remplacerModele(tableDisponibles, BadgeRfid::livreursDisponibles());
    remplacerModele(tableJournal, BadgeRfid::journal());
    labelNbDisponibles->setText(QString::number(BadgeRfid::nombreDisponibles()) + " disponible(s)");
}
