#include "mainwindow.h"

#include <QApplication>

#include <QDebug>
#include <QDir>
#include <QFontDatabase>

#include <QTimer>


#include "play_box_hot.h"




int main(int argc, char *argv[])
{
    //自动适应高分辨率   // 启用高分辨率缩放
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    //QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::Floor);// Round 四舍五入 Ceil（向上取整） Floor：向下取整

    QApplication a(argc, argv);

    Global::setAcc(QApplication::applicationDirPath()+"/userdata/");

    MainWindow w;



       int res = a.exec();

    return res;



    //return a.exec();
}
