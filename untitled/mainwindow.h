#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QModelIndex>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include "xlsxdocument.h"
#include "xlsxcellrange.h"
#include "xlsxformat.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btn_addReader_clicked();
    void on_btn_addBook_clicked();
    void on_btn_issueBook_clicked();
    void on_btn_returnBook_clicked();
    void on_btn_refreshOverdue_clicked();
    void on_tv_overdueList_clicked(const QModelIndex &index);
    void on_tv_overdueList_doubleClicked(const QModelIndex &index);
    void on_btn_reserveBook_clicked();
    void on_tv_readerDetails_doubleClicked(const QModelIndex &index);
    void on_btn_exportExcel_clicked();
    void on_btn_cancelReservation_clicked();

private:
    Ui::MainWindow *ui;

    QSqlTableModel *readersModel = nullptr;
    QSqlTableModel *booksModel = nullptr;
    QSqlTableModel *overdueModel = nullptr;
    QSqlQueryModel *readerDetailsModel = nullptr;

    QString m_tempBookCode;

    void setupReadersModel();
    void setupBooksModel();
    void setupOverdueModel();
    void setupReaderDetailsModel();
    void clearBookForm();
    void logMessage(const QString &message, bool isError = false);
    bool exportAllTablesToXlsx(const QString &fileName);
    void setupReservationsModel();

    void createMenus();

    QMenu *fileMenu;
    QMenu *helpMenu;

    QAction *exitAction;
    QAction *aboutAction;
    QAction *exportAction;
    QSqlQueryModel *reservationsModel = nullptr;
};

#endif // MAINWINDOW_H
