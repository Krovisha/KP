#ifndef ADDBOOKDIALOG_H
#define ADDBOOKDIALOG_H

#include <QDialog>

namespace Ui {
class AddBookDialog; // Правильное предварительное объявление
}

class AddBookDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AddBookDialog(QWidget *parent = nullptr);
    ~AddBookDialog();

private:
    Ui::AddBookDialog *ui;

private slots:
    void saveBook(); // Слот для кнопки "Сохранить"
};

#endif // ADDBOOKDIALOG_H
