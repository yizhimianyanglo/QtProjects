#include "maininterface.h"
#include "global.h"
#include <QApplication>

#include "maininterface.h"
int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    Global::GetWorkPath(QApplication::applicationDirPath() + "/userdata");


    qDebug()<<QApplication::applicationDirPath(); //返回当前应用程序可执行文件所在的目录路径。
    qDebug()<<QApplication::applicationFilePath();//返回当前应用程序可执行文件的完整路径和文件名。


    MainInterface m;


    return a.exec();
}
