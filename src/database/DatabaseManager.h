#pragma once

#include <QString>
#include <QSqlDatabase>

class DatabaseManager
{
public:
    static bool connect();
    static bool initializeDatabase();
    static void close();
    static QSqlDatabase database();

    static QString databasePath();
};
