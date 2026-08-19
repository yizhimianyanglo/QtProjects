#ifndef VIDEOPLAYBACKINTERFACE_H
#define VIDEOPLAYBACKINTERFACE_H

#include <QMediaPlayer>
#include <QWidget>

#include "QtWidgets/qwidget.h"
#include "video_player_interface/video_data_proxy.h"

#include "mywidgetcontrols.h"
#include "tmyvideowidget.h"
#include "tstyleditemdelegate.h"


class QStandardItemModel;

class QMutex;

class QMediaPlayer;
class QSlider;
class QToolButton;
class QLabel;
class QTimer;
class QPropertyAnimation;
class QNetworkAccessManager;
class QNetworkReply;
class QStandardItemModel;


namespace Ui {
class VideoPlaybackInterface;
}

// 唯一实例界面
class VideoPlaybackInterface : public QWidget
{
    Q_OBJECT

public:

    ~VideoPlaybackInterface();
    VideoPlaybackInterface(VideoPlaybackInterface& ) = delete;
    VideoPlaybackInterface& operator=(const VideoPlaybackInterface&) = delete;

    static VideoPlaybackInterface * getVideoPlaybackInterface(QWidget *parent);
    static void releaseInstance()
    {
        if(videoPlayerInterface!=nullptr)
        {

            delete videoPlayerInterface;
            videoPlayerInterface = nullptr;
            qDebug()<<"delete videoPlayerInterface 单例";
        }
    }


    void iniAllMediaPlay(); // 初始化媒体

    void initTMyVideoWidget();//初始化键盘鼠标的事件

    void updateControlsPosition(QWidget *);
    void initControls(); // 初始化控制条控件
    void iniSpeedMenu(HoverMenu& lab); //初始化倍速
    void iniPlayerMode(HoverMenu & lab);//初始化播放模式


    QString formatDuration(quint64 seconds); // 格式化持续时间为 "HH:MM:SS" 或 "MM:SS"
    QString formatCount(quint64 cnt);
    QString getTime(quint64 time);




    void initProgressController();//QMediaPlayer 负责播放视频，ui用定时器更新，解耦



private slots:
    void do_positionChanged(qint64 position);
    void do_durationChanged(qint64 duration);
    void do_playbackStateChanged(QMediaPlayer::PlaybackState newState);

    void do_OneVideo(QString videoPath,quint32 index); //点击单个视频 ，播放

    void  on_speed(qreal rate);
    void on_TBtnStPause_clicked();

    void do_videoNex();
    void do_videoPre();
    void playAtIndex(int index); //播放当前索引视频


    void on_TBtn_Dianzan_clicked(bool checked);

    void on_TBtn_Toubi_clicked(bool checked);

    void on_TBtn_Shoucang_clicked(bool checked);

    void on_TBtn_Huancun_clicked(bool checked);

private:
    Ui::VideoPlaybackInterface *ui;
    explicit VideoPlaybackInterface(QWidget *parent = nullptr);
    static VideoPlaybackInterface *videoPlayerInterface; // 单例对象
    static QMutex m_Mutex;



    QMediaPlayer *m_player;
    QString durationTime; // 视频总时长
    QString positionTime;// 播放时间
    quint16 curPlayerIndex = -1; //当前播放的索引
    PlaybackMode curPlaybackMode  =CurrentItemInLoop;//默认循环播放当前项目

    //PlaybackMode curPlaybackMode = CurrentItemInLoop;

    // 控件成员变量
    QWidget *m_widgetControls;
    QSlider *m_progressBar;
    QToolButton *m_btnStPause;
    QLabel  *m_labProgress;
    HoverMenu  *m_labPlayerMode;
    HoverMenu  *m_labSpeed;
    QToolButton *m_btnFull;


    MyWidgetControls *myControls;
    QWidget * widget_Slider;
    QSlider * m_slider;
    QTimer *m_timer;//定时控制m_slider 滑动条值


    //数据代理
    Video_Data_Proxy *videoDataProxy = Video_Data_Proxy::getVideoDataProxy();



/*##########################################     widget_right            ####################################################*/

public slots:
    void on_btn_jianjie_clicked();

    void on_btn_PLQ_clicked();

private:
    void initWidget_Right(); // 初始化右边
    void initLabAnmation(); // 简介和评论 的label 动画
    void initMVD(); //初始化 Model 、 view、delegate

    QString btn_selectionStyle = QString(R"(
QPushButton
{
    color:rgb(212, 78, 125);
    border-radius:12px;
    font-family: "微软雅黑", "Microsoft YaHei", "苹方", "PingFang SC", "Helvetica", "Arial", sans-serif;
font-weight: 500; /* 中等字重，非粗非细 */
font-size: 11pt;
border:none;
background-color: rgb(24, 25, 28);

}

QPushButton:hover
{

background-color: rgb(24, 25, 28);
    color: rgb(212, 78, 125);
}

                                    )");

    QString btn_Style = QString(R"(

QPushButton
{
    color:rgb(150,150,150);
    border-radius:12px;
    font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';
font-weight: 500; /* 中等字重，非粗非细 */
font-size: 11pt;
border:none;
background-color: rgb(24, 25, 28);

}

QPushButton:hover
{

background-color: rgb(24, 25, 28);
    color: rgb(212, 78, 125);
}


                )");



    QPropertyAnimation *m_labAnmation;


    //因为存储的是up头像路径，怎么获取头像得通过网络请求
    QPixmap pix_UPTX ;
    QNetworkAccessManager *manager_TX = nullptr;
    QNetworkReply *reply = nullptr;

    QStandardItemModel * theListModel = nullptr;
    TStyledItemDelegate *styledItemDelegate = nullptr;



    void iniScrollbar();


public:
    bool eventFilter(QObject *watched, QEvent *event) override;



    // QWidget interface
protected:
    void closeEvent(QCloseEvent *event) override;
};





#endif // VIDEOPLAYBACKINTERFACE_H
