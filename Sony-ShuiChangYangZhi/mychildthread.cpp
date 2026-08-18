#include "mychildthread.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QMessageBox>
#include <QSqlQuery>
#include <QVariant>
#include <QDebug>

MyChildThread::MyChildThread(QObject *parent)
{

}

void MyChildThread::WorkConnectServerStatus()
{
    qDebug()<< QSqlDatabase::drivers();
     db = QSqlDatabase::addDatabase("QMYSQL","YJtype");

    db.setHostName("localhost");//主机
    // db.setPort(3306);//端口号
    db.setDatabaseName("test");//数据库名
    db.setUserName("root");//用户名
    db.setPassword("868789");//密码

    if(!db.open())
    {
        //QMessageBox::warning(nullptr,"提示","数据库打开失败,错误原因：\n"+db.lastError().text());
        emit databaseError(db.lastError().text());
            return;
    }


    timer = new QTimer;
    timer->setInterval(2000);

    connect(timer,&QTimer::timeout,this,[=]()
            {
        QSqlQuery sql(db);
        sql.exec("select fd from Identity;");
        sql.next();
        int YJfd=sql.value(0).toInt();
        sql.next();
        int PCfd=sql.value(0).toInt();
        emit WorkConnectTypeSignal(YJfd,PCfd);
        qDebug()<<YJfd<<" "<<PCfd;
    });

    timer->start();
}

void MyChildThread::stop()
{
    timer->stop();
    if (db.isOpen()) {
        db.close(); // 显式关闭数据库连接
    }
    timer->deleteLater();
}




