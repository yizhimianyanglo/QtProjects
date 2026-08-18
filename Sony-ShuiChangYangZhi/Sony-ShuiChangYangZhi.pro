QT       += core gui charts network sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    faultdetect.cpp \
    graphdata.cpp \
    log.cpp \
    main.cpp \
    mainwindow.cpp \
    menu.cpp \
    mychildthread.cpp \
    mypoint.cpp \
    mytcpsocket.cpp \
    systemstate.cpp \
    waterbottom.cpp \
    watertop.cpp

HEADERS += \
    faultdetect.h \
    graphdata.h \
    log.h \
    mainwindow.h \
    menu.h \
    mychildthread.h \
    mypoint.h \
    mytcpsocket.h \
    systemstate.h \
    waterbottom.h \
    watertop.h

FORMS += \
    faultdetect.ui \
    log.ui \
    mainwindow.ui \
    menu.ui \
    mypoint.ui \
    systemstate.ui \
    waterbottom.ui \
    watertop.ui


#引入库头文件目录  $$PWD 当前 .pro 文件所在的目录路径。
INCLUDEPATH += $$PWD/include

#加载库  -L 库文件放在哪个目录  -l 要链接哪个库文件
LIBS+=  -L$$PWD/lib -lslideButtonLib

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
