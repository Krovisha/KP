#ifndef DATABASE_H
#define DATABASE_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QFile>

class Database
{
public:
    static Database& getInstance() {
        static Database instance;
        return instance;
    }

    void connectToDataBase();

private:
    Database() {}

    QSqlDatabase db;

    bool openDataBase();
    bool restoreDataBase();
    void closeDataBase();
    bool createTables();
};

#endif // DATABASE_H
