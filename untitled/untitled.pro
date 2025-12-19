QT += core gui widgets sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

include(QXlsx/QXlsx.pri)

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    database.cpp \
    addreaderdialog.cpp \
    readerhistorydialog.cpp \
    BitBuffer.cpp \
    QrSegment.cpp \
    QrCode.cpp

HEADERS += \
    mainwindow.h \
    database.h \
    addreaderdialog.h \
    readerhistorydialog.h \
    BitBuffer.hpp \
    QrSegment.hpp \
    QrCode.hpp

FORMS += \
    mainwindow.ui \
    addreaderdialog.ui \
    readerhistorydialog.ui

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
