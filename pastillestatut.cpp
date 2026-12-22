#include "pastillestatut.h"
#include "theme.h"
#include <QApplication>
#include <QPainter>
#include <QStyle>

PastilleStatutDelegate::PastilleStatutDelegate(QObject *parent) : QStyledItemDelegate(parent)
{
}

QColor PastilleStatutDelegate::couleurStatut(const QString &statut)
{
    if (statut == "Planifiée") return Theme::sombre() ? QColor("#3D8BD9") : QColor("#0A4D8C");   // bleu éclairci la nuit
    if (statut == "En cours")  return QColor("#00B4D8");
    if (statut == "Livrée")    return QColor("#2ECC71");
    if (statut == "Retardée")  return QColor("#F39C12");
    if (statut == "Échouée")   return QColor("#E74C3C");
    return QColor("#7F8C8D");
}

void PastilleStatutDelegate::paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    // 1. Fond normal de la cellule (sélection, survol), sans le texte
    QStyleOptionViewItem o(opt);
    initStyleOption(&o, idx);
    const QString texte = o.text;
    o.text.clear();
    const QStyle *st = opt.widget ? opt.widget->style() : QApplication::style();
    st->drawControl(QStyle::CE_ItemViewItem, &o, p, opt.widget);
    if (texte.isEmpty()) return;

    // 2. Pastille arrondie + point + texte du statut
    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    QFont f = opt.font;
    f.setBold(true);
    f.setPointSizeF(8.5);
    p->setFont(f);
    const int largeur = p->fontMetrics().horizontalAdvance(texte) + 22;
    const QRect r(opt.rect.left() + 6, opt.rect.center().y() - 11, largeur, 22);
    const QColor couleur = couleurStatut(texte);
    QColor fond = couleur;
    fond.setAlpha(38);
    p->setPen(Qt::NoPen);
    p->setBrush(fond);
    p->drawRoundedRect(r, 11, 11);
    p->setBrush(couleur);
    p->drawEllipse(QPoint(r.left() + 10, r.center().y() + 1), 3, 3);
    p->setPen(Theme::sombre() ? couleur.lighter(150) : couleur.darker(115));
    p->drawText(r.adjusted(16, 0, 0, 0), Qt::AlignVCenter | Qt::AlignLeft, texte);
    p->restore();
}

QSize PastilleStatutDelegate::sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const
{
    const QSize s = QStyledItemDelegate::sizeHint(opt, idx);
    return QSize(s.width() + 34, qMax(s.height(), 34));
}
