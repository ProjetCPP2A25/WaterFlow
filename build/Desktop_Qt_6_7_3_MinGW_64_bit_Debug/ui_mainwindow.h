/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QDate>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "livraisons.h"
#include "personnel.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QFrame *appSidebar;
    QVBoxLayout *layoutSidebar;
    QLabel *appLogo;
    QLabel *appSlogan;
    QListWidget *listWidget;
    QLabel *appUtilisateur;
    QStackedWidget *stackedWidget;
    QWidget *pageTableauBord;
    QVBoxLayout *dashLayoutPage;
    QFrame *dashHero;
    QHBoxLayout *dashLayoutHero;
    QVBoxLayout *dashLayoutTitres;
    QLabel *dashLabelTitre;
    QLabel *dashLabelSousTitre;
    QSpacerItem *dashSpacerHero;
    QLabel *dashLabelHorloge;
    QHBoxLayout *dashLayoutModules;
    QFrame *dashCartePersonnel;
    QVBoxLayout *dashCartePersonnelLayout;
    QLabel *dashCartePersonnelTitre;
    QLabel *dashCartePersonnelSousTitre;
    QHBoxLayout *dashCartePersonnelKpis;
    QVBoxLayout *dashPersEffectifLayout;
    QLabel *dashPersEffectifValeur;
    QLabel *dashPersEffectifTexte;
    QVBoxLayout *dashPersActifsLayout;
    QLabel *dashPersActifsValeur;
    QLabel *dashPersActifsTexte;
    QVBoxLayout *dashPersAbsentsLayout;
    QLabel *dashPersAbsentsValeur;
    QLabel *dashPersAbsentsTexte;
    QVBoxLayout *dashPersLivreursLayout;
    QLabel *dashPersLivreursValeur;
    QLabel *dashPersLivreursTexte;
    QSpacerItem *dashCartePersonnelSpacer;
    QPushButton *dashCartePersonnelBouton;
    QFrame *dashCarteCommandes;
    QVBoxLayout *dashCarteCommandesLayout;
    QLabel *dashCarteCommandesTitre;
    QLabel *dashCarteCommandesSousTitre;
    QHBoxLayout *dashCarteCommandesKpis;
    QVBoxLayout *dashCmdTotalLayout;
    QLabel *dashCmdTotalValeur;
    QLabel *dashCmdTotalTexte;
    QVBoxLayout *dashCmdAttenteLayout;
    QLabel *dashCmdAttenteValeur;
    QLabel *dashCmdAttenteTexte;
    QVBoxLayout *dashCmdCaLayout;
    QLabel *dashCmdCaValeur;
    QLabel *dashCmdCaTexte;
    QVBoxLayout *dashCmdAlertesLayout;
    QLabel *dashCmdAlertesValeur;
    QLabel *dashCmdAlertesTexte;
    QSpacerItem *dashCarteCommandesSpacer;
    QPushButton *dashCarteCommandesBouton;
    QFrame *dashCarteLivraisons;
    QVBoxLayout *dashCarteLivraisonsLayout;
    QLabel *dashCarteLivraisonsTitre;
    QLabel *dashCarteLivraisonsSousTitre;
    QHBoxLayout *dashCarteLivraisonsKpis;
    QVBoxLayout *dashLivTotalLayout;
    QLabel *dashLivTotalValeur;
    QLabel *dashLivTotalTexte;
    QVBoxLayout *dashLivActivesLayout;
    QLabel *dashLivActivesValeur;
    QLabel *dashLivActivesTexte;
    QVBoxLayout *dashLivRetardsLayout;
    QLabel *dashLivRetardsValeur;
    QLabel *dashLivRetardsTexte;
    QVBoxLayout *dashLivPonctualiteLayout;
    QLabel *dashLivPonctualiteValeur;
    QLabel *dashLivPonctualiteTexte;
    QSpacerItem *dashCarteLivraisonsSpacer;
    QPushButton *dashCarteLivraisonsBouton;
    QFrame *dashCarteAlertes;
    QVBoxLayout *dashLayoutAlertes;
    QLabel *dashLabelAlertes;
    QListWidget *dashListeAlertes;
    QWidget *pageCommandes;
    QVBoxLayout *cmdLayoutPage;
    QScrollArea *cmdScroll;
    QWidget *cmdContenu;
    QVBoxLayout *cmdLayoutContenu;
    QLabel *cmdLabelTitre;
    QHBoxLayout *cmdLayoutRecherche;
    QLineEdit *cmdLineEditRecherche;
    QComboBox *cmdComboFiltreStatut;
    QPushButton *cmdBtnTrierDate;
    QTableView *cmdTableView;
    QGroupBox *cmdGroupDetails;
    QGridLayout *cmdGrilleFormulaire;
    QLabel *cmdLabelForm0a;
    QLineEdit *cmdLineEditId;
    QLabel *cmdLabelForm0b;
    QLineEdit *cmdLineEditClient;
    QLabel *cmdLabelForm1a;
    QLineEdit *cmdLineEditProduit;
    QLabel *cmdLabelForm1b;
    QLineEdit *cmdLineEditQuantite;
    QLabel *cmdLabelForm2a;
    QDateEdit *cmdDateEditCommande;
    QLabel *cmdLabelForm2b;
    QDateEdit *cmdDateEditPrevue;
    QLabel *cmdLabelForm3a;
    QLineEdit *cmdLineEditAdresse;
    QLabel *cmdLabelForm3b;
    QLineEdit *cmdLineEditMontant;
    QLabel *cmdLabelForm4a;
    QComboBox *cmdComboStatut;
    QLabel *cmdLabelForm4b;
    QLineEdit *cmdLineEditTransporteur;
    QHBoxLayout *cmdLayoutBoutons;
    QSpacerItem *cmdSpacerBoutons;
    QPushButton *cmdBtnAjouter;
    QPushButton *cmdBtnModifier;
    QPushButton *cmdBtnSupprimer;
    QPushButton *cmdBtnVider;
    QPushButton *cmdBtnVerifierRetards;
    QPushButton *cmdBtnExporterCsv;
    QLabel *cmdLabelCaTotal;
    QLabel *cmdLabelStats;
    QLabel *cmdLabelAlertes;
    QTableWidget *cmdTableAlertes;
    Livraisons *pageLivraisons;
    QVBoxLayout *livLayoutRacine;
    QFrame *livHeroLivraison;
    QHBoxLayout *livLayoutEntete;
    QVBoxLayout *livLayoutTitres;
    QLabel *livLabelTitre;
    QLabel *livLabelSousTitre;
    QSpacerItem *livSpacerEntete;
    QLabel *livLabelHorloge;
    QFrame *livFrameAlerteRetard;
    QHBoxLayout *livLayoutAlerteRetard;
    QLabel *livLabelAlerteRetard;
    QPushButton *livBtnVoirRetards;
    QTabWidget *livTabsLivraison;
    QWidget *livTabPlanification;
    QVBoxLayout *livLayoutPlanification;
    QHBoxLayout *livLayoutKpi;
    QFrame *livKpiTotal;
    QVBoxLayout *livLk1;
    QLabel *livKpiTotalValeur;
    QLabel *livKpiTotalTexte;
    QFrame *livKpiEnCours;
    QVBoxLayout *livLk2;
    QLabel *livKpiEnCoursValeur;
    QLabel *livKpiEnCoursTexte;
    QFrame *livKpiRetard;
    QVBoxLayout *livLk3;
    QLabel *livKpiRetardValeur;
    QLabel *livKpiRetardTexte;
    QFrame *livKpiLivrees;
    QVBoxLayout *livLk4;
    QLabel *livKpiLivreesValeur;
    QLabel *livKpiLivreesTexte;
    QFrame *livKpiPonctualite;
    QVBoxLayout *livLk5;
    QLabel *livKpiPonctualiteValeur;
    QLabel *livKpiPonctualiteTexte;
    QHBoxLayout *livLayoutFiltres;
    QLineEdit *livLineEditRecherche;
    QComboBox *livComboFiltreStatut;
    QComboBox *livComboFiltreZone;
    QComboBox *livComboTri;
    QPushButton *livBtnExporterListe;
    QHBoxLayout *livLayoutCentre;
    QTableView *livTableView;
    QGroupBox *livGroupDetails;
    QVBoxLayout *livLayoutDetails;
    QGridLayout *livGridDetails;
    QLabel *livL1;
    QComboBox *livComboCommande;
    QLabel *livL2;
    QComboBox *livComboChauffeur;
    QLabel *livL3;
    QLineEdit *livLineEditVehicule;
    QLabel *livL4;
    QComboBox *livComboZone;
    QLabel *livL5;
    QLineEdit *livLineEditDepart;
    QLabel *livL6;
    QLineEdit *livLineEditArrivee;
    QLabel *livL7;
    QDateTimeEdit *livDateTimeEditDepart;
    QLabel *livL8;
    QDateTimeEdit *livDateTimeEditArrivee;
    QLabel *livL9;
    QComboBox *livComboStatut;
    QLabel *livLabelEstimation;
    QLabel *livLabelAide;
    QSpacerItem *livSpacerDetails;
    QGridLayout *livGridBoutons;
    QPushButton *livBtnNouveau;
    QPushButton *livBtnAjouter;
    QPushButton *livBtnModifier;
    QPushButton *livBtnSupprimer;
    QPushButton *livBtnPdf;
    QWidget *livTabStatistiques;
    QVBoxLayout *livLayoutStatistiques;
    QHBoxLayout *livLayoutKpiStats;
    QFrame *livStatDelai;
    QVBoxLayout *livLs1;
    QLabel *livStatDelaiValeur;
    QLabel *livStatDelaiTexte;
    QFrame *livStatDuree;
    QVBoxLayout *livLs2;
    QLabel *livStatDureeValeur;
    QLabel *livStatDureeTexte;
    QFrame *livStatCible;
    QVBoxLayout *livLs3;
    QLabel *livStatCibleValeur;
    QLabel *livStatCibleTexte;
    QFrame *livStatPonctualite;
    QVBoxLayout *livLs4;
    QLabel *livStatPonctualiteValeur;
    QLabel *livStatPonctualiteTexte;
    QHBoxLayout *livLayoutGraphiques;
    QFrame *livCardChartStatut;
    QVBoxLayout *livLayoutChartStatut;
    QFrame *livCardChartLivreur;
    QVBoxLayout *livLayoutChartLivreur;
    QWidget *livTabTournee;
    QVBoxLayout *livLayoutTournee;
    QHBoxLayout *livLayoutOutilsTournee;
    QLabel *livLt1;
    QComboBox *livComboTourneeLivreur;
    QLabel *livLt2;
    QDateEdit *livDateTournee;
    QPushButton *livBtnCalculerTournee;
    QPushButton *livBtnOptimiser;
    QPushButton *livBtnEnregistrerItineraire;
    QPushButton *livBtnAlerterClients;
    QSpacerItem *livSpacerTournee;
    QLabel *livLabelResumeTournee;
    QHBoxLayout *livLayoutTourneeCentre;
    QTableWidget *livTableTournee;
    QFrame *livCardCarte;
    QVBoxLayout *livLayoutCarte;
    QWidget *livTabTracabilite;
    QVBoxLayout *livLayoutTracabilite;
    QHBoxLayout *livLayoutFiltreHistorique;
    QLineEdit *livLineEditHistorique;
    QCheckBox *livCheckHistoriqueSelection;
    QPushButton *livBtnActualiserHistorique;
    QTableView *livTableHistorique;
    Personnel *pagePersonnel;
    QVBoxLayout *persLayoutContenu;
    QFrame *persHero;
    QHBoxLayout *persLayoutEntete;
    QVBoxLayout *persLayoutTitres;
    QLabel *persLabelTitre;
    QLabel *persLabelSousTitre;
    QSpacerItem *persSpacerEntete;
    QLabel *persLabelInfo;
    QFrame *persFrameAlerte;
    QHBoxLayout *persLayoutAlerte;
    QLabel *persLabelAlerte;
    QHBoxLayout *persLayoutKpi;
    QFrame *persKpiTotal;
    QVBoxLayout *persKpiTotalLayout;
    QLabel *persKpiTotalValeur;
    QLabel *persKpiTotalTexte;
    QFrame *persKpiActifs;
    QVBoxLayout *persKpiActifsLayout;
    QLabel *persKpiActifsValeur;
    QLabel *persKpiActifsTexte;
    QFrame *persKpiConge;
    QVBoxLayout *persKpiCongeLayout;
    QLabel *persKpiCongeValeur;
    QLabel *persKpiCongeTexte;
    QFrame *persKpiLivreurs;
    QVBoxLayout *persKpiLivreursLayout;
    QLabel *persKpiLivreursValeur;
    QLabel *persKpiLivreursTexte;
    QFrame *persKpiComptes;
    QVBoxLayout *persKpiComptesLayout;
    QLabel *persKpiComptesValeur;
    QLabel *persKpiComptesTexte;
    QHBoxLayout *persLayoutRecherche;
    QLineEdit *persLineEditRecherche;
    QComboBox *persComboDepartement;
    QComboBox *persComboTri;
    QPushButton *persBtnExporter;
    QHBoxLayout *persLayoutMilieu;
    QFrame *persCardListe;
    QVBoxLayout *persLayoutCardListe;
    QLabel *persLabelTitreListe;
    QTableView *persTableEmployes;
    QFrame *persCardFiche;
    QVBoxLayout *persLayoutCardFiche;
    QLabel *persLabelTitreFiche;
    QGridLayout *persGridFiche;
    QLabel *persLblNom;
    QLabel *persLblPrenom;
    QLineEdit *persLineEditNom;
    QLineEdit *persLineEditPrenom;
    QLabel *persLblPoste;
    QLabel *persLblDepartement;
    QComboBox *persComboPoste;
    QComboBox *persComboDepartementFiche;
    QLabel *persLblDate;
    QLabel *persLblTel;
    QDateEdit *persDateEditEmbauche;
    QLineEdit *persLineEditTelephone;
    QLabel *persLblShift;
    QLabel *persLblStatut;
    QComboBox *persComboShift;
    QComboBox *persComboStatut;
    QLabel *persLblMail;
    QLabel *persLblZone;
    QLineEdit *persLineEditMail;
    QComboBox *persComboZone;
    QLabel *persLabelCompte;
    QLabel *persLblMotDePasse;
    QLabel *persLblQuestion;
    QLineEdit *persLineEditMotDePasse;
    QComboBox *persComboQuestion;
    QLabel *persLblReponse;
    QLineEdit *persLineEditReponse;
    QHBoxLayout *persLayoutBoutons;
    QPushButton *persBtnAjouter;
    QPushButton *persBtnEnregistrer;
    QPushButton *persBtnSupprimer;
    QSpacerItem *persSpacerBoutons;
    QSpacerItem *persSpacerFiche;
    QHBoxLayout *persLayoutBas;
    QFrame *persCardPlanning;
    QVBoxLayout *persLayoutCardPlanning;
    QLabel *persLabelTitrePlanning;
    QTableWidget *persTablePlanning;
    QFrame *persCardGraphique;
    QVBoxLayout *persLayoutCardGraphique;
    QLabel *persLabelTitreGraphique;
    QVBoxLayout *persLayoutGraphique;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1440, 900);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        appSidebar = new QFrame(centralwidget);
        appSidebar->setObjectName("appSidebar");
        appSidebar->setMinimumSize(QSize(220, 0));
        appSidebar->setMaximumSize(QSize(220, 16777215));
        layoutSidebar = new QVBoxLayout(appSidebar);
        layoutSidebar->setSpacing(4);
        layoutSidebar->setObjectName("layoutSidebar");
        layoutSidebar->setContentsMargins(14, 18, 14, 16);
        appLogo = new QLabel(appSidebar);
        appLogo->setObjectName("appLogo");

        layoutSidebar->addWidget(appLogo);

        appSlogan = new QLabel(appSidebar);
        appSlogan->setObjectName("appSlogan");

        layoutSidebar->addWidget(appSlogan);

        listWidget = new QListWidget(appSidebar);
        new QListWidgetItem(listWidget);
        new QListWidgetItem(listWidget);
        new QListWidgetItem(listWidget);
        new QListWidgetItem(listWidget);
        listWidget->setObjectName("listWidget");
        listWidget->setFocusPolicy(Qt::NoFocus);

        layoutSidebar->addWidget(listWidget);

        appUtilisateur = new QLabel(appSidebar);
        appUtilisateur->setObjectName("appUtilisateur");
        appUtilisateur->setWordWrap(true);

        layoutSidebar->addWidget(appUtilisateur);


        horizontalLayout->addWidget(appSidebar);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        pageTableauBord = new QWidget();
        pageTableauBord->setObjectName("pageTableauBord");
        dashLayoutPage = new QVBoxLayout(pageTableauBord);
        dashLayoutPage->setSpacing(14);
        dashLayoutPage->setObjectName("dashLayoutPage");
        dashLayoutPage->setContentsMargins(18, 14, 18, 14);
        dashHero = new QFrame(pageTableauBord);
        dashHero->setObjectName("dashHero");
        dashHero->setMinimumSize(QSize(0, 116));
        dashLayoutHero = new QHBoxLayout(dashHero);
        dashLayoutHero->setObjectName("dashLayoutHero");
        dashLayoutHero->setContentsMargins(24, 14, 20, 34);
        dashLayoutTitres = new QVBoxLayout();
        dashLayoutTitres->setSpacing(0);
        dashLayoutTitres->setObjectName("dashLayoutTitres");
        dashLabelTitre = new QLabel(dashHero);
        dashLabelTitre->setObjectName("dashLabelTitre");

        dashLayoutTitres->addWidget(dashLabelTitre);

        dashLabelSousTitre = new QLabel(dashHero);
        dashLabelSousTitre->setObjectName("dashLabelSousTitre");

        dashLayoutTitres->addWidget(dashLabelSousTitre);


        dashLayoutHero->addLayout(dashLayoutTitres);

        dashSpacerHero = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        dashLayoutHero->addItem(dashSpacerHero);

        dashLabelHorloge = new QLabel(dashHero);
        dashLabelHorloge->setObjectName("dashLabelHorloge");

        dashLayoutHero->addWidget(dashLabelHorloge);


        dashLayoutPage->addWidget(dashHero);

        dashLayoutModules = new QHBoxLayout();
        dashLayoutModules->setSpacing(14);
        dashLayoutModules->setObjectName("dashLayoutModules");
        dashCartePersonnel = new QFrame(pageTableauBord);
        dashCartePersonnel->setObjectName("dashCartePersonnel");
        dashCartePersonnelLayout = new QVBoxLayout(dashCartePersonnel);
        dashCartePersonnelLayout->setSpacing(12);
        dashCartePersonnelLayout->setObjectName("dashCartePersonnelLayout");
        dashCartePersonnelLayout->setContentsMargins(18, 16, 18, 16);
        dashCartePersonnelTitre = new QLabel(dashCartePersonnel);
        dashCartePersonnelTitre->setObjectName("dashCartePersonnelTitre");

        dashCartePersonnelLayout->addWidget(dashCartePersonnelTitre);

        dashCartePersonnelSousTitre = new QLabel(dashCartePersonnel);
        dashCartePersonnelSousTitre->setObjectName("dashCartePersonnelSousTitre");

        dashCartePersonnelLayout->addWidget(dashCartePersonnelSousTitre);

        dashCartePersonnelKpis = new QHBoxLayout();
        dashCartePersonnelKpis->setSpacing(14);
        dashCartePersonnelKpis->setObjectName("dashCartePersonnelKpis");
        dashPersEffectifLayout = new QVBoxLayout();
        dashPersEffectifLayout->setSpacing(0);
        dashPersEffectifLayout->setObjectName("dashPersEffectifLayout");
        dashPersEffectifValeur = new QLabel(dashCartePersonnel);
        dashPersEffectifValeur->setObjectName("dashPersEffectifValeur");

        dashPersEffectifLayout->addWidget(dashPersEffectifValeur);

        dashPersEffectifTexte = new QLabel(dashCartePersonnel);
        dashPersEffectifTexte->setObjectName("dashPersEffectifTexte");

        dashPersEffectifLayout->addWidget(dashPersEffectifTexte);


        dashCartePersonnelKpis->addLayout(dashPersEffectifLayout);

        dashPersActifsLayout = new QVBoxLayout();
        dashPersActifsLayout->setSpacing(0);
        dashPersActifsLayout->setObjectName("dashPersActifsLayout");
        dashPersActifsValeur = new QLabel(dashCartePersonnel);
        dashPersActifsValeur->setObjectName("dashPersActifsValeur");

        dashPersActifsLayout->addWidget(dashPersActifsValeur);

        dashPersActifsTexte = new QLabel(dashCartePersonnel);
        dashPersActifsTexte->setObjectName("dashPersActifsTexte");

        dashPersActifsLayout->addWidget(dashPersActifsTexte);


        dashCartePersonnelKpis->addLayout(dashPersActifsLayout);

        dashPersAbsentsLayout = new QVBoxLayout();
        dashPersAbsentsLayout->setSpacing(0);
        dashPersAbsentsLayout->setObjectName("dashPersAbsentsLayout");
        dashPersAbsentsValeur = new QLabel(dashCartePersonnel);
        dashPersAbsentsValeur->setObjectName("dashPersAbsentsValeur");

        dashPersAbsentsLayout->addWidget(dashPersAbsentsValeur);

        dashPersAbsentsTexte = new QLabel(dashCartePersonnel);
        dashPersAbsentsTexte->setObjectName("dashPersAbsentsTexte");

        dashPersAbsentsLayout->addWidget(dashPersAbsentsTexte);


        dashCartePersonnelKpis->addLayout(dashPersAbsentsLayout);

        dashPersLivreursLayout = new QVBoxLayout();
        dashPersLivreursLayout->setSpacing(0);
        dashPersLivreursLayout->setObjectName("dashPersLivreursLayout");
        dashPersLivreursValeur = new QLabel(dashCartePersonnel);
        dashPersLivreursValeur->setObjectName("dashPersLivreursValeur");

        dashPersLivreursLayout->addWidget(dashPersLivreursValeur);

        dashPersLivreursTexte = new QLabel(dashCartePersonnel);
        dashPersLivreursTexte->setObjectName("dashPersLivreursTexte");

        dashPersLivreursLayout->addWidget(dashPersLivreursTexte);


        dashCartePersonnelKpis->addLayout(dashPersLivreursLayout);


        dashCartePersonnelLayout->addLayout(dashCartePersonnelKpis);

        dashCartePersonnelSpacer = new QSpacerItem(20, 4, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        dashCartePersonnelLayout->addItem(dashCartePersonnelSpacer);

        dashCartePersonnelBouton = new QPushButton(dashCartePersonnel);
        dashCartePersonnelBouton->setObjectName("dashCartePersonnelBouton");

        dashCartePersonnelLayout->addWidget(dashCartePersonnelBouton);


        dashLayoutModules->addWidget(dashCartePersonnel);

        dashCarteCommandes = new QFrame(pageTableauBord);
        dashCarteCommandes->setObjectName("dashCarteCommandes");
        dashCarteCommandesLayout = new QVBoxLayout(dashCarteCommandes);
        dashCarteCommandesLayout->setSpacing(12);
        dashCarteCommandesLayout->setObjectName("dashCarteCommandesLayout");
        dashCarteCommandesLayout->setContentsMargins(18, 16, 18, 16);
        dashCarteCommandesTitre = new QLabel(dashCarteCommandes);
        dashCarteCommandesTitre->setObjectName("dashCarteCommandesTitre");

        dashCarteCommandesLayout->addWidget(dashCarteCommandesTitre);

        dashCarteCommandesSousTitre = new QLabel(dashCarteCommandes);
        dashCarteCommandesSousTitre->setObjectName("dashCarteCommandesSousTitre");

        dashCarteCommandesLayout->addWidget(dashCarteCommandesSousTitre);

        dashCarteCommandesKpis = new QHBoxLayout();
        dashCarteCommandesKpis->setSpacing(14);
        dashCarteCommandesKpis->setObjectName("dashCarteCommandesKpis");
        dashCmdTotalLayout = new QVBoxLayout();
        dashCmdTotalLayout->setSpacing(0);
        dashCmdTotalLayout->setObjectName("dashCmdTotalLayout");
        dashCmdTotalValeur = new QLabel(dashCarteCommandes);
        dashCmdTotalValeur->setObjectName("dashCmdTotalValeur");

        dashCmdTotalLayout->addWidget(dashCmdTotalValeur);

        dashCmdTotalTexte = new QLabel(dashCarteCommandes);
        dashCmdTotalTexte->setObjectName("dashCmdTotalTexte");

        dashCmdTotalLayout->addWidget(dashCmdTotalTexte);


        dashCarteCommandesKpis->addLayout(dashCmdTotalLayout);

        dashCmdAttenteLayout = new QVBoxLayout();
        dashCmdAttenteLayout->setSpacing(0);
        dashCmdAttenteLayout->setObjectName("dashCmdAttenteLayout");
        dashCmdAttenteValeur = new QLabel(dashCarteCommandes);
        dashCmdAttenteValeur->setObjectName("dashCmdAttenteValeur");

        dashCmdAttenteLayout->addWidget(dashCmdAttenteValeur);

        dashCmdAttenteTexte = new QLabel(dashCarteCommandes);
        dashCmdAttenteTexte->setObjectName("dashCmdAttenteTexte");

        dashCmdAttenteLayout->addWidget(dashCmdAttenteTexte);


        dashCarteCommandesKpis->addLayout(dashCmdAttenteLayout);

        dashCmdCaLayout = new QVBoxLayout();
        dashCmdCaLayout->setSpacing(0);
        dashCmdCaLayout->setObjectName("dashCmdCaLayout");
        dashCmdCaValeur = new QLabel(dashCarteCommandes);
        dashCmdCaValeur->setObjectName("dashCmdCaValeur");

        dashCmdCaLayout->addWidget(dashCmdCaValeur);

        dashCmdCaTexte = new QLabel(dashCarteCommandes);
        dashCmdCaTexte->setObjectName("dashCmdCaTexte");

        dashCmdCaLayout->addWidget(dashCmdCaTexte);


        dashCarteCommandesKpis->addLayout(dashCmdCaLayout);

        dashCmdAlertesLayout = new QVBoxLayout();
        dashCmdAlertesLayout->setSpacing(0);
        dashCmdAlertesLayout->setObjectName("dashCmdAlertesLayout");
        dashCmdAlertesValeur = new QLabel(dashCarteCommandes);
        dashCmdAlertesValeur->setObjectName("dashCmdAlertesValeur");

        dashCmdAlertesLayout->addWidget(dashCmdAlertesValeur);

        dashCmdAlertesTexte = new QLabel(dashCarteCommandes);
        dashCmdAlertesTexte->setObjectName("dashCmdAlertesTexte");

        dashCmdAlertesLayout->addWidget(dashCmdAlertesTexte);


        dashCarteCommandesKpis->addLayout(dashCmdAlertesLayout);


        dashCarteCommandesLayout->addLayout(dashCarteCommandesKpis);

        dashCarteCommandesSpacer = new QSpacerItem(20, 4, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        dashCarteCommandesLayout->addItem(dashCarteCommandesSpacer);

        dashCarteCommandesBouton = new QPushButton(dashCarteCommandes);
        dashCarteCommandesBouton->setObjectName("dashCarteCommandesBouton");

        dashCarteCommandesLayout->addWidget(dashCarteCommandesBouton);


        dashLayoutModules->addWidget(dashCarteCommandes);

        dashCarteLivraisons = new QFrame(pageTableauBord);
        dashCarteLivraisons->setObjectName("dashCarteLivraisons");
        dashCarteLivraisonsLayout = new QVBoxLayout(dashCarteLivraisons);
        dashCarteLivraisonsLayout->setSpacing(12);
        dashCarteLivraisonsLayout->setObjectName("dashCarteLivraisonsLayout");
        dashCarteLivraisonsLayout->setContentsMargins(18, 16, 18, 16);
        dashCarteLivraisonsTitre = new QLabel(dashCarteLivraisons);
        dashCarteLivraisonsTitre->setObjectName("dashCarteLivraisonsTitre");

        dashCarteLivraisonsLayout->addWidget(dashCarteLivraisonsTitre);

        dashCarteLivraisonsSousTitre = new QLabel(dashCarteLivraisons);
        dashCarteLivraisonsSousTitre->setObjectName("dashCarteLivraisonsSousTitre");

        dashCarteLivraisonsLayout->addWidget(dashCarteLivraisonsSousTitre);

        dashCarteLivraisonsKpis = new QHBoxLayout();
        dashCarteLivraisonsKpis->setSpacing(14);
        dashCarteLivraisonsKpis->setObjectName("dashCarteLivraisonsKpis");
        dashLivTotalLayout = new QVBoxLayout();
        dashLivTotalLayout->setSpacing(0);
        dashLivTotalLayout->setObjectName("dashLivTotalLayout");
        dashLivTotalValeur = new QLabel(dashCarteLivraisons);
        dashLivTotalValeur->setObjectName("dashLivTotalValeur");

        dashLivTotalLayout->addWidget(dashLivTotalValeur);

        dashLivTotalTexte = new QLabel(dashCarteLivraisons);
        dashLivTotalTexte->setObjectName("dashLivTotalTexte");

        dashLivTotalLayout->addWidget(dashLivTotalTexte);


        dashCarteLivraisonsKpis->addLayout(dashLivTotalLayout);

        dashLivActivesLayout = new QVBoxLayout();
        dashLivActivesLayout->setSpacing(0);
        dashLivActivesLayout->setObjectName("dashLivActivesLayout");
        dashLivActivesValeur = new QLabel(dashCarteLivraisons);
        dashLivActivesValeur->setObjectName("dashLivActivesValeur");

        dashLivActivesLayout->addWidget(dashLivActivesValeur);

        dashLivActivesTexte = new QLabel(dashCarteLivraisons);
        dashLivActivesTexte->setObjectName("dashLivActivesTexte");

        dashLivActivesLayout->addWidget(dashLivActivesTexte);


        dashCarteLivraisonsKpis->addLayout(dashLivActivesLayout);

        dashLivRetardsLayout = new QVBoxLayout();
        dashLivRetardsLayout->setSpacing(0);
        dashLivRetardsLayout->setObjectName("dashLivRetardsLayout");
        dashLivRetardsValeur = new QLabel(dashCarteLivraisons);
        dashLivRetardsValeur->setObjectName("dashLivRetardsValeur");

        dashLivRetardsLayout->addWidget(dashLivRetardsValeur);

        dashLivRetardsTexte = new QLabel(dashCarteLivraisons);
        dashLivRetardsTexte->setObjectName("dashLivRetardsTexte");

        dashLivRetardsLayout->addWidget(dashLivRetardsTexte);


        dashCarteLivraisonsKpis->addLayout(dashLivRetardsLayout);

        dashLivPonctualiteLayout = new QVBoxLayout();
        dashLivPonctualiteLayout->setSpacing(0);
        dashLivPonctualiteLayout->setObjectName("dashLivPonctualiteLayout");
        dashLivPonctualiteValeur = new QLabel(dashCarteLivraisons);
        dashLivPonctualiteValeur->setObjectName("dashLivPonctualiteValeur");

        dashLivPonctualiteLayout->addWidget(dashLivPonctualiteValeur);

        dashLivPonctualiteTexte = new QLabel(dashCarteLivraisons);
        dashLivPonctualiteTexte->setObjectName("dashLivPonctualiteTexte");

        dashLivPonctualiteLayout->addWidget(dashLivPonctualiteTexte);


        dashCarteLivraisonsKpis->addLayout(dashLivPonctualiteLayout);


        dashCarteLivraisonsLayout->addLayout(dashCarteLivraisonsKpis);

        dashCarteLivraisonsSpacer = new QSpacerItem(20, 4, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        dashCarteLivraisonsLayout->addItem(dashCarteLivraisonsSpacer);

        dashCarteLivraisonsBouton = new QPushButton(dashCarteLivraisons);
        dashCarteLivraisonsBouton->setObjectName("dashCarteLivraisonsBouton");

        dashCarteLivraisonsLayout->addWidget(dashCarteLivraisonsBouton);


        dashLayoutModules->addWidget(dashCarteLivraisons);


        dashLayoutPage->addLayout(dashLayoutModules);

        dashCarteAlertes = new QFrame(pageTableauBord);
        dashCarteAlertes->setObjectName("dashCarteAlertes");
        dashLayoutAlertes = new QVBoxLayout(dashCarteAlertes);
        dashLayoutAlertes->setObjectName("dashLayoutAlertes");
        dashLayoutAlertes->setContentsMargins(18, 14, 18, 14);
        dashLabelAlertes = new QLabel(dashCarteAlertes);
        dashLabelAlertes->setObjectName("dashLabelAlertes");

        dashLayoutAlertes->addWidget(dashLabelAlertes);

        dashListeAlertes = new QListWidget(dashCarteAlertes);
        dashListeAlertes->setObjectName("dashListeAlertes");
        dashListeAlertes->setFocusPolicy(Qt::NoFocus);
        dashListeAlertes->setSelectionMode(QAbstractItemView::NoSelection);

        dashLayoutAlertes->addWidget(dashListeAlertes);


        dashLayoutPage->addWidget(dashCarteAlertes);

        dashLayoutPage->setStretch(2, 1);
        stackedWidget->addWidget(pageTableauBord);
        pageCommandes = new QWidget();
        pageCommandes->setObjectName("pageCommandes");
        cmdLayoutPage = new QVBoxLayout(pageCommandes);
        cmdLayoutPage->setObjectName("cmdLayoutPage");
        cmdLayoutPage->setContentsMargins(0, 0, 0, 0);
        cmdScroll = new QScrollArea(pageCommandes);
        cmdScroll->setObjectName("cmdScroll");
        cmdScroll->setFrameShape(QFrame::NoFrame);
        cmdScroll->setWidgetResizable(true);
        cmdContenu = new QWidget();
        cmdContenu->setObjectName("cmdContenu");
        cmdLayoutContenu = new QVBoxLayout(cmdContenu);
        cmdLayoutContenu->setSpacing(10);
        cmdLayoutContenu->setObjectName("cmdLayoutContenu");
        cmdLayoutContenu->setContentsMargins(18, 14, 18, 14);
        cmdLabelTitre = new QLabel(cmdContenu);
        cmdLabelTitre->setObjectName("cmdLabelTitre");

        cmdLayoutContenu->addWidget(cmdLabelTitre);

        cmdLayoutRecherche = new QHBoxLayout();
        cmdLayoutRecherche->setObjectName("cmdLayoutRecherche");
        cmdLineEditRecherche = new QLineEdit(cmdContenu);
        cmdLineEditRecherche->setObjectName("cmdLineEditRecherche");
        cmdLineEditRecherche->setClearButtonEnabled(true);

        cmdLayoutRecherche->addWidget(cmdLineEditRecherche);

        cmdComboFiltreStatut = new QComboBox(cmdContenu);
        cmdComboFiltreStatut->addItem(QString());
        cmdComboFiltreStatut->addItem(QString());
        cmdComboFiltreStatut->addItem(QString());
        cmdComboFiltreStatut->addItem(QString());
        cmdComboFiltreStatut->addItem(QString());
        cmdComboFiltreStatut->addItem(QString());
        cmdComboFiltreStatut->setObjectName("cmdComboFiltreStatut");

        cmdLayoutRecherche->addWidget(cmdComboFiltreStatut);

        cmdBtnTrierDate = new QPushButton(cmdContenu);
        cmdBtnTrierDate->setObjectName("cmdBtnTrierDate");

        cmdLayoutRecherche->addWidget(cmdBtnTrierDate);

        cmdLayoutRecherche->setStretch(0, 1);

        cmdLayoutContenu->addLayout(cmdLayoutRecherche);

        cmdTableView = new QTableView(cmdContenu);
        cmdTableView->setObjectName("cmdTableView");
        cmdTableView->setMinimumSize(QSize(0, 250));
        cmdTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        cmdTableView->setAlternatingRowColors(true);
        cmdTableView->setSelectionMode(QAbstractItemView::SingleSelection);
        cmdTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        cmdTableView->verticalHeader()->setVisible(false);

        cmdLayoutContenu->addWidget(cmdTableView);

        cmdGroupDetails = new QGroupBox(cmdContenu);
        cmdGroupDetails->setObjectName("cmdGroupDetails");
        cmdGrilleFormulaire = new QGridLayout(cmdGroupDetails);
        cmdGrilleFormulaire->setObjectName("cmdGrilleFormulaire");
        cmdLabelForm0a = new QLabel(cmdGroupDetails);
        cmdLabelForm0a->setObjectName("cmdLabelForm0a");

        cmdGrilleFormulaire->addWidget(cmdLabelForm0a, 0, 0, 1, 1);

        cmdLineEditId = new QLineEdit(cmdGroupDetails);
        cmdLineEditId->setObjectName("cmdLineEditId");
        cmdLineEditId->setReadOnly(true);

        cmdGrilleFormulaire->addWidget(cmdLineEditId, 0, 1, 1, 1);

        cmdLabelForm0b = new QLabel(cmdGroupDetails);
        cmdLabelForm0b->setObjectName("cmdLabelForm0b");

        cmdGrilleFormulaire->addWidget(cmdLabelForm0b, 0, 2, 1, 1);

        cmdLineEditClient = new QLineEdit(cmdGroupDetails);
        cmdLineEditClient->setObjectName("cmdLineEditClient");
        cmdLineEditClient->setMaxLength(150);

        cmdGrilleFormulaire->addWidget(cmdLineEditClient, 0, 3, 1, 1);

        cmdLabelForm1a = new QLabel(cmdGroupDetails);
        cmdLabelForm1a->setObjectName("cmdLabelForm1a");

        cmdGrilleFormulaire->addWidget(cmdLabelForm1a, 1, 0, 1, 1);

        cmdLineEditProduit = new QLineEdit(cmdGroupDetails);
        cmdLineEditProduit->setObjectName("cmdLineEditProduit");
        cmdLineEditProduit->setMaxLength(500);

        cmdGrilleFormulaire->addWidget(cmdLineEditProduit, 1, 1, 1, 1);

        cmdLabelForm1b = new QLabel(cmdGroupDetails);
        cmdLabelForm1b->setObjectName("cmdLabelForm1b");

        cmdGrilleFormulaire->addWidget(cmdLabelForm1b, 1, 2, 1, 1);

        cmdLineEditQuantite = new QLineEdit(cmdGroupDetails);
        cmdLineEditQuantite->setObjectName("cmdLineEditQuantite");

        cmdGrilleFormulaire->addWidget(cmdLineEditQuantite, 1, 3, 1, 1);

        cmdLabelForm2a = new QLabel(cmdGroupDetails);
        cmdLabelForm2a->setObjectName("cmdLabelForm2a");

        cmdGrilleFormulaire->addWidget(cmdLabelForm2a, 2, 0, 1, 1);

        cmdDateEditCommande = new QDateEdit(cmdGroupDetails);
        cmdDateEditCommande->setObjectName("cmdDateEditCommande");
        cmdDateEditCommande->setCalendarPopup(true);

        cmdGrilleFormulaire->addWidget(cmdDateEditCommande, 2, 1, 1, 1);

        cmdLabelForm2b = new QLabel(cmdGroupDetails);
        cmdLabelForm2b->setObjectName("cmdLabelForm2b");

        cmdGrilleFormulaire->addWidget(cmdLabelForm2b, 2, 2, 1, 1);

        cmdDateEditPrevue = new QDateEdit(cmdGroupDetails);
        cmdDateEditPrevue->setObjectName("cmdDateEditPrevue");
        cmdDateEditPrevue->setCalendarPopup(true);

        cmdGrilleFormulaire->addWidget(cmdDateEditPrevue, 2, 3, 1, 1);

        cmdLabelForm3a = new QLabel(cmdGroupDetails);
        cmdLabelForm3a->setObjectName("cmdLabelForm3a");

        cmdGrilleFormulaire->addWidget(cmdLabelForm3a, 3, 0, 1, 1);

        cmdLineEditAdresse = new QLineEdit(cmdGroupDetails);
        cmdLineEditAdresse->setObjectName("cmdLineEditAdresse");
        cmdLineEditAdresse->setMaxLength(200);

        cmdGrilleFormulaire->addWidget(cmdLineEditAdresse, 3, 1, 1, 1);

        cmdLabelForm3b = new QLabel(cmdGroupDetails);
        cmdLabelForm3b->setObjectName("cmdLabelForm3b");

        cmdGrilleFormulaire->addWidget(cmdLabelForm3b, 3, 2, 1, 1);

        cmdLineEditMontant = new QLineEdit(cmdGroupDetails);
        cmdLineEditMontant->setObjectName("cmdLineEditMontant");

        cmdGrilleFormulaire->addWidget(cmdLineEditMontant, 3, 3, 1, 1);

        cmdLabelForm4a = new QLabel(cmdGroupDetails);
        cmdLabelForm4a->setObjectName("cmdLabelForm4a");

        cmdGrilleFormulaire->addWidget(cmdLabelForm4a, 4, 0, 1, 1);

        cmdComboStatut = new QComboBox(cmdGroupDetails);
        cmdComboStatut->addItem(QString());
        cmdComboStatut->addItem(QString());
        cmdComboStatut->addItem(QString());
        cmdComboStatut->addItem(QString());
        cmdComboStatut->addItem(QString());
        cmdComboStatut->setObjectName("cmdComboStatut");

        cmdGrilleFormulaire->addWidget(cmdComboStatut, 4, 1, 1, 1);

        cmdLabelForm4b = new QLabel(cmdGroupDetails);
        cmdLabelForm4b->setObjectName("cmdLabelForm4b");

        cmdGrilleFormulaire->addWidget(cmdLabelForm4b, 4, 2, 1, 1);

        cmdLineEditTransporteur = new QLineEdit(cmdGroupDetails);
        cmdLineEditTransporteur->setObjectName("cmdLineEditTransporteur");
        cmdLineEditTransporteur->setReadOnly(true);

        cmdGrilleFormulaire->addWidget(cmdLineEditTransporteur, 4, 3, 1, 1);


        cmdLayoutContenu->addWidget(cmdGroupDetails);

        cmdLayoutBoutons = new QHBoxLayout();
        cmdLayoutBoutons->setObjectName("cmdLayoutBoutons");
        cmdSpacerBoutons = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        cmdLayoutBoutons->addItem(cmdSpacerBoutons);

        cmdBtnAjouter = new QPushButton(cmdContenu);
        cmdBtnAjouter->setObjectName("cmdBtnAjouter");

        cmdLayoutBoutons->addWidget(cmdBtnAjouter);

        cmdBtnModifier = new QPushButton(cmdContenu);
        cmdBtnModifier->setObjectName("cmdBtnModifier");

        cmdLayoutBoutons->addWidget(cmdBtnModifier);

        cmdBtnSupprimer = new QPushButton(cmdContenu);
        cmdBtnSupprimer->setObjectName("cmdBtnSupprimer");

        cmdLayoutBoutons->addWidget(cmdBtnSupprimer);

        cmdBtnVider = new QPushButton(cmdContenu);
        cmdBtnVider->setObjectName("cmdBtnVider");

        cmdLayoutBoutons->addWidget(cmdBtnVider);

        cmdBtnVerifierRetards = new QPushButton(cmdContenu);
        cmdBtnVerifierRetards->setObjectName("cmdBtnVerifierRetards");

        cmdLayoutBoutons->addWidget(cmdBtnVerifierRetards);

        cmdBtnExporterCsv = new QPushButton(cmdContenu);
        cmdBtnExporterCsv->setObjectName("cmdBtnExporterCsv");

        cmdLayoutBoutons->addWidget(cmdBtnExporterCsv);


        cmdLayoutContenu->addLayout(cmdLayoutBoutons);

        cmdLabelCaTotal = new QLabel(cmdContenu);
        cmdLabelCaTotal->setObjectName("cmdLabelCaTotal");

        cmdLayoutContenu->addWidget(cmdLabelCaTotal);

        cmdLabelStats = new QLabel(cmdContenu);
        cmdLabelStats->setObjectName("cmdLabelStats");

        cmdLayoutContenu->addWidget(cmdLabelStats);

        cmdLabelAlertes = new QLabel(cmdContenu);
        cmdLabelAlertes->setObjectName("cmdLabelAlertes");

        cmdLayoutContenu->addWidget(cmdLabelAlertes);

        cmdTableAlertes = new QTableWidget(cmdContenu);
        if (cmdTableAlertes->columnCount() < 3)
            cmdTableAlertes->setColumnCount(3);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        cmdTableAlertes->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        cmdTableAlertes->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        cmdTableAlertes->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        cmdTableAlertes->setObjectName("cmdTableAlertes");
        cmdTableAlertes->setMinimumSize(QSize(0, 110));
        cmdTableAlertes->setEditTriggers(QAbstractItemView::NoEditTriggers);
        cmdTableAlertes->horizontalHeader()->setStretchLastSection(true);
        cmdTableAlertes->verticalHeader()->setVisible(false);

        cmdLayoutContenu->addWidget(cmdTableAlertes);

        cmdScroll->setWidget(cmdContenu);

        cmdLayoutPage->addWidget(cmdScroll);

        stackedWidget->addWidget(pageCommandes);
        pageLivraisons = new Livraisons();
        pageLivraisons->setObjectName("pageLivraisons");
        livLayoutRacine = new QVBoxLayout(pageLivraisons);
        livLayoutRacine->setSpacing(10);
        livLayoutRacine->setObjectName("livLayoutRacine");
        livLayoutRacine->setContentsMargins(18, 14, 18, 14);
        livHeroLivraison = new QFrame(pageLivraisons);
        livHeroLivraison->setObjectName("livHeroLivraison");
        livHeroLivraison->setMinimumSize(QSize(0, 116));
        livLayoutEntete = new QHBoxLayout(livHeroLivraison);
        livLayoutEntete->setObjectName("livLayoutEntete");
        livLayoutEntete->setContentsMargins(24, 14, 20, 34);
        livLayoutTitres = new QVBoxLayout();
        livLayoutTitres->setSpacing(0);
        livLayoutTitres->setObjectName("livLayoutTitres");
        livLabelTitre = new QLabel(livHeroLivraison);
        livLabelTitre->setObjectName("livLabelTitre");

        livLayoutTitres->addWidget(livLabelTitre);

        livLabelSousTitre = new QLabel(livHeroLivraison);
        livLabelSousTitre->setObjectName("livLabelSousTitre");

        livLayoutTitres->addWidget(livLabelSousTitre);


        livLayoutEntete->addLayout(livLayoutTitres);

        livSpacerEntete = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        livLayoutEntete->addItem(livSpacerEntete);

        livLabelHorloge = new QLabel(livHeroLivraison);
        livLabelHorloge->setObjectName("livLabelHorloge");

        livLayoutEntete->addWidget(livLabelHorloge);


        livLayoutRacine->addWidget(livHeroLivraison);

        livFrameAlerteRetard = new QFrame(pageLivraisons);
        livFrameAlerteRetard->setObjectName("livFrameAlerteRetard");
        livLayoutAlerteRetard = new QHBoxLayout(livFrameAlerteRetard);
        livLayoutAlerteRetard->setObjectName("livLayoutAlerteRetard");
        livLayoutAlerteRetard->setContentsMargins(14, 8, 10, 8);
        livLabelAlerteRetard = new QLabel(livFrameAlerteRetard);
        livLabelAlerteRetard->setObjectName("livLabelAlerteRetard");
        livLabelAlerteRetard->setTextFormat(Qt::RichText);
        livLabelAlerteRetard->setWordWrap(true);

        livLayoutAlerteRetard->addWidget(livLabelAlerteRetard);

        livBtnVoirRetards = new QPushButton(livFrameAlerteRetard);
        livBtnVoirRetards->setObjectName("livBtnVoirRetards");

        livLayoutAlerteRetard->addWidget(livBtnVoirRetards);

        livLayoutAlerteRetard->setStretch(0, 1);

        livLayoutRacine->addWidget(livFrameAlerteRetard);

        livTabsLivraison = new QTabWidget(pageLivraisons);
        livTabsLivraison->setObjectName("livTabsLivraison");
        livTabsLivraison->setDocumentMode(true);
        livTabPlanification = new QWidget();
        livTabPlanification->setObjectName("livTabPlanification");
        livLayoutPlanification = new QVBoxLayout(livTabPlanification);
        livLayoutPlanification->setSpacing(12);
        livLayoutPlanification->setObjectName("livLayoutPlanification");
        livLayoutPlanification->setContentsMargins(2, 12, 2, 2);
        livLayoutKpi = new QHBoxLayout();
        livLayoutKpi->setSpacing(12);
        livLayoutKpi->setObjectName("livLayoutKpi");
        livKpiTotal = new QFrame(livTabPlanification);
        livKpiTotal->setObjectName("livKpiTotal");
        livLk1 = new QVBoxLayout(livKpiTotal);
        livLk1->setObjectName("livLk1");
        livKpiTotalValeur = new QLabel(livKpiTotal);
        livKpiTotalValeur->setObjectName("livKpiTotalValeur");

        livLk1->addWidget(livKpiTotalValeur);

        livKpiTotalTexte = new QLabel(livKpiTotal);
        livKpiTotalTexte->setObjectName("livKpiTotalTexte");

        livLk1->addWidget(livKpiTotalTexte);


        livLayoutKpi->addWidget(livKpiTotal);

        livKpiEnCours = new QFrame(livTabPlanification);
        livKpiEnCours->setObjectName("livKpiEnCours");
        livLk2 = new QVBoxLayout(livKpiEnCours);
        livLk2->setObjectName("livLk2");
        livKpiEnCoursValeur = new QLabel(livKpiEnCours);
        livKpiEnCoursValeur->setObjectName("livKpiEnCoursValeur");

        livLk2->addWidget(livKpiEnCoursValeur);

        livKpiEnCoursTexte = new QLabel(livKpiEnCours);
        livKpiEnCoursTexte->setObjectName("livKpiEnCoursTexte");

        livLk2->addWidget(livKpiEnCoursTexte);


        livLayoutKpi->addWidget(livKpiEnCours);

        livKpiRetard = new QFrame(livTabPlanification);
        livKpiRetard->setObjectName("livKpiRetard");
        livLk3 = new QVBoxLayout(livKpiRetard);
        livLk3->setObjectName("livLk3");
        livKpiRetardValeur = new QLabel(livKpiRetard);
        livKpiRetardValeur->setObjectName("livKpiRetardValeur");

        livLk3->addWidget(livKpiRetardValeur);

        livKpiRetardTexte = new QLabel(livKpiRetard);
        livKpiRetardTexte->setObjectName("livKpiRetardTexte");

        livLk3->addWidget(livKpiRetardTexte);


        livLayoutKpi->addWidget(livKpiRetard);

        livKpiLivrees = new QFrame(livTabPlanification);
        livKpiLivrees->setObjectName("livKpiLivrees");
        livLk4 = new QVBoxLayout(livKpiLivrees);
        livLk4->setObjectName("livLk4");
        livKpiLivreesValeur = new QLabel(livKpiLivrees);
        livKpiLivreesValeur->setObjectName("livKpiLivreesValeur");

        livLk4->addWidget(livKpiLivreesValeur);

        livKpiLivreesTexte = new QLabel(livKpiLivrees);
        livKpiLivreesTexte->setObjectName("livKpiLivreesTexte");

        livLk4->addWidget(livKpiLivreesTexte);


        livLayoutKpi->addWidget(livKpiLivrees);

        livKpiPonctualite = new QFrame(livTabPlanification);
        livKpiPonctualite->setObjectName("livKpiPonctualite");
        livLk5 = new QVBoxLayout(livKpiPonctualite);
        livLk5->setObjectName("livLk5");
        livKpiPonctualiteValeur = new QLabel(livKpiPonctualite);
        livKpiPonctualiteValeur->setObjectName("livKpiPonctualiteValeur");

        livLk5->addWidget(livKpiPonctualiteValeur);

        livKpiPonctualiteTexte = new QLabel(livKpiPonctualite);
        livKpiPonctualiteTexte->setObjectName("livKpiPonctualiteTexte");

        livLk5->addWidget(livKpiPonctualiteTexte);


        livLayoutKpi->addWidget(livKpiPonctualite);


        livLayoutPlanification->addLayout(livLayoutKpi);

        livLayoutFiltres = new QHBoxLayout();
        livLayoutFiltres->setSpacing(8);
        livLayoutFiltres->setObjectName("livLayoutFiltres");
        livLineEditRecherche = new QLineEdit(livTabPlanification);
        livLineEditRecherche->setObjectName("livLineEditRecherche");
        livLineEditRecherche->setClearButtonEnabled(true);

        livLayoutFiltres->addWidget(livLineEditRecherche);

        livComboFiltreStatut = new QComboBox(livTabPlanification);
        livComboFiltreStatut->addItem(QString());
        livComboFiltreStatut->addItem(QString());
        livComboFiltreStatut->addItem(QString());
        livComboFiltreStatut->addItem(QString());
        livComboFiltreStatut->addItem(QString());
        livComboFiltreStatut->addItem(QString());
        livComboFiltreStatut->setObjectName("livComboFiltreStatut");

        livLayoutFiltres->addWidget(livComboFiltreStatut);

        livComboFiltreZone = new QComboBox(livTabPlanification);
        livComboFiltreZone->setObjectName("livComboFiltreZone");

        livLayoutFiltres->addWidget(livComboFiltreZone);

        livComboTri = new QComboBox(livTabPlanification);
        livComboTri->addItem(QString());
        livComboTri->addItem(QString());
        livComboTri->addItem(QString());
        livComboTri->addItem(QString());
        livComboTri->addItem(QString());
        livComboTri->setObjectName("livComboTri");

        livLayoutFiltres->addWidget(livComboTri);

        livBtnExporterListe = new QPushButton(livTabPlanification);
        livBtnExporterListe->setObjectName("livBtnExporterListe");

        livLayoutFiltres->addWidget(livBtnExporterListe);

        livLayoutFiltres->setStretch(0, 3);
        livLayoutFiltres->setStretch(1, 1);
        livLayoutFiltres->setStretch(2, 1);
        livLayoutFiltres->setStretch(3, 1);

        livLayoutPlanification->addLayout(livLayoutFiltres);

        livLayoutCentre = new QHBoxLayout();
        livLayoutCentre->setSpacing(12);
        livLayoutCentre->setObjectName("livLayoutCentre");
        livTableView = new QTableView(livTabPlanification);
        livTableView->setObjectName("livTableView");
        livTableView->setAlternatingRowColors(true);
        livTableView->setSelectionBehavior(QAbstractItemView::SelectRows);
        livTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
        livTableView->setShowGrid(false);
        livTableView->horizontalHeader()->setStretchLastSection(false);
        livTableView->verticalHeader()->setVisible(false);

        livLayoutCentre->addWidget(livTableView);

        livGroupDetails = new QGroupBox(livTabPlanification);
        livGroupDetails->setObjectName("livGroupDetails");
        livGroupDetails->setMaximumSize(QSize(470, 16777215));
        livLayoutDetails = new QVBoxLayout(livGroupDetails);
        livLayoutDetails->setSpacing(10);
        livLayoutDetails->setObjectName("livLayoutDetails");
        livGridDetails = new QGridLayout();
        livGridDetails->setObjectName("livGridDetails");
        livGridDetails->setHorizontalSpacing(10);
        livGridDetails->setVerticalSpacing(8);
        livL1 = new QLabel(livGroupDetails);
        livL1->setObjectName("livL1");

        livGridDetails->addWidget(livL1, 0, 0, 1, 1);

        livComboCommande = new QComboBox(livGroupDetails);
        livComboCommande->setObjectName("livComboCommande");

        livGridDetails->addWidget(livComboCommande, 0, 1, 1, 3);

        livL2 = new QLabel(livGroupDetails);
        livL2->setObjectName("livL2");

        livGridDetails->addWidget(livL2, 1, 0, 1, 1);

        livComboChauffeur = new QComboBox(livGroupDetails);
        livComboChauffeur->setObjectName("livComboChauffeur");

        livGridDetails->addWidget(livComboChauffeur, 1, 1, 1, 3);

        livL3 = new QLabel(livGroupDetails);
        livL3->setObjectName("livL3");

        livGridDetails->addWidget(livL3, 2, 0, 1, 1);

        livLineEditVehicule = new QLineEdit(livGroupDetails);
        livLineEditVehicule->setObjectName("livLineEditVehicule");
        livLineEditVehicule->setMaxLength(20);

        livGridDetails->addWidget(livLineEditVehicule, 2, 1, 1, 1);

        livL4 = new QLabel(livGroupDetails);
        livL4->setObjectName("livL4");

        livGridDetails->addWidget(livL4, 2, 2, 1, 1);

        livComboZone = new QComboBox(livGroupDetails);
        livComboZone->setObjectName("livComboZone");

        livGridDetails->addWidget(livComboZone, 2, 3, 1, 1);

        livL5 = new QLabel(livGroupDetails);
        livL5->setObjectName("livL5");

        livGridDetails->addWidget(livL5, 3, 0, 1, 1);

        livLineEditDepart = new QLineEdit(livGroupDetails);
        livLineEditDepart->setObjectName("livLineEditDepart");
        livLineEditDepart->setMaxLength(200);

        livGridDetails->addWidget(livLineEditDepart, 3, 1, 1, 3);

        livL6 = new QLabel(livGroupDetails);
        livL6->setObjectName("livL6");

        livGridDetails->addWidget(livL6, 4, 0, 1, 1);

        livLineEditArrivee = new QLineEdit(livGroupDetails);
        livLineEditArrivee->setObjectName("livLineEditArrivee");
        livLineEditArrivee->setMaxLength(200);

        livGridDetails->addWidget(livLineEditArrivee, 4, 1, 1, 3);

        livL7 = new QLabel(livGroupDetails);
        livL7->setObjectName("livL7");

        livGridDetails->addWidget(livL7, 5, 0, 1, 1);

        livDateTimeEditDepart = new QDateTimeEdit(livGroupDetails);
        livDateTimeEditDepart->setObjectName("livDateTimeEditDepart");
        livDateTimeEditDepart->setCalendarPopup(true);

        livGridDetails->addWidget(livDateTimeEditDepart, 5, 1, 1, 3);

        livL8 = new QLabel(livGroupDetails);
        livL8->setObjectName("livL8");

        livGridDetails->addWidget(livL8, 6, 0, 1, 1);

        livDateTimeEditArrivee = new QDateTimeEdit(livGroupDetails);
        livDateTimeEditArrivee->setObjectName("livDateTimeEditArrivee");
        livDateTimeEditArrivee->setCalendarPopup(true);

        livGridDetails->addWidget(livDateTimeEditArrivee, 6, 1, 1, 3);

        livL9 = new QLabel(livGroupDetails);
        livL9->setObjectName("livL9");

        livGridDetails->addWidget(livL9, 7, 0, 1, 1);

        livComboStatut = new QComboBox(livGroupDetails);
        livComboStatut->addItem(QString());
        livComboStatut->addItem(QString());
        livComboStatut->addItem(QString());
        livComboStatut->addItem(QString());
        livComboStatut->addItem(QString());
        livComboStatut->setObjectName("livComboStatut");

        livGridDetails->addWidget(livComboStatut, 7, 1, 1, 1);

        livLabelEstimation = new QLabel(livGroupDetails);
        livLabelEstimation->setObjectName("livLabelEstimation");
        livLabelEstimation->setWordWrap(true);

        livGridDetails->addWidget(livLabelEstimation, 7, 2, 1, 2);


        livLayoutDetails->addLayout(livGridDetails);

        livLabelAide = new QLabel(livGroupDetails);
        livLabelAide->setObjectName("livLabelAide");
        livLabelAide->setWordWrap(true);

        livLayoutDetails->addWidget(livLabelAide);

        livSpacerDetails = new QSpacerItem(20, 10, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        livLayoutDetails->addItem(livSpacerDetails);

        livGridBoutons = new QGridLayout();
        livGridBoutons->setSpacing(8);
        livGridBoutons->setObjectName("livGridBoutons");
        livBtnNouveau = new QPushButton(livGroupDetails);
        livBtnNouveau->setObjectName("livBtnNouveau");

        livGridBoutons->addWidget(livBtnNouveau, 0, 0, 1, 1);

        livBtnAjouter = new QPushButton(livGroupDetails);
        livBtnAjouter->setObjectName("livBtnAjouter");

        livGridBoutons->addWidget(livBtnAjouter, 0, 1, 1, 1);

        livBtnModifier = new QPushButton(livGroupDetails);
        livBtnModifier->setObjectName("livBtnModifier");

        livGridBoutons->addWidget(livBtnModifier, 0, 2, 1, 1);

        livBtnSupprimer = new QPushButton(livGroupDetails);
        livBtnSupprimer->setObjectName("livBtnSupprimer");

        livGridBoutons->addWidget(livBtnSupprimer, 1, 0, 1, 1);

        livBtnPdf = new QPushButton(livGroupDetails);
        livBtnPdf->setObjectName("livBtnPdf");

        livGridBoutons->addWidget(livBtnPdf, 1, 1, 1, 2);


        livLayoutDetails->addLayout(livGridBoutons);


        livLayoutCentre->addWidget(livGroupDetails);

        livLayoutCentre->setStretch(0, 3);
        livLayoutCentre->setStretch(1, 2);

        livLayoutPlanification->addLayout(livLayoutCentre);

        livLayoutPlanification->setStretch(2, 1);
        livTabsLivraison->addTab(livTabPlanification, QString());
        livTabStatistiques = new QWidget();
        livTabStatistiques->setObjectName("livTabStatistiques");
        livLayoutStatistiques = new QVBoxLayout(livTabStatistiques);
        livLayoutStatistiques->setSpacing(12);
        livLayoutStatistiques->setObjectName("livLayoutStatistiques");
        livLayoutStatistiques->setContentsMargins(2, 12, 2, 2);
        livLayoutKpiStats = new QHBoxLayout();
        livLayoutKpiStats->setSpacing(12);
        livLayoutKpiStats->setObjectName("livLayoutKpiStats");
        livStatDelai = new QFrame(livTabStatistiques);
        livStatDelai->setObjectName("livStatDelai");
        livLs1 = new QVBoxLayout(livStatDelai);
        livLs1->setObjectName("livLs1");
        livStatDelaiValeur = new QLabel(livStatDelai);
        livStatDelaiValeur->setObjectName("livStatDelaiValeur");

        livLs1->addWidget(livStatDelaiValeur);

        livStatDelaiTexte = new QLabel(livStatDelai);
        livStatDelaiTexte->setObjectName("livStatDelaiTexte");

        livLs1->addWidget(livStatDelaiTexte);


        livLayoutKpiStats->addWidget(livStatDelai);

        livStatDuree = new QFrame(livTabStatistiques);
        livStatDuree->setObjectName("livStatDuree");
        livLs2 = new QVBoxLayout(livStatDuree);
        livLs2->setObjectName("livLs2");
        livStatDureeValeur = new QLabel(livStatDuree);
        livStatDureeValeur->setObjectName("livStatDureeValeur");

        livLs2->addWidget(livStatDureeValeur);

        livStatDureeTexte = new QLabel(livStatDuree);
        livStatDureeTexte->setObjectName("livStatDureeTexte");

        livLs2->addWidget(livStatDureeTexte);


        livLayoutKpiStats->addWidget(livStatDuree);

        livStatCible = new QFrame(livTabStatistiques);
        livStatCible->setObjectName("livStatCible");
        livLs3 = new QVBoxLayout(livStatCible);
        livLs3->setObjectName("livLs3");
        livStatCibleValeur = new QLabel(livStatCible);
        livStatCibleValeur->setObjectName("livStatCibleValeur");

        livLs3->addWidget(livStatCibleValeur);

        livStatCibleTexte = new QLabel(livStatCible);
        livStatCibleTexte->setObjectName("livStatCibleTexte");

        livLs3->addWidget(livStatCibleTexte);


        livLayoutKpiStats->addWidget(livStatCible);

        livStatPonctualite = new QFrame(livTabStatistiques);
        livStatPonctualite->setObjectName("livStatPonctualite");
        livLs4 = new QVBoxLayout(livStatPonctualite);
        livLs4->setObjectName("livLs4");
        livStatPonctualiteValeur = new QLabel(livStatPonctualite);
        livStatPonctualiteValeur->setObjectName("livStatPonctualiteValeur");

        livLs4->addWidget(livStatPonctualiteValeur);

        livStatPonctualiteTexte = new QLabel(livStatPonctualite);
        livStatPonctualiteTexte->setObjectName("livStatPonctualiteTexte");

        livLs4->addWidget(livStatPonctualiteTexte);


        livLayoutKpiStats->addWidget(livStatPonctualite);


        livLayoutStatistiques->addLayout(livLayoutKpiStats);

        livLayoutGraphiques = new QHBoxLayout();
        livLayoutGraphiques->setSpacing(12);
        livLayoutGraphiques->setObjectName("livLayoutGraphiques");
        livCardChartStatut = new QFrame(livTabStatistiques);
        livCardChartStatut->setObjectName("livCardChartStatut");
        livLayoutChartStatut = new QVBoxLayout(livCardChartStatut);
        livLayoutChartStatut->setObjectName("livLayoutChartStatut");
        livLayoutChartStatut->setContentsMargins(6, 6, 6, 6);

        livLayoutGraphiques->addWidget(livCardChartStatut);

        livCardChartLivreur = new QFrame(livTabStatistiques);
        livCardChartLivreur->setObjectName("livCardChartLivreur");
        livLayoutChartLivreur = new QVBoxLayout(livCardChartLivreur);
        livLayoutChartLivreur->setObjectName("livLayoutChartLivreur");
        livLayoutChartLivreur->setContentsMargins(6, 6, 6, 6);

        livLayoutGraphiques->addWidget(livCardChartLivreur);

        livLayoutGraphiques->setStretch(0, 2);
        livLayoutGraphiques->setStretch(1, 3);

        livLayoutStatistiques->addLayout(livLayoutGraphiques);

        livLayoutStatistiques->setStretch(1, 1);
        livTabsLivraison->addTab(livTabStatistiques, QString());
        livTabTournee = new QWidget();
        livTabTournee->setObjectName("livTabTournee");
        livLayoutTournee = new QVBoxLayout(livTabTournee);
        livLayoutTournee->setSpacing(10);
        livLayoutTournee->setObjectName("livLayoutTournee");
        livLayoutTournee->setContentsMargins(2, 12, 2, 2);
        livLayoutOutilsTournee = new QHBoxLayout();
        livLayoutOutilsTournee->setSpacing(8);
        livLayoutOutilsTournee->setObjectName("livLayoutOutilsTournee");
        livLt1 = new QLabel(livTabTournee);
        livLt1->setObjectName("livLt1");

        livLayoutOutilsTournee->addWidget(livLt1);

        livComboTourneeLivreur = new QComboBox(livTabTournee);
        livComboTourneeLivreur->setObjectName("livComboTourneeLivreur");
        livComboTourneeLivreur->setMinimumSize(QSize(220, 0));

        livLayoutOutilsTournee->addWidget(livComboTourneeLivreur);

        livLt2 = new QLabel(livTabTournee);
        livLt2->setObjectName("livLt2");

        livLayoutOutilsTournee->addWidget(livLt2);

        livDateTournee = new QDateEdit(livTabTournee);
        livDateTournee->setObjectName("livDateTournee");
        livDateTournee->setCalendarPopup(true);

        livLayoutOutilsTournee->addWidget(livDateTournee);

        livBtnCalculerTournee = new QPushButton(livTabTournee);
        livBtnCalculerTournee->setObjectName("livBtnCalculerTournee");

        livLayoutOutilsTournee->addWidget(livBtnCalculerTournee);

        livBtnOptimiser = new QPushButton(livTabTournee);
        livBtnOptimiser->setObjectName("livBtnOptimiser");

        livLayoutOutilsTournee->addWidget(livBtnOptimiser);

        livBtnEnregistrerItineraire = new QPushButton(livTabTournee);
        livBtnEnregistrerItineraire->setObjectName("livBtnEnregistrerItineraire");

        livLayoutOutilsTournee->addWidget(livBtnEnregistrerItineraire);

        livBtnAlerterClients = new QPushButton(livTabTournee);
        livBtnAlerterClients->setObjectName("livBtnAlerterClients");

        livLayoutOutilsTournee->addWidget(livBtnAlerterClients);

        livSpacerTournee = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        livLayoutOutilsTournee->addItem(livSpacerTournee);


        livLayoutTournee->addLayout(livLayoutOutilsTournee);

        livLabelResumeTournee = new QLabel(livTabTournee);
        livLabelResumeTournee->setObjectName("livLabelResumeTournee");
        livLabelResumeTournee->setTextFormat(Qt::RichText);
        livLabelResumeTournee->setWordWrap(true);

        livLayoutTournee->addWidget(livLabelResumeTournee);

        livLayoutTourneeCentre = new QHBoxLayout();
        livLayoutTourneeCentre->setSpacing(12);
        livLayoutTourneeCentre->setObjectName("livLayoutTourneeCentre");
        livTableTournee = new QTableWidget(livTabTournee);
        livTableTournee->setObjectName("livTableTournee");
        livTableTournee->setAlternatingRowColors(true);
        livTableTournee->setSelectionBehavior(QAbstractItemView::SelectRows);
        livTableTournee->setEditTriggers(QAbstractItemView::NoEditTriggers);
        livTableTournee->setShowGrid(false);
        livTableTournee->verticalHeader()->setVisible(false);

        livLayoutTourneeCentre->addWidget(livTableTournee);

        livCardCarte = new QFrame(livTabTournee);
        livCardCarte->setObjectName("livCardCarte");
        livLayoutCarte = new QVBoxLayout(livCardCarte);
        livLayoutCarte->setObjectName("livLayoutCarte");
        livLayoutCarte->setContentsMargins(0, 0, 0, 0);

        livLayoutTourneeCentre->addWidget(livCardCarte);

        livLayoutTourneeCentre->setStretch(0, 3);
        livLayoutTourneeCentre->setStretch(1, 2);

        livLayoutTournee->addLayout(livLayoutTourneeCentre);

        livLayoutTournee->setStretch(2, 1);
        livTabsLivraison->addTab(livTabTournee, QString());
        livTabTracabilite = new QWidget();
        livTabTracabilite->setObjectName("livTabTracabilite");
        livLayoutTracabilite = new QVBoxLayout(livTabTracabilite);
        livLayoutTracabilite->setSpacing(10);
        livLayoutTracabilite->setObjectName("livLayoutTracabilite");
        livLayoutTracabilite->setContentsMargins(2, 12, 2, 2);
        livLayoutFiltreHistorique = new QHBoxLayout();
        livLayoutFiltreHistorique->setObjectName("livLayoutFiltreHistorique");
        livLineEditHistorique = new QLineEdit(livTabTracabilite);
        livLineEditHistorique->setObjectName("livLineEditHistorique");
        livLineEditHistorique->setClearButtonEnabled(true);

        livLayoutFiltreHistorique->addWidget(livLineEditHistorique);

        livCheckHistoriqueSelection = new QCheckBox(livTabTracabilite);
        livCheckHistoriqueSelection->setObjectName("livCheckHistoriqueSelection");

        livLayoutFiltreHistorique->addWidget(livCheckHistoriqueSelection);

        livBtnActualiserHistorique = new QPushButton(livTabTracabilite);
        livBtnActualiserHistorique->setObjectName("livBtnActualiserHistorique");

        livLayoutFiltreHistorique->addWidget(livBtnActualiserHistorique);

        livLayoutFiltreHistorique->setStretch(0, 1);

        livLayoutTracabilite->addLayout(livLayoutFiltreHistorique);

        livTableHistorique = new QTableView(livTabTracabilite);
        livTableHistorique->setObjectName("livTableHistorique");
        livTableHistorique->setAlternatingRowColors(true);
        livTableHistorique->setSelectionBehavior(QAbstractItemView::SelectRows);
        livTableHistorique->setEditTriggers(QAbstractItemView::NoEditTriggers);
        livTableHistorique->setShowGrid(false);
        livTableHistorique->horizontalHeader()->setStretchLastSection(true);
        livTableHistorique->verticalHeader()->setVisible(false);

        livLayoutTracabilite->addWidget(livTableHistorique);

        livLayoutTracabilite->setStretch(1, 1);
        livTabsLivraison->addTab(livTabTracabilite, QString());

        livLayoutRacine->addWidget(livTabsLivraison);

        livLayoutRacine->setStretch(2, 1);
        stackedWidget->addWidget(pageLivraisons);
        pagePersonnel = new Personnel();
        pagePersonnel->setObjectName("pagePersonnel");
        persLayoutContenu = new QVBoxLayout(pagePersonnel);
        persLayoutContenu->setSpacing(10);
        persLayoutContenu->setObjectName("persLayoutContenu");
        persLayoutContenu->setContentsMargins(16, 16, 16, 16);
        persHero = new QFrame(pagePersonnel);
        persHero->setObjectName("persHero");
        persHero->setMinimumSize(QSize(0, 116));
        persLayoutEntete = new QHBoxLayout(persHero);
        persLayoutEntete->setObjectName("persLayoutEntete");
        persLayoutEntete->setContentsMargins(24, 14, 20, 34);
        persLayoutTitres = new QVBoxLayout();
        persLayoutTitres->setSpacing(0);
        persLayoutTitres->setObjectName("persLayoutTitres");
        persLabelTitre = new QLabel(persHero);
        persLabelTitre->setObjectName("persLabelTitre");

        persLayoutTitres->addWidget(persLabelTitre);

        persLabelSousTitre = new QLabel(persHero);
        persLabelSousTitre->setObjectName("persLabelSousTitre");

        persLayoutTitres->addWidget(persLabelSousTitre);


        persLayoutEntete->addLayout(persLayoutTitres);

        persSpacerEntete = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        persLayoutEntete->addItem(persSpacerEntete);

        persLabelInfo = new QLabel(persHero);
        persLabelInfo->setObjectName("persLabelInfo");

        persLayoutEntete->addWidget(persLabelInfo);


        persLayoutContenu->addWidget(persHero);

        persFrameAlerte = new QFrame(pagePersonnel);
        persFrameAlerte->setObjectName("persFrameAlerte");
        persLayoutAlerte = new QHBoxLayout(persFrameAlerte);
        persLayoutAlerte->setObjectName("persLayoutAlerte");
        persLayoutAlerte->setContentsMargins(10, 10, 10, 10);
        persLabelAlerte = new QLabel(persFrameAlerte);
        persLabelAlerte->setObjectName("persLabelAlerte");
        persLabelAlerte->setTextFormat(Qt::RichText);
        persLabelAlerte->setWordWrap(true);

        persLayoutAlerte->addWidget(persLabelAlerte);


        persLayoutContenu->addWidget(persFrameAlerte);

        persLayoutKpi = new QHBoxLayout();
        persLayoutKpi->setSpacing(12);
        persLayoutKpi->setObjectName("persLayoutKpi");
        persKpiTotal = new QFrame(pagePersonnel);
        persKpiTotal->setObjectName("persKpiTotal");
        persKpiTotalLayout = new QVBoxLayout(persKpiTotal);
        persKpiTotalLayout->setObjectName("persKpiTotalLayout");
        persKpiTotalValeur = new QLabel(persKpiTotal);
        persKpiTotalValeur->setObjectName("persKpiTotalValeur");

        persKpiTotalLayout->addWidget(persKpiTotalValeur);

        persKpiTotalTexte = new QLabel(persKpiTotal);
        persKpiTotalTexte->setObjectName("persKpiTotalTexte");

        persKpiTotalLayout->addWidget(persKpiTotalTexte);


        persLayoutKpi->addWidget(persKpiTotal);

        persKpiActifs = new QFrame(pagePersonnel);
        persKpiActifs->setObjectName("persKpiActifs");
        persKpiActifsLayout = new QVBoxLayout(persKpiActifs);
        persKpiActifsLayout->setObjectName("persKpiActifsLayout");
        persKpiActifsValeur = new QLabel(persKpiActifs);
        persKpiActifsValeur->setObjectName("persKpiActifsValeur");

        persKpiActifsLayout->addWidget(persKpiActifsValeur);

        persKpiActifsTexte = new QLabel(persKpiActifs);
        persKpiActifsTexte->setObjectName("persKpiActifsTexte");

        persKpiActifsLayout->addWidget(persKpiActifsTexte);


        persLayoutKpi->addWidget(persKpiActifs);

        persKpiConge = new QFrame(pagePersonnel);
        persKpiConge->setObjectName("persKpiConge");
        persKpiCongeLayout = new QVBoxLayout(persKpiConge);
        persKpiCongeLayout->setObjectName("persKpiCongeLayout");
        persKpiCongeValeur = new QLabel(persKpiConge);
        persKpiCongeValeur->setObjectName("persKpiCongeValeur");

        persKpiCongeLayout->addWidget(persKpiCongeValeur);

        persKpiCongeTexte = new QLabel(persKpiConge);
        persKpiCongeTexte->setObjectName("persKpiCongeTexte");

        persKpiCongeLayout->addWidget(persKpiCongeTexte);


        persLayoutKpi->addWidget(persKpiConge);

        persKpiLivreurs = new QFrame(pagePersonnel);
        persKpiLivreurs->setObjectName("persKpiLivreurs");
        persKpiLivreursLayout = new QVBoxLayout(persKpiLivreurs);
        persKpiLivreursLayout->setObjectName("persKpiLivreursLayout");
        persKpiLivreursValeur = new QLabel(persKpiLivreurs);
        persKpiLivreursValeur->setObjectName("persKpiLivreursValeur");

        persKpiLivreursLayout->addWidget(persKpiLivreursValeur);

        persKpiLivreursTexte = new QLabel(persKpiLivreurs);
        persKpiLivreursTexte->setObjectName("persKpiLivreursTexte");

        persKpiLivreursLayout->addWidget(persKpiLivreursTexte);


        persLayoutKpi->addWidget(persKpiLivreurs);

        persKpiComptes = new QFrame(pagePersonnel);
        persKpiComptes->setObjectName("persKpiComptes");
        persKpiComptesLayout = new QVBoxLayout(persKpiComptes);
        persKpiComptesLayout->setObjectName("persKpiComptesLayout");
        persKpiComptesValeur = new QLabel(persKpiComptes);
        persKpiComptesValeur->setObjectName("persKpiComptesValeur");

        persKpiComptesLayout->addWidget(persKpiComptesValeur);

        persKpiComptesTexte = new QLabel(persKpiComptes);
        persKpiComptesTexte->setObjectName("persKpiComptesTexte");

        persKpiComptesLayout->addWidget(persKpiComptesTexte);


        persLayoutKpi->addWidget(persKpiComptes);


        persLayoutContenu->addLayout(persLayoutKpi);

        persLayoutRecherche = new QHBoxLayout();
        persLayoutRecherche->setObjectName("persLayoutRecherche");
        persLineEditRecherche = new QLineEdit(pagePersonnel);
        persLineEditRecherche->setObjectName("persLineEditRecherche");

        persLayoutRecherche->addWidget(persLineEditRecherche);

        persComboDepartement = new QComboBox(pagePersonnel);
        persComboDepartement->addItem(QString());
        persComboDepartement->addItem(QString());
        persComboDepartement->addItem(QString());
        persComboDepartement->addItem(QString());
        persComboDepartement->addItem(QString());
        persComboDepartement->addItem(QString());
        persComboDepartement->setObjectName("persComboDepartement");

        persLayoutRecherche->addWidget(persComboDepartement);

        persComboTri = new QComboBox(pagePersonnel);
        persComboTri->addItem(QString());
        persComboTri->addItem(QString());
        persComboTri->setObjectName("persComboTri");

        persLayoutRecherche->addWidget(persComboTri);

        persBtnExporter = new QPushButton(pagePersonnel);
        persBtnExporter->setObjectName("persBtnExporter");

        persLayoutRecherche->addWidget(persBtnExporter);

        persLayoutRecherche->setStretch(0, 3);
        persLayoutRecherche->setStretch(1, 1);
        persLayoutRecherche->setStretch(2, 1);

        persLayoutContenu->addLayout(persLayoutRecherche);

        persLayoutMilieu = new QHBoxLayout();
        persLayoutMilieu->setSpacing(12);
        persLayoutMilieu->setObjectName("persLayoutMilieu");
        persCardListe = new QFrame(pagePersonnel);
        persCardListe->setObjectName("persCardListe");
        persLayoutCardListe = new QVBoxLayout(persCardListe);
        persLayoutCardListe->setSpacing(8);
        persLayoutCardListe->setObjectName("persLayoutCardListe");
        persLayoutCardListe->setContentsMargins(12, 12, 12, 12);
        persLabelTitreListe = new QLabel(persCardListe);
        persLabelTitreListe->setObjectName("persLabelTitreListe");

        persLayoutCardListe->addWidget(persLabelTitreListe);

        persTableEmployes = new QTableView(persCardListe);
        persTableEmployes->setObjectName("persTableEmployes");
        persTableEmployes->setShowGrid(false);
        persTableEmployes->setSelectionBehavior(QAbstractItemView::SelectRows);
        persTableEmployes->setAlternatingRowColors(true);
        persTableEmployes->setEditTriggers(QAbstractItemView::NoEditTriggers);
        persTableEmployes->horizontalHeader()->setStretchLastSection(true);
        persTableEmployes->verticalHeader()->setVisible(false);

        persLayoutCardListe->addWidget(persTableEmployes);

        persLayoutCardListe->setStretch(1, 1);

        persLayoutMilieu->addWidget(persCardListe);

        persCardFiche = new QFrame(pagePersonnel);
        persCardFiche->setObjectName("persCardFiche");
        persLayoutCardFiche = new QVBoxLayout(persCardFiche);
        persLayoutCardFiche->setSpacing(8);
        persLayoutCardFiche->setObjectName("persLayoutCardFiche");
        persLayoutCardFiche->setContentsMargins(12, 12, 12, 12);
        persLabelTitreFiche = new QLabel(persCardFiche);
        persLabelTitreFiche->setObjectName("persLabelTitreFiche");

        persLayoutCardFiche->addWidget(persLabelTitreFiche);

        persGridFiche = new QGridLayout();
        persGridFiche->setObjectName("persGridFiche");
        persGridFiche->setHorizontalSpacing(10);
        persGridFiche->setVerticalSpacing(4);
        persLblNom = new QLabel(persCardFiche);
        persLblNom->setObjectName("persLblNom");

        persGridFiche->addWidget(persLblNom, 0, 0, 1, 1);

        persLblPrenom = new QLabel(persCardFiche);
        persLblPrenom->setObjectName("persLblPrenom");

        persGridFiche->addWidget(persLblPrenom, 0, 1, 1, 1);

        persLineEditNom = new QLineEdit(persCardFiche);
        persLineEditNom->setObjectName("persLineEditNom");

        persGridFiche->addWidget(persLineEditNom, 1, 0, 1, 1);

        persLineEditPrenom = new QLineEdit(persCardFiche);
        persLineEditPrenom->setObjectName("persLineEditPrenom");

        persGridFiche->addWidget(persLineEditPrenom, 1, 1, 1, 1);

        persLblPoste = new QLabel(persCardFiche);
        persLblPoste->setObjectName("persLblPoste");

        persGridFiche->addWidget(persLblPoste, 2, 0, 1, 1);

        persLblDepartement = new QLabel(persCardFiche);
        persLblDepartement->setObjectName("persLblDepartement");

        persGridFiche->addWidget(persLblDepartement, 2, 1, 1, 1);

        persComboPoste = new QComboBox(persCardFiche);
        persComboPoste->addItem(QString());
        persComboPoste->addItem(QString());
        persComboPoste->setObjectName("persComboPoste");

        persGridFiche->addWidget(persComboPoste, 3, 0, 1, 1);

        persComboDepartementFiche = new QComboBox(persCardFiche);
        persComboDepartementFiche->addItem(QString());
        persComboDepartementFiche->addItem(QString());
        persComboDepartementFiche->addItem(QString());
        persComboDepartementFiche->addItem(QString());
        persComboDepartementFiche->addItem(QString());
        persComboDepartementFiche->setObjectName("persComboDepartementFiche");

        persGridFiche->addWidget(persComboDepartementFiche, 3, 1, 1, 1);

        persLblDate = new QLabel(persCardFiche);
        persLblDate->setObjectName("persLblDate");

        persGridFiche->addWidget(persLblDate, 4, 0, 1, 1);

        persLblTel = new QLabel(persCardFiche);
        persLblTel->setObjectName("persLblTel");

        persGridFiche->addWidget(persLblTel, 4, 1, 1, 1);

        persDateEditEmbauche = new QDateEdit(persCardFiche);
        persDateEditEmbauche->setObjectName("persDateEditEmbauche");
        persDateEditEmbauche->setCalendarPopup(true);
        persDateEditEmbauche->setDate(QDate(2026, 10, 3));

        persGridFiche->addWidget(persDateEditEmbauche, 5, 0, 1, 1);

        persLineEditTelephone = new QLineEdit(persCardFiche);
        persLineEditTelephone->setObjectName("persLineEditTelephone");

        persGridFiche->addWidget(persLineEditTelephone, 5, 1, 1, 1);

        persLblShift = new QLabel(persCardFiche);
        persLblShift->setObjectName("persLblShift");

        persGridFiche->addWidget(persLblShift, 6, 0, 1, 1);

        persLblStatut = new QLabel(persCardFiche);
        persLblStatut->setObjectName("persLblStatut");

        persGridFiche->addWidget(persLblStatut, 6, 1, 1, 1);

        persComboShift = new QComboBox(persCardFiche);
        persComboShift->addItem(QString());
        persComboShift->addItem(QString());
        persComboShift->addItem(QString());
        persComboShift->setObjectName("persComboShift");

        persGridFiche->addWidget(persComboShift, 7, 0, 1, 1);

        persComboStatut = new QComboBox(persCardFiche);
        persComboStatut->addItem(QString());
        persComboStatut->addItem(QString());
        persComboStatut->addItem(QString());
        persComboStatut->setObjectName("persComboStatut");

        persGridFiche->addWidget(persComboStatut, 7, 1, 1, 1);

        persLblMail = new QLabel(persCardFiche);
        persLblMail->setObjectName("persLblMail");

        persGridFiche->addWidget(persLblMail, 8, 0, 1, 1);

        persLblZone = new QLabel(persCardFiche);
        persLblZone->setObjectName("persLblZone");

        persGridFiche->addWidget(persLblZone, 8, 1, 1, 1);

        persLineEditMail = new QLineEdit(persCardFiche);
        persLineEditMail->setObjectName("persLineEditMail");

        persGridFiche->addWidget(persLineEditMail, 9, 0, 1, 1);

        persComboZone = new QComboBox(persCardFiche);
        persComboZone->setObjectName("persComboZone");

        persGridFiche->addWidget(persComboZone, 9, 1, 1, 1);

        persLabelCompte = new QLabel(persCardFiche);
        persLabelCompte->setObjectName("persLabelCompte");

        persGridFiche->addWidget(persLabelCompte, 10, 0, 1, 2);

        persLblMotDePasse = new QLabel(persCardFiche);
        persLblMotDePasse->setObjectName("persLblMotDePasse");

        persGridFiche->addWidget(persLblMotDePasse, 11, 0, 1, 1);

        persLblQuestion = new QLabel(persCardFiche);
        persLblQuestion->setObjectName("persLblQuestion");

        persGridFiche->addWidget(persLblQuestion, 11, 1, 1, 1);

        persLineEditMotDePasse = new QLineEdit(persCardFiche);
        persLineEditMotDePasse->setObjectName("persLineEditMotDePasse");
        persLineEditMotDePasse->setEchoMode(QLineEdit::Password);

        persGridFiche->addWidget(persLineEditMotDePasse, 12, 0, 1, 1);

        persComboQuestion = new QComboBox(persCardFiche);
        persComboQuestion->addItem(QString());
        persComboQuestion->addItem(QString());
        persComboQuestion->addItem(QString());
        persComboQuestion->addItem(QString());
        persComboQuestion->addItem(QString());
        persComboQuestion->setObjectName("persComboQuestion");

        persGridFiche->addWidget(persComboQuestion, 12, 1, 1, 1);

        persLblReponse = new QLabel(persCardFiche);
        persLblReponse->setObjectName("persLblReponse");

        persGridFiche->addWidget(persLblReponse, 13, 0, 1, 2);

        persLineEditReponse = new QLineEdit(persCardFiche);
        persLineEditReponse->setObjectName("persLineEditReponse");
        persLineEditReponse->setEchoMode(QLineEdit::Password);

        persGridFiche->addWidget(persLineEditReponse, 14, 0, 1, 2);


        persLayoutCardFiche->addLayout(persGridFiche);

        persLayoutBoutons = new QHBoxLayout();
        persLayoutBoutons->setObjectName("persLayoutBoutons");
        persBtnAjouter = new QPushButton(persCardFiche);
        persBtnAjouter->setObjectName("persBtnAjouter");

        persLayoutBoutons->addWidget(persBtnAjouter);

        persBtnEnregistrer = new QPushButton(persCardFiche);
        persBtnEnregistrer->setObjectName("persBtnEnregistrer");

        persLayoutBoutons->addWidget(persBtnEnregistrer);

        persBtnSupprimer = new QPushButton(persCardFiche);
        persBtnSupprimer->setObjectName("persBtnSupprimer");

        persLayoutBoutons->addWidget(persBtnSupprimer);

        persSpacerBoutons = new QSpacerItem(20, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        persLayoutBoutons->addItem(persSpacerBoutons);


        persLayoutCardFiche->addLayout(persLayoutBoutons);

        persSpacerFiche = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        persLayoutCardFiche->addItem(persSpacerFiche);


        persLayoutMilieu->addWidget(persCardFiche);

        persLayoutMilieu->setStretch(0, 5);
        persLayoutMilieu->setStretch(1, 3);

        persLayoutContenu->addLayout(persLayoutMilieu);

        persLayoutBas = new QHBoxLayout();
        persLayoutBas->setSpacing(12);
        persLayoutBas->setObjectName("persLayoutBas");
        persCardPlanning = new QFrame(pagePersonnel);
        persCardPlanning->setObjectName("persCardPlanning");
        persLayoutCardPlanning = new QVBoxLayout(persCardPlanning);
        persLayoutCardPlanning->setSpacing(8);
        persLayoutCardPlanning->setObjectName("persLayoutCardPlanning");
        persLayoutCardPlanning->setContentsMargins(12, 12, 12, 12);
        persLabelTitrePlanning = new QLabel(persCardPlanning);
        persLabelTitrePlanning->setObjectName("persLabelTitrePlanning");

        persLayoutCardPlanning->addWidget(persLabelTitrePlanning);

        persTablePlanning = new QTableWidget(persCardPlanning);
        if (persTablePlanning->columnCount() < 6)
            persTablePlanning->setColumnCount(6);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        persTablePlanning->setHorizontalHeaderItem(0, __qtablewidgetitem3);
        QTableWidgetItem *__qtablewidgetitem4 = new QTableWidgetItem();
        persTablePlanning->setHorizontalHeaderItem(1, __qtablewidgetitem4);
        QTableWidgetItem *__qtablewidgetitem5 = new QTableWidgetItem();
        persTablePlanning->setHorizontalHeaderItem(2, __qtablewidgetitem5);
        QTableWidgetItem *__qtablewidgetitem6 = new QTableWidgetItem();
        persTablePlanning->setHorizontalHeaderItem(3, __qtablewidgetitem6);
        QTableWidgetItem *__qtablewidgetitem7 = new QTableWidgetItem();
        persTablePlanning->setHorizontalHeaderItem(4, __qtablewidgetitem7);
        QTableWidgetItem *__qtablewidgetitem8 = new QTableWidgetItem();
        persTablePlanning->setHorizontalHeaderItem(5, __qtablewidgetitem8);
        persTablePlanning->setObjectName("persTablePlanning");
        persTablePlanning->setShowGrid(false);
        persTablePlanning->setSelectionBehavior(QAbstractItemView::SelectRows);
        persTablePlanning->setEditTriggers(QAbstractItemView::NoEditTriggers);
        persTablePlanning->horizontalHeader()->setStretchLastSection(true);
        persTablePlanning->verticalHeader()->setVisible(false);

        persLayoutCardPlanning->addWidget(persTablePlanning);

        persLayoutCardPlanning->setStretch(1, 1);

        persLayoutBas->addWidget(persCardPlanning);

        persCardGraphique = new QFrame(pagePersonnel);
        persCardGraphique->setObjectName("persCardGraphique");
        persLayoutCardGraphique = new QVBoxLayout(persCardGraphique);
        persLayoutCardGraphique->setSpacing(8);
        persLayoutCardGraphique->setObjectName("persLayoutCardGraphique");
        persLayoutCardGraphique->setContentsMargins(12, 12, 12, 12);
        persLabelTitreGraphique = new QLabel(persCardGraphique);
        persLabelTitreGraphique->setObjectName("persLabelTitreGraphique");

        persLayoutCardGraphique->addWidget(persLabelTitreGraphique);

        persLayoutGraphique = new QVBoxLayout();
        persLayoutGraphique->setObjectName("persLayoutGraphique");
        persLayoutGraphique->setContentsMargins(0, 0, 0, 0);

        persLayoutCardGraphique->addLayout(persLayoutGraphique);

        persLayoutCardGraphique->setStretch(1, 1);

        persLayoutBas->addWidget(persCardGraphique);

        persLayoutBas->setStretch(0, 5);
        persLayoutBas->setStretch(1, 3);

        persLayoutContenu->addLayout(persLayoutBas);

        persLayoutContenu->setStretch(4, 3);
        persLayoutContenu->setStretch(5, 2);
        stackedWidget->addWidget(pagePersonnel);

        horizontalLayout->addWidget(stackedWidget);

        horizontalLayout->setStretch(1, 1);
        MainWindow->setCentralWidget(centralwidget);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(0);
        livTabsLivraison->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "WaterFlow \342\200\224 Smart Water Factory", nullptr));
        appLogo->setText(QCoreApplication::translate("MainWindow", "\360\237\222\247 WaterFlow", nullptr));
        appSlogan->setText(QCoreApplication::translate("MainWindow", "SMART WATER FACTORY", nullptr));

        const bool __sortingEnabled = listWidget->isSortingEnabled();
        listWidget->setSortingEnabled(false);
        QListWidgetItem *___qlistwidgetitem = listWidget->item(0);
        ___qlistwidgetitem->setText(QCoreApplication::translate("MainWindow", "Tableau de bord", nullptr));
        QListWidgetItem *___qlistwidgetitem1 = listWidget->item(1);
        ___qlistwidgetitem1->setText(QCoreApplication::translate("MainWindow", "Commandes", nullptr));
        QListWidgetItem *___qlistwidgetitem2 = listWidget->item(2);
        ___qlistwidgetitem2->setText(QCoreApplication::translate("MainWindow", "Livraisons", nullptr));
        QListWidgetItem *___qlistwidgetitem3 = listWidget->item(3);
        ___qlistwidgetitem3->setText(QCoreApplication::translate("MainWindow", "Personnel", nullptr));
        listWidget->setSortingEnabled(__sortingEnabled);

        appUtilisateur->setText(QCoreApplication::translate("MainWindow", "Connect\303\251", nullptr));
        dashLabelTitre->setText(QCoreApplication::translate("MainWindow", "Tableau de bord", nullptr));
        dashLabelSousTitre->setText(QCoreApplication::translate("MainWindow", "Vue d'ensemble de l'usine : personnel, commandes et livraisons en temps r\303\251el", nullptr));
        dashLabelHorloge->setText(QCoreApplication::translate("MainWindow", "--", nullptr));
        dashCartePersonnel->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "module", nullptr)));
        dashCartePersonnel->setProperty("accent", QVariant(QCoreApplication::translate("MainWindow", "bleu", nullptr)));
        dashCartePersonnelTitre->setText(QCoreApplication::translate("MainWindow", "Personnel", nullptr));
        dashCartePersonnelTitre->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTitreModule", nullptr)));
        dashCartePersonnelSousTitre->setText(QCoreApplication::translate("MainWindow", "Effectif et disponibilit\303\251 des \303\251quipes", nullptr));
        dashCartePersonnelSousTitre->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashPersEffectifValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashPersEffectifValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashPersEffectifTexte->setText(QCoreApplication::translate("MainWindow", "Effectif", nullptr));
        dashPersEffectifTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashPersActifsValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashPersActifsValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashPersActifsTexte->setText(QCoreApplication::translate("MainWindow", "Actifs", nullptr));
        dashPersActifsTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashPersAbsentsValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashPersAbsentsValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashPersAbsentsTexte->setText(QCoreApplication::translate("MainWindow", "En cong\303\251 / suspendus", nullptr));
        dashPersAbsentsTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashPersLivreursValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashPersLivreursValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashPersLivreursTexte->setText(QCoreApplication::translate("MainWindow", "Livreurs actifs", nullptr));
        dashPersLivreursTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCartePersonnelBouton->setText(QCoreApplication::translate("MainWindow", "Ouvrir Personnel  \342\206\222", nullptr));
        dashCarteCommandes->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "module", nullptr)));
        dashCarteCommandes->setProperty("accent", QVariant(QCoreApplication::translate("MainWindow", "cyan", nullptr)));
        dashCarteCommandesTitre->setText(QCoreApplication::translate("MainWindow", "Commandes", nullptr));
        dashCarteCommandesTitre->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTitreModule", nullptr)));
        dashCarteCommandesSousTitre->setText(QCoreApplication::translate("MainWindow", "Suivi des commandes clients", nullptr));
        dashCarteCommandesSousTitre->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCmdTotalValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashCmdTotalValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashCmdTotalTexte->setText(QCoreApplication::translate("MainWindow", "Commandes", nullptr));
        dashCmdTotalTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCmdAttenteValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashCmdAttenteValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashCmdAttenteTexte->setText(QCoreApplication::translate("MainWindow", "En attente", nullptr));
        dashCmdAttenteTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCmdCaValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashCmdCaValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashCmdCaTexte->setText(QCoreApplication::translate("MainWindow", "Chiffre d'affaires (TND)", nullptr));
        dashCmdCaTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCmdAlertesValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashCmdAlertesValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashCmdAlertesTexte->setText(QCoreApplication::translate("MainWindow", "Quantit\303\251s > 200", nullptr));
        dashCmdAlertesTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCarteCommandesBouton->setText(QCoreApplication::translate("MainWindow", "Ouvrir Commandes  \342\206\222", nullptr));
        dashCarteLivraisons->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "module", nullptr)));
        dashCarteLivraisons->setProperty("accent", QVariant(QCoreApplication::translate("MainWindow", "vert", nullptr)));
        dashCarteLivraisonsTitre->setText(QCoreApplication::translate("MainWindow", "Livraisons", nullptr));
        dashCarteLivraisonsTitre->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTitreModule", nullptr)));
        dashCarteLivraisonsSousTitre->setText(QCoreApplication::translate("MainWindow", "Logistique et tourn\303\251es des livreurs", nullptr));
        dashCarteLivraisonsSousTitre->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashLivTotalValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashLivTotalValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashLivTotalTexte->setText(QCoreApplication::translate("MainWindow", "Livraisons", nullptr));
        dashLivTotalTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashLivActivesValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashLivActivesValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashLivActivesTexte->setText(QCoreApplication::translate("MainWindow", "Planifi\303\251es / en cours", nullptr));
        dashLivActivesTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashLivRetardsValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        dashLivRetardsValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashLivRetardsTexte->setText(QCoreApplication::translate("MainWindow", "En retard", nullptr));
        dashLivRetardsTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashLivPonctualiteValeur->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        dashLivPonctualiteValeur->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashValeur", nullptr)));
        dashLivPonctualiteTexte->setText(QCoreApplication::translate("MainWindow", "Ponctualit\303\251", nullptr));
        dashLivPonctualiteTexte->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTexte", nullptr)));
        dashCarteLivraisonsBouton->setText(QCoreApplication::translate("MainWindow", "Ouvrir Livraisons  \342\206\222", nullptr));
        dashCarteAlertes->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "module", nullptr)));
        dashLabelAlertes->setText(QCoreApplication::translate("MainWindow", "Alertes et activit\303\251", nullptr));
        dashLabelAlertes->setProperty("role", QVariant(QCoreApplication::translate("MainWindow", "dashTitreModule", nullptr)));
        cmdLabelTitre->setText(QCoreApplication::translate("MainWindow", "Gestion des Commandes", nullptr));
        cmdLineEditRecherche->setPlaceholderText(QCoreApplication::translate("MainWindow", "Rechercher (ID, client, produit, adresse)...", nullptr));
        cmdComboFiltreStatut->setItemText(0, QCoreApplication::translate("MainWindow", "Tous les statuts", nullptr));
        cmdComboFiltreStatut->setItemText(1, QCoreApplication::translate("MainWindow", "En attente", nullptr));
        cmdComboFiltreStatut->setItemText(2, QCoreApplication::translate("MainWindow", "En pr\303\251paration", nullptr));
        cmdComboFiltreStatut->setItemText(3, QCoreApplication::translate("MainWindow", "Exp\303\251di\303\251e", nullptr));
        cmdComboFiltreStatut->setItemText(4, QCoreApplication::translate("MainWindow", "Livr\303\251e", nullptr));
        cmdComboFiltreStatut->setItemText(5, QCoreApplication::translate("MainWindow", "Annul\303\251e", nullptr));

        cmdBtnTrierDate->setText(QCoreApplication::translate("MainWindow", "Trier par Date", nullptr));
        cmdGroupDetails->setTitle(QCoreApplication::translate("MainWindow", "D\303\251tails de la commande", nullptr));
        cmdLabelForm0a->setText(QCoreApplication::translate("MainWindow", "ID Commande :", nullptr));
        cmdLineEditId->setPlaceholderText(QCoreApplication::translate("MainWindow", "G\303\251n\303\251r\303\251 automatiquement", nullptr));
        cmdLabelForm0b->setText(QCoreApplication::translate("MainWindow", "Client / Soci\303\251t\303\251 :", nullptr));
        cmdLabelForm1a->setText(QCoreApplication::translate("MainWindow", "Produits :", nullptr));
        cmdLabelForm1b->setText(QCoreApplication::translate("MainWindow", "Quantit\303\251 :", nullptr));
        cmdLabelForm2a->setText(QCoreApplication::translate("MainWindow", "Date commande :", nullptr));
        cmdDateEditCommande->setDisplayFormat(QCoreApplication::translate("MainWindow", "dd/MM/yyyy", nullptr));
        cmdLabelForm2b->setText(QCoreApplication::translate("MainWindow", "Date pr\303\251visionnelle :", nullptr));
        cmdDateEditPrevue->setDisplayFormat(QCoreApplication::translate("MainWindow", "dd/MM/yyyy", nullptr));
        cmdLabelForm3a->setText(QCoreApplication::translate("MainWindow", "Adresse livraison :", nullptr));
        cmdLabelForm3b->setText(QCoreApplication::translate("MainWindow", "Montant (TND) :", nullptr));
        cmdLabelForm4a->setText(QCoreApplication::translate("MainWindow", "Statut :", nullptr));
        cmdComboStatut->setItemText(0, QCoreApplication::translate("MainWindow", "En attente", nullptr));
        cmdComboStatut->setItemText(1, QCoreApplication::translate("MainWindow", "En pr\303\251paration", nullptr));
        cmdComboStatut->setItemText(2, QCoreApplication::translate("MainWindow", "Exp\303\251di\303\251e", nullptr));
        cmdComboStatut->setItemText(3, QCoreApplication::translate("MainWindow", "Livr\303\251e", nullptr));
        cmdComboStatut->setItemText(4, QCoreApplication::translate("MainWindow", "Annul\303\251e", nullptr));

        cmdLabelForm4b->setText(QCoreApplication::translate("MainWindow", "Transporteur :", nullptr));
        cmdLineEditTransporteur->setPlaceholderText(QCoreApplication::translate("MainWindow", "Assign\303\251 depuis le module Livraisons", nullptr));
        cmdBtnAjouter->setText(QCoreApplication::translate("MainWindow", "Ajouter", nullptr));
        cmdBtnModifier->setText(QCoreApplication::translate("MainWindow", "Modifier", nullptr));
        cmdBtnSupprimer->setText(QCoreApplication::translate("MainWindow", "Supprimer", nullptr));
        cmdBtnVider->setText(QCoreApplication::translate("MainWindow", "Vider", nullptr));
        cmdBtnVerifierRetards->setText(QCoreApplication::translate("MainWindow", "V\303\251rifier Retards", nullptr));
        cmdBtnExporterCsv->setText(QCoreApplication::translate("MainWindow", "Exporter CSV", nullptr));
        cmdLabelCaTotal->setText(QString());
        cmdLabelStats->setText(QString());
        cmdLabelAlertes->setText(QCoreApplication::translate("MainWindow", "Alertes", nullptr));
        QTableWidgetItem *___qtablewidgetitem = cmdTableAlertes->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "ID Cmd", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = cmdTableAlertes->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Client", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = cmdTableAlertes->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Alerte", nullptr));
        livLabelTitre->setText(QCoreApplication::translate("MainWindow", "Logistique de livraison", nullptr));
        livLabelSousTitre->setText(QCoreApplication::translate("MainWindow", "Planification, suivi en temps r\303\251el et optimisation des tourn\303\251es", nullptr));
        livLabelHorloge->setText(QCoreApplication::translate("MainWindow", "--", nullptr));
        livLabelAlerteRetard->setText(QCoreApplication::translate("MainWindow", "Alerte", nullptr));
        livBtnVoirRetards->setText(QCoreApplication::translate("MainWindow", "Voir les retards", nullptr));
        livKpiTotalValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        livKpiTotalTexte->setText(QCoreApplication::translate("MainWindow", "Livraisons", nullptr));
        livKpiEnCoursValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        livKpiEnCoursTexte->setText(QCoreApplication::translate("MainWindow", "Planifi\303\251es / en cours", nullptr));
        livKpiRetardValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        livKpiRetardTexte->setText(QCoreApplication::translate("MainWindow", "En retard", nullptr));
        livKpiLivreesValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        livKpiLivreesTexte->setText(QCoreApplication::translate("MainWindow", "Livr\303\251es", nullptr));
        livKpiPonctualiteValeur->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        livKpiPonctualiteTexte->setText(QCoreApplication::translate("MainWindow", "Ponctualit\303\251", nullptr));
        livLineEditRecherche->setPlaceholderText(QCoreApplication::translate("MainWindow", "Rechercher : livreur, client, zone, v\303\251hicule, n\302\260\342\200\246", nullptr));
        livComboFiltreStatut->setItemText(0, QCoreApplication::translate("MainWindow", "Tous les statuts", nullptr));
        livComboFiltreStatut->setItemText(1, QCoreApplication::translate("MainWindow", "Planifi\303\251e", nullptr));
        livComboFiltreStatut->setItemText(2, QCoreApplication::translate("MainWindow", "En cours", nullptr));
        livComboFiltreStatut->setItemText(3, QCoreApplication::translate("MainWindow", "Livr\303\251e", nullptr));
        livComboFiltreStatut->setItemText(4, QCoreApplication::translate("MainWindow", "Retard\303\251e", nullptr));
        livComboFiltreStatut->setItemText(5, QCoreApplication::translate("MainWindow", "\303\211chou\303\251e", nullptr));

#if QT_CONFIG(tooltip)
        livComboFiltreStatut->setToolTip(QCoreApplication::translate("MainWindow", "Filtrer par statut", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        livComboFiltreZone->setToolTip(QCoreApplication::translate("MainWindow", "Filtrer par zone g\303\251ographique", nullptr));
#endif // QT_CONFIG(tooltip)
        livComboTri->setItemText(0, QCoreApplication::translate("MainWindow", "Tri : n\302\260 de livraison", nullptr));
        livComboTri->setItemText(1, QCoreApplication::translate("MainWindow", "Tri : d\303\251part (plus r\303\251cent)", nullptr));
        livComboTri->setItemText(2, QCoreApplication::translate("MainWindow", "Tri : d\303\251part (plus ancien)", nullptr));
        livComboTri->setItemText(3, QCoreApplication::translate("MainWindow", "Tri : statut (urgences d'abord)", nullptr));
        livComboTri->setItemText(4, QCoreApplication::translate("MainWindow", "Tri : livreur", nullptr));

#if QT_CONFIG(tooltip)
        livComboTri->setToolTip(QCoreApplication::translate("MainWindow", "Trier la liste", nullptr));
#endif // QT_CONFIG(tooltip)
        livBtnExporterListe->setText(QCoreApplication::translate("MainWindow", "Exporter la liste (PDF)", nullptr));
#if QT_CONFIG(tooltip)
        livBtnExporterListe->setToolTip(QCoreApplication::translate("MainWindow", "Exporte les livraisons affich\303\251es (filtres appliqu\303\251s)", nullptr));
#endif // QT_CONFIG(tooltip)
        livGroupDetails->setTitle(QCoreApplication::translate("MainWindow", "Nouvelle livraison", nullptr));
        livL1->setText(QCoreApplication::translate("MainWindow", "Commande *", nullptr));
#if QT_CONFIG(tooltip)
        livComboCommande->setToolTip(QCoreApplication::translate("MainWindow", "Commandes \303\240 livrer (module Commandes)", nullptr));
#endif // QT_CONFIG(tooltip)
        livL2->setText(QCoreApplication::translate("MainWindow", "Livreur *", nullptr));
#if QT_CONFIG(tooltip)
        livComboChauffeur->setToolTip(QCoreApplication::translate("MainWindow", "Employ\303\251s actifs au poste \302\253 Livreur \302\273 (module Personnel)", nullptr));
#endif // QT_CONFIG(tooltip)
        livL3->setText(QCoreApplication::translate("MainWindow", "V\303\251hicule *", nullptr));
        livLineEditVehicule->setPlaceholderText(QCoreApplication::translate("MainWindow", "123 TUN 4567", nullptr));
#if QT_CONFIG(tooltip)
        livLineEditVehicule->setToolTip(QCoreApplication::translate("MainWindow", "Immatriculation tunisienne : 123 TUN 4567 ou RS 123456", nullptr));
#endif // QT_CONFIG(tooltip)
        livL4->setText(QCoreApplication::translate("MainWindow", "Zone", nullptr));
        livL5->setText(QCoreApplication::translate("MainWindow", "D\303\251part *", nullptr));
        livLineEditDepart->setPlaceholderText(QCoreApplication::translate("MainWindow", "Adresse de d\303\251part", nullptr));
        livL6->setText(QCoreApplication::translate("MainWindow", "Arriv\303\251e *", nullptr));
        livLineEditArrivee->setPlaceholderText(QCoreApplication::translate("MainWindow", "Adresse de livraison (propos\303\251e depuis la commande)", nullptr));
        livL7->setText(QCoreApplication::translate("MainWindow", "D\303\251part pr\303\251vu", nullptr));
        livDateTimeEditDepart->setDisplayFormat(QCoreApplication::translate("MainWindow", "dd/MM/yyyy HH:mm", nullptr));
        livL8->setText(QCoreApplication::translate("MainWindow", "Arriv\303\251e pr\303\251vue", nullptr));
        livDateTimeEditArrivee->setDisplayFormat(QCoreApplication::translate("MainWindow", "dd/MM/yyyy HH:mm", nullptr));
        livL9->setText(QCoreApplication::translate("MainWindow", "Statut", nullptr));
        livComboStatut->setItemText(0, QCoreApplication::translate("MainWindow", "Planifi\303\251e", nullptr));
        livComboStatut->setItemText(1, QCoreApplication::translate("MainWindow", "En cours", nullptr));
        livComboStatut->setItemText(2, QCoreApplication::translate("MainWindow", "Livr\303\251e", nullptr));
        livComboStatut->setItemText(3, QCoreApplication::translate("MainWindow", "Retard\303\251e", nullptr));
        livComboStatut->setItemText(4, QCoreApplication::translate("MainWindow", "\303\211chou\303\251e", nullptr));

        livLabelEstimation->setText(QString());
        livLabelAide->setText(QCoreApplication::translate("MainWindow", "* champs obligatoires. La commande li\303\251e suit automatiquement le statut de sa livraison.", nullptr));
        livBtnNouveau->setText(QCoreApplication::translate("MainWindow", "Nouveau", nullptr));
#if QT_CONFIG(tooltip)
        livBtnNouveau->setToolTip(QCoreApplication::translate("MainWindow", "Vider le formulaire pour planifier une nouvelle livraison", nullptr));
#endif // QT_CONFIG(tooltip)
        livBtnAjouter->setText(QCoreApplication::translate("MainWindow", "Planifier", nullptr));
        livBtnModifier->setText(QCoreApplication::translate("MainWindow", "Enregistrer", nullptr));
        livBtnSupprimer->setText(QCoreApplication::translate("MainWindow", "Supprimer", nullptr));
        livBtnPdf->setText(QCoreApplication::translate("MainWindow", "Bordereau de livraison (PDF)", nullptr));
        livTabsLivraison->setTabText(livTabsLivraison->indexOf(livTabPlanification), QCoreApplication::translate("MainWindow", "Planification", nullptr));
        livStatDelaiValeur->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        livStatDelaiTexte->setText(QCoreApplication::translate("MainWindow", "D\303\251lai moyen commande \342\206\222 livraison", nullptr));
        livStatDureeValeur->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        livStatDureeTexte->setText(QCoreApplication::translate("MainWindow", "Dur\303\251e moyenne d\303\251part \342\206\222 client", nullptr));
        livStatCibleValeur->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        livStatCibleTexte->setText(QCoreApplication::translate("MainWindow", "Livr\303\251es en moins de 48 h", nullptr));
        livStatPonctualiteValeur->setText(QCoreApplication::translate("MainWindow", "\342\200\224", nullptr));
        livStatPonctualiteTexte->setText(QCoreApplication::translate("MainWindow", "Livr\303\251es \303\240 l'heure pr\303\251vue", nullptr));
        livTabsLivraison->setTabText(livTabsLivraison->indexOf(livTabStatistiques), QCoreApplication::translate("MainWindow", "Statistiques", nullptr));
        livLt1->setText(QCoreApplication::translate("MainWindow", "Livreur", nullptr));
        livLt2->setText(QCoreApplication::translate("MainWindow", "Jour", nullptr));
        livDateTournee->setDisplayFormat(QCoreApplication::translate("MainWindow", "dd/MM/yyyy", nullptr));
        livBtnCalculerTournee->setText(QCoreApplication::translate("MainWindow", "Calculer la tourn\303\251e", nullptr));
        livBtnOptimiser->setText(QCoreApplication::translate("MainWindow", "Optimiser l'itin\303\251raire", nullptr));
#if QT_CONFIG(tooltip)
        livBtnOptimiser->setToolTip(QCoreApplication::translate("MainWindow", "Ordre de passage le plus court depuis le d\303\251p\303\264t", nullptr));
#endif // QT_CONFIG(tooltip)
        livBtnEnregistrerItineraire->setText(QCoreApplication::translate("MainWindow", "Valider la tourn\303\251e", nullptr));
        livBtnAlerterClients->setText(QCoreApplication::translate("MainWindow", "Alerter les clients en retard", nullptr));
        livLabelResumeTournee->setText(QCoreApplication::translate("MainWindow", "S\303\251lectionnez un livreur et un jour.", nullptr));
        livTabsLivraison->setTabText(livTabsLivraison->indexOf(livTabTournee), QCoreApplication::translate("MainWindow", "Tourn\303\251es && ETA", nullptr));
        livLineEditHistorique->setPlaceholderText(QCoreApplication::translate("MainWindow", "Rechercher dans l'historique : action, utilisateur, n\302\260 de livraison\342\200\246", nullptr));
        livCheckHistoriqueSelection->setText(QCoreApplication::translate("MainWindow", "Livraison s\303\251lectionn\303\251e uniquement", nullptr));
        livBtnActualiserHistorique->setText(QCoreApplication::translate("MainWindow", "Actualiser", nullptr));
        livTabsLivraison->setTabText(livTabsLivraison->indexOf(livTabTracabilite), QCoreApplication::translate("MainWindow", "Tra\303\247abilit\303\251", nullptr));
        persLabelTitre->setText(QCoreApplication::translate("MainWindow", "Gestion du personnel", nullptr));
        persLabelSousTitre->setText(QCoreApplication::translate("MainWindow", "\303\211quipes, comptes d'acc\303\250s s\303\251curis\303\251s et planning des shifts", nullptr));
        persLabelInfo->setText(QCoreApplication::translate("MainWindow", "Responsable RH \302\267 0 employ\303\251", nullptr));
        persLabelAlerte->setText(QCoreApplication::translate("MainWindow", "<b>Alertes assiduit\303\251 :</b> aucune alerte pour le moment. Les employ\303\251s d\303\251passant le seuil d'absences configur\303\251 appara\303\256tront ici.", nullptr));
        persKpiTotalValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        persKpiTotalTexte->setText(QCoreApplication::translate("MainWindow", "Employ\303\251s", nullptr));
        persKpiActifsValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        persKpiActifsTexte->setText(QCoreApplication::translate("MainWindow", "Actifs", nullptr));
        persKpiCongeValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        persKpiCongeTexte->setText(QCoreApplication::translate("MainWindow", "En cong\303\251 / suspendus", nullptr));
        persKpiLivreursValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        persKpiLivreursTexte->setText(QCoreApplication::translate("MainWindow", "Livreurs (attribution auto)", nullptr));
        persKpiComptesValeur->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        persKpiComptesTexte->setText(QCoreApplication::translate("MainWindow", "Comptes de connexion", nullptr));
        persLineEditRecherche->setPlaceholderText(QCoreApplication::translate("MainWindow", "Rechercher un employ\303\251 (nom, pr\303\251nom)\342\200\246", nullptr));
        persComboDepartement->setItemText(0, QCoreApplication::translate("MainWindow", "Tous les d\303\251partements", nullptr));
        persComboDepartement->setItemText(1, QCoreApplication::translate("MainWindow", "Personnel", nullptr));
        persComboDepartement->setItemText(2, QCoreApplication::translate("MainWindow", "\303\211quipements", nullptr));
        persComboDepartement->setItemText(3, QCoreApplication::translate("MainWindow", "Production & stocks", nullptr));
        persComboDepartement->setItemText(4, QCoreApplication::translate("MainWindow", "Commandes", nullptr));
        persComboDepartement->setItemText(5, QCoreApplication::translate("MainWindow", "Livraisons", nullptr));

        persComboTri->setItemText(0, QCoreApplication::translate("MainWindow", "Trier par nom (A \342\206\222 Z)", nullptr));
        persComboTri->setItemText(1, QCoreApplication::translate("MainWindow", "Trier par nom (Z \342\206\222 A)", nullptr));

        persBtnExporter->setText(QCoreApplication::translate("MainWindow", "Attestation de pr\303\251sence (PDF)", nullptr));
        persLabelTitreListe->setText(QCoreApplication::translate("MainWindow", "Liste des employ\303\251s", nullptr));
        persLabelTitreFiche->setText(QCoreApplication::translate("MainWindow", "Fiche employ\303\251 \342\200\224 Modifier", nullptr));
        persLblNom->setText(QCoreApplication::translate("MainWindow", "Nom", nullptr));
        persLblNom->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLblPrenom->setText(QCoreApplication::translate("MainWindow", "Pr\303\251nom", nullptr));
        persLblPrenom->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLineEditNom->setText(QString());
        persLineEditPrenom->setText(QString());
        persLblPoste->setText(QCoreApplication::translate("MainWindow", "Poste", nullptr));
        persLblPoste->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLblDepartement->setText(QCoreApplication::translate("MainWindow", "D\303\251partement", nullptr));
        persLblDepartement->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persComboPoste->setItemText(0, QCoreApplication::translate("MainWindow", "Technicien", nullptr));
        persComboPoste->setItemText(1, QCoreApplication::translate("MainWindow", "Livreur", nullptr));

        persComboDepartementFiche->setItemText(0, QCoreApplication::translate("MainWindow", "Personnel", nullptr));
        persComboDepartementFiche->setItemText(1, QCoreApplication::translate("MainWindow", "\303\211quipements", nullptr));
        persComboDepartementFiche->setItemText(2, QCoreApplication::translate("MainWindow", "Production & stocks", nullptr));
        persComboDepartementFiche->setItemText(3, QCoreApplication::translate("MainWindow", "Commandes", nullptr));
        persComboDepartementFiche->setItemText(4, QCoreApplication::translate("MainWindow", "Livraisons", nullptr));

        persLblDate->setText(QCoreApplication::translate("MainWindow", "Date d'embauche", nullptr));
        persLblDate->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLblTel->setText(QCoreApplication::translate("MainWindow", "T\303\251l\303\251phone", nullptr));
        persLblTel->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persDateEditEmbauche->setDisplayFormat(QCoreApplication::translate("MainWindow", "dd/MM/yyyy", nullptr));
        persLineEditTelephone->setText(QString());
        persLblShift->setText(QCoreApplication::translate("MainWindow", "Shift assign\303\251", nullptr));
        persLblShift->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLblStatut->setText(QCoreApplication::translate("MainWindow", "Statut", nullptr));
        persLblStatut->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persComboShift->setItemText(0, QCoreApplication::translate("MainWindow", "Matin", nullptr));
        persComboShift->setItemText(1, QCoreApplication::translate("MainWindow", "Apr\303\250s-midi", nullptr));
        persComboShift->setItemText(2, QCoreApplication::translate("MainWindow", "Nuit", nullptr));

        persComboStatut->setItemText(0, QCoreApplication::translate("MainWindow", "Actif", nullptr));
        persComboStatut->setItemText(1, QCoreApplication::translate("MainWindow", "En cong\303\251", nullptr));
        persComboStatut->setItemText(2, QCoreApplication::translate("MainWindow", "Suspendu", nullptr));

        persLblMail->setText(QCoreApplication::translate("MainWindow", "E-mail (identifiant de connexion)", nullptr));
        persLblMail->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLblZone->setText(QCoreApplication::translate("MainWindow", "Zone de travail (livreur)", nullptr));
        persLblZone->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLineEditMail->setPlaceholderText(QCoreApplication::translate("MainWindow", "prenom.nom@societe.com", nullptr));
        persLabelCompte->setText(QCoreApplication::translate("MainWindow", "Compte de connexion", nullptr));
        persLblMotDePasse->setText(QCoreApplication::translate("MainWindow", "Mot de passe", nullptr));
        persLblMotDePasse->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLblQuestion->setText(QCoreApplication::translate("MainWindow", "Question de s\303\251curit\303\251", nullptr));
        persLblQuestion->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLineEditMotDePasse->setPlaceholderText(QCoreApplication::translate("MainWindow", "6 caract\303\250res minimum", nullptr));
        persComboQuestion->setItemText(0, QCoreApplication::translate("MainWindow", "Quel est le nom de votre premier animal de compagnie ?", nullptr));
        persComboQuestion->setItemText(1, QCoreApplication::translate("MainWindow", "Quelle est votre ville de naissance ?", nullptr));
        persComboQuestion->setItemText(2, QCoreApplication::translate("MainWindow", "Quel est le pr\303\251nom de votre meilleur ami d'enfance ?", nullptr));
        persComboQuestion->setItemText(3, QCoreApplication::translate("MainWindow", "Quel est le nom de votre \303\251cole primaire ?", nullptr));
        persComboQuestion->setItemText(4, QCoreApplication::translate("MainWindow", "Quel est votre plat pr\303\251f\303\251r\303\251 ?", nullptr));

        persLblReponse->setText(QCoreApplication::translate("MainWindow", "R\303\251ponse \303\240 la question de s\303\251curit\303\251", nullptr));
        persLblReponse->setStyleSheet(QCoreApplication::translate("MainWindow", "color:#5B6B7B; font-size:8pt;", nullptr));
        persLineEditReponse->setPlaceholderText(QCoreApplication::translate("MainWindow", "R\303\251ponse (non sensible \303\240 la casse)", nullptr));
        persBtnAjouter->setText(QCoreApplication::translate("MainWindow", "Ajouter", nullptr));
        persBtnEnregistrer->setText(QCoreApplication::translate("MainWindow", "Enregistrer", nullptr));
        persBtnSupprimer->setText(QCoreApplication::translate("MainWindow", "Supprimer", nullptr));
        persLabelTitrePlanning->setText(QCoreApplication::translate("MainWindow", "Planning par shift \342\200\224 semaine 40", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = persTablePlanning->horizontalHeaderItem(0);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "Employ\303\251", nullptr));
        QTableWidgetItem *___qtablewidgetitem4 = persTablePlanning->horizontalHeaderItem(1);
        ___qtablewidgetitem4->setText(QCoreApplication::translate("MainWindow", "Lun", nullptr));
        QTableWidgetItem *___qtablewidgetitem5 = persTablePlanning->horizontalHeaderItem(2);
        ___qtablewidgetitem5->setText(QCoreApplication::translate("MainWindow", "Mar", nullptr));
        QTableWidgetItem *___qtablewidgetitem6 = persTablePlanning->horizontalHeaderItem(3);
        ___qtablewidgetitem6->setText(QCoreApplication::translate("MainWindow", "Mer", nullptr));
        QTableWidgetItem *___qtablewidgetitem7 = persTablePlanning->horizontalHeaderItem(4);
        ___qtablewidgetitem7->setText(QCoreApplication::translate("MainWindow", "Jeu", nullptr));
        QTableWidgetItem *___qtablewidgetitem8 = persTablePlanning->horizontalHeaderItem(5);
        ___qtablewidgetitem8->setText(QCoreApplication::translate("MainWindow", "Ven", nullptr));
        persLabelTitreGraphique->setText(QCoreApplication::translate("MainWindow", "Effectif par d\303\251partement", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
