/********************************************************************************
** Form generated from reading UI file 'addreaderdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ADDREADERDIALOG_H
#define UI_ADDREADERDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_AddReaderDialog
{
public:
    QLabel *label;
    QLineEdit *le_name;
    QLabel *label_2;
    QLineEdit *le_phone;
    QLabel *lbl_qrCodePreview;
    QPushButton *btn_save;

    void setupUi(QDialog *AddReaderDialog)
    {
        if (AddReaderDialog->objectName().isEmpty())
            AddReaderDialog->setObjectName("AddReaderDialog");
        AddReaderDialog->resize(589, 476);
        label = new QLabel(AddReaderDialog);
        label->setObjectName("label");
        label->setGeometry(QRect(78, 40, 61, 20));
        QFont font;
        font.setPointSize(10);
        font.setBold(true);
        font.setItalic(true);
        label->setFont(font);
        le_name = new QLineEdit(AddReaderDialog);
        le_name->setObjectName("le_name");
        le_name->setGeometry(QRect(140, 40, 171, 22));
        label_2 = new QLabel(AddReaderDialog);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(70, 90, 71, 20));
        label_2->setFont(font);
        le_phone = new QLineEdit(AddReaderDialog);
        le_phone->setObjectName("le_phone");
        le_phone->setGeometry(QRect(140, 90, 171, 22));
        lbl_qrCodePreview = new QLabel(AddReaderDialog);
        lbl_qrCodePreview->setObjectName("lbl_qrCodePreview");
        lbl_qrCodePreview->setGeometry(QRect(130, 200, 200, 200));
        lbl_qrCodePreview->setMinimumSize(QSize(200, 200));
        lbl_qrCodePreview->setFrameShape(QFrame::Shape::Box);
        lbl_qrCodePreview->setAlignment(Qt::AlignmentFlag::AlignCenter);
        btn_save = new QPushButton(AddReaderDialog);
        btn_save->setObjectName("btn_save");
        btn_save->setGeometry(QRect(350, 380, 221, 24));
        btn_save->setFont(font);

        retranslateUi(AddReaderDialog);

        QMetaObject::connectSlotsByName(AddReaderDialog);
    } // setupUi

    void retranslateUi(QDialog *AddReaderDialog)
    {
        AddReaderDialog->setWindowTitle(QCoreApplication::translate("AddReaderDialog", "Dialog", nullptr));
        label->setText(QCoreApplication::translate("AddReaderDialog", "\320\244\320\230\320\236:", nullptr));
        label_2->setText(QCoreApplication::translate("AddReaderDialog", "\320\242\320\265\320\273\320\265\321\204\320\276\320\275:", nullptr));
        lbl_qrCodePreview->setText(QString());
        btn_save->setText(QCoreApplication::translate("AddReaderDialog", "\320\241\320\276\321\205\321\200\320\260\320\275\320\270\321\202\321\214 \320\270 \321\201\320\276\320\267\320\264\320\260\321\202\321\214 QR", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AddReaderDialog: public Ui_AddReaderDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ADDREADERDIALOG_H
