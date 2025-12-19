/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab;
    QLabel *le_readerQrIssue;
    QLineEdit *le_mainInput;
    QLabel *label_2;
    QDateEdit *de_issueDate;
    QLabel *label_3;
    QDateEdit *de_dueDate;
    QTextBrowser *tb_log;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QPushButton *btn_reserveBook;
    QPushButton *btn_issueBook;
    QPushButton *btn_returnBook;
    QWidget *tab_2;
    QPushButton *btn_addReader;
    QTableView *tv_readersList;
    QWidget *tab_3;
    QPushButton *btn_addBook;
    QTableView *tv_booksList;
    QLineEdit *le_title;
    QLineEdit *le_author;
    QLineEdit *le_isbn;
    QSpinBox *sb_totalCopies;
    QSpinBox *sb_year;
    QTableView *tv_reservations;
    QLabel *label_5;
    QPushButton *btn_cancelReservation;
    QWidget *tab_4;
    QPushButton *btn_refreshOverdue;
    QTableView *tv_overdueList;
    QTableView *tv_readerDetails;
    QLabel *label;
    QLabel *label_4;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(772, 666);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(0, 0, 761, 621));
        tab = new QWidget();
        tab->setObjectName("tab");
        le_readerQrIssue = new QLabel(tab);
        le_readerQrIssue->setObjectName("le_readerQrIssue");
        le_readerQrIssue->setGeometry(QRect(10, 20, 131, 41));
        QFont font;
        font.setPointSize(10);
        font.setBold(true);
        le_readerQrIssue->setFont(font);
        le_mainInput = new QLineEdit(tab);
        le_mainInput->setObjectName("le_mainInput");
        le_mainInput->setGeometry(QRect(150, 20, 113, 41));
        label_2 = new QLabel(tab);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(280, 20, 101, 41));
        label_2->setFont(font);
        de_issueDate = new QDateEdit(tab);
        de_issueDate->setObjectName("de_issueDate");
        de_issueDate->setGeometry(QRect(380, 20, 110, 41));
        de_issueDate->setCalendarPopup(true);
        label_3 = new QLabel(tab);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(510, 20, 101, 41));
        label_3->setFont(font);
        de_dueDate = new QDateEdit(tab);
        de_dueDate->setObjectName("de_dueDate");
        de_dueDate->setGeometry(QRect(600, 20, 110, 41));
        de_dueDate->setCalendarPopup(true);
        tb_log = new QTextBrowser(tab);
        tb_log->setObjectName("tb_log");
        tb_log->setGeometry(QRect(30, 171, 711, 371));
        layoutWidget = new QWidget(tab);
        layoutWidget->setObjectName("layoutWidget");
        layoutWidget->setGeometry(QRect(30, 100, 711, 27));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        btn_reserveBook = new QPushButton(layoutWidget);
        btn_reserveBook->setObjectName("btn_reserveBook");
        QFont font1;
        font1.setPointSize(10);
        font1.setBold(true);
        font1.setUnderline(true);
        btn_reserveBook->setFont(font1);

        horizontalLayout->addWidget(btn_reserveBook);

        btn_issueBook = new QPushButton(layoutWidget);
        btn_issueBook->setObjectName("btn_issueBook");
        btn_issueBook->setFont(font1);

        horizontalLayout->addWidget(btn_issueBook);

        btn_returnBook = new QPushButton(layoutWidget);
        btn_returnBook->setObjectName("btn_returnBook");
        btn_returnBook->setFont(font1);

        horizontalLayout->addWidget(btn_returnBook);

        tabWidget->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        btn_addReader = new QPushButton(tab_2);
        btn_addReader->setObjectName("btn_addReader");
        btn_addReader->setGeometry(QRect(450, 20, 281, 24));
        QFont font2;
        font2.setPointSize(10);
        font2.setBold(true);
        font2.setUnderline(true);
        font2.setStrikeOut(false);
        btn_addReader->setFont(font2);
        tv_readersList = new QTableView(tab_2);
        tv_readersList->setObjectName("tv_readersList");
        tv_readersList->setGeometry(QRect(0, 10, 421, 571));
        tv_readersList->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);
        tv_readersList->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        tabWidget->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        btn_addBook = new QPushButton(tab_3);
        btn_addBook->setObjectName("btn_addBook");
        btn_addBook->setGeometry(QRect(580, 10, 161, 41));
        QFont font3;
        font3.setPointSize(11);
        font3.setBold(true);
        font3.setUnderline(true);
        btn_addBook->setFont(font3);
        tv_booksList = new QTableView(tab_3);
        tv_booksList->setObjectName("tv_booksList");
        tv_booksList->setGeometry(QRect(10, 10, 361, 561));
        tv_booksList->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectRows);
        le_title = new QLineEdit(tab_3);
        le_title->setObjectName("le_title");
        le_title->setGeometry(QRect(390, 10, 161, 22));
        le_author = new QLineEdit(tab_3);
        le_author->setObjectName("le_author");
        le_author->setGeometry(QRect(390, 40, 161, 22));
        le_isbn = new QLineEdit(tab_3);
        le_isbn->setObjectName("le_isbn");
        le_isbn->setGeometry(QRect(390, 70, 161, 22));
        sb_totalCopies = new QSpinBox(tab_3);
        sb_totalCopies->setObjectName("sb_totalCopies");
        sb_totalCopies->setGeometry(QRect(480, 120, 71, 22));
        sb_year = new QSpinBox(tab_3);
        sb_year->setObjectName("sb_year");
        sb_year->setGeometry(QRect(390, 120, 71, 22));
        tv_reservations = new QTableView(tab_3);
        tv_reservations->setObjectName("tv_reservations");
        tv_reservations->setGeometry(QRect(390, 200, 351, 371));
        label_5 = new QLabel(tab_3);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(470, 170, 191, 21));
        QFont font4;
        font4.setPointSize(11);
        font4.setBold(true);
        label_5->setFont(font4);
        btn_cancelReservation = new QPushButton(tab_3);
        btn_cancelReservation->setObjectName("btn_cancelReservation");
        btn_cancelReservation->setGeometry(QRect(580, 60, 161, 41));
        btn_cancelReservation->setFont(font3);
        tabWidget->addTab(tab_3, QString());
        tab_4 = new QWidget();
        tab_4->setObjectName("tab_4");
        btn_refreshOverdue = new QPushButton(tab_4);
        btn_refreshOverdue->setObjectName("btn_refreshOverdue");
        btn_refreshOverdue->setGeometry(QRect(290, 540, 131, 24));
        btn_refreshOverdue->setFont(font1);
        tv_overdueList = new QTableView(tab_4);
        tv_overdueList->setObjectName("tv_overdueList");
        tv_overdueList->setGeometry(QRect(390, 50, 341, 471));
        tv_readerDetails = new QTableView(tab_4);
        tv_readerDetails->setObjectName("tv_readerDetails");
        tv_readerDetails->setGeometry(QRect(20, 50, 341, 471));
        label = new QLabel(tab_4);
        label->setObjectName("label");
        label->setGeometry(QRect(530, 20, 71, 16));
        QFont font5;
        font5.setPointSize(10);
        font5.setBold(true);
        font5.setUnderline(false);
        label->setFont(font5);
        label_4 = new QLabel(tab_4);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(140, 20, 91, 16));
        label_4->setFont(font5);
        tabWidget->addTab(tab_4, QString());
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 772, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        le_readerQrIssue->setText(QCoreApplication::translate("MainWindow", "\320\241\320\272\320\260\320\275\320\270\321\200\320\276\320\262\320\260\321\202\321\214 QR \320\272\320\276\320\264", nullptr));
        le_mainInput->setPlaceholderText(QCoreApplication::translate("MainWindow", "R-101", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "\320\224\320\260\321\202\320\260 \320\262\321\213\320\264\320\260\321\207\320\270:", nullptr));
        de_issueDate->setDisplayFormat(QCoreApplication::translate("MainWindow", "yyyy-MM-dd", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "\320\222\320\265\321\200\320\275\321\203\321\202\321\214 \320\264\320\276:", nullptr));
        de_dueDate->setDisplayFormat(QCoreApplication::translate("MainWindow", "yyyy-MM-dd", nullptr));
        btn_reserveBook->setText(QCoreApplication::translate("MainWindow", "\320\227\320\220\320\221\320\240\320\236\320\235\320\230\320\240\320\236\320\222\320\220\320\242\320\254", nullptr));
        btn_issueBook->setText(QCoreApplication::translate("MainWindow", "\320\222\320\253\320\224\320\220\320\242\320\254 \320\232\320\235\320\230\320\223\320\243", nullptr));
        btn_returnBook->setText(QCoreApplication::translate("MainWindow", "\320\222\320\225\320\240\320\235\320\243\320\242\320\254 \320\232\320\235\320\230\320\223\320\243", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "\320\222\321\213\320\264\320\260\321\207\320\260 \320\270 \320\222\320\276\320\267\320\262\321\200\320\260\321\202", nullptr));
        btn_addReader->setText(QCoreApplication::translate("MainWindow", "+ \320\235\320\276\320\262\321\213\320\271 \321\207\320\270\321\202\320\260\321\202\320\265\320\273\321\214", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "\320\247\320\270\321\202\320\260\321\202\320\265\320\273\320\270", nullptr));
        btn_addBook->setText(QCoreApplication::translate("MainWindow", "+ \320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\272\320\275\320\270\320\263\321\203", nullptr));
        le_title->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\235\320\260\320\267\320\262\320\260\320\275\320\270\320\265...", nullptr));
        le_author->setPlaceholderText(QCoreApplication::translate("MainWindow", "\320\220\320\262\321\202\320\276\321\200...", nullptr));
        le_isbn->setPlaceholderText(QCoreApplication::translate("MainWindow", "ISBN...", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "\320\227\320\260\320\261\321\200\320\276\320\275\320\270\321\200\320\276\320\262\320\260\320\275\320\275\321\213\320\265 \320\272\320\275\320\270\320\263\320\270", nullptr));
        btn_cancelReservation->setText(QCoreApplication::translate("MainWindow", "\320\243\320\261\321\200\320\260\321\202\321\214 \320\261\321\200\320\276\320\275\321\214", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_3), QCoreApplication::translate("MainWindow", "\320\232\320\275\320\270\320\266\320\275\321\213\320\271 \321\204\320\276\320\275\320\264", nullptr));
        btn_refreshOverdue->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214 \321\201\320\277\320\270\321\201\320\276\320\272", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\321\201\321\200\320\276\321\207\320\272\320\270", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "\320\232\320\276\320\274\321\203 \320\262\321\213\320\264\320\260\320\275\320\260", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_4), QCoreApplication::translate("MainWindow", "\320\237\321\200\320\276\321\201\321\200\320\276\321\207\320\272\320\270 \320\270 \320\262\321\213\320\264\320\260\321\207\320\270", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
