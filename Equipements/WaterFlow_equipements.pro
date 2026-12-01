QT += core gui widgets sql printsupport
CONFIG += c++17
TEMPLATE = app
TARGET = WaterFlow_equipements
SOURCES += main.cpp mainwindow.cpp connection.cpp equipement.cpp
HEADERS += mainwindow.h connection.h equipement.h
FORMS += mainwindow.ui
RESOURCES += resources.qrc
