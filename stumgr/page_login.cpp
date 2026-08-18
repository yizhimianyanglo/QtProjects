#include "page_login.h"
#include "ui_page_login.h"

#include"stusql.h"

#include<QSqlDatabase>
#include<QSqlError>
#include<QMessageBox>

Page_Login::Page_Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Page_Login)
{
    ui->setupUi(this);
    styleSheet();

}

Page_Login::~Page_Login()
{
    delete ui;
}

void Page_Login::on_btn_login_clicked()
{
    QString userName=ui->le_user->text();
    QString userPassword=ui->le_password->text();
    stusql stu;
    if(stu.dengluYanzheng(userName,userPassword)==true)
    {
        emit sendLoginSuccess();
    }

   // emit sendLoginSuccess();
}


void Page_Login::on_btn_exit_clicked()
{
    exit(0);//exit() 是一个标准库函数，用于终止当前运行的程序或进程
}

void Page_Login::styleSheet()
{
    ui->btn_exit->setStyleSheet(
        "background-color: #117192;"
        "color: white;"
        );
    ui->btn_login->setStyleSheet(
        "background-color: #117192;"
        "color: white;"
        );

}

