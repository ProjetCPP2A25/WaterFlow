#include "mainwindow.h"
#include "connection.h"
#include "equipement.h"
#include <QApplication>
#include <QMessageBox>
int main(int argc,char *argv[]) {
    QApplication app(argc,argv);
    QString erreur;
    if(!Connection::ouvrir(&erreur)) {QMessageBox::critical(nullptr,"WaterFlow — BD",erreur);return 1;}
    if(!Equipement::initialiser(&erreur)) {QMessageBox::critical(nullptr,"WaterFlow — Schéma",erreur);return 1;}
    MainWindow w;w.show();return app.exec();
}
