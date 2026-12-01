#pragma once
#include <QtWidgets>
#include <QtSql>
#include "equipement.h"
#include "ui_mainwindow.h"
class ParcWidget;
class EtatsChart;
// Vue/Contrôleur : AUCUNE requête SQL dans cette classe.
class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private:
    Ui::MainWindow *ui;
    QTableView *table = nullptr;
    QSqlQueryModel *source = nullptr;
    QSortFilterProxyModel *proxy = nullptr;
    QLineEdit *search = nullptr;
    QComboBox *filter = nullptr;
    QLabel *stats[4]{};
    QLabel *analysis = nullptr;
    QLabel *status = nullptr;
    QMap<QString, QWidget*> inputs;
    int editingId = -1;
    ParcWidget *parc = nullptr;
    EtatsChart *graphique = nullptr;
    QLabel *bandeau = nullptr;
    QVector<QPushButton*> navigation;
    void actualiserParc(); // tuiles, graphique et bandeau d'alerte
    void construireInterface();
    QWidget *pageTableauDeBord();
    QWidget *pageRegistre();
    QWidget *pageAnalyse();
    QWidget *formulaire();
    void afficher();
    void statistiques();
    void selectionner();
    void ajouterModifier();
    void supprimer();
    void vider();
    void pdf();
    void evenement();
    void naviguer(int page);
    QVariant valeur(const QString &champ) const;
    void affecter(const QString &champ, const QVariant &valeur);
    void message(const QString &msg, bool erreur = false);
};
