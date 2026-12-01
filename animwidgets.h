#pragma once
#include <QColor>
#include <QDate>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QWidget>

class QLabel;
class QTimer;
class QVariantAnimation;

// Fait défiler un compteur de sa valeur actuelle jusqu'à « cible »
void animerCompteur(QLabel *label, int cible);

// Fondu d'apparition
void fondu(QWidget *w, int duree);

// Parc des équipements : une tuile par machine.
// Rotor : tourne vite (en service), lentement (en maintenance), à l'arrêt sinon ;
// halo clignotant en cas de panne.
// Anneau : temps restant avant la prochaine maintenance.
class ParcWidget : public QWidget {
    Q_OBJECT
public:
    struct Machine {
        int id = 0;
        QString nom, etat;
        int frequence = 30; // jours entre deux maintenances
        QDate derniere;
        bool operator==(const Machine &o) const {
            return id == o.id && nom == o.nom && etat == o.etat &&
                   frequence == o.frequence && derniere == o.derniere;
        }
    };

    explicit ParcWidget(QWidget *parent = nullptr);
    void setMachines(const QVector<Machine> &machines);
    static QColor couleurEtat(const QString &etat);

protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;
    void showEvent(QShowEvent *) override;
    void hideEvent(QHideEvent *) override;

private:
    int colonnes() const;
    void ajusterHauteur();
    void dessinerTuile(QPainter &p, const QRectF &r, const Machine &m, double angle);

    QVector<Machine> m_machines;
    QVector<double> m_angles;
    double m_pulse = 0;
    double m_apparition = 1.0; // 0 -> 1 : remplissage des anneaux
    QTimer *m_timer;
    QVariantAnimation *m_anim;
};

// Histogramme animé : nombre d'équipements par état
class EtatsChart : public QWidget {
    Q_OBJECT
public:
    explicit EtatsChart(QWidget *parent = nullptr);
    void setData(const QStringList &etats, const QVector<int> &nombres);
    QSize minimumSizeHint() const override { return {320, 150}; }

protected:
    void paintEvent(QPaintEvent *) override;

private:
    QStringList m_etats;
    QVector<int> m_nombres;
    double m_progress = 1.0;
    QVariantAnimation *m_anim;
};
