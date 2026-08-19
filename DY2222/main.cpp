#include "mainwindow.h"

#include <QApplication>

#include <QDebug>
#include <QDir>

#include <QTimer>
#include "recitem.h"
#include "listbox.h"
#include "global.h"
#include <QDebug>

#include "friends.h"
#include "chatdatawidth.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Global::setAcc(QApplication::applicationDirPath()+"/userdata/");

    MainWindow w;

   // qDebug()<<QApplication::applicationDirPath()+"/userdata/";



    //w.show();

    // RecItem r;
    // r.show();

    // ListBox l;
    // l.show();


    // Friends *f = Friends::getInterface();
    // QList<FriendInfo> list = f->fsInfo;

    // for(int i=0;i<list.size();++i)
    // {
    //     qDebug()<<list[i].nickName;
    // }

    // f->deleteLater();
    // f = nullptr;


    // ChatDataWidth *c = new ChatDataWidth();
    // c->show();

    // QTimer::singleShot(3000,[=]()
    //                    {
    //     c->deleteLater();
    //     qDebug()<<"In c delete";
    // });


    return a.exec();
}
