QT       += core gui sql printsupport charts network serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# Application WaterFlow : Commandes + Livraisons + Personnel
# Ordre des dépendances : Personnel (livreurs) et Commandes -> Livraisons
#
# Une classe par département :
#   Livraison : livraison.h/.cpp, UNE seule classe pour tout le département (CRUD, recherche, statistiques,
#             attribution du livreur, tournées, ETA, traçabilité, badge RFID, Arduino, page Livraisons)
#   Employé : employe.h/.cpp, UNE seule classe pour tout le département (CRUD, connexion, session,
#             mot de passe oublié, e-mails SMTP, page Personnel). smtp_config.h : mot de passe
#             d'envoi des e-mails, fichier local jamais publié (.gitignore)
#   Commande : commande.h/.cpp (sa page est dans mainwindow)
# Commun : main, mainwindow (.ui unique), connection, theme, style.h
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    connection.cpp \
    theme.cpp \
    commande.cpp \
    employe.cpp \
    livraison.cpp \
    arduino.cpp
HEADERS += \
    mainwindow.h \
    connection.h \
    commande.h \
    employe.h \
    livraison.h \
    theme.h \
    style.h \
    smtp_config.h \
    arduino.h
# Interface UNIQUE : un seul fichier .ui (dashboard + Commandes + Livraisons + Personnel)
FORMS += \
    mainwindow.ui
