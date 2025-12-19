#include "addbookdialog.h"
#include "ui_addbookdialog.h" // <--- КРИТИЧЕСКИ ВАЖНОЕ ВКЛЮЧЕНИЕ
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QDate> // Для QDate::currentDate()

AddBookDialog::AddBookDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddBookDialog)
{
    ui->setupUi(this);

    // Настраиваем поля для ввода
    ui->sb_year->setMaximum(QDate::currentDate().year());
    ui->sb_year->setMinimum(1800);
    ui->sb_totalCopies->setMinimum(1);

    // Подключаем кнопку "Сохранить"
    connect(ui->btn_save, &QPushButton::clicked, this, &AddBookDialog::saveBook);
}

AddBookDialog::~AddBookDialog()
{
    delete ui;
}

void AddBookDialog::saveBook()
{
    QString title = ui->le_title->text();
    QString author = ui->le_author->text();
    QString isbn = ui->le_isbn->text();
    int year = ui->sb_year->value();
    int totalCopies = ui->sb_totalCopies->value();

    if(title.isEmpty() || author.isEmpty() || totalCopies == 0) {
        QMessageBox::warning(this, "Ошибка", "Заполните Название, Автора и укажите количество копий!");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO Books (title, author, isbn, publication_year, total_copies, available_copies) "
                  "VALUES (:title, :author, :isbn, :year, :total, :available)");

    query.bindValue(":title", title);
    query.bindValue(":author", author);
    query.bindValue(":isbn", isbn);
    query.bindValue(":year", year);
    query.bindValue(":total", totalCopies);
    query.bindValue(":available", totalCopies);

    if(query.exec()) {
        this->accept(); // Успех
    } else {
        QMessageBox::critical(this, "Ошибка БД", query.lastError().text());
    }
}
