# employe.cpp contient aussi la page Personnel : le test se compile donc avec les modules graphiques
QT += core gui widgets sql printsupport charts network serialport
CONFIG += c++17 console
CONFIG -= app_bundle
INCLUDEPATH += ..
SOURCES += test_integration.cpp $$files(../*.cpp)
SOURCES -= ../main.cpp ../commandes.cpp
HEADERS += $$files(../*.h)
HEADERS -= ../commandes.h
FORMS += ../mainwindow.ui
