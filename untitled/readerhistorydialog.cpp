#include "readerhistorydialog.h"
#include "ui_readerhistorydialog.h"
#include <QHeaderView>
#include <QSqlError>
#include <QDebug>


void ReaderHistoryDialog::setupHistoryModel(int readerId)
{
    historyModel = new QSqlTableModel(this);
    historyModel->setTable("Issues");

    QString filter = QString("reader_id = %1").arg(readerId);
    historyModel->setFilter(filter);
    historyModel->setSort(0, Qt::DescendingOrder);
    historyModel->select();

    historyModel->setHeaderData(0, Qt::Horizontal, "ID Выдачи");
    historyModel->setHeaderData(1, Qt::Horizontal, "ID Книги");
    historyModel->setHeaderData(2, Qt::Horizontal, "ID Читателя");
    historyModel->setHeaderData(3, Qt::Horizontal, "Выдано");
    historyModel->setHeaderData(4, Qt::Horizontal, "Срок сдачи");
    historyModel->setHeaderData(5, Qt::Horizontal, "Возвращено");

    if (ui->tv_historyList) {
        ui->tv_historyList->setModel(historyModel);
        ui->tv_historyList->hideColumn(2);
        ui->tv_historyList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
}


ReaderHistoryDialog::ReaderHistoryDialog(int readerId, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ReaderHistoryDialog)
{
    ui->setupUi(this);

    setupHistoryModel(readerId);
}

ReaderHistoryDialog::~ReaderHistoryDialog()
{
    delete ui;
    if (historyModel) delete historyModel;
}
