#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "global.h"
#include "hovermenu.h"
#include "tmyvideowidget.h"
#include "tstyleditemdelegate.h"
#include "listbox.h"
#include "tcpthread.h"
#include "login.h"
#include "tmyfrinendsstyleditemdelegate.h"
#include "tmychatdelegate.h"

#include "friends.h"

#include <QMainWindow>

#include <QMediaPlayer>


//#include <QStandardItemModel>

class QVideoWidget;
class QStandardItemModel;
class QSqlDatabase;


// // 视频播放模式 ，
// enum PlaybackMode
// {
//     CurrentItemOnce=0,      // 只播放当前项目一次
//     CurrentItemInLoop,    // 循环播放当前项目
//     Sequential,           // 顺序播放，播放到末尾停止
//     Loop,                 // 循环播放整个列表
//     Random                // 随机播放
// };

class QThread;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_speed(qreal rate); // 调整倍速

    void on_TBtnFull_clicked();

    void on_TBtnStPause_clicked();

    void on_TBtnFile_clicked();

    void on_TBtnPicture_clicked();

    void on_btnSend_clicked();

public:
    void iniAllMediaPlat();
    void iniMenu();//初始化状态栏
    void iniSpeedMenu();//初始化倍速菜单
    void iniMediaPlayerList(); //初始化媒体播放列表
    void iniPlayerList();//初始化播放列表

    void iniScrollbar();//初始化 homepage页面的滑动条


    /*  聊天  */
    void iniFriendsList();
    void sortFriendsList(quint32 acc); //按时间更新好友列表的顺序
    void recvMsg(QString str);//接收到了消息
    void recvFileInfo(QString fileName,quint64 fileAllSize,QString filePath);
    void iniChatView(); //初始化聊天的模型
    void createItem(MsgType info,Direction dir,QString Text); //创建Item
    void createSendItem(MsgType type,QString msg); //创建发送消息的item

    void userClickedFriendsList(const QModelIndex &index); //单集好友列表


signals:
    void sendMsgToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg);
    void sendMsgToCreate(MsgType type,QString msg);

    void starting();
public slots:
    void do_positionChanged(qint64 position);
    void do_durationChanged(qint64 duration);
    void do_playbackStateChanged(QMediaPlayer::PlaybackState newState);


     void do_mediaPlayPause();
     void do_videoNex();
     void do_videoPre();

   void playAtIndex(int index); //播放当前索引视频


   /*点击视频 播放单个视频*/
   void do_OneVideo(QString videoPath,quint32 index);

private:
    Ui::MainWindow *ui;

    QMediaPlayer *player;
    QString durationTime; // 视频总时长
    QString positionTime;// 播放时间

    PlaybackMode curPlaybackMode = CurrentItemInLoop;


        /*播放列表*/
        QList<QUrl> m_mediaPlayerLsit;//媒体播放列表
        int curPlayerIndex = -1; //当前播放的索引

         QList<VideoInfo> m_videoInfoList; // 视频信息列表

        QStandardItemModel *theListModel; // 视频 数据模型
         TStyledItemDelegate *styledItemDelegate; //代理
         // Global *m_global;


private:
         TcpThread *m_tcpThread;
         QThread *myTh01;
         Login *log;

         QStandardItemModel *theFrendsListModel;
         QSqlDatabase db;

         // 聊天的
         QStandardItemModel *theChatModel;
         TMyChatDelegate *ChatDelegate;

         quint64 count=0;


         Friends *f ;
         TMyFrinendsStyleditemDelegate *myFStyDelegate; //好友列表代理

         /* 接收的文件信息*/
         QString m_fileName;
         quint64 m_fileAllSize;
         QString m_filePath;



};
#endif // MAINWINDOW_H
