#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <QMovie>
#include <QMutex>
#include <QWidget>
#include <QCloseEvent>


#include "global.h"

namespace Ui {
class Account;
}

class Account : public QWidget
{
    Q_OBJECT

public:

    ~Account();

    static Account *GetAccount(bool find);  //单例模式
    static Account* GetM_Acc();
    Account(Account&)=delete;  // 单例模式删除拷贝构造
    Account operator=(const Account&)=delete;//单例模式(删除赋值构造)

    void closeEvent(QCloseEvent* event) override; //重写关闭事件，退出则返回登录界面
protected:
    void isFind(bool find); //为找回密码需隐藏密码输入栏

public slots:
    void recvResultFromTcp(int type, QString pwd, QString result); //接收tcp套接字传回的结果
    void DisConnectedFromSer(bool onl); //断开连接

signals:
   void BacktoLogin(bool fromacc);// 返回登录界面
    void AccountReg(int type,int Account,QString pwd=""); //发送账号密码信息

private slots:
   void on_btnZhuCe_clicked();

       void on_FanHui_clicked();

private:
   Ui::Account *ui;

   explicit Account(bool find,QWidget *parent=nullptr);//单例模式（将构造函数私有）

   bool m_find = false; // 是否为找回密码
   QMovie *m_movie; // 动态图
   static Account *m_Acc; //单例模式
   static QMutex m_mutex; // 锁

};

#endif // ACCOUNT_H
