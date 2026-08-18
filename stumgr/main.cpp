#include "mainwindow.h"
#include"page_login.h"
#include <QApplication>

#include"stusql.h"
int main(int argc, char *argv[])
{
    //Qt的UI操作必须在主线程


    QApplication a(argc, argv);

    // Page_Login p;
    // p.show();

     MainWindow w;

     stusql sql;

    // w.show();
    return a.exec();
}
