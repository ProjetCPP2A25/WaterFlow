#include "animwidgets.h"

#include <QGraphicsOpacityEffect>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include <QTimer>
#include <QVariantAnimation>
#include <cmath>

namespace {
constexpr int kTuileMin = 162;
constexpr int kTuileH = 176;
constexpr int kEspace = 12;
}

void animerCompteur(QLabel *label, int cible) {
    if (!label || label->property("cible").toInt() == cible)
        return;
    label->setProperty("cible", cible);
    // une seule animation par compteur
    auto *anim = label->findChild<QVariantAnimation *>();
    if (!anim) {
        anim = new QVariantAnimation(label);
        anim->setDuration(800);
        anim->setEasingCurve(QEasingCurve::OutCubic);
        QObject::connect(anim, &QVariantAnimation::valueChanged, label,
                         [label](const QVariant &v) { label->setText(QString::number(v.toInt())); });
    }
    anim->stop();
    anim->setStartValue(label->text().toInt());
    anim->setEndValue(cible);
    anim->start();
}

void fondu(QWidget *w, int duree) {
    auto *effet = new QGraphicsOpacityEffect(w);
    effet->setOpacity(0);
    w->setGraphicsEffect(effet);
    auto *anim = new QPropertyAnimation(effet, "opacity", effet);
    anim->setDuration(duree);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    // l'effet est retiré à la fin pour ne pas ralentir les animations
    QObject::connect(anim, &QPropertyAnimation::finished, w, [w, effet] {
        if (w->graphicsEffect() == effet)
            w->setGraphicsEffect(nullptr);
    });
    anim->start();
}

// ===========================================================================
//  ParcWidget
// ===========================================================================
ParcWidget::ParcWidget(QWidget *parent) : QWidget(parent) {
    m_timer = new QTimer(this);
    m_timer->setInterval(33); // ~30 images/s, seulement quand la page est visible
    connect(m_timer, &QTimer::timeout, this, [this] {
        for (int i = 0; i < m_machines.size(); ++i) {
            const QString &e = m_machines[i].etat;
            const double vitesse = e == "En service" ? 6.0 : e == "En maintenance" ? 1.2 : 0.0;
            m_angles[i] = std::fmod(m_angles[i] + vitesse, 360.0);
        }
        m_pulse = std::fmod(m_pulse + 0.12, 6.283185307179586);
        update();
    });

    m_anim = new QVariantAnimation(this);
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(1.0);
    m_anim->setDuration(1100);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_anim, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        m_apparition = v.toDouble();
        update();
    });
    ajusterHauteur();
}

QColor ParcWidget::couleurEtat(const QString &etat) {
    if (etat == "En service")     return QColor("#27AE60");
    if (etat == "En maintenance") return QColor("#F39C12");
    if (etat == "En panne")       return QColor("#E74C3C");
    return QColor("#8CA0B3"); // Hors service
}

void ParcWidget::setMachines(const QVector<Machine> &machines) {
    if (machines == m_machines)
        return;
    m_machines = machines;
    m_angles.resize(machines.size());
    ajusterHauteur();
    m_anim->stop();
    m_anim->start();
    update();
}

int ParcWidget::colonnes() const {
    return qMax(1, (width() + kEspace) / (kTuileMin + kEspace));
}

void ParcWidget::ajusterHauteur() {
    const int cols = colonnes();
    const int lignes = qMax(1, int((m_machines.size() + cols - 1) / cols));
    setMinimumHeight(lignes * kTuileH + (lignes - 1) * kEspace);
}

void ParcWidget::resizeEvent(QResizeEvent *) { ajusterHauteur(); }
void ParcWidget::showEvent(QShowEvent *) { m_timer->start(); }
void ParcWidget::hideEvent(QHideEvent *) { m_timer->stop(); }

void ParcWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    if (m_machines.isEmpty()) {
        p.setPen(QColor("#71889C"));
        p.drawText(rect(), Qt::AlignCenter,
                   "Aucun équipement pour le moment. Ajoutez-en dans « Registre & CRUD ».");
        return;
    }

    const int cols = colonnes();
    const double w = (width() - (cols - 1) * kEspace) / double(cols);
    for (int i = 0; i < m_machines.size(); ++i) {
        const QRectF r((i % cols) * (w + kEspace), (i / cols) * (kTuileH + kEspace), w, kTuileH);
        dessinerTuile(p, r.adjusted(1, 1, -1, -1), m_machines[i], m_angles[i]);
    }
}

void ParcWidget::dessinerTuile(QPainter &p, const QRectF &r, const Machine &m, double angle) {
    const QColor couleur = couleurEtat(m.etat);
    const bool panne = m.etat == "En panne";

    p.setPen(QPen(panne ? couleur : QColor("#DEEAF3"), panne ? 1.6 : 1));
    p.setBrush(Qt::white);
    p.drawRoundedRect(r, 13, 13);

    const QPointF centre(r.center().x(), r.top() + 55);

    if (panne) { // halo clignotant
        QColor halo = couleur;
        halo.setAlpha(int(35 + 35 * std::sin(m_pulse * 1.6)));
        p.setPen(Qt::NoPen);
        p.setBrush(halo);
        p.drawEllipse(centre, 47, 47);
    }

    // anneau : part du délai restant avant la prochaine maintenance
    const bool dateValide = m.derniere.isValid();
    const int jours = dateValide
        ? int(QDate::currentDate().daysTo(m.derniere.addDays(m.frequence))) : 0;
    const double reste = dateValide ? qBound(0.0, double(jours) / qMax(1, m.frequence), 1.0) : 0.0;
    const QColor couleurAnneau = jours < 0 ? QColor("#E74C3C")
                               : jours <= 7 ? QColor("#F39C12") : QColor("#00B4D8");

    const QRectF anneau(centre.x() - 40, centre.y() - 40, 80, 80);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(jours < 0 ? QColor("#F9D5D2") : QColor("#E6EFF5"), 6));
    p.drawEllipse(anneau);
    p.setPen(QPen(couleurAnneau, 6, Qt::SolidLine, Qt::RoundCap));
    if (reste > 0)
        p.drawArc(anneau, 90 * 16, int(-360 * 16 * reste * m_apparition));

    // rotor
    p.save();
    p.translate(centre);
    p.rotate(angle);
    p.setPen(Qt::NoPen);
    p.setBrush(couleur);
    for (int k = 0; k < 3; ++k) {
        QPainterPath pale;
        pale.moveTo(0, 0);
        pale.cubicTo(6, -10, 22, -26, 8, -29);
        pale.cubicTo(-8, -29, -9, -12, 0, 0);
        p.drawPath(pale);
        p.rotate(120);
    }
    p.setBrush(Qt::white);
    p.drawEllipse(QPointF(0, 0), 8, 8);
    p.setBrush(QColor("#0A3158"));
    p.drawEllipse(QPointF(0, 0), 3.5, 3.5);
    p.restore();

    const QFont base = font();
    QFont gras = base;
    gras.setBold(true);
    const double largeur = r.width() - 16;

    p.setFont(gras);
    p.setPen(QColor("#0A3158"));
    p.drawText(QRectF(r.left() + 8, r.top() + 105, largeur, 20), Qt::AlignCenter,
               QFontMetrics(gras).elidedText(m.nom, Qt::ElideRight, int(largeur)));

    // pastille d'état
    const double pw = QFontMetrics(gras).horizontalAdvance(m.etat) + 20;
    const QRectF pastille(r.center().x() - pw / 2, r.top() + 128, pw, 20);
    p.setPen(Qt::NoPen);
    p.setBrush(couleur);
    p.drawRoundedRect(pastille, 10, 10);
    p.setPen(Qt::white);
    p.drawText(pastille, Qt::AlignCenter, m.etat);

    QString echeance;
    if (!dateValide)      echeance = "Date de maintenance inconnue";
    else if (jours < 0)   echeance = QString("En retard de %1 j").arg(-jours);
    else if (jours == 0)  echeance = "Maintenance aujourd'hui";
    else                  echeance = QString("Maintenance dans %1 j").arg(jours);
    QFont petit = base;
    petit.setPointSizeF(qMax(8.0, base.pointSizeF() - 1.5));
    p.setFont(petit);
    p.setPen(jours < 0 ? QColor("#C0392B") : QColor("#71889C"));
    p.drawText(QRectF(r.left() + 6, r.top() + 151, r.width() - 12, 18), Qt::AlignCenter,
               QFontMetrics(petit).elidedText(echeance, Qt::ElideRight, int(r.width() - 12)));
    p.setFont(base);
}

// ===========================================================================
//  EtatsChart
// ===========================================================================
EtatsChart::EtatsChart(QWidget *parent) : QWidget(parent) {
    m_anim = new QVariantAnimation(this);
    m_anim->setStartValue(0.0);
    m_anim->setEndValue(1.0);
    m_anim->setDuration(900);
    m_anim->setEasingCurve(QEasingCurve::OutBack);
    connect(m_anim, &QVariantAnimation::valueChanged, this, [this](const QVariant &v) {
        m_progress = v.toDouble();
        update();
    });
}

void EtatsChart::setData(const QStringList &etats, const QVector<int> &nombres) {
    if (etats == m_etats && nombres == m_nombres)
        return;
    m_etats = etats;
    m_nombres = nombres;
    m_anim->stop();
    m_anim->start();
    update();
}

void EtatsChart::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    const int n = m_nombres.size();
    if (n == 0)
        return;

    const QRectF zone(8, 24, width() - 16, height() - 24 - 24);
    int maxV = 1;
    for (int v : m_nombres)
        maxV = qMax(maxV, v);
    const double pas = zone.width() / n;
    const double bw = qMin(56.0, pas * 0.5);

    p.setPen(QPen(QColor("#DEEAF3"), 1));
    p.drawLine(zone.bottomLeft(), zone.bottomRight());

    QFont gras = font();
    gras.setBold(true);
    for (int i = 0; i < n; ++i) {
        const double h = (zone.height() - 4) * m_nombres[i] / maxV * m_progress;
        const double x = zone.left() + i * pas + (pas - bw) / 2;
        p.setPen(Qt::NoPen);
        p.setBrush(ParcWidget::couleurEtat(m_etats[i]));
        p.drawRoundedRect(QRectF(x, zone.bottom() - h, bw, h), 4, 4);

        p.setFont(gras);
        p.setPen(QColor("#0A3158"));
        p.drawText(QRectF(x - 20, zone.bottom() - h - 20, bw + 40, 18), Qt::AlignCenter,
                   QString::number(m_nombres[i]));
        p.setFont(font());
        p.setPen(QColor("#71889C"));
        p.drawText(QRectF(zone.left() + i * pas, zone.bottom() + 4, pas, 18), Qt::AlignCenter,
                   m_etats[i]);
    }
}
