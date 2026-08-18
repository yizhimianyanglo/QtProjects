#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>


int main(int argc, char *argv[])
{
     //自动适应高分辨率   // 启用高分辨率缩放
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
        //设置高 DPI 缩放因子的 舍入策略。
   QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::Floor);// Round 四舍五入 Ceil（向上取整） Floor：向下取整

    QApplication a(argc, argv);

   qDebug()<< QSqlDatabase::drivers();
   QSqlDatabase db = QSqlDatabase::addDatabase("QMYSQL");


   db.setHostName("localhost");//主机
   // db.setPort(3306);//端口号
   db.setDatabaseName("test");//数据库名
   db.setUserName("root");//用户名
   db.setPassword("868789");//密码
   bool ok = db.open();
   if (ok){
       qDebug()<< "数据库连接成功"<<endl;
   }
   else {
       QMessageBox::information(nullptr, "提示", "数据库连接失败,错误原因:\n"+db.lastError().text());
       return -1;
   }


    MainWindow w;
    w.show();


    return a.exec();
}
