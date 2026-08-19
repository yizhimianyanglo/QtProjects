#ifndef FRIENDS_H
#define FRIENDS_H

#include <QWidget>

#include "global.h"
#include "chatdatawidth.h"

#include <QSqlDatabase>

#include <QDateTime>
#include <QMutex>
#include <QMutexLocker>

class QStandardItemModel;
class QStackedWidget;

struct FriendInfo
{
    quint32 acc;//每个好友的账号
    QString nickName; //昵称
    QPixmap TouXiang;
    quint32 index;
    QDateTime lastMessageTime; //最后一条消息的时间
    QString lastStr; //最后一条消息内容


    // 初始化构造函数（避免未初始化问题）
    FriendInfo() : acc(0), index(0) {}
};



class Friends : public QWidget
{
    //Q_OBJECT
public:



    ~Friends();

    Friends(Friends&)=delete;
    Friends operator=(const Friends&)=delete;

   void iniFriendsList();
    void updateLastMessageTime(quint32 acc); //更新最后一条消息的时间
   static Friends* getInterface();


signals:

public:
     QList<FriendInfo> fsInfo; // 好友信息


    QSqlDatabase db;


    QStandardItemModel* getModel(quint32 acc);
    ChatDataWidth* getChat(quint32 acc);

    void switchToChat(quint32 acc);
    void onFriendListItemClicked(const QModelIndex& index);

    QStackedWidget* m_chatStackedWidget;  // 用于管理多好友聊天界面
    QHash<quint32, int> m_accToPageIndex; // ACC -> 页面索引映射

private:
    Friends(QWidget * parent = nullptr);

    static Friends *f;

   static QMutex m_mutex;



    QHash<quint16,QStandardItemModel*> m_friendModels;
    QHash<quint16,ChatDataWidth*> m_friendChats;
};

#endif // FRIENDS_H
