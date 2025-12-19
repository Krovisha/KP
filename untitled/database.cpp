#include "database.h"
#include <QFile>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>


void Database::connectToDataBase()
{
    if(!QFile("library.db").exists()){
        this->restoreDataBase();
    } else {
        this->openDataBase();
    }
}

bool Database::restoreDataBase()
{
    if (QFile::exists("library.db")) {
        if (QFile::remove("library.db")) {
            qDebug() << "Старый файл базы данных library.db успешно удален.";
        } else {
            qDebug() << "Ошибка: Не удалось удалить старый файл базы данных library.db!";
            QMessageBox::critical(nullptr, "Ошибка БД", "Не удалось удалить старую базу данных. Закройте приложение и проверьте права доступа или удалите файл library.db вручную.");
            return false;
        }
    }

    if(this->openDataBase()){
        return (this->createTables());
    } else {
        qDebug() << "Не удалось восстановить базу данных";
        return false;
    }
}

bool Database::openDataBase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setHostName("LibraryDB");
    db.setDatabaseName("library.db");

    if(db.open()){
        return true;
    } else {
        qDebug() << "Ошибка открытия базы данных: " << db.lastError().text();
        return false;
    }
}

void Database::closeDataBase()
{
    db.close();
}


bool Database::createTables()
{
    QSqlQuery query;
    if(!query.exec( "CREATE TABLE IF NOT EXISTS Readers ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "full_name TEXT NOT NULL, "
                    "phone TEXT, "
                    "qr_code TEXT"
                    " )"
                    )){
        qDebug() << "Ошибка создания таблицы Readers: " << query.lastError().text();
        return false;
    }

    if(!query.exec( "CREATE TABLE IF NOT EXISTS Books ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "title TEXT NOT NULL, "
                    "author TEXT, "
                    "isbn TEXT, "
                    "publication_year INTEGER, "
                    "total_copies INTEGER, "
                    "available_copies INTEGER"
                    " )"
                    )){
        qDebug() << "Ошибка создания таблицы Books: " << query.lastError().text();
        return false;
    }

    if(!query.exec( "CREATE TABLE IF NOT EXISTS Issues ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "book_id INTEGER, "
                    "reader_id INTEGER, "
                    "issue_date DATE, "
                    "due_date DATE, "
                    "return_date DATE, "
                    "FOREIGN KEY (book_id) REFERENCES Books(id), "
                    "FOREIGN KEY (reader_id) REFERENCES Readers(id)"
                    " )"
                    )){
        qDebug() << "Ошибка создания таблицы Issues: " << query.lastError().text();
        return false;
    }

    if(!query.exec( "CREATE TABLE IF NOT EXISTS Reservations ("
                    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                    "book_id INTEGER, "
                    "reader_id INTEGER, "
                    "status TEXT, " // 'Active', 'Completed'
                    "FOREIGN KEY (book_id) REFERENCES Books(id), "
                    "FOREIGN KEY (reader_id) REFERENCES Readers(id)"
                    " )"
                    )){
        qDebug() << "Ошибка создания таблицы Reservations: " << query.lastError().text();
        return false;
    }

    return true;
}
