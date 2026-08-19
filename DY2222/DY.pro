QT       += core gui
QT += multimediawidgets multimedia
QT += network
QT += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17


# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    chatdatawidth.cpp \
    friends.cpp \
    global.cpp \
    hovermenu.cpp \
    listbox.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    recitem.cpp \
    tcpthread.cpp \
    tmychatdelegate.cpp \
    tmyfrinendsstyleditemdelegate.cpp \
    tmyvideowidget.cpp \
    tstyleditemdelegate.cpp

HEADERS += \
    chatdatawidth.h \
    friends.h \
    global.h \
    hovermenu.h \
    listbox.h \
    login.h \
    mainwindow.h \
    recitem.h \
    tcpthread.h \
    tmychatdelegate.h \
    tmyfrinendsstyleditemdelegate.h \
    tmyvideowidget.h \
    tstyleditemdelegate.h

FORMS += \
    chatdatawidth.ui \
    listbox.ui \
    login.ui \
    mainwindow.ui \
    recitem.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
