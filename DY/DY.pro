QT       += core gui
QT += multimediawidgets multimedia
QT += network
QT += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17


# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


#指定 .ui 文件编译后的 .h 文件的输出目录
UI_DIR = $$PWD/ui_h



SOURCES += \
    chatdatawidth.cpp \
    friends.cpp \
    global.cpp \
    hovermenu.cpp \
    listbox.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    menu.cpp \
    mywidgetcontrols.cpp \
    picturepixmapitem.cpp \
    play_box.cpp \
    play_box_hot.cpp \
    play_box_tv.cpp \
    recitem.cpp \
    recitem_2.cpp \
    tcpthread.cpp \
    thread_qxlsx_read.cpp \
    tmychatdelegate.cpp \
    tmyfrinendsstyleditemdelegate.cpp \
    tmyvideowidget.cpp \
    tstyleditemdelegate.cpp \
    video_player_interface/video_data_proxy.cpp \
    video_player_interface/videoplaybackinterface.cpp \
    video_source_writefile.cpp


HEADERS += \
    chatdatawidth.h \
    friends.h \
    global.h \
    hovermenu.h \
    listbox.h \
    login.h \
    mainwindow.h \
    menu.h \
    mywidgetcontrols.h \
    picturepixmapitem.h \
    play_box.h \
    play_box_hot.h \
    play_box_tv.h \
    recitem.h \
    recitem_2.h \
    tcpthread.h \
    thread_qxlsx_read.h \
    tmychatdelegate.h \
    tmyfrinendsstyleditemdelegate.h \
    tmyvideowidget.h \
    tstyleditemdelegate.h \
    video_player_interface/video_data_proxy.h \
    video_player_interface/videoplaybackinterface.h \
    video_source_writefile.h


FORMS += \
    chatdatawidth.ui \
    listbox.ui \
    login.ui \
    mainwindow.ui \
    play_box.ui \
    play_box_hot.ui \
    play_box_tv.ui \
    recitem.ui \
    recitem_2.ui \
    video_player_interface/videoplaybackinterface.ui \


# QXlsx code for Application Qt project
QXLSX_PARENTPATH=./        # 当前 QXlsx 路径（. 表示 .pro 所在目录）
QXLSX_HEADERPATH=./header/ # QXlsx 头文件目录
QXLSX_SOURCEPATH=./source/ # QXlsx 源文件目录
include(./QXlsx.pri)



# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
