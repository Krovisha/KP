#include "mainwindow.h"
#include <QApplication>
#include "database.h"
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Database::getInstance().connectToDataBase();

    MainWindow w;
    w.show();
    return a.exec();
}
