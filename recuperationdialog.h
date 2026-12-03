#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <QStackedWidget>
#include <QMessageBox>
#include <QApplication>
#include <QDateTime>
#include "employe.h"
#include "mailer.h"
#include "bandeaudialogue.h"

// Mot de passe oublié, en 3 étapes (module Personnel de Dhia ; tout est lu dans la table EMPLOYE) :
//   1. l'employé saisit son e-mail    -> on affiche SA question de sécurité
//   2. il répond                      -> réponse fausse : « Accès refusé » + e-mail d'alerte envoyé à son adresse
//   3. réponse correcte               -> il choisit un nouveau mot de passe
class RecuperationDialog : public QDialog {
public:
    explicit RecuperationDialog(QWidget *parent = nullptr, const QString &mailInitial = QString()) : QDialog(parent) {
        setWindowTitle("WaterFlow | Mot de passe oublié");
        setFixedSize(500, 420);
        auto *form = preparerDialogueConnexion(this, "Mot de passe oublié",
                                               "Récupération sécurisée par question de sécurité");
        pages = new QStackedWidget;
        form->addWidget(pages);

        // ---- étape 1 : e-mail
        auto *p1 = new QWidget; auto *l1 = new QVBoxLayout(p1); l1->setContentsMargins(0, 0, 0, 0); l1->setSpacing(10);
        auto *s1 = new QLabel("Saisissez l'adresse e-mail de votre compte WaterFlow."); s1->setObjectName("loginSub"); s1->setWordWrap(true);
        auto *e1 = new QLabel("Adresse e-mail"); e1->setObjectName("loginFieldLabel");
        mailEdit = new QLineEdit; mailEdit->setObjectName("loginUser");
        mailEdit->setPlaceholderText("prenom.nom@societe.com"); mailEdit->setText(mailInitial);
        auto *b1 = new QPushButton("Continuer   →"); b1->setObjectName("loginButton");
        err1 = new QLabel; err1->setObjectName("loginErreur"); err1->setWordWrap(true);
        l1->addWidget(s1); l1->addSpacing(4); l1->addWidget(e1); l1->addWidget(mailEdit);
        l1->addWidget(b1); l1->addWidget(err1); l1->addStretch();
        pages->addWidget(p1);

        // ---- étape 2 : question de sécurité
        auto *p2 = new QWidget; auto *l2 = new QVBoxLayout(p2); l2->setContentsMargins(0, 0, 0, 0); l2->setSpacing(10);
        auto *s2 = new QLabel("Répondez à votre question de sécurité."); s2->setObjectName("loginSub");
        questionLabel = new QLabel; questionLabel->setObjectName("loginQuestion"); questionLabel->setWordWrap(true);
        repEdit = new QLineEdit; repEdit->setObjectName("loginPass"); repEdit->setEchoMode(QLineEdit::Password);
        repEdit->setPlaceholderText("Votre réponse");
        auto *b2 = new QPushButton("Valider   →"); b2->setObjectName("loginButton");
        l2->addWidget(s2); l2->addWidget(questionLabel); l2->addWidget(repEdit);
        l2->addWidget(b2); l2->addStretch();
        pages->addWidget(p2);

        // ---- étape 3 : nouveau mot de passe
        auto *p3 = new QWidget; auto *l3 = new QVBoxLayout(p3); l3->setContentsMargins(0, 0, 0, 0); l3->setSpacing(10);
        auto *s3 = new QLabel("Choisissez un nouveau mot de passe (6 caractères minimum)."); s3->setObjectName("loginSub"); s3->setWordWrap(true);
        mdp1 = new QLineEdit; mdp1->setObjectName("loginPass"); mdp1->setEchoMode(QLineEdit::Password); mdp1->setPlaceholderText("Nouveau mot de passe");
        mdp2 = new QLineEdit; mdp2->setObjectName("loginPass"); mdp2->setEchoMode(QLineEdit::Password); mdp2->setPlaceholderText("Confirmer le mot de passe");
        auto *b3 = new QPushButton("Changer le mot de passe"); b3->setObjectName("loginButton");
        err3 = new QLabel; err3->setObjectName("loginErreur"); err3->setWordWrap(true);
        l3->addWidget(s3); l3->addWidget(mdp1); l3->addWidget(mdp2);
        l3->addWidget(b3); l3->addWidget(err3); l3->addStretch();
        pages->addWidget(p3);

        connect(b1, &QPushButton::clicked, this, [this] { etapeEmail(); });
        connect(mailEdit, &QLineEdit::returnPressed, this, [this] { etapeEmail(); });
        connect(b2, &QPushButton::clicked, this, [this] { etapeReponse(); });
        connect(repEdit, &QLineEdit::returnPressed, this, [this] { etapeReponse(); });
        connect(b3, &QPushButton::clicked, this, [this] { etapeMotDePasse(); });
        connect(mdp2, &QLineEdit::returnPressed, this, [this] { etapeMotDePasse(); });
    }

private:
    void etapeEmail() {
        const QString mail = mailEdit->text().trimmed();
        QString question;
        if (mail.isEmpty()) { err1->setText("Saisissez votre adresse e-mail."); return; }
        switch (Employe::questionDe(mail, question)) {
        case Employe::EtatCompte::Ok:
            break;
        case Employe::EtatCompte::MailInconnu:
            err1->setText("Aucun employé n'a cette adresse e-mail. Demandez au responsable du personnel "
                          "(ou au compte admin) de l'enregistrer dans votre fiche employé.");
            return;
        case Employe::EtatCompte::SansQuestion:
            err1->setText("Votre fiche n'a pas encore de question de sécurité. Demandez au responsable du "
                          "personnel (ou au compte admin) de la compléter dans le module Personnel.");
            return;
        case Employe::EtatCompte::ErreurBase:
            err1->setText("Lecture impossible dans la base (colonnes du compte absentes ?). "
                          "Exécutez sql/07_comptes_employes.sql puis réessayez.");
            return;
        }
        m_mail = mail;
        questionLabel->setText(question);
        repEdit->clear();
        pages->setCurrentIndex(1);
        repEdit->setFocus();
    }

    void etapeReponse() {
        if (repEdit->text().trimmed().isEmpty()) return;
        if (Employe::reponseCorrecte(m_mail, repEdit->text())) {
            pages->setCurrentIndex(2);
            mdp1->setFocus();
            return;
        }
        // Réponse fausse : accès refusé + notification à l'adresse e-mail de l'employé.
        QString erreurMail;
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool envoye = Mailer::envoyer(m_mail,
            "WaterFlow : tentative de réinitialisation de votre mot de passe",
            "Bonjour,\n\n"
            "Une tentative de réinitialisation du mot de passe de votre compte WaterFlow a échoué le "
            + QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm")
            + " : la réponse à la question de sécurité était incorrecte.\n\n"
            "Si c'était vous, vous pouvez réessayer. Sinon, quelqu'un a peut-être essayé d'accéder à votre compte : "
            "prévenez votre administrateur.\n\nWaterFlow",
            &erreurMail);
        QApplication::restoreOverrideCursor();

        QString texte = "Désolé, accès refusé.\nLa réponse à la question de sécurité est incorrecte.";
        if (envoye) texte += "\n\nUne notification a été envoyée à l'adresse e-mail du compte.";
        else        texte += "\n\n(La notification e-mail n'a pas pu être envoyée : " + erreurMail + ")";
        QMessageBox::warning(this, "Accès refusé", texte);
        reject();
    }

    void etapeMotDePasse() {
        if (mdp1->text().size() < 6) { err3->setText("Le mot de passe doit contenir au moins 6 caractères."); return; }
        if (mdp1->text() != mdp2->text()) { err3->setText("Les deux mots de passe ne correspondent pas."); return; }
        QString e;
        if (!Employe::changerMotDePasse(m_mail, mdp1->text(), &e)) {
            err3->setText("Changement impossible. " + e);
            return;
        }
        QMessageBox::information(this, "Mot de passe modifié", "Votre mot de passe a été modifié. Vous pouvez vous connecter.");
        accept();
    }

    QStackedWidget *pages{};
    QLineEdit *mailEdit{}, *repEdit{}, *mdp1{}, *mdp2{};
    QLabel *questionLabel{}, *err1{}, *err3{};
    QString m_mail;
};
