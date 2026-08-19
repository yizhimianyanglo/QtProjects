#include "login.h"

#include "ui_login.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <QTimer>

#include "global.h"
Login::Login(QWidget *parent): QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    ui->widget_10->setVisible(false);
}

Login::~Login()
{
    delete ui;
}

void Login::on_btnLogin_clicked()
{

/*
    quint32 m_acc = ui->lineEdit_Account->text().toInt();
    QString m_pwd = ui->lineEdit_Pwd->text();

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

    QString sel = QString("select acc,pwd,nick from DYACC where acc = %1").arg(m_acc);
    QSqlQuery query(db);

    if(!query.exec(sel))
    {
        qDebug()<<"查询失败！"<<db.lastError();
        return;
    }

    if(query.next())
    {
        qDebug()<<query.value(0).toInt()<<" "<<query.value(1).toString();
        if(query.value(0).toInt()==m_acc && query.value(1).toString()==m_pwd)
        {

            Global::acc = m_acc;
            Global::pwd = m_pwd;
            Global::nick = query.value(2).toString();
            Global::TXPath = Global::userPath + QString::number(m_acc) +"/" + QString("%1").arg(m_acc) + ".png";

            emit UserLogin(login,m_acc,0,m_pwd,"");

        }
        else
        {
            ui->label_tishi->setText("密码错误，请重新输入");
            ui->widget_10->show();
            QTimer::singleShot(3000,ui->widget_10,&QWidget::hide);
        }

    }
    else
    {
        ui->label_tishi->setText("该用户不存在！ 请注册");
        ui->widget_10->show();
        QTimer::singleShot(3000,ui->widget_10,&QWidget::hide);
    }


*/
    quint32 m_acc = ui->lineEdit_Account->text().toInt();
    QString m_pwd = ui->lineEdit_Pwd->text();

    Global::acc = m_acc;
    Global::pwd = m_pwd;

    Global::createWorkPath(Global::userPath + QString::number(m_acc)); //创建 个人用户的acc文件夹
    Global::createWorkPath(Global::userPath + QString::number(m_acc) + "/" + "friendsTX");//创建 个人用户的acc的好友头像文件夹
    Global::createWorkPath(Global::userPath + QString::number(m_acc) + "/" +"recvMsg");
    Global::TXPath = Global::userPath + QString::number(m_acc) +"/" + QString("%1").arg(m_acc) + ".png";


    emit UserLogin(login,m_acc,0,m_pwd,"");
}

