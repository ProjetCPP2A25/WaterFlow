#include "connection.h"
#include <QDir>
#include <QStandardPaths>
#include <QProcessEnvironment>

bool Connection::ouvrir(QString *erreur) {
    // Une connexion partagée pour toute l'application (équivalent à un singleton).
    if (QSqlDatabase::contains("waterflow_shared")) return QSqlDatabase::database("waterflow_shared").isOpen();
    QSqlDatabase db;
    const QString odbc = qEnvironmentVariable("WATERFLOW_ODBC_DSN");
    if (!odbc.isEmpty()) {
        db = QSqlDatabase::addDatabase("QODBC", "waterflow_shared");
        db.setDatabaseName(odbc);
        db.setUserName(qEnvironmentVariable("WATERFLOW_DB_USER"));
        db.setPassword(qEnvironmentVariable("WATERFLOW_DB_PASSWORD"));
    } else {
        db = QSqlDatabase::addDatabase("QSQLITE", "waterflow_shared");
        const QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(path);
        db.setDatabaseName(path + "/waterflow_equipements.sqlite");
    }
    if (!db.open()) { if (erreur) *erreur = db.lastError().text(); return false; }
    return true;
}
QSqlDatabase Connection::database() { return QSqlDatabase::database("waterflow_shared"); }
