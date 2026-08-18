#include "allmain.h"
#include "loadfileqss.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    //自动适应高分辨率   // 启用高分辨率缩放
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication a(argc, argv);
    LoadFileQss::setStyle("./Allthe.qss"); //加载qss 样式表，用静态方式
    AllMain w;
    w.show();

    return a.exec();
}
