QT       += core gui sql network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    account.cpp \
    addfriend.cpp \
    changedata.cpp \
    chatwindow.cpp \
    findfriends.cpp \
    global.cpp \
    login.cpp \
    main.cpp \
    maininterface.cpp \
    personaldata.cpp \
    pwderr.cpp \
    tcpthread.cpp

HEADERS += \
    account.h \
    addfriend.h \
    changedata.h \
    chatwindow.h \
    findfriends.h \
    global.h \
    login.h \
    maininterface.h \
    personaldata.h \
    pwderr.h \
    tcpthread.h

FORMS += \
    account.ui \
    addfriend.ui \
    changedata.ui \
    chatwindow.ui \
    findfriends.ui \
    login.ui \
    maininterface.ui \
    personaldata.ui \
    pwderr.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
