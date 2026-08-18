#include "account.h"
#include "ui_account.h"

#include <QMessageBox>
#include <QRegularExpressionValidator>

Account* Account::m_Acc=nullptr;
QMutex Account::m_mutex;
Account* Account::GetM_Acc() // 类内声明 类外初始化
{
    if(m_Acc==nullptr)
    {
        m_mutex.lock();
        if(m_Acc == nullptr)
        {
            m_Acc = new Account(false,nullptr);
        }
        m_mutex.unlock();
    }

    return m_Acc;
}

Account::Account(bool find,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Account)
{
    ui->setupUi(this);



    // 在 Qt 中为 QLineEdit 设置输入验证器（Validator），用于限制用户输入的内容格式。
    //账户AccountLine只能输入数字
    ui->lineEdit_acc->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]+$")));
    //密码PwdLineEdit不允许输入#
    ui->lineEdit_pwd->setValidator(new QRegularExpressionValidator(QRegularExpression("[^#]*")));
    ui->lineEdit_doublePwd->setValidator(new QRegularExpressionValidator(QRegularExpression("[^#]*")));

     //初始化背景动态图
    m_movie = new QMovie(":/lib/find.gif");
    m_movie->setScaledSize(ui->AcMovieLabel->size());  // 设置缩放尺寸
    m_movie->setSpeed(80); //设置速度
    ui->AcMovieLabel->setMovie(m_movie);
    m_movie->start();

    //是找回密码则更改界面
    isFind(m_find);
}

Account::~Account()
{
    if(m_Acc)
    {
        m_Acc->deleteLater();
    }
    delete ui;
}

Account *Account::GetAccount(bool find)
{
    if(m_Acc == nullptr)
    {
        m_mutex.lock(); // 互斥锁
        if(m_Acc == nullptr)
        {
            m_Acc = new Account(find);
        }
        m_mutex.unlock();
    }
    else  //如果当前已经存在一个 Account 实例 (m_Acc != nullptr)，但它的成员变量 m_find 和当前请求的 find 不一致，就先删除旧对象，再新建一个新的 Account(find) 对象
    {
        //如果指针不为空但与此次请求的界面不同则重新构造，相同则直接返回
        if(m_Acc->m_find != find)
        {
            m_mutex.lock();

            if(m_Acc != nullptr)
            {
                delete m_Acc;
                m_Acc = new Account(find);
            }

            m_mutex.unlock();
        }
    }

    return m_Acc;
}



// 重写关闭事件
void Account::closeEvent(QCloseEvent *event)
{
    this->hide();
    emit BacktoLogin(true);
    //忽略要关闭这个窗口的事件.当前窗口不会被关闭
     event->ignore();
}

// 是否为找回密码还是注册
void Account::isFind(bool find)
{
    if(find==true)
    {
        setWindowTitle("找回密码");
        ui->lineEdit_pwd->hide();
        ui->label_3->hide();
        ui->label_4->hide();
        ui->lineEdit_doublePwd->hide();
        ui->btnZhuCe->setText("找回");
    }
    m_find = find;
}

// 接收套接字传回的结果
void Account::recvResultFromTcp(int type, QString pwd, QString result)
{
    if(type == FindPwd)
    {
        if(pwd == "")
        {
              QMessageBox::warning(this, "警告", "该账号不存在请重新输入!");
        }
        else
        {
            QMessageBox::information(this,"密码已找回","你的密码为"+pwd+"请牢记你的密码");
        }

        //服务器回应后恢复按钮
        ui->btnZhuCe->setEnabled(true);
        ui->btnZhuCe->setStyleSheet("font-size:15px;color:white;border-style:none;border-radius:8px 8px;background-color:rgb(0, 170, 255);");
        return;
    }
    else if(type == Registration)
    {
        if(result == "注册成功")
        {
            QMessageBox::information(this, "注册成功", "您的账号注册成功!");
        }
        else
        {
            QMessageBox::warning(this, "注册失败", "注册失败！该账号已存在，请重新输入新的账号或点击找回密码。");
        }

        ui->btnZhuCe->setEnabled(true);
        ui->btnZhuCe->setStyleSheet("font-size:15px;color:white;border-style:none;border-radius:8px 8px;background-color:rgb(0, 170, 255);");
        return;
    }
}

// 断开连接
void Account::DisConnectedFromSer(bool onl)
{
    /*
    this->isVisible() 判断一个控件或窗口是否当前对用户可见
        true：表示该控件或窗口当前是可见的。
        false：表示该控件或窗口当前是隐藏的  */

    //如果信息为断开连接且用户当前停留在注册界面则提示并返回
    if(onl == false && this->isVisible())
    {
        QMessageBox::warning(this, "警告", "您已断开连接!");
        this->hide();
        emit BacktoLogin(true);
    }

}

void Account::on_btnZhuCe_clicked()
{
   // 先判断账号密码合法性

    // 找回
       QString acc = ui->lineEdit_acc->text();
        if(acc.isEmpty())
       {
           QMessageBox::warning(this, "警告", "请输入账号!");
           return;
        }
        else if(acc.size()>9 || acc.size()<4)
        {
            QMessageBox::warning(this, "警告", "账号位数为4到9位!");
            return;
        }

        if(m_find == false) // 注册
        {
            QString pwd = ui->lineEdit_pwd->text();
            QString doublePwd = ui->lineEdit_doublePwd->text();

            if(pwd.isEmpty() || doublePwd.isEmpty())
            {
                QMessageBox::warning(this, "警告", "请输入密码!");
                return;
            }
            else if(pwd.size()<6 || doublePwd.size()<6)
            {
                QMessageBox::information(this, "提示", "密码位数至少为6位");
                return;
            }
            else if(pwd != doublePwd)
            {
                QMessageBox::warning(this, "警告", "两次输入的密码不一致!");
                return;
            }
        }


      //获取账号密码并发送，如果为找回密码则只发送账号
        int account = ui->lineEdit_acc->text().toInt();

        if(m_find)
        {
            emit AccountReg(FindPwd, account);
            //在服务器返回结果前关闭按钮
            ui->btnZhuCe->setEnabled(false);
            ui->btnZhuCe->setStyleSheet("font-size:15px;color:black;border-style:none;border-radius:8px 8px;background-color:rgb(170,170,170);");
            //qDebug() << "找回密码";
        }
        else
        {
            QString pwd = ui->lineEdit_pwd->text();
            emit AccountReg(Registration,account,pwd);
            ui->btnZhuCe->setEnabled(false);
            ui->btnZhuCe->setStyleSheet("font-size:15px;color:black;border-style:none;border-radius:8px 8px;background-color:rgb(170,170,170);");
            //qDebug()<<"注册账号";
        }

}


void Account::on_FanHui_clicked()
{
    this->hide();
    emit BacktoLogin(true);
}


