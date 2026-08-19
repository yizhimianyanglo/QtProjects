#include "video_player_interface/videoplaybackinterface.h"


#include "qevent.h"
#include "ui_h/ui_videoplaybackinterface.h"

//媒体
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QRandomGenerator>

#include <QMutex>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QToolButton>
#include <QLabel>
#include <QSlider>
#include <QSpacerItem>
#include <QTimer>
#include <QMenu>
#include <QAction>
#include <QEvent>
#include <QPropertyAnimation>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPixmap>
#include <QImage>
#include <QStandardItemModel>
#include <QTimeZone>
#include <QScrollBar>

VideoPlaybackInterface* VideoPlaybackInterface::videoPlayerInterface = nullptr;
QMutex  VideoPlaybackInterface::m_Mutex;

VideoPlaybackInterface::VideoPlaybackInterface(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VideoPlaybackInterface)

{


    ui->setupUi(this);


    ui->widget_left->installEventFilter(this);
    ui->widget_left->setMouseTracking(true);


    initControls(); // 初始化控制条控件
    iniAllMediaPlay();
    initTMyVideoWidget();//初始化视频界面的键盘鼠标事件

    ui->widget_player->setFocus(Qt::MouseFocusReason);

    connect(videoDataProxy,&Video_Data_Proxy::sendOneVideoPlayerIndo,this,&VideoPlaybackInterface::do_OneVideo);

    initWidget_Right();




}

VideoPlaybackInterface::~VideoPlaybackInterface()
{

    if(m_widgetControls)
    {
        delete m_widgetControls;
        m_widgetControls = nullptr;
        qDebug()<<"m_widgetControls delete ";
    }

    if(widget_Slider)
    {
        delete widget_Slider;
        widget_Slider = nullptr;
        qDebug()<<"widget_Slider delete";
    }
    if(myControls)
    {
        delete myControls;
        myControls = nullptr;
        qDebug()<<"myControls delete ";
    }


    if(m_player->isAvailable())
    {
        m_player->pause();
        m_player->stop();

    }




    if(manager_TX!=nullptr)
    {

        if(reply)
        {
            delete reply;
            reply = nullptr;
            qDebug()<<"delete reply";
        }
        delete manager_TX;
        manager_TX = nullptr;
        qDebug()<<"delete manager_TX";
    }




    delete ui;
}


void VideoPlaybackInterface::initWidget_Right()
{
    initLabAnmation();
    initMVD();
    iniScrollbar();



    //提醒模型数据已更换
    connect(videoDataProxy,&Video_Data_Proxy::uodataModelData,this,[this]()
            {


        qDebug()<<"提醒model 数据更换";
        for(int i=0;i<videoDataProxy->m_homeListVideo.size();++i)
        {
            QStandardItem *aItem = theListModel->item(i,0);
            if(aItem)
            {
                aItem->setData(QVariant::fromValue(videoDataProxy->m_homeListVideo[i]),Qt::UserRole);

                QModelIndex index = theListModel->index(i, 0);
                emit theListModel->dataChanged(index,index,{Qt::UserRole});
            }
        }
    });




}

void VideoPlaybackInterface::initLabAnmation()
{
    m_labAnmation = new QPropertyAnimation(this);
    m_labAnmation->setTargetObject(ui->label);
    m_labAnmation->setPropertyName("geometry");//必须设置属性名
    m_labAnmation->setDuration(200);
    m_labAnmation->setEasingCurve(QEasingCurve::OutQuad);//设置宽松曲线

    m_labAnmation->setStartValue(QRect(ui->label->x(),ui->label->y(),ui->label->width(),ui->label->height()));
    m_labAnmation->setEndValue(QRect(ui->label->x()+65,ui->label->y(),ui->label->width(),ui->label->height()));


}

void VideoPlaybackInterface::initMVD()
{
    theListModel = new QStandardItemModel(this);  // model

    styledItemDelegate = new TStyledItemDelegate(this); // 委托，代理
    styledItemDelegate->setThumbnailSize(QSize(ui->listView_playList->width()/3+20,80));

    ui->listView_playList->setModel(theListModel);
    ui->listView_playList->setItemDelegate(styledItemDelegate);

    ui->listView_playList->setSelectionMode(QAbstractItemView::SelectionMode::SingleSelection);//设置选择模式
    ui->listView_playList->setSelectionBehavior(QAbstractItemView::SelectionBehavior::SelectItems);//设置选择行为
    ui->listView_playList->setEditTriggers(QAbstractItemView::EditTrigger::NoEditTriggers);//设置 编辑触发器

    ui->listView_playList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);


    ui->listView_playList->setMouseTracking(true);

    ui->listView_playList->setAttribute(Qt::WA_Hover, true);


    ui->listView_playList->setFixedHeight(100*20);


 //   ui->listView_playList->
    //ui->scrollArea->verticalScrollBar()->setSingleStep(20);


    qDebug()<<"视频资源初始话好了，现在初始话播放列表。videoDataProxy->m_homeListVideo.size: "<<videoDataProxy->m_homeListVideo.size();

    for(quint16 i = 0;i<videoDataProxy->m_homeListVideo.size();++i)
    {

        QStandardItem *aItem = new QStandardItem();
        aItem->setData(QVariant::fromValue(videoDataProxy->m_homeListVideo[i]),Qt::UserRole);
        theListModel->setItem(i,aItem);
    }





    connect(ui->listView_playList,&QListView::clicked,this,[=](const QModelIndex &index){

        if(!index.isValid()) return;

        QVariant data = index.data(Qt::UserRole); //获取用户自定义数据
        if(data.canConvert<VideoInfo>()) //判断是否可以转换
        {
            VideoInfo info = data.value<VideoInfo>();//转换

            do_OneVideo(videoDataProxy->m_homeListVideoUrl[info.index].toLocalFile(),info.index);
        }

    });



    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->scrollArea->viewport()->installEventFilter(this);





}

void VideoPlaybackInterface::iniScrollbar()
{

    /*
    QString scrollBarStyle =
        "QScrollBar:vertical {"
        "background-color: rgb(14, 26, 50);"
        "width: 6px;"
        "border: none;"
        "}"
        "QScrollBar::handle:vertical {"
        "background-color: rgb(122, 175, 229);"
        "border-radius: 3px;"
        "min-height: 20px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "background-color: rgb(150, 195, 255);"
        "border-radius: 3px;"
        "}"
        "QScrollBar::handle:vertical:pressed {"
        "background-color: rgb(100, 150, 200);"
        "}"
        "QScrollBar::sub-line:vertical, "
        "QScrollBar::add-line:vertical {"
        "height: 0px;"
        "background: none;"
        "}"
        "QScrollBar::sub-page:vertical, "
        "QScrollBar::add-page:vertical {"
        "background: none;"
        "}"
        "QScrollBar::up-arrow:vertical, "
        "QScrollBar::down-arrow:vertical {"
        "width: 0px;"
        "height: 0px;"
        "background: none;"
        "}"; */

    QString scrollBarStyle =
        "QScrollBar:vertical {"
        "background-color: transparent;"
        "width: 6px;"
        "border: none;"
        "}"
        "QScrollBar::handle:vertical {"
        "background-color: #46494e;"
        "border-radius: 3px;"
        "min-height: 10px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "background-color: #595d63;"
        "border-radius: 3px;"
        "}"
        "QScrollBar::handle:vertical:pressed {"
        "background-color: #595d63;"
        "}"
        "QScrollBar::sub-line:vertical, "
        "QScrollBar::add-line:vertical {"
        "height: 0px;"
        "background: none;"
        "}"
        "QScrollBar::sub-page:vertical, "
        "QScrollBar::add-page:vertical {"
        "background: none;"
        "}"
        "QScrollBar::up-arrow:vertical, "
        "QScrollBar::down-arrow:vertical {"
        "width: 0px;"
        "height: 0px;"
        "background: none;"
        "}";

    QString scrollBarStyle_2 =
    "QScrollBar:vertical{background-color:transparent}"
                             "QScrollBar::handle{"
                             "background-color:#46494e;"
                             "border-radius:5px;"
                             "}"
                             "QScrollBar::handle:hover{"
                             "    background-color:#595d63;"
                             "}"
                             "QScrollBar::sub-page{"
                             "    background-color:transparent;"
                             "}"
                             "QScrollBar::add-page{"
                             "    background-color:transparent;"
                             "}"
                             "QScrollBar::sub-line{"
                             "    background-color:transparent;"
                             "}"
                             "QScrollBar::add-line{"
                             "    background-color:transparent;"
                             "}";



    ui->listView_playList->setStyleSheet(ui->listView_playList->styleSheet()+scrollBarStyle);
    ui->scrollArea->setStyleSheet(ui->scrollArea->styleSheet()+scrollBarStyle);
    //ui->scrollArea->setStyleSheet(ui->scrollArea->styleSheet()+scrollBarStyle_2);
}



VideoPlaybackInterface *VideoPlaybackInterface::getVideoPlaybackInterface(QWidget *parent)
{
    if(videoPlayerInterface==nullptr)
    {
        m_Mutex.lock();
        if(videoPlayerInterface == nullptr)
        {
            videoPlayerInterface = new VideoPlaybackInterface(nullptr);
        }

        m_Mutex.unlock();
    }

    return videoPlayerInterface;
}



void VideoPlaybackInterface::iniAllMediaPlay()
{
    try {
        m_player = new QMediaPlayer(this);
        QAudioOutput *audioOutput = new QAudioOutput(this);
        m_player->setAudioOutput(audioOutput); // 设置音频输出
        m_player->setVideoOutput(ui->widget_player); //设置视频输出

        connect(m_player,&QMediaPlayer::positionChanged,this,&VideoPlaybackInterface::do_positionChanged,Qt::QueuedConnection);//当媒体的播放位置发生变化时，会发出此信号，并携带当前的播放位置（以毫秒为单位）
        connect(m_player,&QMediaPlayer::durationChanged,this,&VideoPlaybackInterface::do_durationChanged,Qt::QueuedConnection); //当媒体的总时长确定或发生变化时，会发出此信号，并携带媒体的总时长（以毫秒为单位）。
        connect(m_player,&QMediaPlayer::playbackStateChanged,this,&VideoPlaybackInterface::do_playbackStateChanged,Qt::QueuedConnection);//播放器的播放控制状态（用户的操作状态）


        //当媒体的状态发生变化时，会发出此信号，并携带新的 QMediaPlayer::MediaStatus 枚举值。
        connect(m_player,&QMediaPlayer::mediaStatusChanged,this,[=](QMediaPlayer::MediaStatus newState)
                {
                    if(newState==QMediaPlayer::EndOfMedia)//媒体播放到达结尾
                    {
                        do_videoNex();//下一首
                    }
                    else if (newState == QMediaPlayer::BufferedMedia) {
                        qDebug() << "媒体已缓冲完成";
                    }
                    else if (newState == QMediaPlayer::StalledMedia) {
                        qDebug() << "媒体卡顿，尝试恢复...";

                    }

                });

        connect(m_player, &QMediaPlayer::errorOccurred, this, [=](QMediaPlayer::Error error, const QString &errorString){
            qDebug() << "播放器错误：" << errorString << "，错误代码：" << error;
        });


        // // 添加缓冲状态监控
        connect(m_player, &QMediaPlayer::bufferProgressChanged, this, [=](qreal progress){
            qDebug() << "缓冲进度：" << progress * 100 << "%";
            if (progress < 0.2) {
                // 缓冲不足警告
                qDebug() << "警告：缓冲不足";
            }
        });




    }
    catch (...)
    {

        qDebug()<<"崩溃出错";
    }



}

void VideoPlaybackInterface::do_videoNex()
{

    if(curPlayerIndex==-1 || videoDataProxy->m_homeListVideoUrl.isEmpty()) return;

    // 当前的播放模式
    int nexIndex;
    switch(curPlaybackMode)
    {
    case CurrentItemOnce: // 只播放当前项目一次
    {
        nexIndex=-1;
        break;
    }
    case CurrentItemInLoop: // 循环播放当前项目
    {
        nexIndex = curPlayerIndex;
        break;
    }
    case Sequential:  // 顺序播放，播放到末尾停止
    {
        nexIndex = curPlayerIndex+1;
        if (nexIndex >= videoDataProxy->m_homeListVideoUrl.size()) nexIndex = -1; // 结束
        break;
    }
    case Loop:  // 循环播放整个列表
    {
        nexIndex = curPlayerIndex+1;
        if(nexIndex>=videoDataProxy->m_homeListVideoUrl.size())
            nexIndex = 0;
        break;
    }
    case Random: // 随机播放
    {
        nexIndex = QRandomGenerator::global()->bounded(0,videoDataProxy->m_homeListVideoUrl.size());
        break;
    }
    default:
        break;

    }

    // qDebug()<<"下一条视频index："<<nexIndex;
    if(nexIndex!= -1)
    {
        playAtIndex(nexIndex);
    }
    else
    {
        playAtIndex(curPlayerIndex);
    }
}

void VideoPlaybackInterface::do_videoPre()
{
    int preIndex;

    preIndex = curPlayerIndex-1;

    if(preIndex!=-1)
    {
        playAtIndex(preIndex);
    }
    else
        playAtIndex(curPlayerIndex);

    // qDebug()<<"上一条视频index："<<curPlayerIndex;
}

void VideoPlaybackInterface::initTMyVideoWidget()
{
    connect(ui->widget_player,&TMyVideoWidget::togglePlayPause,this,&VideoPlaybackInterface::on_TBtnStPause_clicked);
    connect(ui->widget_player,&TMyVideoWidget::playerNex,this,&VideoPlaybackInterface::do_videoNex);
    connect(ui->widget_player,&TMyVideoWidget::playerPre,this,&VideoPlaybackInterface::do_videoPre);
}

// 格式化持续时间为 "HH:MM:SS" 或 "MM:SS"
QString VideoPlaybackInterface::formatDuration(quint64 seconds)
{
    if (seconds <= 0) return "00:00";

    seconds/=1000; //毫秒转化成秒

    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int secs = seconds % 60;

    if (hours > 0) {
        return QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    } else {
        return QString("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }


}

QString VideoPlaybackInterface::formatCount(quint64 cnt)
{
    int t = cnt/10000;
    int b = cnt%10000;

    if(t>0)
    {
        return QString("%1.%2万").arg(t).arg(QString::number(b).left(1));
    }
    else if(t==0)
        return QString::number(cnt);
}

QString VideoPlaybackInterface::getTime(quint64 time)
{
    // 方法5：获取系统时区 的时间戳时间
    QTimeZone systemTimeZone = QTimeZone::systemTimeZone();
    QDateTime systemTime = QDateTime::fromSecsSinceEpoch(time, systemTimeZone);



    quint64 curTime = QDateTime::currentSecsSinceEpoch();  //返回自 1970 年开始以来的当前秒数（UTC）。

    quint64 epoch_sec = curTime - time; // 当前时间 - 视频发布时间

    if(epoch_sec<=60)
    {
        return "1分钟前";
    }
    else if(epoch_sec<=600)
    {
        return "10分钟前";
    }
    else if(epoch_sec<=1800)
    {
        return "半小时前";
    }
    else if(epoch_sec<=3600)
    {
        return "1个小时前";
    }
    else if(epoch_sec<=3600*24)
    {
        return QString::number(epoch_sec/3600)+"小时前";
    }
    else if(epoch_sec < 2*24*60*60)
    {
        return "1天前";
    }
    else if(epoch_sec < 30*24*60*60)
    {
        return QString::number(epoch_sec/(3600*24)) + "天前";
    }
    else
    {
        return systemTime.toString("yyyy-MM-dd");
    }
}

void VideoPlaybackInterface::initProgressController()
{
    // m_timer = new QTimer(this);
    // m_timer->setInterval(100);
    // m_timer->setTimerType(Qt::TimerType::CoarseTimer);
    // connect(m_timer,&QTimer::timeout,[=]()
    //         {
    //     if (!m_player)
    //         return;

    //     if (m_player->playbackState() != QMediaPlayer::PlayingState)
    //         return;

    //     if (m_progressBar->isSliderDown())
    //         return;

    //             quint64 pos = m_player->position();

    //             if(m_progressBar->value() != pos)
    //                 {
    //                 m_progressBar->setValue(pos);
    //                // m_slider->setValue(pos);
    //             }

    //             positionTime = formatDuration(pos);
    //             m_labProgress->setText(positionTime+"/"+durationTime);


    //         });

    // m_timer->start();
}

void VideoPlaybackInterface::playAtIndex(int index)
{
    if(index<0 || index>=videoDataProxy->m_homeListVideoUrl.size()) return;



    // QModelIndex indexToSelect = theListModel->index(curPlayerIndex, 0);
    // ui->listView->setCurrentIndex(indexToSelect);


    curPlayerIndex = index;

    qDebug() << "开始播放视频 index：" << index;

    m_player->stop();

    m_player->setSource(videoDataProxy->m_homeListVideoUrl.at(index));
    m_player->play();
}

void VideoPlaybackInterface::do_positionChanged(qint64 position)
{
    //正在拖动滑动条，退出
    if(m_progressBar->isSliderDown())
        return;


    if (m_progressBar->value() == position)
        return;

    // 更新进度条
    m_progressBar->setValue(position);
    m_slider->setValue(position);


    positionTime = formatDuration(position);
    m_labProgress->setText(positionTime+"/"+durationTime);

}

void VideoPlaybackInterface::do_durationChanged(qint64 duration)
{
    m_progressBar->setRange(0,duration);
    m_slider->setRange(0,duration);


    durationTime = formatDuration(duration);

    m_labProgress->setText(positionTime+"/"+durationTime);
}

void VideoPlaybackInterface::do_playbackStateChanged(QMediaPlayer::PlaybackState newState)
{
    if(newState==QMediaPlayer::PlayingState)
    {
        m_btnStPause->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/pause.png"));

            //m_timer->start();
    }
    else if(newState==QMediaPlayer::PausedState)
    {
        m_btnStPause->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/start.png"));
         //m_timer->stop();
    }
}


void VideoPlaybackInterface::do_OneVideo(QString videoPath, quint32 index)
{

    Q_UNUSED(videoPath);

    if(index>=0 && index<videoDataProxy->m_homeListVideoUrl.size())
    {


        if(this->isHidden())
        {
            this->show();
           // this->raise();
        }
        curPlayerIndex = index;
        this->raise();

        if(manager_TX==nullptr)
        {
            manager_TX = new QNetworkAccessManager(this);
        }

        QString tx = videoDataProxy->m_homeListVideo[index].UPTXPath;
        QNetworkRequest request((QUrl(tx)));


        reply = manager_TX->get(request);


        connect(reply,&QNetworkReply::finished,this,[this,index]()
                {
                    if(reply->error()== QNetworkReply::NoError)
                    {
                        pix_UPTX = QPixmap::fromImage(QImage::fromData(reply->readAll()));

                        VideoInfo info = videoDataProxy->m_homeListVideo[index];
                        ui->label_UPTX->setPixmap(Global::CreateHeadShot2(pix_UPTX));
                        ui->label_UPTX->setScaledContents(true);
                        ui->label_UPTX->setStyleSheet("border-radius:22px;");
                        ui->label_UPName->setText(info.UPName);
                        ui->label_UPInfo->setText("66.6万粉丝 666.6万点赞");
                        ui->label_title->setText(info.title.size()>=30 ? info.title.left(30)+"..." : info.title);
                        ui->label_playCount->setText(formatCount(info.play_count));
                        ui->label_Danmu->setText(formatCount(info.danmu_count));
                        ui->label_time->setText(getTime(info.videoTime));
                        ui->TBtn_Dianzan->setText(formatCount(info.likeCount));
                        ui->TBtn_Shoucang->setText(formatCount(info.Shoucang));
                        ui->TBtn_Toubi->setText(formatCount(info.Toubi));
                    }

                    delete reply;
                    reply = nullptr;

                });


        playAtIndex(curPlayerIndex);
    }
}

void VideoPlaybackInterface::on_speed(qreal rate)
{
    //qDebug()<<"设置倍速为："<<rate*100 << "%";
    m_player->setPlaybackRate(rate);
}

void VideoPlaybackInterface::on_TBtnStPause_clicked()
{


    if(m_player->isPlaying())
    {
        m_player->pause();
    }
    else
    {
        m_player->play();
    }
}

void VideoPlaybackInterface::initControls()
{

    ui->widget_player->setFocus(Qt::MouseFocusReason);

    myControls = new MyWidgetControls();
    widget_Slider = myControls->getVideoSlider(); // 单独的滑动条窗口
    m_widgetControls = myControls->getControlsWidget(); //视频控制管理窗口
    m_progressBar = myControls->getProgressBar();
    m_labSpeed = myControls->getLabSpeed();
    m_btnStPause = myControls->getPlayPauseButton();
    m_labPlayerMode = myControls->getLabPlayerMode();
    m_btnFull = myControls->getFullScreenButton();
    m_labProgress = myControls->getProgressLabel();


    m_slider = myControls->getSlider(); //单个滑动条
    m_slider->setEnabled(false);
    m_slider->blockSignals(true);//永远不发出信号



    connect(m_labSpeed,&HoverMenu::menuActionTriggered,this,[=](qreal speed)
            {
                on_speed(speed);
            });

    connect(m_btnStPause,&QToolButton::clicked,this,&VideoPlaybackInterface::on_TBtnStPause_clicked);

    connect(m_labPlayerMode,&HoverMenu::menuActionTriggeredModel,this,[=](PlaybackMode playbackMode)
            {
                curPlaybackMode = playbackMode;
            });

    connect(m_btnFull,&QToolButton::clicked,this,[=]()
            {
                if(ui->widget_player->isFullScreen())
                {
                    ui->widget_player->setFullScreen(false);
                }
                else
                {
                    ui->widget_player->setFullScreen(true);
                }

                updateControlsPosition(m_widgetControls);
            });


    //关键：在拖动结束后才跳转
    connect(m_progressBar,&QSlider::sliderReleased,this,[this](){
        m_player->setPosition(m_progressBar->value());
    });



    //initProgressController();




    // 手动定位方案：使用浮动窗口确保在视频渲染表面之上
    if (ui->widget_left && m_widgetControls) {
        // 计算相对于屏幕的全局位置
        QPoint globalPos = ui->widget_left->mapToGlobal(QPoint(0, 0));
        int x = globalPos.x();
        int y = globalPos.y() + ui->widget_left->height() - m_widgetControls->height();

        // qDebug() << "Floating window setup - Global position:" << globalPos
        //          << "Widget left size:" << ui->widget_left->size()
        //          << "Controls height:" << m_widgetControls->height()
        //          << "Setting geometry to:" << QRect(x, y, ui->widget_left->width(), m_widgetControls->height());

        m_widgetControls->setGeometry(x, y, ui->widget_left->width(), m_widgetControls->height());
        m_widgetControls->show();
        m_widgetControls->raise(); // 确保在最前面

        m_widgetControls->hide();
    }

    // 使用QTimer::singleShot确保在事件循环中正确位置
    QTimer::singleShot(0, [this]() {
        if (ui->widget_left && m_widgetControls) {
            QPoint globalPos = ui->widget_left->mapToGlobal(QPoint(0, 0));
            int x = globalPos.x();
            int y = globalPos.y() + ui->widget_left->height() - m_widgetControls->height();

            // qDebug() << "Timer floating window setup - Global position:" << globalPos
            //          << "Widget left size:" << ui->widget_left->size()
            //          << "Controls height:" << m_widgetControls->height()
            //          << "Setting geometry to:" << QRect(x, y, ui->widget_left->width(), m_widgetControls->height());

            m_widgetControls->setGeometry(x, y, ui->widget_left->width(), m_widgetControls->height());
            m_widgetControls->show();
            m_widgetControls->raise();

            m_widgetControls->hide();
        }
    });


}



void VideoPlaybackInterface::iniSpeedMenu(HoverMenu &lab)
{
    // QMenu * menu_speed = new QMenu(this);

    // QAction *ac0_75 = new QAction("0.75x",menu_speed);
    // QAction *ac1_0 = new QAction("1.0x",menu_speed);
    // QAction *ac1_25 = new QAction("1.25x",menu_speed);
    // QAction *ac1_5 = new QAction("1.5x",menu_speed);
    // QAction *ac1_75 = new QAction("1.75x",menu_speed);
    // QAction *ac2_0 = new QAction("2.0x",menu_speed);
    // QAction *ac3_0 = new QAction("3.0x",menu_speed);

    // menu_speed->addAction(ac0_75);
    // menu_speed->addAction(ac1_0);
    // menu_speed->addAction(ac1_25);
    // menu_speed->addAction(ac1_5);
    // menu_speed->addAction(ac1_75);
    // menu_speed->addAction(ac2_0);
    // menu_speed->addAction(ac3_0);


    // lab.setMenu(menu_speed);

    // connect(&lab,&HoverMenu::menuActionTriggered,this,&VideoPlaybackInterface::on_speed);

}

void VideoPlaybackInterface::iniPlayerMode(HoverMenu &lab)
{
    // QMenu *m_playerMode = new QMenu(this);

    // QAction *actionDanji = new QAction("单集循环",this);
    // QAction *actionList = new QAction("列表循环",this);
    // m_playerMode->addAction(actionDanji);
    // m_playerMode->addAction(actionList);

    // lab.setMenu(m_playerMode);

    // // 改变播放模式
    // connect(&lab,&HoverMenu::menuActionTriggeredModel,this,[=](const PlaybackMode &playerMode)
    //         {
    //             curPlaybackMode = playerMode;

    //         });
}

void VideoPlaybackInterface::updateControlsPosition(QWidget *m_widgetControls)
{
    // if (!m_widgetControls || !ui->widget_left) return;

    // // 计算相对于屏幕的全局位置
    // QPoint globalPos = ui->widget_left->mapToGlobal(QPoint(0, 0));
    // int x = globalPos.x();
    // int y = globalPos.y() + ui->widget_left->height() - m_widgetControls->height();

    // // 确保 y 坐标不会超出边界
    // if (y < globalPos.y()) y = globalPos.y();
    // if (y > globalPos.y() + ui->widget_left->height() - m_widgetControls->height()) {
    //     y = globalPos.y() + ui->widget_left->height() - m_widgetControls->height();
    // }

    // // qDebug() << "Updating floating controls position: x=" << x << "y=" << y
    // //           << "width=" << ui->widget_left->width() << "height=" << m_widgetControls->height();

    // m_widgetControls->setGeometry(x, y, ui->widget_left->width(), m_widgetControls->height());
    // m_widgetControls->raise(); // 确保在最前面



    if (!m_widgetControls || !ui->widget_player) return;

    // 计算相对于屏幕的全局位置
    QPoint globalPos = ui->widget_player->mapToGlobal(QPoint(0, 0));
    int x = globalPos.x();
    int y = globalPos.y() + ui->widget_player->height() - m_widgetControls->height();

    // 确保 y 坐标不会超出边界
    if (y < globalPos.y()) y = globalPos.y();
    if (y > globalPos.y() + ui->widget_player->height() - m_widgetControls->height()) {
        y = globalPos.y() + ui->widget_player->height() - m_widgetControls->height();
    }

    // qDebug() << "Updating floating controls position: x=" << x << "y=" << y
    //           << "width=" << ui->widget_left->width() << "height=" << m_widgetControls->height();


    if(m_widgetControls->objectName() == "widget_Slider")
        y+=15;

    m_widgetControls->setGeometry(x, y, ui->widget_player->width(), m_widgetControls->height());
    m_widgetControls->raise(); // 确保在最前面

}

bool VideoPlaybackInterface::eventFilter(QObject *w, QEvent *e)
{
    if(w ==ui->widget_left || w == m_widgetControls)
    {
        if(e->type() == QEvent::Enter)
        {
            //   qDebug()<<"In widget_left";
            // 确保控件存在且已正确设置
            if (m_widgetControls && ui->widget_left) {
                widget_Slider->hide();
                m_widgetControls->show();
                updateControlsPosition(m_widgetControls);
                m_widgetControls->raise();//提升到最前面
                m_labSpeed->raise();
                m_labPlayerMode->raise();
                m_btnStPause->raise();
            }
            return true;
        }
        else if(e->type()==QEvent::Leave)
        {
            // 检查鼠标是否真的离开了整个控制区域
            if(m_widgetControls && ui->widget_left) {
                // 获取鼠标的全局位置
                QPoint globalMousePos = QCursor::pos();
                
                // 获取widget_left的全局矩形区域
                QPoint widgetLeftGlobalPos = ui->widget_left->mapToGlobal(QPoint(0, 0));
                QRect widgetLeftGlobalRect(widgetLeftGlobalPos, ui->widget_left->size());
                
                // 获取m_widgetControls的全局矩形区域
                QPoint controlsGlobalPos = m_widgetControls->mapToGlobal(QPoint(0, 0));
                QRect controlsGlobalRect(controlsGlobalPos, m_widgetControls->size());
                
                // 检查鼠标是否在widget_left或m_widgetControls区域内
                if (!widgetLeftGlobalRect.contains(globalMousePos) && !controlsGlobalRect.contains(globalMousePos)) {
                    // 只有当鼠标真正离开整个区域时才隐藏
                    m_widgetControls->hide();
                    widget_Slider->show();
                   updateControlsPosition(widget_Slider);
                }
            }
            return true;
        }

    }

    else if(w == ui->scrollArea->viewport() && e->type() == QEvent::Wheel)
    {
        QWheelEvent  * event = static_cast<QWheelEvent*>(e);
        int delta = event->angleDelta().y();  // 传统鼠标滚轮

        int step = delta / 120 * 60; // 控制速度   传统鼠标滚轮： 滚一格 ≈ ±120 像素    120/120  * 60  设置一个滚动的像素

        QScrollBar *bar = ui->scrollArea->verticalScrollBar();
        bar->setValue(bar->value()-step);

       // qDebug()<<"控制滚轮速度";

        return true; // 拦截默认滚动
    }

    return  QWidget::eventFilter(w,e);
}

void VideoPlaybackInterface::closeEvent(QCloseEvent *event)
{
    event->ignore();   // ❗关键:忽略关闭窗口

    if(m_player)
    {
        m_player->pause();
        m_player->stop();
    }

    if(!widget_Slider->isHidden())
    widget_Slider->hide();

    if(videoPlayerInterface)
    videoPlayerInterface->hide();

}



void VideoPlaybackInterface::on_btn_jianjie_clicked()
{
    ui->btn_jianjie->setStyleSheet(btn_selectionStyle);
    ui->btn_PLQ->setStyleSheet(btn_Style);


    m_labAnmation->setDirection(QAbstractAnimation::Direction::Backward);
    m_labAnmation->start();
}


void VideoPlaybackInterface::on_btn_PLQ_clicked()
{
    ui->btn_jianjie->setStyleSheet(btn_Style);
    ui->btn_PLQ->setStyleSheet(btn_selectionStyle);

    m_labAnmation->setDirection(QAbstractAnimation::Direction::Forward);
    m_labAnmation->start();
}





void VideoPlaybackInterface::on_TBtn_Dianzan_clicked(bool checked)
{
    if(checked)
    {
        ui->TBtn_Dianzan->setIcon(QIcon("://images/dianzan_sel.png"));

        ui->TBtn_Dianzan->setText(formatCount(++videoDataProxy->m_homeListVideo[curPlayerIndex].likeCount));
    }
    else
    {
        ui->TBtn_Dianzan->setIcon(QIcon("://images/dianan_2.png"));
        ui->TBtn_Dianzan->setText(formatCount(--videoDataProxy->m_homeListVideo[curPlayerIndex].likeCount));
    }
}


void VideoPlaybackInterface::on_TBtn_Toubi_clicked(bool checked)
{
    if(checked)
    {
        ui->TBtn_Toubi->setIcon(QIcon("://images/toubi_sle.png"));

        ui->TBtn_Toubi->setText(formatCount(++videoDataProxy->m_homeListVideo[curPlayerIndex].Toubi));
    }
    else
    {
        ui->TBtn_Toubi->setIcon(QIcon("://images/toubi.png"));
        ui->TBtn_Toubi->setText(formatCount(--videoDataProxy->m_homeListVideo[curPlayerIndex].Toubi));
    }
}


void VideoPlaybackInterface::on_TBtn_Shoucang_clicked(bool checked)
{
    if(checked)
    {
        ui->TBtn_Shoucang->setIcon(QIcon("://images/shoucang_sle.png"));

        ui->TBtn_Shoucang->setText(formatCount(++videoDataProxy->m_homeListVideo[curPlayerIndex].Shoucang));
    }
    else
    {
        ui->TBtn_Shoucang->setIcon(QIcon("://images/shoucang.png"));
        ui->TBtn_Shoucang->setText(formatCount(--videoDataProxy->m_homeListVideo[curPlayerIndex].Shoucang));
    }
}


void VideoPlaybackInterface::on_TBtn_Huancun_clicked(bool checked)
{
    if(checked)
    {
        ui->TBtn_Huancun->setIcon(QIcon("://images/shoucang_sle.png"));

    }
    else
    {
        ui->TBtn_Huancun->setIcon(QIcon("://images/shoucang.png"));

    }
}

