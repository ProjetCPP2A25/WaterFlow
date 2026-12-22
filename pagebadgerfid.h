#pragma once
#include <QWidget>
#include "badgerfid.h"

class ArduinoRfid;
class QComboBox;
class QPushButton;
class QLabel;
class QLineEdit;
class QTableView;
class QFrame;
class QTimer;

// Onglet « Badge RFID » de la page Livraisons (vue + contrôleur, AUCUNE requête SQL ici).
//
//   Arduino + RC522 --(USB, "UID:...")--> ArduinoRfid --> BadgeRfid::scanner() (Oracle)
//        ^                                                        |
//        +------------- "OK|nom|DISPONIBLE" (LED, LCD) <-----------+   + affichage dans Qt
class PageBadgeRfid : public QWidget
{
    Q_OBJECT
public:
    explicit PageBadgeRfid(QWidget *parent = nullptr);
    void actualiser();                         // listes « disponibles » + journal + livreurs

signals:
    void livreurBadge(const ResultatBadge &r); // pour la page Livraisons (notification)

private slots:
    void carteLue(const QString &uid);
    void connecterOuDeconnecter();
    void rafraichirPorts();
    void etatArduino(bool connecte, const QString &message);
    void associerCarte();
    void simuler();

private:
    void afficherResultat(const ResultatBadge &r);
    void remplirLivreurs();

    ArduinoRfid *arduino = nullptr;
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
