#include "qqsqldata.h"

#include"global.h"
#include <QRandomGenerator>
#include<QSqlError>
#include<QMessageBox>
#include<QStringList>


Qqsqldata::Qqsqldata(QObject *parent)
    : QObject{parent}
{}

// 连接数据库
bool Qqsqldata::connectToSql()
{
    db=QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("localhost");
    db.setUserName("root");
    db.setPassword("868789");
    db.setDatabaseName("test");

    if(!db.open())
    {
        qDebug()<<"数据库打开失败"<<db.lastError();
        return false;
    }
    query=QSqlQuery(db);//进行绑定 此后可以使用query对象对数据库进行操作
    return true;

}

// 注册新用户
QString Qqsqldata::Addaccount(int account, QString pwd)
{
    bool is_ = query.exec(QString("insert into qqaccount(account,pwd) value(%1,'%2');").arg(account).arg(pwd));

    if(!is_)
    {
        qDebug()<<"用户注册失败"<<query.lastError();
        return "";
    }

    CreateFriends(account);
    // 生成随机数
    int rand = QRandomGenerator::global()->bounded(1,18);
    QString headshot = ":/lib/DefaultHead/touxiang"+QString::number(rand)+".jpg";  //随机分配一个默认头像编号
    return headshot;
}

//注册成功时在数据库创建该用户的好友列表
bool Qqsqldata::CreateFriends(int acc)
{
   bool is_ =  query.exec(QString("insert into qqfriends(account,friends) value(%1,'');").arg(acc));
    if(!is_)
   {
       qDebug()<<"好友列表创建失败"<<query.lastError();
        return false;
    }
    return true;
}

// 找回密码
QString Qqsqldata::FindPwd(int account)
{
    QString sel=QString("select pws from qqaccount where account=%1").arg(account);
    if(!query.exec(sel))
    {
        qDebug()<<"密码找回失败，查无此人"<<query.lastError();
        return "";
    }

    if(query.next())
    {
        QString  pwd=query.value(0).toString();
        return pwd;
    }
}


//验证登录账户密码是否错误，返回1为登录成功，返回0为重复登录，返回-1为账号密码错误
int Qqsqldata::LoginVerification(int acc, QString pwd)
{
    QString login = QString("select pwd,onlinestatus from qqaccount where account=%1;").arg(acc);
    if(!query.exec(login))
    {
        QMessageBox::about(NULL,"提示","查无此人");
        qDebug()<<"查无此人";
        return -1;
    }

    if(query.next()==false)
    {
        QMessageBox::about(NULL,"提示","查无此人");
        qDebug()<<"查无此人";
        return -1;
    }

    QString selPwd=query.value("pwd").toString();
    if(selPwd!=pwd)
    {
         QMessageBox::about(NULL,"提示","密码错误");
        qDebug()<<"密码错误";
         return -1;
    }


    QString is_zaixian = query.value("onlinestatus").toString();
    if(is_zaixian=="离线")
    {
        qDebug()<<"重复登录,该账号已登陆";
        QMessageBox::about(NULL,"提示","重复登录,该账号已登陆");
        return 0;
    }
    // 更改在线离线状态
   bool suc =  query.exec(QString("update qqaccount set onlinestatus='在线' where account=%1;").arg(acc));
    if(!suc)
   {
       qDebug()<<"在线状态更新失败";
   }
    return 1;
}

//返回该用户的所有好友
QVector<int> Qqsqldata::ReturnFris(int acc)
{
   bool is_ =  query.exec(QString("select friends from qqfriends where account=%1;").arg(acc));
    if(!is_)
   {
       qDebug()<<"返回用户好友列表失败"<<query.lastError();
        return {};
    }

    if(!query.next())
    {
        qDebug()<<" 好友列表空";
    }

    QVector<int> ans;
    QStringList FDList=query.value("friends").toString().split(","); //获取好友列表

    for(const auto &FD  : FDList) // 好友列表储存的字符账号
    {
        ans.push_back(FD.toInt());
        qDebug()<<FD.toInt();
    }

    return ans;
}

// 返回用户资料
QStringList Qqsqldata::UserMessages(int acc)
{
    QStringList userDatas;
    QString selM=QString("select nickname,signature,sex,age,birthday,location,blood_type,work,sch_comp from qqaccount where account = %1;").arg(acc);
    query.exec(selM);
    if(!query.next())
    {
        qDebug()<<"资料查找失败"<<query.lastError();
        return userDatas;
    }

    for(int i=0;i<9;i++)
    {
        userDatas.append(query.value(i).toString());
    }
    return userDatas;
}

//更改用户资料
bool Qqsqldata::ChangeUserMessages(int acc, QStringList uD)
{
    for(auto d : uD)
    {
        qDebug() << d;
    }

    //可以通过枚举值直接访问对应字段：
    QString sel =QString("update qqaccount set nickname = '%1',signature = '%2',sex = '%3',age = %4,birthday = '%5',location = '%6',blood_type = '%7',work = '%8',sch_comp = '%9' "
                                       "where account = %10;").arg(uD.at(ennickname)).arg(uD.at(ensignature)).arg(uD.at(ensex)).arg(uD.at(enage).toInt()).arg(uD.at(enbirthday)).arg(uD.at(enlocation)).arg(uD.at(enblood_type)).arg(uD.at(enwork)).arg(uD.at(ensch_comp)).arg(acc);



    if(!query.exec(sel))
    {
        qDebug()<<"更改用户资料失败"<<query.lastError();
        return false;
    }
    return true;
}

// 添加好友
bool Qqsqldata::AddFriend(int acc1, int acc2)
{
     //更新第一个用户的好友列表
    QString sel_1 = QString("select friends from qqfriends where account=%1").arg(acc1);
    if(!query.exec(sel_1))
    {
        qDebug()<<"查找好友失败"<<query.lastError();
        return false;
    }
    if(!query.next())
    {
        qDebug()<<"添加好友失败"<<query.lastError();
        return false;
    }

    QString FdData = query.value("friends").toString()+QString::number(acc2)+",";
    if(!query.exec(QString("update qqfriends set friends='%1' where account=%2;").arg(FdData).arg(acc1)))
    {
        qDebug()<<"修改失败"<<query.lastError();
        return false;
    }


     //更新第二个用户的好友列表
    QString sel_2 = QString("select friends from qqfriends where account=%1").arg(acc2);

    query.exec(sel_2);
    if(query.next()==false)
    {
        qDebug() << "acc1查找好友失败!";
        return false;
    }

    QString FdData_2 = query.value("friends").toString()+QString::number(acc1)+",";

    bool suc = query.exec(QString("update qqfriends set friends='%1' where account=%2;").arg(FdData).arg(acc2));
    if(!suc)
    {
        qDebug()<<"acc2 修改失败"<<query.lastError();
        return false;
    }

    return true;

}

// 删除好友
bool Qqsqldata::DelFriend(int acc1, int acc2)
{
    //QSqlQuery需要先调用next()来定位到结果集中的行，之后才能通过value()获取数据


    // 删除第一个用户的好友列表中的acc2
    QString delacc2 = QString::number(acc2); //将acc2转为字符串 方便比较
    query.exec(QString("select friends from qqfriends where account=%1 ;").arg(acc1));// 查询用户的好友列表
    if(!query.next())
    {
        qDebug()<<"acc1删除好友失败"<<query.lastError();
        return false;
    }

    QStringList user_DelFriends = query.value("friends").toString().split(",");
    QString user_friends;
    for(int i=0;i<user_DelFriends.size();i++)
    {
        if(user_DelFriends[i]==delacc2)
        {
            continue;
        }
        user_friends+=user_DelFriends[i]+",";
    }
    if(! query.exec(QString("update qqfriends set friends=%1;").arg(user_friends)))
    {
        qDebug()<<"acc1用户的好友列表删除和更新"<<query.lastError();
        return false;
    }



    // 删除第二个用户的好友列表中的acc1
    QString delacc1 = QString::number(acc1);
    query.exec(QString("select friends from qqfriends where account=%1").arg(acc2));
    if(!query.next())
    {
        qDebug()<<"acc2删除好友失败"<<query.lastError();
        return false;
    }

    QStringList user2_DelFriends = query.value("friends").toString().split(",");
    QString user2_friends;
    for(int i=0;i<user2_DelFriends.size();i++)
    {
        if(user2_DelFriends[i]==delacc1)
        {
            continue;
        }
        user2_friends+=user2_DelFriends[i]+",";
    }
    if(! query.exec(QString("update qqfriends set friends=%1;").arg(user2_friends)))
    {
        qDebug()<<"acc2用户的好友列表删除和更新"<<query.lastError();
        return false;
    }

    return true;
}

//更改在线状态
bool Qqsqldata::ChangeOnlineSta(int acc, QString sta)
{
   bool is_ =  query.exec(QString("update qqaccount set onlinestatus=%1 where account=%2;").arg(sta).arg(acc));
    if(!is_)
   {
       qDebug()<<"更改在线状态失败"<<query.lastError();
   }
    return is_;
}

//返回该用户的在线状态
QString Qqsqldata::OnLineSta(int acc)
{
   bool is_ =  query.exec(QString("select onlinestatus from qqaaccount where account=%1;").arg(acc));
    if(!is_)
   {
       qDebug()<<"返回用户的在线状态失败"<<query.lastError();
        return "";
    }

    if(!query.next())
    {
        qDebug()<<"无该账号";
            return "";
    }
   return query.value("onlinestatus").toString();
}

// 注销账户
bool Qqsqldata::Deleteaccount(int account)
{
    bool is_ = query.exec(QString("delete from qqaccount where account=%1;").arg(account));
    if(!is_)
    {
        qDebug()<<"账号注销失败"<<query.lastError();
        return false;
    }
    return true;
}
