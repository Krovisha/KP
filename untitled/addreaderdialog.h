#ifndef ADDREADERDIALOG_H
#define ADDREADERDIALOG_H

#include <QDialog>
#include <QPixmap>

namespace Ui {
class AddReaderDialog;
}

class AddReaderDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddReaderDialog(QWidget *parent = nullptr);
    ~AddReaderDialog();

private slots:
    void saveReader();

private:
    Ui::AddReaderDialog *ui;
    QPixmap generateQrCode(const QString &text);

    QString currentQrId;
};

#endif // ADDREADERDIALOG_H
