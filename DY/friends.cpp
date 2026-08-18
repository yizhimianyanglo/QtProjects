#include "friends.h"


#include <QList>
#include <QSqlError>
#include <QSqlQuery>
#include <QStackedWidget>
#include <QVBoxLayout>

#include <QStandardItemModel>


Friends *Friends::f=nullptr;

QMutex Friends::m_mutex;

Friends::Friends(QWidget *parent) :QWidget(parent)
{
    // 创建 QStackedWidget 作为聊天容器
    m_chatStackedWidget = new QStackedWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(m_chatStackedWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    setLayout(layout);

    iniFriendsList();

}

Friends::~Friends()
{
    if(f!=nullptr)
    {
        f->deleteLater();
        f = nullptr;
    }


}



void Friends::iniFriendsList()
{
    db = QSqlDatabase::addDatabase("QMYSQL","iniFirendsList");
    db.setHostName("192.168.88.88"); // localhost
    db.setUserName("root");
    db.setDatabaseName("test");
    db.setPassword("123456"); // 868789


    bool is_ok = db.open();

    if(!is_ok)
    {
        qDebug()<<"数据库打开失败："<<db.lastError();
        return;
    }


    QString sel = QString("select friends from dyfriend where acc = %1").arg(Global::acc); //Global::acc

    //QString selNick = QString("SELECT dyacc.nick, dyfriend.friends FROM dyacc, dyfriend WHERE dyacc.acc = %1 AND dyfriend.acc = %1").arg(8888);



    QSqlQuery q(db);

    if(!q.exec(sel))
    {
        qDebug()<<"查询失败！"<<db.lastError();
        return;
    }

    if(q.next())
    {
        QString str = q.value(0).toString();

        QStringList Accs = str.split("#");

        qDebug()<<"Accs.size: "<<Accs.size()<<"  "<<Accs[0]<<" "<<Accs[1];

        int pageIndex = 0;



        for(int i=0;i<Accs.size()-1;i++)
        {
            QString selNick = QString("select nick from DYACC where acc = %1").arg(Accs[i].toInt());
            q.exec(selNick);
            q.next();

            FriendInfo info;
            info.acc = Accs[i].toInt();
            info.index =i;
            info.nickName = q.value(0).toString();
            //info.TouXiang = Global::TXPath;
            info.TouXiang = Global::CreateRadiusborder(Global::userPath+Accs[i]+"/"+Accs[i]+".png",30);

            QString selTime = QString("select time from accmsg where acc = %1").arg(Global::acc);
            if(!q.exec(selTime))
            {
                info.lastMessageTime = QDateTime::fromString("2025-01-01 00:00:00", "yyyy-MM-dd hh:mm:ss"); //初始化时间
            }
            info.lastMessageTime = QDateTime::fromString("2025-01-01 00:00:00", "yyyy-MM-dd hh:mm:ss"); //初始化时间
            if(q.next())
            {
                info.lastMessageTime = q.value("time").toDateTime();
            }

            fsInfo.append(info);

            m_frInfoHash[info.acc] = info;


            // 为好友创建独立的 Model
            QStandardItemModel *model = new QStandardItemModel(this);
            m_friendModels[info.acc] = model;

            // 为好友创建独立的聊天界面
            ChatDataWidth *chat = new ChatDataWidth(this,info.nickName);
            m_friendChats[info.acc] = chat;

            // 添加到 QStackedWidget
            m_chatStackedWidget->addWidget(chat);
            m_accToPageIndex[info.acc] = pageIndex;
            pageIndex++;


            // 设置聊天模型
            chat->setChatModel(m_friendModels[info.acc]);

        }


        // 默认显示第一个好友的聊天界面
        if (m_chatStackedWidget->count() > 0) {
            m_chatStackedWidget->setCurrentIndex(0);
        }

    }

    db.close();
}

void Friends::updateLastMessageTime(quint32 acc)
{
    for (int i = 0; i < fsInfo.size(); ++i)
    {
        if (fsInfo[i].acc == acc)
        {
            fsInfo[i].lastMessageTime = QDateTime::currentDateTime(); // 更新为当前时间
            return;
        }
    }


}

Friends *Friends::getInterface()
{
    if(f == nullptr)
    {

        m_mutex.lock();
        if(f==nullptr)
        {
            f = new Friends;
        }
        m_mutex.unlock();
    }

    return f;
}


QStandardItemModel* Friends::getModel(quint32 acc)
{
    return m_friendModels.value(acc, nullptr);
}

ChatDataWidth* Friends::getChat(quint32 acc)
{
    return m_friendChats.value(acc, nullptr);
}

void Friends::switchToChat(quint32 acc)
{
    if (m_accToPageIndex.contains(acc))
    {
        m_chatStackedWidget->setCurrentIndex(m_accToPageIndex[acc]);

        Global::targetAcc = acc; // 更新当前聊天的目标 ACC

    }
}

// 假设这是好友列表的点击事件处理
void Friends::onFriendListItemClicked(const QModelIndex& index)
{
    // 获取当前点击好友的 ACC
    quint32 acc = fsInfo[index.row()].acc;

    // 切换到该好友的聊天界面
    switchToChat(acc);
}
