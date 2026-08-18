#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPixmap>
#include <QLabel>
#include <QLineEdit>
#include <QHBoxLayout>
#include <QToolButton>

#include <QAudioOutput>
#include <QAction>
#include <QMenu>
#include <QDir>
#include <QRandomGenerator>
#include <QTimer>
#include <QFileDialog>


#include <QVideoWidget>
#include <QStandardItemModel>
#include <QMessageBox>

#include <QThread>

#include <QDebug>
#include <QDir>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    ui->stackedWidget->setCurrentIndex(0);


    connect(ui->TBtnHomePage,&QToolButton::clicked,this,[=]()
            {
                if(player->isPlaying()) player->stop();
                ui->stackedWidget->setCurrentIndex(0);
            });
    connect(ui->TBtnTuiJian,&QToolButton::clicked,this,[=]()
            {
                ui->stackedWidget->setCurrentIndex(1);
                if(curPlayerIndex!=-1)
                {
                    playAtIndex(curPlayerIndex);
                }
                else
                {
                    playAtIndex(0);
                }
            });
    connect(ui->TBtnFriends,&QToolButton::clicked,this,[=]()
            {
                if(player->isPlaying()) player->stop();
                ui->stackedWidget->setCurrentIndex(2);
            });


    ui->widget_player->setFocus();

    /*   视频播放   #######################################################################*/
    // 完成homepage 的播放 现在把初始化放在 global 然后在listbox 给每个recitem 初始化图片和点击播放
    iniScrollbar();// 初始化 homepage页面的滑动条
    iniAllMediaPlat(); //初始化视频播放

    // 当用户点击单个视频时，开始播放单个视频
    connect(ui->scrollAreaWidgetContents,&ListBox::sendResource,this,&MainWindow::do_OneVideo);




    /*######################################   抖音聊天   #################################################*/
    m_tcpThread = new TcpThread;
    myTh01 = new QThread(this);
    connect(this,&MainWindow::starting,m_tcpThread,&TcpThread::StartConnect);
    connect(this,&MainWindow::sendMsgToServer,m_tcpThread,&TcpThread::SendDataToServer);//发送文件
    connect(ui->listView_friendsList,&QListView::clicked,this,&MainWindow::userClickedFriendsList);


    m_tcpThread->moveToThread(myTh01);
    myTh01->start();
    emit starting(); //主界面发送开始连接服务器信号

    log = new Login;
    log->show();

    connect(log,&Login::UserLogin,m_tcpThread,&TcpThread::SendDataToServer);
    connect(log,&Login::UserLogin,this,[=]()
            {
                log->hide();
                log->deleteLater();
                log = nullptr;
              iniMenu(); //初始化状态栏
                this->show();
                f = Friends::getInterface();

              iniFriendsList();// 初始化好友列表
                iniChatView();//初始化chatView

            });


    ui->btnSend->setEnabled(false);
    connect(ui->textEdit,&QTextEdit::textChanged,[=]()
            {
                //qDebug()<<"textEdit 文本发生变化";
                if(ui->textEdit->toPlainText().size()==0)
                {
                    ui->btnSend->setEnabled(false);
                }
                else
                {
                    ui->btnSend->setEnabled(true);
                }
            });


    // 接收发来的消息
    connect(m_tcpThread,&TcpThread::sendMsgToMain,this,&MainWindow::recvMsg);
    connect(m_tcpThread,&TcpThread::sendFileInfoToMain,this,&MainWindow::recvFileInfo);
    connect(m_tcpThread,&TcpThread::recvWanCheng,this,&MainWindow::createItem);

    //connect(this,&MainWindow::sendMsgToServer,this,&MainWindow::createSendItem);
    connect(this,&MainWindow::sendMsgToCreate,this,&MainWindow::createSendItem);

    // // 点击好友
    // connect(ui->listView_friendsList, &QListView::clicked,this,[=](const QModelIndex& index)
    //         {
    //     QVariant data = index.data(Qt::UserRole);
    //    FriendInfo info = data.value<FriendInfo>();

    //     ChatDataWidth *chatPanel = f->getChat(info.acc);
    //    if(chatPanel) //检查是否存在
    //        {
    //         quint16 index = ui->stackedWidget_chatRight->indexOf(chatPanel);
    //        if(index == -1) //不存在
    //         {
    //             // 添加到 stackedWidget
    //             ui->stackedWidget_chatRight->addWidget(chatPanel);
    //             index = ui->stackedWidget_chatRight->indexOf(chatPanel);
    //        }

    //        // 切换到该聊天界面
    //        ui->stackedWidget_chatRight->setCurrentIndex(index);
    //    }
    // });

}

MainWindow::~MainWindow()
{
    if(myTh01->isRunning())
    {
        myTh01->quit();
        myTh01->wait();
        myTh01->deleteLater();
        m_tcpThread->deleteLater();
    }

    if(f!=nullptr)
    {
        f->deleteLater();
        f = nullptr;
    }

    delete ui;
}

void MainWindow::iniAllMediaPlat()
{
    //QVideoWidget（以及你继承的 TMyVideoWidget）默认是不接受焦点的，所以你按键盘它根本收不到事件
    ui->widget_player->setFocus(); //  手动设置焦点

    player = new QMediaPlayer(this);
    QAudioOutput *audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput); // 设置音频输出
    player->setVideoOutput(ui->widget_player); //设置视频输出

    connect(player,&QMediaPlayer::positionChanged,this,&MainWindow::do_positionChanged);//当媒体的播放位置发生变化时，会发出此信号，并携带当前的播放位置（以毫秒为单位）
    connect(player,&QMediaPlayer::durationChanged,this,&MainWindow::do_durationChanged);//当媒体的总时长确定或发生变化时，会发出此信号，并携带媒体的总时长（以毫秒为单位）。
    connect(player,&QMediaPlayer::playbackStateChanged,this,&MainWindow::do_playbackStateChanged);//播放器的播放控制状态（用户的操作状态）

    /* 暂停、播放、上一个、下一个*/
    connect(ui->widget_player,&TMyVideoWidget::togglePlayPause,this,&MainWindow::do_mediaPlayPause);
    connect(ui->widget_player,&TMyVideoWidget::playerNex,this,&MainWindow::do_videoNex);
    connect(ui->widget_player,&TMyVideoWidget::playerPre,this,&MainWindow::do_videoPre);

    //当媒体的状态发生变化时，会发出此信号，并携带新的 QMediaPlayer::MediaStatus 枚举值。
    connect(player,&QMediaPlayer::mediaStatusChanged,this,[=](QMediaPlayer::MediaStatus newState)
            {
                if(newState==QMediaPlayer::EndOfMedia)//媒体播放到达结尾
                {
                    do_videoNex();//下一首
                }
            });

    //关键：在拖动结束后才跳转
    connect(ui->ProgressBar,&QSlider::sliderReleased,this,[this](){
        player->setPosition(ui->ProgressBar->value());
    });



    iniSpeedMenu(); //倍速
    iniMediaPlayerList(); //媒体列表
    iniPlayerList(); // 初始化播放列表

    connect(ui->listView,&QListView::doubleClicked,this,[=](const QModelIndex &index){

        if(!index.isValid()) return;

        QVariant data = index.data(Qt::UserRole); //获取用户自定义数据
        if(data.canConvert<VideoInfo>()) //判断是否可以转换
        {
            VideoInfo info = data.value<VideoInfo>();//转换

            playAtIndex(info.index);
        }

    });
}

void MainWindow::iniMenu()
{

        // 创建一个容器 widget 来放图标 + 标题 + 搜索框
    QWidget *leftContainer = new QWidget(this);
    QHBoxLayout *leftLayout = new QHBoxLayout(leftContainer);
    leftLayout->setContentsMargins(10, 0, 10, 0); // 左右留点边距
    leftLayout->setSpacing(10); // 组件间距

    // 1. 图标
    QLabel *icon = new QLabel(this);
    QPixmap pix(":/C:/Users/22700/Desktop/DY/DY.png"); // 注意：路径如果是资源文件，应为 ":/xxx"
    if (pix.isNull()) {
        qDebug() << "图标加载失败！";
    }
    icon->setPixmap(pix.scaled(25, 25, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    icon->setFixedSize(25,25);

    // 2. 标题
    QLabel *title = new QLabel("抖音", this);
    title->setStyleSheet("font: 18pt 微软雅黑; color: white;");

    // 3. 搜索框
    QLineEdit *line = new QLineEdit(this);
    line->setPlaceholderText("搜索您感兴趣的内容");
    line->setFixedWidth(250); // 固定宽度，避免拉伸整个工具栏
    line->setStyleSheet(
        "QLineEdit {"
        "   font-family: 'Microsoft YaHei';"
        "   font-size: 14px;"
        "   border: 1px solid #555555;"
        "   border-radius: 15px;"
        "   padding: 5px 10px;"
        "   background-color: #333333;"
        "   color: white;"
        "}"
        "QLineEdit:hover { border: 1px solid #FFFFFF; }"
        "QLineEdit:focus { border: 1px solid #007BFF; }"
        );

    // 添加到左侧布局
    leftLayout->addWidget(icon);
    leftLayout->addWidget(title);
    leftLayout->addStretch();
    leftLayout->addWidget(line);
    // leftLayout->addStretch(); // 推后面的控件靠右
    leftLayout->setSpacing(10);


    // 添加左侧容器到工具栏
    ui->toolBar->addWidget(leftContainer);

    // 添加伸缩弹簧，把后续按钮推到右边
    QWidget *spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->toolBar->addWidget(spacer);

    // 放入用户头像和昵称
    QWidget *widget_TX_nick = new QWidget(this);
    QHBoxLayout *layout02 = new QHBoxLayout;

    //QPixmap Tx = Global::CreateHeadShot(":/C:/Users/22700/Desktop/DY/TX.png");

     // qDebug()<<"用户文件夹："<<Global::userPath;
     // qDebug()<<"用户头像："<<Global::TXPath;
    QPixmap Tx = Global::CreateHeadShot(Global::TXPath);
    if(Tx.isNull()) qDebug()<<"pix null";
    QLabel *labTX = new QLabel(this);
    labTX->setPixmap(Tx);
    labTX->setScaledContents(true);
    labTX->setFixedSize(28,28);

    QLabel *nick = new QLabel;
    nick->setText(Global::nick);
    nick->setStyleSheet("QLabel {font:12pt 隶书;color:white;}");

    layout02->setDirection(QHBoxLayout::LeftToRight);
    layout02->addWidget(labTX);
    layout02->addWidget(nick);
    layout02->addStretch();
    widget_TX_nick->setLayout(layout02);
    widget_TX_nick->setFixedWidth(150);
    layout02->setSpacing(10);
    layout02->setContentsMargins(0,0,0,0);

    ui->toolBar->addWidget(widget_TX_nick);

    //设置分割器样式表
    // 可选：设置工具栏样式
    ui->toolBar->setStyleSheet(
        "QToolBar { background: #161823;; spacing: 0px; }"
        "QToolBar::separator { width: 1px; margin-top:10px;margin-bottom:10px;margin-right:10px; background: #7d7d7d;}"
        );
    ui->toolBar->addSeparator();


    // 添加窗口控制按钮
    // 设置工具栏图标大小
    ui->toolBar->setIconSize(QSize(15,15));
    QWidget * widget_Tool = new QWidget(this);
    QHBoxLayout *layout03 = new QHBoxLayout;

    QToolButton *TBtnMin = new QToolButton;
    QToolButton *TBtnMAX = new QToolButton;
    QToolButton *TBtnClose = new QToolButton;

    connect(TBtnMin,&QToolButton::clicked,this,&MainWindow::showMinimized);
    connect(TBtnMAX,&QToolButton::clicked,this,&MainWindow::showMaximized);
    connect(TBtnClose,&QToolButton::clicked,this,&MainWindow::close);

    TBtnMin->setMinimumSize(15,15);
    TBtnMin->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/zuixiaohua.png"));
    TBtnMin->setIconSize(QSize(20,20));
    TBtnMin->setAutoRaise(true);

    TBtnMAX->setMinimumSize(20,20);
    TBtnMAX->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/Big.png"));
    TBtnMAX->setIconSize(QSize(12,12));
    TBtnMAX->setAutoRaise(true);

    TBtnClose->setMinimumSize(20,20);
    TBtnClose->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/guanbi.png"));
    TBtnClose->setIconSize(QSize(15,15));
    TBtnClose->setAutoRaise(true);

    layout03->addWidget(TBtnMin);
    layout03->addWidget(TBtnMAX);
    layout03->addWidget(TBtnClose);
    layout03->setSpacing(10);

    widget_Tool->setLayout(layout03);

    ui->toolBar->addWidget(widget_Tool);

}

// 初始化倍速菜单
void MainWindow::iniSpeedMenu()
{
    QMenu *menu_speed = new QMenu(this);

    QAction *ac0_75 = new QAction("0.75x",this);
    QAction *ac1_0 = new QAction("1.0x",this);
    QAction *ac1_25 = new QAction("1.25x",this);
    QAction *ac1_5 = new QAction("1.5x",this);
    QAction *ac1_75 = new QAction("1.75x",this);
    QAction *ac2_0 = new QAction("2.0x",this);
    QAction *ac3_0 = new QAction("3.0x",this);

    menu_speed->addAction(ac0_75);
    menu_speed->addAction(ac1_0);
    menu_speed->addAction(ac1_25);
    menu_speed->addAction(ac1_5);
    menu_speed->addAction(ac1_75);
    menu_speed->addAction(ac2_0);
    menu_speed->addAction(ac3_0);

    // 在 Designer 中，ui->labSpeed 已被提升为 HoverLabel
    ui->labSpeed->setMenu(menu_speed);

    connect(ui->labSpeed,&HoverMenu::menuActionTriggered,this,&MainWindow::on_speed);

    /*#################################################################*/
    QMenu *m_playerMode = new QMenu(this);

    QAction *actionDanji = new QAction("单集循环",this);
    QAction *actionList = new QAction("列表循环",this);
    m_playerMode->addAction(actionDanji);
    m_playerMode->addAction(actionList);

    ui->labPlayerMode->setMenu(m_playerMode);

    // 改变播放模式
    connect(ui->labPlayerMode,&HoverMenu::menuActionTriggeredModel,this,[=](const PlaybackMode &playerMode)
            {
                curPlaybackMode = playerMode;

            });

}
//初始化媒体播放列表
void MainWindow::iniMediaPlayerList()
{
    m_mediaPlayerLsit.clear();
    /*
    QDir dir("C:/Users/22700/Desktop/video/");
    if(!dir.exists())
    {
        qDebug()<<"not exists"<<"C:/Users/22700/Desktop/video";
        return;
    }
    else
    {
        qDebug()<<"video 初始化成功";
    }

    // const QStringList &nameFilters —— 文件名过滤器  QDir::Filters filters —— 条目类型过滤器   QDir::SortFlags sort —— 排序方式
  //  QStringList QDir::entryList(const QStringList &nameFilters, QDir::Filters filters = NoFilter, QDir::SortFlags sort = NoSort) const

    // 常见视频格式扩展名
    QStringList videoExtensions;
    videoExtensions << "*.mp4" << "*.avi" << "*.mkv" << "*.mov" << "*.wmv"
                    << "*.flv" << "*.mpg" << "*.mpeg" << "*.m4v" << "*.webm"
                    << "*.3gp" << "*.rmvb" << "*.ts" << "*.vob";

    // 获取所有匹配的文件
    QStringList files = dir.entryList(videoExtensions, QDir::Files, QDir::NoSort);

    for(int i=0;i<files.size();++i)
    {
        QString fullPath = dir.absoluteFilePath(files.at(i)); // ✅ 拼接完整路径
        qDebug()<<files.at(i)<<"    "<<fullPath;
        m_mediaPlayerLsit.append(QUrl::fromLocalFile(fullPath));
    }

    if(m_mediaPlayerLsit.isEmpty())
    {
        return;
    }

     playAtIndex(0);
*/
    for(int i=0;i<ListBox::m_homeListVideo.size();i++)
    {
        m_mediaPlayerLsit.append(QUrl::fromLocalFile(ListBox::m_homeListVideo[i].videoPath));
    }

    if(m_mediaPlayerLsit.isEmpty())
    {
        return;
    }

    //playAtIndex(0);

}

//初始化播放列表
void MainWindow::iniPlayerList()
{
    m_videoInfoList.clear();

    int st = m_mediaPlayerLsit.size();

    //给播放列表初始化
    theListModel = new QStandardItemModel(this);
    styledItemDelegate = new TStyledItemDelegate(this);
    styledItemDelegate->setThumbnailSize(QSize(ui->listView->width()/2,100));

    ui->listView->setModel(theListModel);
    ui->listView->setItemDelegate(styledItemDelegate);

    ui->listView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->listView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->listView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // 启用鼠标跟踪以支持 hover 效果
    ui->listView->setMouseTracking(true);
    ui->listView->setAttribute(Qt::WA_Hover, true);

    // 视频储存在 本地文件夹中
    QString str ="C:/Users/22700/Desktop/home_video/";

    for(int i=0;i<st;i++)
    {
        QUrl url(m_mediaPlayerLsit.at(i));

        QString videoPath = url.toLocalFile(); //视频路径
        QFileInfo fileVideoInfo(videoPath); //视频信息

        VideoInfo info;
        info.filePath = videoPath;
        info.fileSize = fileVideoInfo.size();
        info.title = " ";
        info.index = i;
        info.thumbnail = str+QString::number(i+1)+".png";

        m_videoInfoList.append(info);

        // 创建模型项并绑定 VideoInfo
        QStandardItem *aItem = new QStandardItem(info.title);
        aItem->setData(QVariant::fromValue(info), Qt::UserRole);
        theListModel->setItem(i, aItem);
    }

    m_videoInfoList[0].title = "【四慌/诀别书】 “每个升调都是我不舍得的回眸”#二次元 #四月是你的谎言";
    m_videoInfoList[1].title = "别给我小马唱死了呜呜呜 《王妃》 ";
    m_videoInfoList[2].title = "那为何紫灵能常伴韩立左右？这就不得不说韩天尊与紫灵仙子的七次 重逢啦！#凡人修仙传";
    m_videoInfoList[3].title = "“你才几岁，却要等她一辈子”#二次元";
    m_videoInfoList[4].title = "我不是什么二次元，只是一个臭看番的#中二病";
    m_videoInfoList[5].title = "“回头看见的永远都是你！” #二次元";
    m_videoInfoList[6].title = "“五岁小孩的人生哲理” #蜡笔小新";
    m_videoInfoList[7].title = "单细胞的小新是在太可爱了 #蜡笔小新";
    m_videoInfoList[8].title = "小新没有一顿打是白挨的 #蜡笔小新";
    m_videoInfoList[9].title = "“今天又是被自己帅醒的一天！”";
    m_videoInfoList[10].title = "“怕你知道，又怕你不知道我不喜欢你” #情书 #藤井树";
    m_videoInfoList[11].title = "完美的“灵魂伴侣”，是爱情里最大的隐形陷阱 #花束般的恋爱 #深度解析";
    m_videoInfoList[12].title = "球场上的羽球精灵，球场下的温柔姐姐-志田千阳";
    m_videoInfoList[13].title = "我是第一个上岛的中国人？在世界上最孤独的房子里过一夜！";
    m_videoInfoList[14].title = "Links | 隐藏着600万年的地球记忆！探索日本人最神秘的离岛群--隐岐诸岛";
    m_videoInfoList[15].title = "我们在东京，找到了异世界的入口！";
    m_videoInfoList[16].title = "【你为什么总是觉得很累？】如何高效休息！";
    m_videoInfoList[17].title = "【每天6杯咖啡】我的身体发生了什么变化! ";
    m_videoInfoList[18].title = "世界上最美的岛屿！断崖绝壁上的旷野之息！| 法罗群岛 ";
    m_videoInfoList[19].title = "《咋们结婚吧！》#中二病 ";

    for(int i=0;i<st;i++)
    {
        QStandardItem *item = theListModel->item(i);
        if (item) {
            item->setData(QVariant::fromValue(m_videoInfoList[i]), Qt::UserRole);  // 更改了模型数据

            QModelIndex idx = theListModel->index(i, 0);
            emit theListModel->dataChanged(idx, idx, {Qt::UserRole}); //通知数据已更换  改了数据，就必须 主动告诉 Qt。QT会自动处理信号
        }
    }
}

void MainWindow::iniScrollbar()
{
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
        "}";


    QString listStyle = ui->listView->styleSheet();

    ui->scrollArea->setStyleSheet(scrollBarStyle);
    ui->listView->setStyleSheet(listStyle+scrollBarStyle);

    QString chatStyle = ui->listView_chat->styleSheet();
    ui->listView_chat->setStyleSheet(chatStyle+scrollBarStyle);

    QString friendsStyle = ui->listView_friendsList->styleSheet();
    ui->listView_friendsList->setStyleSheet(friendsStyle+scrollBarStyle);
}

// 初始化好友列表
void MainWindow::iniFriendsList()
{

    // 当前用户的好友信息和列表

    theFrendsListModel = new QStandardItemModel(this);
    myFStyDelegate = new TMyFrinendsStyleditemDelegate(this);

    ui->listView_friendsList->setModel(theFrendsListModel); //设置模型
    ui->listView_friendsList->setItemDelegate(myFStyDelegate);//设置代理
    myFStyDelegate->setImageSize(QSize(40,40));

    ui->listView_friendsList->setEditTriggers(QAbstractItemView::NoEditTriggers); //设置编辑触发器
    ui->listView_friendsList->setSelectionBehavior(QAbstractItemView::SelectItems); //选择行为
    ui->listView_friendsList->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->listView_friendsList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff); // 设置水平滑动条

    QList<FriendInfo> list = f->fsInfo; //好友列表信息

    for(int i=0;i<list.size();i++)
    {
        FriendInfo info = list[i]; //获取当前好友的信息

        qDebug()<<"好友"<<i+1<<"  正在加载";

        // 创建模型项并绑定 用户自定义数据
        QStandardItem *aitem = new QStandardItem;
        aitem->setData(QVariant::fromValue(info),Qt::UserRole);
        theFrendsListModel->setItem(i,aitem);
    }


}

void MainWindow::sortFriendsList(quint32 acc)
{
    f->updateLastMessageTime(acc);

    int targetItem = -1;
    for(int i=0;i<theFrendsListModel->rowCount();++i)
    {
        QStandardItem *aItem = theFrendsListModel->item(i,0);
        FriendInfo info = aItem->data(Qt::UserRole).value<FriendInfo>(); //提取自定义数据
        if(info.acc == acc)
        {
            targetItem = i;
            break;
        }
    }

    if(targetItem>0)
    {
        //QStandardItem *aItem = theFrendsListModel->takeItem(targetItem);
        QList<QStandardItem*> aItems = theFrendsListModel->takeRow(targetItem);
        //theFrendsListModel->removeRow(targetItem);
        theFrendsListModel->insertRow(0,aItems); //插入到第一行
    }

}

void MainWindow::recvMsg(QString str)
{
    // ui->textEdit->append("接收到了信息："+ str);
    // QMessageBox::information(nullptr,tr("消息"),str);
}

void MainWindow::recvFileInfo(QString fileName, quint64 fileAllSize, QString filePath)
{
    // ui->textEdit->append("接收到文件信息："+ fileName + "##"+QString::number(fileAllSize)+"##"+filePath);

     // 接收文件头，储存文件信息
    m_fileName = fileName;
    m_fileAllSize = fileAllSize;
    m_filePath = filePath;
}

void MainWindow::iniChatView()
{
    // // 创建模型和代理
    // theChatModel = new QStandardItemModel(this);
    // ChatDelegate = new TMyChatDelegate(this);

    // ChatDelegate->setImageSize(QSize(40,40));//设置头像的size

    // ui->listView_chat->setModel(theChatModel);
    // ui->listView_chat->setItemDelegate(ChatDelegate);

    // ui->listView_chat->setEditTriggers(QAbstractItemView::NoEditTriggers);
    // ui->listView_chat->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // ui->listView_chat->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    // ui->listView_chat->setSelectionMode(QAbstractItemView::NoSelection);


    // ui->listView_chat->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    // // 确保 ListView 内容不会影响 Splitter
    // ui->listView_chat->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);

    // ui->listView_chat->setSpacing(15);

   // ui->listView_chat->scrollToBottom();

    if(!ui->widget_chatRight->layout())
    {
        QVBoxLayout* layout = new QVBoxLayout(ui->widget_chatRight);
        layout->setContentsMargins(0, 0, 0, 0);
    }

    ui->widget_chatRight->layout()->addWidget(f->m_chatStackedWidget);

    // 4. 重要：移除 Friends 对 m_chatStackedWidget 的所有权
    //    （避免 Friends 销毁时删除这个控件）
    f->m_chatStackedWidget->setParent(ui->widget_chatRight);

}

void MainWindow::createItem(MsgType info,Direction dir,QString str)
{
    // 设置model的自定义数据，然后qt自动调用paint ，获取自定义数据来选择画哪种类型消息

    MsgSendorRecv msgInfo;
    msgInfo.dirtion = dir;
    msgInfo.time = QDateTime::currentDateTime();
    msgInfo.msgtype=info;


    if(dir==In) //接收,显示对方头像
    {
        sortFriendsList(Global::msgFromacc);
        msgInfo.TXPath = Global::userPath+QString::number(Global::msgFromacc)+"/"+QString::number(Global::msgFromacc)+".png";//对象头像

        QDir m_dir;

        if(!m_dir.exists(Global::userPath+QString::number(Global::msgFromacc)+"/"+QString::number(Global::msgFromacc)+".png"))
        {
            qDebug()<<"头像路径不存在："<<Global::userPath+QString::number(Global::msgFromacc)+"/"+QString::number(Global::msgFromacc)+".png";
        }
    }
    else if(dir == Out) //发送
    {
        sortFriendsList(Global::targetAcc);
        msgInfo.TXPath = Global::TXPath; //自己的头像
    }

     msgInfo.TX = Global::CreateRadiusborder(msgInfo.TXPath,30); // 储存头像

    switch(info)
    {
        case itsMsg:
        {
            if(!str.isNull())
            msgInfo.text = str;
          //  msgInfo.pix = Global::CreateRadiusborder(msgInfo.filePath,0);// 储存发送或接收的图片，不要圆角

            QStandardItem *aItem = new QStandardItem;
            aItem->setData(QVariant::fromValue(msgInfo),Qt::UserRole);
            theChatModel->appendRow(aItem);
            qDebug()<<msgInfo.text;

            // 更新好友列表的提示消息
            QStandardItem *item = theFrendsListModel->item(0,0);
            FriendInfo info = QVariant(item->data(Qt::UserRole)).value<FriendInfo>();
            info.lastStr = str;
            item->setData(QVariant::fromValue(info),Qt::UserRole);

            break;
        }
        case itsImage:
        {
            msgInfo.filePath= m_filePath;
            msgInfo.pix = Global::CreateRadiusborder(msgInfo.filePath,0); //提前储存图片


            QImage image(msgInfo.filePath);
            if(!image.isNull())
            {
                qDebug()<<"发送的图片Size: "<<image.width()<<" "<<image.height();
                const int MAX_WIDTH = 300;
                if(image.width()>MAX_WIDTH)
                {
                    //将图像按原始宽高比（aspect ratio）缩放，使其宽度等于指定值，高度自动按比例调整。
                    msgInfo.cachedImageSize = image.scaledToWidth(300,Qt::SmoothTransformation).size();
                }
                else
                {
                    msgInfo.cachedImageSize = image.size();
                }
            }
            else
            {
                qDebug()<<"路径空";
                msgInfo.cachedImageSize = QSize(100,100);
            }

            qDebug()<<"图片压缩后size："<<msgInfo.cachedImageSize;

            QStandardItem *aItem = new QStandardItem();
            aItem->setData(QVariant::fromValue(msgInfo),Qt::UserRole);
            theChatModel->appendRow(aItem);

            // 更新好友列表的提示消息
            QStandardItem *item = theFrendsListModel->item(0,0);
            FriendInfo info = QVariant(item->data(Qt::UserRole)).value<FriendInfo>();
            info.lastStr = "[图片]";
            item->setData(QVariant::fromValue(info),Qt::UserRole);

            break;
        }
        case itsFile:
        {
            msgInfo.filePath = m_filePath;
            msgInfo.fileName = m_fileName;
            msgInfo.fileAllSize = m_fileAllSize;
            qDebug()<<"msgInfo.fileName: "<<msgInfo.fileName;


            // 提前存储文件类型的图片
            QStringList str = m_fileName.split(".");
            if(str.size()==2)
            {
                if(str[1]=="txt")
                {
                    msgInfo.pix = Global::CreateRadiusborder(":/C:/Users/22700/Desktop/DY/txt.png",0).scaledToWidth(40); // 存储着txt的图标
                    msgInfo.fileType = txt;
                }
                else if(str[1]=="pdf")
                {
                    msgInfo.pix = Global::CreateRadiusborder(":/C:/Users/22700/Desktop/DY/PDF.png",0).scaledToWidth(40);
                    msgInfo.fileType = pdf;
                }
                else if(str[1]=="docx" || str[1]=="doc")
                {
                    msgInfo.pix = Global::CreateRadiusborder("://C:/Users/22700/Desktop/DY/WORD.png",0).scaledToWidth(40);
                    msgInfo.fileType = docx;
                }

            }

            qDebug()<<"文件图标压缩后size："<<msgInfo.pix.size();

            QStandardItem *aItem = new QStandardItem;
            aItem->setData(QVariant::fromValue(msgInfo),Qt::UserRole);
            theChatModel->appendRow(aItem);


            // 更新好友列表的提示消息
            QStandardItem *item = theFrendsListModel->item(0,0);
            FriendInfo info = QVariant(item->data(Qt::UserRole)).value<FriendInfo>();
            info.lastStr = "[文件] "+msgInfo.fileName;
            item->setData(QVariant::fromValue(info),Qt::UserRole);

            break;
        }
        default:
            break;
    }

        // 确保在 UI 更新完成后滚动
        QMetaObject::invokeMethod(this, [this]() {
            ui->listView_chat->scrollToBottom();
        }, Qt::QueuedConnection);


        QModelIndex idx = theListModel->index(0, 0);
        emit theFrendsListModel->dataChanged(idx,idx,{Qt::UserRole}); //通知视图模型数据已更改
}

void MainWindow::createSendItem(MsgType type, QString msg)
{
    switch(type)
    {
    case itsMsg:
    {
        createItem(itsMsg,Out,msg);
        break;
    }
    case itsImage:
    {
        createItem(itsImage,Out,msg);
        break;
    }
    case itsFile:
    {
        createItem(itsFile,Out,msg);
        break;
    }
    default:
        break;

    }
}

void MainWindow::userClickedFriendsList(const QModelIndex &index)
{
    QVariant data = index.data(Qt::UserRole);
    if(data.canConvert<FriendInfo>())
    {
        FriendInfo info = data.value<FriendInfo>();
        // 更换目标 acc
        Global::targetAcc = info.acc;
        Global::nick = info.nickName;

        // 判断 创建

    }

}



void MainWindow::do_positionChanged(qint64 position)
{
    //正在拖动滑动条，退出
    if(ui->ProgressBar->isSliderDown()) return;

    ui->ProgressBar->setValue(position); //设置当前的滑块位置

    qint64 secs = position/1000;
    qint32 mins = secs/60;//分钟
    secs%=60; //余数秒

    positionTime = QString("%1:%2").arg(mins,3,10,QLatin1Char('0')) // 分，宽度3，十进制，前补'0'
                       .arg(secs,2,10,QLatin1Char('0'));  // 秒，宽度2，十进制，前补'0'

    ui->labProgress->setText(positionTime+"/"+durationTime);
}

void MainWindow::do_durationChanged(qint64 duration)
{
    qDebug()<<"文件更改";
    ui->ProgressBar->setMaximum(duration);

    qint64 secs = duration/1000;//秒
    qint32 mins = secs/60;//分钟
    secs%=60; //余数秒

    durationTime = QString("%1:%2").arg(mins,3,10,QLatin1Char('0')) // 分，宽度3，十进制，前补'0'
                       .arg(secs,2,10,QLatin1Char('0'));  // 秒，宽度2，十进制，前补'0'
    ui->labProgress->setText(positionTime+"/"+durationTime);
}

void MainWindow::do_playbackStateChanged(QMediaPlayer::PlaybackState newState)
{
    if(newState==QMediaPlayer::PlayingState)
    {
        ui->TBtnStPause->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/pause.png"));
    }
    else if(newState==QMediaPlayer::PausedState)
    {
        ui->TBtnStPause->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/start.png"));
    }
}

// 暂停、播放
void MainWindow::do_mediaPlayPause()
{
    if(player->isPlaying())
    {
        player->pause();
    }
    else
    {
        player->play();
    }
}

void MainWindow::do_videoNex()
{
    if(curPlayerIndex==-1 || m_mediaPlayerLsit.isEmpty()) return;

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
        if (nexIndex >= m_mediaPlayerLsit.size()) nexIndex = -1; // 结束
        break;
    }
    case Loop:  // 循环播放整个列表
    {
        nexIndex = curPlayerIndex+1;
        if(nexIndex>=m_mediaPlayerLsit.size())
            nexIndex = 0;
        break;
    }
    case Random: // 随机播放
    {
        nexIndex = QRandomGenerator::global()->bounded(0,m_mediaPlayerLsit.size());
        break;
    }
    default:
        break;

    }

    if(nexIndex!= -1)
    {
        playAtIndex(nexIndex);
    }
    else
    {
        player->stop();
    }
}

void MainWindow::do_videoPre()
{
    int preIndex;

    preIndex = curPlayerIndex-1;

    if(preIndex!=-1)
    {
        playAtIndex(preIndex);
    }
    else
        player->stop();
}

//播放当前索引的视频
void MainWindow::playAtIndex(int index)
{
    if(index<0 || index>=m_mediaPlayerLsit.size()) return;

    curPlayerIndex = index;

    QModelIndex indexToSelect = theListModel->index(curPlayerIndex, 0);
    ui->listView->setCurrentIndex(indexToSelect);

    if(m_mediaPlayerLsit.isEmpty()) return;

    player->setSource(m_mediaPlayerLsit.at(index));
    player->setPosition(0); //必须设置，重投开始

    player->play();
}

void MainWindow::do_OneVideo(QString videoPath,quint32 index)
{
    player->setSource(QUrl::fromLocalFile(videoPath));
    ui->stackedWidget->setCurrentIndex(1);

    // m_mediaPlayerLsit.remove(index);
    // m_mediaPlayerLsit.insert(0,QUrl::fromLocalFile(videoPath));

    // QList<QStandardItem*> aItemList = theListModel->takeRow(index);
    //theListModel->removeRow(index);

    //theListModel->insertRow(0,aItemList[0]);

    // 设置当前选中项
    // QModelIndex indexToSelect = theListModel->index(0, 0); // 第0行第0列
    // QModelIndex indexToSelect = theListModel->index(index, 0);
    //     ui->listView->setCurrentIndex(indexToSelect);


    curPlayerIndex = m_videoInfoList[index].index;

    // player->play();

    playAtIndex(curPlayerIndex);
}

void MainWindow::on_speed(qreal rate)
{
    player->setPlaybackRate(rate);
}

void MainWindow::on_TBtnFull_clicked()
{
    ui->widget_player->setFullScreen(true);
}


void MainWindow::on_TBtnStPause_clicked()
{
    do_mediaPlayPause();
}


void MainWindow::on_TBtnFile_clicked()
{
    QString dir = QDir::home().absolutePath();


    QString fileName = QFileDialog::getOpenFileName(this, "选择文件", dir, tr("Text video (*.txt *.xml *.doc *.docx *.mp4 *.mp3)"));

    if(!fileName.isNull())
    {
        //  void sendMsgToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg);
        emit sendMsgToServer(fileHead,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径

        //fileHead 0 size acc targetAcc fileName fileSize      fileDatas 0 filesize  fileData

        emit sendMsgToServer(fileDatas,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径


        // 记得赋值
        m_filePath = fileName;
        m_fileName = QFileInfo(m_filePath).fileName();
        m_fileAllSize = QFileInfo(fileName).size();

        emit  sendMsgToCreate(itsFile,fileName);
    }

}


void MainWindow::on_TBtnPicture_clicked()
{
    QString dir = QDir::home().absolutePath();
    QString fileName = QFileDialog::getOpenFileName(this, "选择文件", dir, tr("Images (*.png *.xpm *.jpg *.jpeg)"));

    if(!fileName.isNull())
    {
        //  void sendMsgToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg);
        emit sendMsgToServer(fileHead,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径

        //fileHead 0 size acc targetAcc fileName fileSize      fileDatas 0 filesize  fileData

        emit sendMsgToServer(fileDatas,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径

        m_filePath = fileName; //记得赋值

        emit  sendMsgToCreate(itsImage,fileName);
    }
}

// 发送按钮 发送消息
void MainWindow::on_btnSend_clicked()
{
    QByteArray text = ui->textEdit->toPlainText().toUtf8();

    if(text.isNull())
    {
        return;
    }
    emit sendMsgToServer(msgHead,Global::acc,Global::targetAcc,"","");
    emit sendMsgToServer(msgDatas,Global::acc,Global::targetAcc,"",text);
    emit sendMsgToCreate(itsMsg,QString::fromUtf8(text));

    ui->textEdit->clear();
}

