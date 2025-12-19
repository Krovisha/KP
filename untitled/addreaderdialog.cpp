#include "addreaderdialog.h"
#include "ui_addreaderdialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QDebug>
#include <QUuid>
#include "QrCode.hpp"
#include <QPainter>
#include <QPixmap>


AddReaderDialog::AddReaderDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AddReaderDialog)
{
    ui->setupUi(this);

    ui->le_phone->setInputMask("+7-(999)-999-99-99;_");
    this->currentQrId = "R-" + QUuid::createUuid().toString().mid(1, 8).toUpper();

    QPixmap qrImage = generateQrCode(this->currentQrId);

    ui->lbl_qrCodePreview->setPixmap(qrImage.scaled(200, 200,
                                                    Qt::KeepAspectRatio,
                                                    Qt::SmoothTransformation));

    connect(ui->btn_save, &QPushButton::clicked, this, &AddReaderDialog::saveReader);
}

AddReaderDialog::~AddReaderDialog()
{
    delete ui;
}

QPixmap AddReaderDialog::generateQrCode(const QString &text)
{
    using namespace qrcodegen;

    const QrCode::Ecc errCorLvl = QrCode::Ecc::LOW;
    const QrCode qr = QrCode::encodeText(text.toUtf8().constData(), errCorLvl);

    const int scale = 10;
    const int size = qr.getSize() * scale;
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.setBrush(Qt::black);
    painter.setPen(Qt::NoPen);

    for (int y = 0; y < qr.getSize(); y++) {
        for (int x = 0; x < qr.getSize(); x++) {
            if (qr.getModule(x, y)) {
                painter.drawRect(x * scale, y * scale, scale, scale);
            }
        }
    }
    return pixmap;
}

void AddReaderDialog::saveReader()
{
    QString name = ui->le_name->text();
    QString phone = ui->le_phone->text();

    if(name.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите ФИО!");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO Readers (full_name, phone, qr_code) VALUES (:name, :phone, :qr)");

    query.bindValue(":name", name);
    query.bindValue(":phone", phone);
    query.bindValue(":qr", this->currentQrId);

    if(query.exec()) {
        this->accept();
    } else {
        QMessageBox::critical(this, "Ошибка БД", query.lastError().text());
    }
}
