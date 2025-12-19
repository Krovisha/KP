#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "addreaderdialog.h"
#include "readerhistorydialog.h"
#include <QHeaderView>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDate>
#include <QDebug>
#include <QSqlDatabase>
#include <QDateTime>
#include <QModelIndex>
#include <QAbstractItemView>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QSqlRecord>
#include <QFileDialog>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDate>
#include "xlsxdocument.h"
#include "xlsxformat.h"
#include "xlsxcellrange.h"

using namespace QXlsx;


void MainWindow::logMessage(const QString &message, bool isError)
{
    if (ui && ui->tb_log) {
        QString htmlMessage = "<span style=\"color:";
        htmlMessage += isError ? "red" : "black";
        htmlMessage += ";\">[" + QDateTime::currentDateTime().toString("HH:mm:ss") + "] ";
        htmlMessage += message + "</span>";
        ui->tb_log->append(htmlMessage);
    }
}

void MainWindow::clearBookForm()
{
    if (ui->le_title) ui->le_title->clear();
    if (ui->le_author) ui->le_author->clear();
    if (ui->le_isbn) ui->le_isbn->clear();
    if (ui->sb_year) ui->sb_year->setValue(QDate::currentDate().year());
    if (ui->sb_totalCopies) ui->sb_totalCopies->setValue(1);
}


void MainWindow::setupReadersModel()
{
    if (!readersModel) readersModel = new QSqlTableModel(this);
    readersModel->setTable("Readers");
    readersModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    readersModel->select();

    readersModel->setHeaderData(1, Qt::Horizontal, "ФИО");
    readersModel->setHeaderData(2, Qt::Horizontal, "Телефон");
    readersModel->setHeaderData(3, Qt::Horizontal, "QR-Код");

    if (ui->tv_readersList) {
        ui->tv_readersList->setModel(readersModel);
        ui->tv_readersList->hideColumn(0);
        ui->tv_readersList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    }
}

void MainWindow::setupBooksModel()
{
    if (!booksModel) booksModel = new QSqlTableModel(this);
    booksModel->setTable("Books");
    booksModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    booksModel->select();

    booksModel->setHeaderData(0, Qt::Horizontal, "ID");
    booksModel->setHeaderData(1, Qt::Horizontal, "Название");
    booksModel->setHeaderData(2, Qt::Horizontal, "Автор");
    booksModel->setHeaderData(3, Qt::Horizontal, "ISBN");
    booksModel->setHeaderData(4, Qt::Horizontal, "Год");
    booksModel->setHeaderData(5, Qt::Horizontal, "Всего");
    booksModel->setHeaderData(6, Qt::Horizontal, "Доступно");

    if (ui->tv_booksList) {
        ui->tv_booksList->setModel(booksModel);
        ui->tv_booksList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tv_booksList->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
        ui->tv_booksList->horizontalHeader()->setSectionResizeMode(5, QHeaderView::ResizeToContents);
        ui->tv_booksList->horizontalHeader()->setSectionResizeMode(6, QHeaderView::ResizeToContents);
    }
}

void MainWindow::setupOverdueModel()
{
    if (!overdueModel) overdueModel = new QSqlTableModel(this);
    overdueModel->setTable("Issues");
    overdueModel->setEditStrategy(QSqlTableModel::OnManualSubmit);

    QString filter = QString("return_date IS NULL AND due_date < '%1'")
                         .arg(QDate::currentDate().toString("yyyy-MM-dd"));

    overdueModel->setFilter(filter);
    overdueModel->select();

    overdueModel->setHeaderData(0, Qt::Horizontal, "ID Выдачи");
    overdueModel->setHeaderData(1, Qt::Horizontal, "ID Книги");
    overdueModel->setHeaderData(2, Qt::Horizontal, "ID Читателя");
    overdueModel->setHeaderData(3, Qt::Horizontal, "Выдано");
    overdueModel->setHeaderData(4, Qt::Horizontal, "Срок");

    if (ui->tv_overdueList) {
        ui->tv_overdueList->setModel(overdueModel);
        ui->tv_overdueList->hideColumn(5);
        ui->tv_overdueList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tv_overdueList->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tv_overdueList->setSelectionMode(QAbstractItemView::SingleSelection);
    }
}

void MainWindow::setupReaderDetailsModel()
{
    if (!readerDetailsModel) {
        readerDetailsModel = new QSqlQueryModel(this);
    }

    QSqlQuery query;
    query.prepare("SELECT i.id, b.title, r.full_name, r.phone, i.due_date, r.id "
                  "FROM Issues i "
                  "JOIN Books b ON i.book_id = b.id "
                  "JOIN Readers r ON i.reader_id = r.id "
                  "WHERE i.return_date IS NULL "
                  "ORDER BY i.due_date ASC");

    if(query.exec()) {
        readerDetailsModel->setQuery(std::move(query));
        readerDetailsModel->setHeaderData(0, Qt::Horizontal, "ID Выдачи");
        readerDetailsModel->setHeaderData(1, Qt::Horizontal, "Книга");
        readerDetailsModel->setHeaderData(2, Qt::Horizontal, "Читатель");
        readerDetailsModel->setHeaderData(3, Qt::Horizontal, "Телефон");
        readerDetailsModel->setHeaderData(4, Qt::Horizontal, "Вернуть до");
    } else {
        logMessage("Ошибка загрузки списка выданных книг: " + query.lastError().text(), true);
    }

    if (ui->tv_readerDetails) {
        ui->tv_readerDetails->setModel(readerDetailsModel);
        ui->tv_readerDetails->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        ui->tv_readerDetails->verticalHeader()->setVisible(false);

        ui->tv_readerDetails->hideColumn(5);
    }
}


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Система управления библиотекой");

    if (ui->le_isbn) {
        ui->le_isbn->setInputMask("999-9-99999-999-9;_");
    }

    createMenus();

    setupReadersModel();
    setupBooksModel();
    setupOverdueModel();
    setupReaderDetailsModel();
    setupReservationsModel();

    m_tempBookCode.clear();

    if (ui->de_issueDate) ui->de_issueDate->setDate(QDate::currentDate());
    if (ui->de_dueDate) ui->de_dueDate->setDate(QDate::currentDate().addDays(14));

    if (ui->sb_year) {
        ui->sb_year->setMaximum(QDate::currentDate().year());
        ui->sb_year->setMinimum(1800);
    }
    if (ui->sb_totalCopies) ui->sb_totalCopies->setMinimum(1);

    logMessage("Система готова. Введите ID Книги для выдачи.");
}

MainWindow::~MainWindow()
{
    delete ui;
    if (readersModel) delete readersModel;
    if (booksModel) delete booksModel;
    if (overdueModel) delete overdueModel;
    if (readerDetailsModel) delete readerDetailsModel;
}


void MainWindow::on_btn_addReader_clicked()
{
    AddReaderDialog dialog(this);
    dialog.setWindowTitle("Добавление нового читателя");
    if (dialog.exec() == QDialog::Accepted) {
        readersModel->select();
        logMessage("Новый читатель добавлен.");
    }
}

void MainWindow::on_btn_addBook_clicked()
{
    QString title = ui->le_title->text().trimmed();
    QString author = ui->le_author->text().trimmed();
    QString isbn = ui->le_isbn->text().trimmed();
    int year = ui->sb_year->value();
    int totalCopies = ui->sb_totalCopies->value();

    if(title.isEmpty() || author.isEmpty() || totalCopies == 0) {
        logMessage("Ошибка: Заполните Название, Автора и количество копий!", true);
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
        logMessage("Книга успешно добавлена: " + title);
        QMessageBox::information(this, "Успех", "Книга успешно добавлена!");
        booksModel->select();
        clearBookForm();
    } else {
        logMessage("Ошибка БД при добавлении книги: " + query.lastError().text(), true);
        QMessageBox::critical(this, "Ошибка БД", query.lastError().text());
    }
}

void MainWindow::on_btn_reserveBook_clicked()
{
    QString inputCode = ui->le_mainInput->text().trimmed();

    if (inputCode.isEmpty()) {
        logMessage("Ошибка: Введите ID!", true);
        return;
    }

    if (m_tempBookCode.isEmpty())
    {
        QSqlQuery query;

        query.prepare("SELECT id, available_copies FROM Books WHERE id = :code OR isbn = :code");
        query.bindValue(":code", inputCode);

        if (query.exec() && query.next()) {
            int availableCopies = query.value(1).toInt();

            if (availableCopies > 0) {
                logMessage("Книга доступна. Рекомендуется не бронировать, а сразу выдать.", true);
            }

            m_tempBookCode = inputCode;
            ui->le_mainInput->clear();
            logMessage("Книга выбрана для бронирования. Введите ID Читателя.");
            ui->le_mainInput->setPlaceholderText("Введите ID Читателя для бронирования (Шаг 2)");
        } else {
            logMessage("Книга с кодом " + inputCode + " не найдена. Сброс.", true);
            ui->le_mainInput->clear();
        }
    }
    else
    {
        QString bookCode = m_tempBookCode;
        int readerId = -1;
        int bookId = -1;
        QSqlQuery query;

        query.prepare("SELECT id FROM Readers WHERE id = :code OR qr_code = :code");
        query.bindValue(":code", inputCode);
        if (query.exec() && query.next()) {
            readerId = query.value(0).toInt();
        } else {
            logMessage("Читатель не найден. Сброс.", true);
            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
            return;
        }

        query.prepare("SELECT id FROM Books WHERE id = :code OR isbn = :code");
        query.bindValue(":code", bookCode);
        if (query.exec() && query.next()) {
            bookId = query.value(0).toInt();
        } else {
            logMessage("Ошибка: ID книги был утерян. Сброс.", true);
            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
            return;
        }

        QSqlDatabase::database().transaction();
        bool success = true;

        query.prepare("INSERT INTO Reservations (book_id, reader_id, status) VALUES (:bookId, :readerId, 'Active')");
        query.bindValue(":bookId", bookId);
        query.bindValue(":readerId", readerId);

        if (!query.exec()) {
            success = false;
            logMessage("Ошибка создания брони: " + query.lastError().text(), true);
        }

        if (success) {
            query.prepare("UPDATE Books SET available_copies = available_copies - 1 WHERE id = :bookId");
            query.bindValue(":bookId", bookId);

            if (!query.exec()) {
                success = false;
                logMessage("Ошибка обновления количества книг: " + query.lastError().text(), true);
            }
        }

        if (success) {
            QSqlDatabase::database().commit();

            logMessage(QString("УСПЕХ! Книга (ID %1) забронирована читателем (ID %2).").arg(bookId).arg(readerId));
            QMessageBox::information(this, "Успех", "Книга успешно забронирована!");

            if (booksModel) booksModel->select();

            setupReservationsModel();

            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
        } else {
            QSqlDatabase::database().rollback();

            QMessageBox::critical(this, "Ошибка БД", "Не удалось забронировать книгу. См. лог.");
            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
        }
    }
}


void MainWindow::on_btn_issueBook_clicked()
{
    QString inputCode = ui->le_mainInput->text().trimmed();

    if (inputCode.isEmpty()) {
        logMessage("Ошибка: Введите ID!", true);
        return;
    }

    if (m_tempBookCode.isEmpty())
    {
        QSqlQuery query;

        query.prepare("SELECT id, available_copies FROM Books WHERE id = :code OR isbn = :code");
        query.bindValue(":code", inputCode);

        if (query.exec() && query.next()) {
            if (query.value(1).toInt() <= 0) {
                logMessage("Нет доступных копий книги.", true);
                ui->le_mainInput->clear();
                return;
            }
        } else {
            logMessage("Книга с кодом " + inputCode + " не найдена.", true);
            ui->le_mainInput->clear();
            return;
        }

        m_tempBookCode = inputCode;
        ui->le_mainInput->clear();
        logMessage("Книга выбрана. Введите ID Читателя.");
        ui->le_mainInput->setPlaceholderText("Введите ID Читателя (Шаг 2)");
    }
    else
    {
        QString bookCode = m_tempBookCode;
        int readerId = -1;
        int bookId = -1;

        QSqlQuery query;
        query.prepare("SELECT id FROM Readers WHERE id = :code OR qr_code = :code");
        query.bindValue(":code", inputCode);
        if (query.exec() && query.next()) {
            readerId = query.value(0).toInt();
        } else {
            logMessage("Читатель не найден. Сброс.", true);
            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
            return;
        }

        query.prepare("SELECT id FROM Books WHERE id = :code OR isbn = :code");
        query.bindValue(":code", bookCode);
        if (query.exec() && query.next()) {
            bookId = query.value(0).toInt();
        }

        if (ui->de_dueDate->date() < ui->de_issueDate->date()) {
            logMessage("Ошибка: Дата возврата не может быть раньше даты выдачи!", true);
            QMessageBox::warning(this, "Ошибка даты", "Дата возврата не может быть раньше даты выдачи!");
            return;
        }

        QSqlDatabase::database().transaction();
        bool success = true;

        query.prepare("INSERT INTO Issues (book_id, reader_id, issue_date, due_date, return_date) "
                      "VALUES (:bookId, :readerId, :issueDate, :dueDate, NULL)");
        query.bindValue(":bookId", bookId);
        query.bindValue(":readerId", readerId);
        query.bindValue(":issueDate", ui->de_issueDate->date());
        query.bindValue(":dueDate", ui->de_dueDate->date());

        if (!query.exec()) success = false;

        if (success) {
            query.prepare("UPDATE Books SET available_copies = available_copies - 1 WHERE id = :bookId");
            query.bindValue(":bookId", bookId);
            if (!query.exec()) success = false;
        }

        if (success) {
            QSqlDatabase::database().commit();
            logMessage(QString("УСПЕХ! Книга (ID %1) выдана читателю (ID %2).").arg(bookId).arg(readerId));
            QMessageBox::information(this, "Успех", "Книга выдана!");

            booksModel->select();
            setupOverdueModel();
            setupReaderDetailsModel();

            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
        } else {
            QSqlDatabase::database().rollback();
            logMessage("Ошибка транзакции при выдаче: " + query.lastError().text(), true);
            m_tempBookCode.clear();
            ui->le_mainInput->clear();
            ui->le_mainInput->setPlaceholderText("");
        }
    }
}



void MainWindow::on_btn_returnBook_clicked()
{
    m_tempBookCode.clear();
    ui->le_mainInput->setPlaceholderText("");

    QString issueCode = ui->le_mainInput->text().trimmed();
    if (issueCode.isEmpty()) {
        logMessage("Введите ID Выдачи для возврата.", true);
        return;
    }

    int issueIdToReturn = issueCode.toInt();
    if (issueIdToReturn <= 0) {
        logMessage("ID Выдачи должен быть числом.", true);
        return;
    }

    QSqlQuery query;
    int bookId = -1;

    query.prepare("SELECT book_id FROM Issues WHERE id = :issueId AND return_date IS NULL");
    query.bindValue(":issueId", issueIdToReturn);

    if (query.exec() && query.next()) {
        bookId = query.value(0).toInt();
    } else {
        logMessage("Активная выдача с ID " + issueCode + " не найдена.", true);
        return;
    }

    QSqlDatabase::database().transaction();
    bool success = true;

    query.prepare("UPDATE Issues SET return_date = :returnDate WHERE id = :issueId");
    query.bindValue(":returnDate", QDate::currentDate());
    query.bindValue(":issueId", issueIdToReturn);
    if (!query.exec()) success = false;

    if (success) {
        query.prepare("UPDATE Books SET available_copies = available_copies + 1 WHERE id = :bookId");
        query.bindValue(":bookId", bookId);
        if (!query.exec()) success = false;
    }

    if (success) {
        QSqlDatabase::database().commit();
        logMessage(QString("УСПЕХ! Книга (Issue ID %1) возвращена.").arg(issueIdToReturn));
        QMessageBox::information(this, "Успех", "Книга возвращена.");

        booksModel->select();
        setupOverdueModel();
        setupReaderDetailsModel();

        ui->le_mainInput->clear();
    } else {
        QSqlDatabase::database().rollback();
        logMessage("Ошибка транзакции при возврате: " + query.lastError().text(), true);
    }
}


void MainWindow::on_btn_refreshOverdue_clicked()
{
    setupOverdueModel();
    setupReaderDetailsModel();
    logMessage("Списки просрочек и активных выдач обновлены.");
}

void MainWindow::on_tv_overdueList_clicked(const QModelIndex &index)
{
    Q_UNUSED(index);
}

void MainWindow::on_tv_overdueList_doubleClicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    int readerId = overdueModel->data(overdueModel->index(index.row(), 2)).toInt();

    if (readerId > 0) {
        ReaderHistoryDialog dialog(readerId, this);
        dialog.setWindowTitle(QString("История читателя ID: %1").arg(readerId));
        dialog.exec();
    }
}

void MainWindow::on_tv_readerDetails_doubleClicked(const QModelIndex &index)
{
    if (!index.isValid()) return;

    int readerId = readerDetailsModel->record(index.row()).value(5).toInt();

    if (readerId > 0) {
        ReaderHistoryDialog dialog(readerId, this);
        dialog.setWindowTitle(QString("История читателя ID: %1").arg(readerId));
        dialog.exec();
    }
}

void MainWindow::createMenus()
{
    exitAction = new QAction(QIcon::fromTheme("application-exit"), "Выход", this);
    exitAction->setShortcut(QKeySequence::Quit);
    exitAction->setStatusTip("Закрыть приложение");
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    aboutAction = new QAction(QIcon::fromTheme("help-about"), "О программе", this);
    aboutAction->setStatusTip("Информация о разработчике");
    connect(aboutAction, &QAction::triggered, this, [this](){
        QMessageBox::about(this, "О программе",
                           "<h2>Система учета книг</h2>"
                           "<p>Курсовой проект</p>"
                           "<p>Версия 1.0</p>"
                           "<p>Разработал(а): [Маринка]</p>");
    });


    exportAction = new QAction(QIcon::fromTheme("document-save"), "Экспорт в Excel", this);
    exportAction->setShortcut(QKeySequence("Ctrl+Shift+E"));

    exportAction->setStatusTip("Экспортировать таблицы в файл XLSX");
    connect(exportAction, &QAction::triggered, this, &MainWindow::on_btn_exportExcel_clicked);

    fileMenu = menuBar()->addMenu("Файл");
    fileMenu->addAction(exportAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    helpMenu = menuBar()->addMenu("Справка");
    helpMenu->addAction(aboutAction);
}

void MainWindow::on_btn_exportExcel_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Сохранить файл Excel",
                                                    QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/library_export.xlsx",
                                                    "Excel Files (*.xlsx)");

    if (fileName.isEmpty()) {
        return;
    }

    if (exportAllTablesToXlsx(fileName)) {
        logMessage("Таблицы успешно экспортированы в: " + fileName);
        QMessageBox::information(this, "Успех", "Файл успешно сохранен!");
    } else {
        logMessage("Ошибка при экспорте таблиц!", true);
        QMessageBox::critical(this, "Ошибка", "Не удалось создать файл Excel!");
    }
}


bool MainWindow::exportAllTablesToXlsx(const QString &fileName)
{
    Document xlsx;

    if (booksModel && booksModel->rowCount() > 0) {
        xlsx.addSheet("Книги");

        Format headerFormat;
        headerFormat.setPatternBackgroundColor(QColor(52, 73, 94));
        headerFormat.setFontColor(Qt::white);
        headerFormat.setFontBold(true);
        headerFormat.setHorizontalAlignment(Format::AlignHCenter);

        int col = 1;
        for (int i = 0; i < booksModel->columnCount(); ++i) {
            QString header = booksModel->headerData(i, Qt::Horizontal).toString();
            xlsx.write(1, col, header, headerFormat);
            col++;
        }

        Format dataFormat;
        dataFormat.setHorizontalAlignment(Format::AlignLeft);

        for (int row = 0; row < booksModel->rowCount(); ++row) {
            col = 1;
            for (int i = 0; i < booksModel->columnCount(); ++i) {
                QModelIndex index = booksModel->index(row, i);
                QString value = booksModel->data(index).toString();
                xlsx.write(row + 2, col, value, dataFormat);
                col++;
            }
        }

        for (int i = 1; i <= booksModel->columnCount(); ++i) {
            xlsx.setColumnWidth(i, 18);
        }
    }

    if (readersModel && readersModel->rowCount() > 0) {
        xlsx.addSheet("Читатели");

        Format headerFormat;
        headerFormat.setPatternBackgroundColor(QColor(46, 125, 50));
        headerFormat.setFontColor(Qt::white);
        headerFormat.setFontBold(true);
        headerFormat.setHorizontalAlignment(Format::AlignHCenter);

        int col = 1;
        for (int i = 0; i < readersModel->columnCount(); ++i) {
            QString header = readersModel->headerData(i, Qt::Horizontal).toString();
            xlsx.write(1, col, header, headerFormat);
            col++;
        }

        Format dataFormat;
        dataFormat.setHorizontalAlignment(Format::AlignLeft);

        for (int row = 0; row < readersModel->rowCount(); ++row) {
            col = 1;
            for (int i = 0; i < readersModel->columnCount(); ++i) {
                QModelIndex index = readersModel->index(row, i);
                QString value = readersModel->data(index).toString();
                xlsx.write(row + 2, col, value, dataFormat);
                col++;
            }
        }

        for (int i = 1; i <= readersModel->columnCount(); ++i) {
            xlsx.setColumnWidth(i, 18);
        }
    }

    if (readerDetailsModel && readerDetailsModel->rowCount() > 0) {
        xlsx.addSheet("Выдачи");

        Format headerFormat;
        headerFormat.setPatternBackgroundColor(QColor(230, 126, 34));
        headerFormat.setFontColor(Qt::white);
        headerFormat.setFontBold(true);
        headerFormat.setHorizontalAlignment(Format::AlignHCenter);

        int col = 1;
        for (int i = 0; i < readerDetailsModel->columnCount(); ++i) {
            QString header = readerDetailsModel->headerData(i, Qt::Horizontal).toString();
            xlsx.write(1, col, header, headerFormat);
            col++;
        }

        Format dataFormat;
        dataFormat.setHorizontalAlignment(Format::AlignLeft);

        for (int row = 0; row < readerDetailsModel->rowCount(); ++row) {
            col = 1;
            for (int i = 0; i < readerDetailsModel->columnCount(); ++i) {
                QVariant value = readerDetailsModel->record(row).value(i);
                xlsx.write(row + 2, col, value.toString(), dataFormat);
                col++;
            }
        }

        for (int i = 1; i <= readerDetailsModel->columnCount(); ++i) {
            xlsx.setColumnWidth(i, 18);
        }
    }

    if (overdueModel && overdueModel->rowCount() > 0) {
        xlsx.addSheet("Просрочки");

        Format headerFormat;
        headerFormat.setPatternBackgroundColor(QColor(192, 57, 43));
        headerFormat.setFontColor(Qt::white);
        headerFormat.setFontBold(true);
        headerFormat.setHorizontalAlignment(Format::AlignHCenter);

        int col = 1;
        for (int i = 0; i < overdueModel->columnCount(); ++i) {
            QString header = overdueModel->headerData(i, Qt::Horizontal).toString();
            xlsx.write(1, col, header, headerFormat);
            col++;
        }

        Format dataFormat;
        dataFormat.setHorizontalAlignment(Format::AlignLeft);

        for (int row = 0; row < overdueModel->rowCount(); ++row) {
            col = 1;
            for (int i = 0; i < overdueModel->columnCount(); ++i) {
                QModelIndex index = overdueModel->index(row, i);
                QString value = overdueModel->data(index).toString();
                xlsx.write(row + 2, col, value, dataFormat);
                col++;
            }
        }

        for (int i = 1; i <= overdueModel->columnCount(); ++i) {
            xlsx.setColumnWidth(i, 18);
        }
    }

    if (reservationsModel && reservationsModel->rowCount() > 0) {
        xlsx.addSheet("Бронирования");

        Format headerFormat;
        headerFormat.setPatternBackgroundColor(QColor(149, 117, 205));
        headerFormat.setFontColor(Qt::white);
        headerFormat.setFontBold(true);
        headerFormat.setHorizontalAlignment(Format::AlignHCenter);

        int col = 1;
        for (int i = 0; i < reservationsModel->columnCount(); ++i) {
            QString header = reservationsModel->headerData(i, Qt::Horizontal).toString();
            xlsx.write(1, col, header, headerFormat);
            col++;
        }

        Format dataFormat;
        dataFormat.setHorizontalAlignment(Format::AlignLeft);

        for (int row = 0; row < reservationsModel->rowCount(); ++row) {
            col = 1;
            for (int i = 0; i < reservationsModel->columnCount(); ++i) {
                QVariant value = reservationsModel->record(row).value(i);
                xlsx.write(row + 2, col, value.toString(), dataFormat);
                col++;
            }
        }

        for (int i = 1; i <= reservationsModel->columnCount(); ++i) {
            xlsx.setColumnWidth(i, 18);
        }
    }

    return xlsx.saveAs(fileName);
}

void MainWindow::setupReservationsModel()
{
    if (!reservationsModel) {
        reservationsModel = new QSqlQueryModel(this);
    }

    QSqlQuery query;
    query.prepare("SELECT res.id, b.title, r.full_name, "
                  "CASE WHEN res.status = 'Active' THEN 'Бронь!' ELSE res.status END "
                  "FROM Reservations res "
                  "JOIN Books b ON res.book_id = b.id "
                  "JOIN Readers r ON res.reader_id = r.id "
                  "WHERE res.status = 'Active'");

    if (query.exec()) {
        reservationsModel->setQuery(std::move(query));

        reservationsModel->setHeaderData(0, Qt::Horizontal, "ID");
        reservationsModel->setHeaderData(1, Qt::Horizontal, "Книга");
        reservationsModel->setHeaderData(2, Qt::Horizontal, "Читатель");
        reservationsModel->setHeaderData(3, Qt::Horizontal, "Статус");
    }

    if (ui->tv_reservations) {
        ui->tv_reservations->setModel(reservationsModel);
        ui->tv_reservations->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        ui->tv_reservations->hideColumn(0);
    }
}

void MainWindow::on_btn_cancelReservation_clicked()
{
    QModelIndex currentIndex = ui->tv_reservations->currentIndex();
    if (!currentIndex.isValid()) {
        QMessageBox::warning(this, "Внимание", "Выберите бронь для отмены!");
        return;
    }

    int reservationId = reservationsModel->record(currentIndex.row()).value(0).toInt();

    if (reservationId == 0) {
        logMessage("Ошибка получения ID брони!", true);
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение", "Вы действительно хотите снять эту бронь?",
                                  QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::No) return;

    QSqlDatabase::database().transaction();
    bool success = true;

    QSqlQuery getBookQuery;
    getBookQuery.prepare("SELECT book_id FROM Reservations WHERE id = :id");
    getBookQuery.bindValue(":id", reservationId);

    int bookId = -1;
    if (getBookQuery.exec() && getBookQuery.next()) {
        bookId = getBookQuery.value(0).toInt();
    } else {
        success = false;
        logMessage("Не удалось найти книгу по ID брони.", true);
    }

    QSqlQuery updateRes;
    updateRes.prepare("DELETE FROM Reservations WHERE id = :id");

    updateRes.bindValue(":id", reservationId);
    if (!updateRes.exec()) success = false;

    if (success && bookId != -1) {
        QSqlQuery updateBook;
        updateBook.prepare("UPDATE Books SET available_copies = available_copies + 1 WHERE id = :id");
        updateBook.bindValue(":id", bookId);
        if (!updateBook.exec()) success = false;
    }

    if (success) {
        QSqlDatabase::database().commit();
        logMessage(QString("Бронь (ID %1) успешно отменена.").arg(reservationId));
        QMessageBox::information(this, "Успех", "Бронь снята, книга возвращена в доступные!");

        setupReservationsModel();
        if (booksModel) booksModel->select();
    } else {
        QSqlDatabase::database().rollback();
        QMessageBox::critical(this, "Ошибка", "Не удалось отменить бронь!");
    }
}

