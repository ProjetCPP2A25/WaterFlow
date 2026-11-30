#pragma once
#include <QtSql>
class Connection {
public:
    static bool ouvrir(QString *erreur = nullptr);
    static QSqlDatabase database();
private:
    Connection() = delete;
};
