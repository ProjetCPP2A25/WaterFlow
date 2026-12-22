#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QApplication>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include "session.h"
#include "animationlivraison.h"
#include "bandeaudialogue.h"
#include "recuperationdialog.h"

// Connexion commune à toute l'application (logique du module Personnel de Dhia, design WaterFlow) :
//   1. e-mail + mot de passe (table EMPLOYE ; le département fixe le menu accessible)
//   2. code à 6 chiffres envoyé par e-mail (VerificationDialog)
//   + « Mot de passe oublié ? » (RecuperationDialog, question de sécurité)
// Compte intégré : admin / admin123 (accès complet, sans code), pour créer les premiers employés.

// Étape 2 de la connexion : saisie du code à 6 chiffres reçu par e-mail.
class VerificationDialog : public QDialog {
public:
    explicit VerificationDialog(const QString &mailDestinataire, QWidget *parent = nullptr) : QDialog(parent) {
        setWindowTitle("WaterFlow | Vérification");
        setFixedSize(500, 400);
        auto *l = preparerDialogueConnexion(this, "Code de vérification", "Double authentification par e-mail");
        info = new QLabel; info->setObjectName("loginSub"); info->setWordWrap(true);
        info->setText("Un code à 6 chiffres vient d'être envoyé à <b>" + masquer(mailDestinataire).toHtmlEscaped()
                      + "</b>.<br>Saisissez-le pour terminer la connexion (valable 10 minutes).");
        code = new QLineEdit; code->setObjectName("loginCode");
        code->setMaxLength(6); code->setAlignment(Qt::AlignCenter);
        code->setPlaceholderText("••••••");
        code->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]{0,6}"), code));
        auto *ok = new QPushButton("Valider   →"); ok->setObjectName("loginButton");
        renvoyer = new QPushButton("Renvoyer le code"); renvoyer->setObjectName("loginLien");
        renvoyer->setCursor(Qt::PointingHandCursor);
        message = new QLabel; message->setObjectName("loginErreur"); message->setWordWrap(true);
        l->addWidget(info); l->addSpacing(4); l->addWidget(code);
        l->addWidget(ok); l->addWidget(renvoyer, 0, Qt::AlignLeft); l->addWidget(message); l->addStretch();

        connect(ok, &QPushButton::clicked, this, [this] { valider(); });
        connect(code, &QLineEdit::returnPressed, this, [this] { valider(); });
        connect(renvoyer, &QPushButton::clicked, this, [this] { renvoyerCode(); });
        code->setFocus();
    }

private:
    static QString masquer(const QString &mail) {          // exemple : d*****@gmail.com
        const int at = mail.indexOf('@');
        if (at <= 1) return mail;
        return mail.left(1) + QString(qMin(at - 1, 5), '*') + mail.mid(at);
    }

    void afficher(const QString &texte, bool succes) {
        message->setObjectName(succes ? "loginSucces" : "loginErreur");
        message->style()->unpolish(message);
        message->style()->polish(message);
        message->setText(texte);
    }

    void valider() {
        if (code->text().size() != 6) { afficher("Saisissez les 6 chiffres du code.", false); return; }
        switch (Session::verifierCode(code->text())) {
        case Session::ResultatCode::Valide:
            accept();
            break;
        case Session::ResultatCode::Incorrect:
            afficher(QString("Code incorrect. Il vous reste %1 essai(s).").arg(Session::essaisRestants()), false);
            code->selectAll();
            break;
        case Session::ResultatCode::Expire:
            afficher("Ce code a expiré. Cliquez sur « Renvoyer le code ».", false);
            break;
        case Session::ResultatCode::TropDEssais:
            afficher("Trop d'essais. Cliquez sur « Renvoyer le code » pour en recevoir un nouveau.", false);
            break;
        }
    }

    void renvoyerCode() {
        QString err;
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool ok = Session::envoyerCode(&err);
        QApplication::restoreOverrideCursor();
        if (ok) { afficher("Un nouveau code vient d'être envoyé.", true); code->clear(); }
        else    afficher("Envoi impossible : " + err, false);
    }

    QLabel *info{}, *message{};
    QLineEdit *code{};
    QPushButton *renvoyer{};
};

class LoginDialog : public QDialog {
public:
    explicit LoginDialog(QWidget *parent=nullptr) : QDialog(parent) {
        setObjectName("loginDialog");
        setWindowTitle("WaterFlow | Connexion");
        setFixedSize(820, 500);
        auto *root = new QHBoxLayout(this);
        root->setContentsMargins(0,0,0,0);
        root->setSpacing(0);

        auto *brand = new QFrame;
        brand->setObjectName("loginBrandPanel");
        brand->setMinimumWidth(320);
        auto *brandLayout = new QVBoxLayout(brand);
        brandLayout->setContentsMargins(34,34,34,34);
        brandLayout->setSpacing(16);
        auto *mark = new QLabel("W");
        mark->setObjectName("loginMark");
        mark->setAlignment(Qt::AlignCenter);
        mark->setFixedSize(58,58);
        auto *word = new QLabel("WaterFlow");
        word->setObjectName("brandWord");
        auto *tag = new QLabel("SMART WATER FACTORY\nPERSONNEL · COMMANDES · LIVRAISONS");
        tag->setObjectName("brandTag");
        tag->setWordWrap(true);
        auto *decor = new QLabel("Pilotez votre usine,\nde l'embouteillage\njusqu'à la livraison.");
        decor->setStyleSheet("color:#D7EEF8;font-size:14pt;font-weight:600;");
        auto *bottom = new QLabel("WATERFLOW  •  v2.0  •  ÉQUIPE VENCORD");
        bottom->setStyleSheet("color:#8FC3DE;font-size:8pt;letter-spacing:1px;");
        brandLayout->addWidget(mark,0,Qt::AlignLeft);
        brandLayout->addSpacing(5);
        brandLayout->addWidget(word);
        brandLayout->addWidget(tag);
        brandLayout->addStretch();
        brandLayout->addWidget(decor);
        brandLayout->addStretch();
        brandLayout->addWidget(bottom);
        new AnimationLivraison(brand, AnimationLivraison::Sombre);   // vagues et bulles animées
        root->addWidget(brand,4);

        auto *right = new QWidget;
        auto *form = new QVBoxLayout(right);
        form->setContentsMargins(48,42,48,34);
        form->setSpacing(12);
        auto *welcome = new QLabel("Bienvenue");
        welcome->setObjectName("loginTitle");
        auto *sub = new QLabel("Connectez-vous à votre espace de gestion.");
        sub->setObjectName("loginSub");
        auto *userLabel = new QLabel("Adresse e-mail");
        userLabel->setObjectName("loginFieldLabel");
        user = new QLineEdit;
        user->setObjectName("loginUser");
        user->setPlaceholderText("prenom.nom@societe.com  (ou admin)");
        user->setClearButtonEnabled(true);
        auto *passLabel = new QLabel("Mot de passe");
        passLabel->setObjectName("loginFieldLabel");
        pass = new QLineEdit;
        pass->setObjectName("loginPass");
        pass->setPlaceholderText("Saisir votre mot de passe");
        pass->setEchoMode(QLineEdit::Password);
        btn = new QPushButton("Se connecter   →");
        btn->setObjectName("loginButton");
        auto *oublie = new QPushButton("Mot de passe oublié ?");
        oublie->setObjectName("loginLien");
        oublie->setCursor(Qt::PointingHandCursor);
        error = new QLabel;
        error->setObjectName("loginErreur");
        error->setWordWrap(true);
        auto *hint = new QLabel("Accès sécurisé : un code de vérification est envoyé par e-mail.");
        hint->setObjectName("loginHint");
        form->addStretch(1);
        form->addWidget(welcome);
        form->addWidget(sub);
        form->addSpacing(17);
        form->addWidget(userLabel);
        form->addWidget(user);
        form->addWidget(passLabel);
        form->addWidget(pass);
        form->addSpacing(6);
        form->addWidget(btn);
        form->addWidget(oublie, 0, Qt::AlignLeft);
        form->addWidget(error);
        form->addStretch(1);
        form->addWidget(hint);
        root->addWidget(right,5);

        connect(btn,&QPushButton::clicked,this,[this]{ login(); });
        connect(pass,&QLineEdit::returnPressed,this,[this]{ login(); });
        connect(oublie,&QPushButton::clicked,this,[this]{
            RecuperationDialog d(this, user->text().trimmed());
            d.exec();
        });
    }
private:
    void login() {
        error->clear();
        const QString u=user->text().trimmed(), p=pass->text();
        if (u.isEmpty() || p.isEmpty()) { error->setText("Veuillez remplir les deux champs."); return; }

        // Étape 1 : e-mail + mot de passe (table EMPLOYE ; le département fixe le menu accessible)
        switch (Session::verifierIdentifiants(u, p)) {
        case Session::Resultat::Refuse:
            error->setText("E-mail ou mot de passe incorrect (ou compte suspendu).");
            return;
        case Session::Resultat::SansAcces:
            error->setText("Ce compte n'est rattaché à aucun menu : vérifiez le département de l'employé.");
            return;
        case Session::Resultat::Ok:
            break;
        }

        // Compte administrateur intégré : pas d'e-mail, donc pas de code
        if (!Session::codeRequis()) { Session::ouvrirSession(); accept(); return; }

        // Étape 2 : code de vérification envoyé par e-mail
        QString err;
        btn->setEnabled(false);
        QApplication::setOverrideCursor(Qt::WaitCursor);
        const bool envoye = Session::envoyerCode(&err);
        QApplication::restoreOverrideCursor();
        btn->setEnabled(true);
        if (!envoye) {
            Session::logout();
            error->setText("Le code de vérification n'a pas pu être envoyé : " + err);
            return;
        }
        VerificationDialog dlg(Session::emailCode(), this);
        if (dlg.exec() == QDialog::Accepted) accept();
        else { Session::logout(); pass->clear(); }
    }
    QLineEdit *user{}, *pass{};
    QPushButton *btn{};
    QLabel *error{};
};
