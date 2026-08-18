#include "mainwindow.h"

#include"global.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    QString path = QApplication::applicationDirPath() + "/usersdata";
    qDebug()<<"userdata 目录: "<<path;

    // QApplication::applicationDirPath() 用于获取应用程序可执行文件所在的目录路径
    Global::GetWorkPath(path); //用户数据文件夹

    MainWindow w;
    w.show();
    return a.exec();
}
