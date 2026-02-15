QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
        boardlinkedlist.cpp \
        boardwindow.cpp \
        loginwindow.cpp \
        main.cpp \
        mainwindow.cpp \
        mapselectiondialog.cpp \
        splashwindow.cpp

HEADERS += \
    boardlinkedlist.h \
    boardwindow.h \
    cell.h \
    loginwindow.h \
    mainwindow.h \
    mapselectiondialog.h \
    splashwindow.h

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc \
    resources.qrc

FORMS += \
    MapSelectionDialog.ui \
    boardwindow.ui \
    loginwindow.ui \
    mainwindow.ui \
    splashwindow.ui
