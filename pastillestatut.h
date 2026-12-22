#pragma once
#include <QStyledItemDelegate>
#include <QColor>
#include <QString>

// Vue : dessine la colonne « Statut » d'un tableau sous forme de pastille colorée.
// Héritage : on dérive de QStyledItemDelegate et on redéfinit (polymorphisme) paint() et sizeHint().
class PastilleStatutDelegate : public QStyledItemDelegate
{
public:
    explicit PastilleStatutDelegate(QObject *parent = nullptr);

    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;
    QSize sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const override;

    // Couleur d'un statut selon la charte graphique du cahier (utilisée aussi par les graphiques et les PDF)
    static QColor couleurStatut(const QString &statut);
};
