/********************************************************************************
** Form generated from reading UI file 'readerhistorydialog.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_READERHISTORYDIALOG_H
#define UI_READERHISTORYDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTableView>

QT_BEGIN_NAMESPACE

class Ui_ReaderHistoryDialog
{
public:
    QLabel *lbl_readerName;
    QTableView *tv_historyList;

    void setupUi(QDialog *ReaderHistoryDialog)
    {
        if (ReaderHistoryDialog->objectName().isEmpty())
            ReaderHistoryDialog->setObjectName("ReaderHistoryDialog");
        ReaderHistoryDialog->resize(449, 435);
        lbl_readerName = new QLabel(ReaderHistoryDialog);
        lbl_readerName->setObjectName("lbl_readerName");
        lbl_readerName->setGeometry(QRect(10, 210, 121, 16));
        QFont font;
        font.setPointSize(10);
        font.setBold(true);
        lbl_readerName->setFont(font);
        tv_historyList = new QTableView(ReaderHistoryDialog);
        tv_historyList->setObjectName("tv_historyList");
        tv_historyList->setGeometry(QRect(140, 40, 301, 371));
        tv_historyList->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);
        tv_historyList->setAlternatingRowColors(true);
        tv_historyList->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);

        retranslateUi(ReaderHistoryDialog);

        QMetaObject::connectSlotsByName(ReaderHistoryDialog);
    } // setupUi

    void retranslateUi(QDialog *ReaderHistoryDialog)
    {
        ReaderHistoryDialog->setWindowTitle(QCoreApplication::translate("ReaderHistoryDialog", "Dialog", nullptr));
        lbl_readerName->setText(QCoreApplication::translate("ReaderHistoryDialog", "\320\230\321\201\321\202\320\276\321\200\320\270\321\217 \321\207\320\270\321\202\320\260\321\202\320\265\320\273\321\217:", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ReaderHistoryDialog: public Ui_ReaderHistoryDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_READERHISTORYDIALOG_H
