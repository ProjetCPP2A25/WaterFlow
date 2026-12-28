QT       += core gui sql printsupport charts network serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Application WaterFlow : Commandes + Livraisons + Personnel
# Ordre des dépendances : Personnel (livreurs) et Commandes -> Livraisons
#
# Architecture MVC :
#   Modèle  : commande, livraison, historiquelivraison (accès Oracle)
#             itineraire (logique métier pure : optimisation des tournées, ETA)
#   Vue     : mainwindow.ui (fichier .ui unique), cartetournee, style.h
#   Contrôleur : mainwindow, livraisons (slots)
#   Badge RFID : arduinorfid (port série QSerialPort), badgerfid (modèle Oracle), pagebadgerfid (onglet)
#   Employé : employe.h/.cpp, UNE seule classe pour tout le département (CRUD, connexion, session,
#             mot de passe oublié, e-mails SMTP, page Personnel). smtp_config.h : mot de passe
#             d'envoi des e-mails, fichier local jamais publié (.gitignore)
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    connection.cpp \
    theme.cpp \
    commande.cpp \
    employe.cpp \
    animationlivraison.cpp \
    itineraire.cpp \
    historiquelivraison.cpp \
    livraison.cpp \
    cartetournee.cpp \
    livraisons.cpp \
    pastillestatut.cpp \
    arduinorfid.cpp \
    badgerfid.cpp \
    pagebadgerfid.cpp

HEADERS += \
    mainwindow.h \
    connection.h \
    commande.h \
    employe.h \
    animationlivraison.h \
    itineraire.h \
    historiquelivraison.h \
    livraison.h \
    cartetournee.h \
    livraisons.h \
    pastillestatut.h \
    theme.h \
    style.h \
    smtp_config.h \
    arduinorfid.h \
    badgerfid.h \
    pagebadgerfid.h

# Interface UNIQUE : un seul fichier .ui (dashboard + Commandes + Livraisons + Personnel)
FORMS += \
    mainwindow.ui
