#include "widget.h"

#include <QApplication>
#include<denglu.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
   // Widget w;
   // w.show();

    denglu b; //开始时 显示登录界面
    b.show();
    return a.exec();
}
