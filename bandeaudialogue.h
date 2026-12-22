#pragma once
#include <QDialog>
#include <QFrame>
#include <QLabel>
#include <QVBoxLayout>

// Mise en page commune des petites fenêtres de connexion (code de vérification, mot de passe oublié) :
// bandeau bleu en haut (même charte que l'écran de connexion), formulaire en dessous.
// Renvoie le layout dans lequel placer le formulaire.
inline QVBoxLayout *preparerDialogueConnexion(QDialog *d, const QString &titre, const QString &sousTitre)
{
    d->setObjectName("loginDialog");
    auto *root = new QVBoxLayout(d);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *bandeau = new QFrame;
    bandeau->setObjectName("loginBrandPanel");
    bandeau->setFixedHeight(96);
    auto *lb = new QVBoxLayout(bandeau);
    lb->setContentsMargins(28, 16, 28, 16);
    lb->setSpacing(2);
    auto *t = new QLabel(titre);
    t->setObjectName("dialogBandeauTitre");
    auto *st = new QLabel(sousTitre);
    st->setObjectName("dialogBandeauSousTitre");
    st->setWordWrap(true);
    lb->addStretch();
    lb->addWidget(t);
    lb->addWidget(st);
    lb->addStretch();
    root->addWidget(bandeau);

    auto *corps = new QWidget;
    auto *form = new QVBoxLayout(corps);
    form->setContentsMargins(32, 22, 32, 22);
    form->setSpacing(10);
    root->addWidget(corps, 1);
    return form;
}
