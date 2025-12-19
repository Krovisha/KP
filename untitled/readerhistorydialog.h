#ifndef READERHISTORYDIALOG_H
#define READERHISTORYDIALOG_H

#include <QDialog>
#include <QSqlTableModel>

namespace Ui {
class ReaderHistoryDialog;
}

class ReaderHistoryDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ReaderHistoryDialog(int readerId, QWidget *parent = nullptr);
    ~ReaderHistoryDialog();

private:
    Ui::ReaderHistoryDialog *ui;

    QSqlTableModel *historyModel;
    void setupHistoryModel(int readerId);
};

#endif // READERHISTORYDIALOG_H
