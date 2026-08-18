#include "databasework.h"

#include <QSqlError>


DatabaseWork &DatabaseWork::getSqldb()
{

}

DatabaseWork::DatabaseWork(QWidget *parent)
{
    qDebug()<< QSqlDatabase::drivers();
    db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("localhost");
    db.setUserName("root");
    db.setDatabaseName("test");
    db.setPassword("868789");

    bool is_ok = db.open();

    if(!is_ok)
    {
        qDebug()<<"数据库打开失败："<<db.lastError();
        return;
    }
}


