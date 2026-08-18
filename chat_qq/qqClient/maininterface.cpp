#include "maininterface.h"

#include "ui_maininterface.h"

#include<QDebug>
#include<QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QThread>
#include<QScrollBar>


#define Margin 6

MainInterface::MainInterface(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MainInterface)
{
    ui->setupUi(this);

    /* MainInterface 是一个QWidget类，里面包含了ui->frame, (这个包含在无边框里，要留有间隔才能在ui->frame周围设置阴影和)
所有的布局都在ui->frame里。在Maininterface的LayoutMargin的上下左右 必须有间隔比如 10，才会有阴影效果，和鼠标样式改变和窗口缩放。
*/

    //创建用户数据目录
    Global::CreateWorkPath();

    //更新全局路径
    updateGlobalPath();

    // 设置透明背景 当窗口设置为透明（Qt::WA_TranslucentBackground）时，Qt会认为窗口的透明区域是“空的”，无法接收鼠标事件（如点击、移动）。
    this->setAttribute(Qt::WA_TranslucentBackground,true);
    // 设置无边框
    this->setWindowFlag(Qt::FramelessWindowHint,true);

    // 启动鼠标追踪
    this->setMouseTracking(true); // mouseMoveEvent 默认是当左键按下时，才会触发。开启鼠标追踪后

    // 设置阴影边框  ,阴影效果会自动适配控件的尺寸变化
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setOffset(0,0); // 偏移量(x,y)
    shadow->setColor(Qt::black);
    shadow->setBlurRadius(10); //阴影模糊半径
    ui->frame->setGraphicsEffect(shadow); // 设置图形效果

    //初始化tabwidget宽度
    TabWidgetWidth = ui->tabWidget->width();

    //添加搜索图标
    QAction* searchAc = new QAction(ui->SearchEdit);
    searchAc->setIcon(QIcon(":/lib/search.png"));
    ui->SearchEdit->addAction(searchAc, QLineEdit::LeadingPosition); //显示在左侧

     //安装事件过滤器，处理绘画事件
    ui->frame->installEventFilter(this);
    update();

    //初始化登录界面
    m_log = new Login;
    connect(m_log, &Login::ToAccount, this, &MainInterface::ShowAccount);
    m_log->show();

    thread = new QThread;
    //创建网络连接对象
    m_mytcp = new TcpThread;

    connect(m_log, &Login::LoginClose, m_mytcp, &TcpThread::GetClose);
    connect(m_log, &Login::LoginToServer, m_mytcp, &TcpThread::LoginToServer);
    connect(m_mytcp, &TcpThread::sendResultToLogin, m_log, &Login::GetResultFromSer);
    connect(this, &MainInterface::SendMsgToServer, m_mytcp, &TcpThread::MsgToJson);
    connect(this, &MainInterface::MainInterfaceClose, m_mytcp, &TcpThread::GetClose);
    connect(m_mytcp, &TcpThread::isConnectingWithServer, this, &MainInterface::Reconnection);
    connect(m_mytcp, &TcpThread::sendResultToMainInterFace, this, &MainInterface::GetResultFromSer);
    m_mytcp->moveToThread(thread);

    //连接到服务器
    connect(this, &MainInterface::StartConnecting, m_mytcp, &TcpThread::StartConnect);
    thread->start();
    emit StartConnecting();
    //qDebug() << "主界面的线程ID为:" << QThread::currentThreadId();

    //初始化系统托盘
    initSystemIcon();

    //初始化查找好友窗口
    m_FindFri = FindFriends::createFindFriends();

    connect(m_FindFri, &FindFriends::SearchingAcc, this, &MainInterface::SearchingAcc);
    connect(this, &MainInterface::SendReplyToFindFri, m_FindFri, &FindFriends::GetReply);

    connect(ui->AddFriends, &QToolButton::clicked, this, &MainInterface::ShowFindFri);
    connect(ui->AddFriends_2, &QToolButton::clicked, this, &MainInterface::ShowFindFri);


    // 在构造函数中启用标签自动扩展
    QTabBar *tabBar = ui->tabWidget->tabBar();
    tabBar->setExpanding(true); // 标签自动扩展

    ui->treeWidget->verticalScrollBar()->setStyleSheet(Global::scrollbarStyle);

    isPressed=false;
    m_loc=Center;

}

MainInterface::~MainInterface()
{
    //如果好友列表有改动则更新好友列表本地文件
    if(FriIsChanged)
    {
        //获取好友信息
        QJsonArray jsonArr;

        for(auto groupN : m_groupNames)
        {
            QJsonObject obj;
            obj.insert("name", groupN);
            QJsonArray arr;
            QList<int> FriAccs = m_friends.values(groupN);

            for(auto fri : FriAccs)
            {
                QString fridata = QString::number(fri) + "##" + m_frinicknames[fri] + "##" + m_friisignatures[fri];
                arr.append(fridata);
            }

            obj.insert("friends", arr);
            jsonArr.append(obj);
        }

        QJsonDocument doc(jsonArr);

        //存入本地用户文件中
        QFile file(Global::UserPath() + "/friends.json");
        file.open(QFile::WriteOnly | QFile::Truncate);
        file.write(doc.toJson());
        file.close();
    }

    emit
        thread->quit();
    thread->wait();
    thread->deleteLater();
    m_mytcp->deleteLater();
    m_log->deleteLater();

    if(m_editData)
    {
        m_editData->deleteLater();
    }

    for(auto chat : m_chatWindows)
    {
        chat->deleteLater();
    }

    for(auto pdata : m_PersonData)
    {
        pdata->deleteLater();
    }

    for(auto af : m_addfri)
    {
        af->deleteLater();
    }

    delete ui;

}

// 显示注册界面
void MainInterface::ShowAccount(bool isfind)
{
    m_accClass = Account::GetAccount(isfind); // 单例 确保整个程序中只有一个 Account 窗口实例，避免重复创建。
    connect(m_accClass,&Account::BacktoLogin,m_log,&Login::ShowWindow);
    connect(m_accClass,&Account::AccountReg,m_mytcp,&TcpThread::recvAccMsg);//账号请求发送给 TCP 线程，并通过网络发送到服务器。
    connect(m_mytcp,&TcpThread::isConnectingWithServer,m_accClass,&Account::DisConnectedFromSer);
    connect(m_mytcp,&TcpThread::sendResultToAccMsg,m_accClass,&Account::recvResultFromTcp); //TCP 线程返回处理结果给账号模块
    m_log->hide();
    m_accClass->show();
}
//获取服务器返回的数据
void MainInterface::GetResultFromSer(int type, int targetAcc, QString uData, QString Msg, QString MsgType)
{
    switch(type)
    {
        case LoginAcc:
        {
            // 标记为已读
            isLogined = true;
            m_loc = Center;

            //设置用户头像
            ui->HeadShotBtn->setToolTip("设置个人资料");
            QPixmap pix = Global::CreateHeadShot(Global::UserHeadShot());
            ui->HeadShotBtn->setIcon(QIcon(pix));
            ui->HeadShotBtn->setIconSize(QSize(ui->HeadShotBtn->width() - 5, ui->HeadShotBtn->height() - 5));

            //设置用户昵称签名
            ui->NickNameLab->setText(Global::UserNickName());
            ui->SignatureLine->setText(Global::UserSignature());

            //获取好友列表信息
            GetFriendsData();
            //初始化好友列表
            InitTreeWidget();
            //初始化好友列表右键菜单
            InitFriRitBtnMenu();


            //显示好友列表
            // ui->tabWidget->setCurrentIndex(2);
            ui->tabWidget->setCurrentIndex(1);

            //退出登录界面
            m_log->closeSystemIcon(); // 托盘hide
            m_log->hide();

            //显示主界面
            m_sysIcon->setToolTip("QQ:" + Global::UserNickName() + "(" + QString::number(Global::UserAccount()) + ")");
            m_sysIcon->show();
            this->show();
            break;
        }


        case SearchFri:
        {
            if(MsgType == "查找失败")
            {
                emit SendReplyToFindFri(false);
                return;
            }
            else
            {
                AddFriend* af = new AddFriend(true, m_groupNames, uData.split("##"));
                connect(af, &AddFriend::CloseAddFriend, this, &MainInterface::AddFriendClosed);
                m_addfri.append(af); // 添加好友界面
                af->activateWindow();
                af->show();
            }

            break;
        }


        case AddFri:
        {
            if(MsgType == "该好友已下线")
            {
                m_waitFriReply.remove(targetAcc);
                QMessageBox::information(this, "提示", QString("添加/删除好友%1失败,该用户已下线").arg(targetAcc));
            }
            else
            {
                if(MsgType == "发送好友申请")
                {
                    qDebug() << "收到好友申请";
                    AddFriend* af = new AddFriend(false, m_groupNames, uData.split("##"), Msg);
                    connect(af, &AddFriend::CloseAddFriend, this, &MainInterface::AddFriendClosed);
                    m_addfri.append(af);
                    af->activateWindow();
                    af->show();
                }
                else if(MsgType == "成功删除好友")
                {
                    qDebug() << "删除好友" << targetAcc << "中...";
                    QString gpN = "";

                    for(auto g : m_groupNames)
                    {
                        qDebug() << g;
                        QList<int> fris = m_friends.values(g);

                        for(auto f : fris)
                        {
                            if(f == targetAcc)
                            {
                                qDebug() << "找到该好友，该好友在" << g << "分组";
                                gpN = g;
                                break;
                            }
                        }

                        //若已找到则退出循环
                        if(gpN != "")
                        {
                            break;
                        }
                    }

                    //删除该好友
                    m_friends.remove(gpN, targetAcc);
                    m_frinicknames.remove(targetAcc);
                    m_friisignatures.remove(targetAcc);

                    //已更改好友列表
                    FriIsChanged = true;

                    //更新好友列表
                    UpdateTreeWidget();
                }
            }

            break;
        }


        case SendMsg:
        {
            if(MsgType == "发送图片")
            {
                ChatWindow* ctw = showFriChatWindow(targetAcc);
                ctw->FriendSendMsg(false, itsPicture, Msg);
                return;
            }
            else if(MsgType == "添加好友成功")
            {
                //好友列表已更改
                FriIsChanged = true;
                QString gn = m_waitFriReply[targetAcc];
                m_friends.insert(gn, targetAcc);
                m_frinicknames.insert(targetAcc, uData.split("##").at(Dnickname));
                m_friisignatures.insert(targetAcc, uData.split("##").at(Dsignature));
                UpdateTreeWidget();
            }

            //若未创建聊天信息框则创建
            ChatWindow* ctw = showFriChatWindow(targetAcc);
            ctw->FriendSendMsg(false, itsMsg, Msg);
            break;
        }


        case AskForData:
        {
            if(MsgType == "请求自己的")
            {
                QStringList Datas = uData.split("##");
                PersonalData* pd = new PersonalData(true, Global::UserAccount(), Datas);
                connect(pd, &PersonalData::ClosePerData, this, &MainInterface::ClosePerData);
                connect(pd, &PersonalData::ChangingData, this, &MainInterface::EditPersonalData);
                connect(pd, &PersonalData::ChangingHeadShot, this, &MainInterface::ChangingHeadShot);
                m_PersonData.insert(Global::UserAccount(), pd);
                pd->activateWindow();
                pd->show();
            }
            else
            {
                QString fnkn = uData.split("##").at(Dnickname);
                QString fsig = uData.split("##").at(Dsignature);

                qDebug() << Msg << fnkn << fsig;

                //显示用户资料
                QStringList Datas = uData.split("##");
                PersonalData* pd = new PersonalData(false, targetAcc, Datas);
                connect(pd, &PersonalData::ClosePerData, this, &MainInterface::ClosePerData);
                m_PersonData.insert(targetAcc, pd);
                pd->activateWindow();
                pd->show();

                //有任何更改则更新好友列表
                if(Msg != "不更新头像" || m_frinicknames[targetAcc] != fnkn || m_friisignatures[targetAcc] != fsig)
                {
                    //更新好友列表
                    FriIsChanged = true;

                    if(m_frinicknames[targetAcc] != fnkn)
                    {
                        m_frinicknames[targetAcc] = fnkn;
                    }

                    if(m_friisignatures[targetAcc] != fsig)
                    {
                        m_friisignatures[targetAcc] = fsig;
                    }

                    UpdateTreeWidget();
                }
            }

            break;
        }

        case SendFileToFri:
        {
            if(MsgType == "发送文件")
            {
                ChatWindow* ctw = showFriChatWindow(targetAcc);
                ctw->SendOrRecvFile(false, Msg);
                return;
            }

            break;
        }


    }

}

//掉线重新连接上线
void MainInterface::Reconnection(bool onl)
{
    if(onl == false)
    {
        qDebug() << "与服务器断开连接";
    }
    else
    {
        qDebug() << "恢复连接";

        //如果已登录到主界面则重新上线
        if(isLogined)
        {
            emit SendMsgToServer(ChangeOnlSta, Global::UserAccount(), -1, "在线");
        }
    }
}



// 初始化系统托盘
void MainInterface::initSystemIcon()
{

    m_quit = new QAction("退出",this);
    connect(m_quit,&QAction::triggered,this,&QApplication::quit);


    m_show = new QAction("打开主界面",this);
    connect(m_show,&QAction::triggered,this,&MainInterface::showNormal); // 正常化显示

    m_menu->addAction(m_show);
    m_menu->addSeparator(); // 添加分割线  addSection:添加带标题的分隔符
    m_menu->addAction(m_quit);


    QIcon icon(":/lib/QQ.png");
    m_sysIcon = new QSystemTrayIcon(this);
    m_sysIcon->setIcon(icon);
   // m_sysIcon->setToolTip("QQ");

    /*这个信号在用户点击或与系统托盘图标交互时被触发：鼠标左键单击图标	✅ 是 鼠标双击图标	✅ 是 鼠标中键点击图标	✅ 是鼠标右键点击图标（通常弹出菜单）
   信号会传递一个参数：触发原因（ActivationReason），是一个枚举类型：
     enum QSystemTrayIcon::ActivationReason
    {
        Unknown,           // 未知原因
        Context,           // 右键菜单（上下文菜单）
        DoubleClick,       // 双击
        Trigger,           // 单击
        MiddleClick        // 中键点击
    };*/

    connect(m_sysIcon,&QSystemTrayIcon::activated,this,&MainInterface::on_activatedSysTrayIcon);

    //m_sysIcon->show();

}
// 点击托盘
void MainInterface::on_activatedSysTrayIcon(QSystemTrayIcon::ActivationReason reason)
{
    /*show()	显示窗口，窗口恢复为原来的状态（可能是最大化、最小化或正常）
    showNormal()	显示窗口，并强制恢复为“正常状态”（非最小化）
    如果窗口之前是最小化状态，调用 show() 后窗口仍然最小化，不会出现在前台  */
    switch(reason)
    {
    case QSystemTrayIcon::Trigger: //单击恢复
        this->show();
        break;

    case QSystemTrayIcon::DoubleClick: //双击恢复
        this->show();
        break;

    default:
        break;
    }
}
// 更改鼠标样式
void MainInterface::ChangeCurSor(const QPoint &p)
{
    //获取当前鼠标在窗口中的位置
    int x = p.x();
    int y = p.y();

    //获取当前位置与窗口最右侧及最下方的距离
    int fromRight = this->frameGeometry().width() - x;
    int fromBottom = this->frameGeometry().height() - y;

    //若当前位置x,y坐标都小于Margin距离则在左上角
    if(x < Margin && y < Margin)
    {
        m_loc = Top_Left;
        setCursor(QCursor(Qt::SizeFDiagCursor));
    }
    //在上边
    else if(x > Margin && fromRight > Margin && y < Margin)
    {
        m_loc = Top;
        setCursor(QCursor(Qt::SizeVerCursor));
    }
    //右上角
    else if(fromRight < Margin && y < Margin)
    {
        m_loc = Top_Right;
        setCursor(QCursor(Qt::SizeBDiagCursor));
    }
    //右边
    else if(fromRight < Margin && y > Margin && fromBottom > Margin)
    {
        m_loc = Right;
        setCursor(QCursor(Qt::SizeHorCursor));
    }
    //右下角
    else if(fromRight < Margin && fromBottom < Margin)
    {
        m_loc = Bottom_Right;
        setCursor(QCursor(Qt::SizeFDiagCursor));
    }
    //下边
    else if(fromBottom < Margin && x > Margin && fromRight > Margin)
    {
        m_loc = Bottom;
        setCursor(QCursor(Qt::SizeVerCursor));
    }
    //左下角
    else if(fromBottom < Margin && x < Margin)
    {
        m_loc = Bottom_Left;
        setCursor(QCursor(Qt::SizeBDiagCursor));
    }
    //左边
    else if(x < Margin && y > Margin && fromBottom > Margin)
    {
        m_loc = Left;
        setCursor(QCursor(Qt::SizeHorCursor));
    }
    //否则位于中心界面
    else
    {
        m_loc = Center;
        setCursor(QCursor(Qt::ArrowCursor));
    }

}

//初始化窗口边框阴影
void MainInterface::initShadow()
{
    QPainter painter(ui->frame);
    painter.fillRect(ui->frame->rect().adjusted(-10, -10, 10, 10), QColor(220, 220, 220));
}

bool MainInterface::eventFilter(QObject *w, QEvent *e)
{
    if((w == ui->frame) && (e->type()==QEvent::Paint))
    {

        initShadow();
        return true;
    }

    return QWidget::eventFilter(w,e);
}
//当窗口设置为透明（Qt::WA_TranslucentBackground）时，Qt会认为窗口的透明区域是“空的”，无法接收鼠标事件（如点击、移动）。
// 所以 绘制一个全局路径获取鼠标moveEvent的位置
void MainInterface::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setPen(Qt::transparent);
    painter.setBrush(QColor(0, 0, 0, 2)); //窗口全透明无法接收鼠标移动事件
    painter.drawPath(m_globalPath); //绘制全局路径
}

void MainInterface::mousePressEvent(QMouseEvent *e)
{
    if(e->button() == Qt::LeftButton)
    {
        isPressed = true;
        //获取鼠标点下位置相对于窗口左上角的偏移量
        m_point = e->globalPos() - this->frameGeometry().topLeft();
    }
}



void MainInterface::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    //释放时将bool值恢复false,鼠标恢复默认状态
    setCursor(QCursor(Qt::ArrowCursor));
    isPressed=false;
    m_loc=Center;
}

void MainInterface::updateGlobalPath()
{
    // m_globalPath = QPainterPath();
    // m_globalPath.addRect(this->rect()); // 生成当前窗口尺寸的矩形路径

    m_globalPath = QPainterPath(); // 重置全局路径
    m_globalPath.lineTo(this->frameGeometry().width(),0);
    m_globalPath.lineTo(this->frameGeometry().width(),this->frameGeometry().height());
    m_globalPath.lineTo(0,this->frameGeometry().height());
    m_globalPath.lineTo(0,0);
}

void MainInterface::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);

    // 更新全局路径
    updateGlobalPath();
    update(); // 触发重绘
}

//从本地数据文件中获取好友列表信息
void MainInterface::GetFriendsData()
{
    //读取用户本地存放好友的json文件
    QFile file(Global::UserPath()+"friends.json");
    file.open(QFile::ReadOnly);
    QByteArray filedata = file.readAll();
    file.close();
  /*
    [
        {
            "name": "分组名称1",
            "friends": [
                "账号1##昵称1##个性签名1",
                "账号2##昵称2##个性签名2"
            ]
        },
        {
            "name": "分组名称2",
            "friends": [
                "账号3##昵称3##个性签名3"
    ]
        }
    ]
*/
    //将文件中数据读取到存放好友数据的容器中
    QJsonArray jsonarr = QJsonDocument::fromJson(filedata).array();

    for(QJsonValue group : jsonarr)
    {
        QString fenzuming = group.toObject().value("name").toString();
        qDebug()<<"===========分组："<<fenzuming;
        m_groupNames.append(fenzuming);
        QJsonArray arr = group.toObject().value("friends").toArray();

        for(auto fri :arr )
        {
            // 将好友数据拆开
            QString frimsg = fri.toString();
            int friacc = frimsg.split("##").at(0).toInt();
            QString frinkname = frimsg.split("##").at(1);
            QString frisig = frimsg.split("##").at(2);

            //将数据放入各容器中
            m_friends.insert(fenzuming, friacc);
            m_frinicknames.insert(friacc, frinkname);
            m_friisignatures.insert(friacc, frisig);
            qDebug() << "账号:" << friacc << "昵称:" << frinkname << "个性签名:" << frisig;
        }
    }
}
//初始化好友列表TreeWidget
void MainInterface::InitTreeWidget()
{
    // 隐藏列头
    ui->treeWidget->setHeaderHidden(true);
    //设置列数
    ui->treeWidget->setColumnCount(1);
    //设置头像大小
    ui->treeWidget->setIconSize(QSize(50,50)); //设置 QTreeWidget 中所有节点的图标大小为 50x50 像素。
    //设置分组item和好友item对齐
    ui->treeWidget->setIndentation(0); // 设置 QTreeWidget 中子节点相对于父节点的缩进距离为 0 像素

    //设置自定义右键菜单 设置 QTreeWidget 的右键菜单策略为“自定义上下文菜单”，这意味着当用户在 QTreeWidget 上右键点击时，不会显示系统默认的上下文菜单，而是由开发者手动控制右键菜单的显示和行为。
    // 设置为 Qt::CustomContextMenu 后，当用户在控件上右键点击时，会触发 customContextMenuRequested(QPoint pos) 信号。
    ui->treeWidget->setContextMenuPolicy(Qt::CustomContextMenu); // 自定义菜单

    connect(ui->treeWidget,&QTreeWidget::itemClicked,this,&MainInterface::onTreeWidgetClicked);
    connect(ui->treeWidget,&QTreeWidget::itemDoubleClicked,this,&MainInterface::onTreeWidgetDoubleClicked); // 双击时，打开聊天界面
    connect(ui->treeWidget,&QTreeWidget::itemExpanded,this,&MainInterface::onItemExpended);//当指定项目扩展时，发出此信号，以便显示其所有子女。
    connect(ui->treeWidget,&QTreeWidget::itemCollapsed,this,&MainInterface::onItemCollapsed); //当指定的项目被折叠时，会发出此信号，以便没有其子项进行显示。
    connect(ui->treeWidget, &QTreeWidget::customContextMenuRequested, this, &MainInterface::FriRightBtnMenu); //右键点击，弹出自定义右键菜单

    UpdateTreeWidget();
}

//初始化好友列表右键菜单
void MainInterface::InitFriRitBtnMenu()
{
    /* 好友列表右键菜单 */

    m_Chat = new QAction(QIcon(":/lib/Chat.png"),"发送即使信息",this);
    connect(m_Chat,&QAction::triggered,this,[=]()
            {
        if(m_friItem) //选择的好友item
            {
            int acc = m_friItem->data(0,Qt::UserRole).toInt();
            showFriChatWindow(acc);
        }
    });


    m_FriData = new QAction("查看资料",this);
    connect(m_FriData,&QAction::triggered,this,[=]()
            {
       int targetAcc =  m_friItem->data(0,Qt::UserRole).toInt();
        emit SendMsgToServer(AskForData, targetAcc, -1, "", "请求好友的");
    });


    // 移动好友分组
    m_moveFri = new QMenu(this);
     m_moveFri->setIcon(QIcon(":/lib/MoveF.png"));
    m_moveFri->setTitle("移动联系人至");
     for(auto gN : m_groupNames)
    {
        QAction * act = new QAction(gN,this); //  组名
         connect(act,&QAction::triggered,this,&MainInterface::MoveFriend);
        m_movegroups.insert(gN,act);
         m_moveFri->addAction(act); // 每个组名添加到菜单
    }

    m_delete = new QAction("删除好友",this);
    connect(m_delete,&QAction::triggered,this,&MainInterface::DelFri);

    m_frimenu = new QMenu(this);
    m_frimenu->addAction(m_Chat);
    m_frimenu->addAction(m_FriData);
    m_frimenu->addMenu(m_moveFri);
    m_frimenu->addAction(m_delete);


     /* 好友分组右键菜单 */

    m_grpmenu = new QMenu(this);

    m_addgrp = new QAction("添加分组",this);
    connect(m_addgrp,&QAction::triggered,this,&MainInterface::AddGroup);

    m_renamegrp = new QAction("重命名",this);
    connect(m_renamegrp,&QAction::triggered,this,&MainInterface::ReNameGroup);

    m_delete = new QAction("删除",this);
    connect(m_delete,&QAction::triggered,this,&MainInterface::RemoveGroup);

    m_grpmenu->addAction(m_addgrp);
    m_grpmenu->addAction(m_renamegrp); // 重命名
    m_grpmenu->addAction(m_delete);


}
//更新好友列表TreeWidget
void MainInterface::UpdateTreeWidget()
{
    ui->treeWidget->clear();

    // 遍历每个分组名的好友
    for(auto gname : m_groupNames)
    {
        //QTreeWidgetItem 的父对象由 QTreeWidget 的 addTopLevelItem() 或 addChild() 方法自动设置,无需手动释放。 移除好友时，需要手动释放
        QTreeWidgetItem *hitem = CreateTreeWidgetItem(gname); // 创建一个父节点item 分组名
        ui->treeWidget->addTopLevelItem(hitem);  // 父节点

        QList<int> flist = m_friends.values(gname); //QMultiMap<QString, int> m_friends; //保存好友信息,Key为分组名，value为账号
        for(auto friAcc :flist)
        {
            QTreeWidgetItem * item = CreateTreeWidgetItem("",friAcc);
            hitem->addChild(item);
        }
    }
}

//创建好友列表节点指针
QTreeWidgetItem *MainInterface::CreateTreeWidgetItem(QString fenzuming, int acc)
{

     //如果acc为默认值则传入的是分组名
    if(acc == -1)
     {
         QTreeWidgetItem * item = new QTreeWidgetItem(engroup); // 创建分组名的item
        item->setSizeHint(0,QSize(ui->treeWidget->width(),36));

         QPixmap pix(":/lib/FLeftArrow.png");
        pix.scaled(12,12);
         item->setIcon(0,QIcon(pix));

         item->setText(0,fenzuming);
         //设置分组行不能选择
         item->setFlags(Qt::ItemIsEnabled); //启用节点，允许用户交互（必须设置，否则其他标志无效,如 点击 编辑 选择 。先启用）
         return item;
    }
    else
    {
        /*
        [头像图标] [昵称]
                  [签名]  */

        QTreeWidgetItem* item = new QTreeWidgetItem(enfriend);

        item->setData(0, Qt::UserRole, acc); // 在当前item中存储用户自定义数据，不会显示出来的。后续可以通过data拿取该项的acc

        QPixmap pix = Global::CreateHeadShot(Global::AppAllUserPath() + "/" + QString::number(acc) + ".jpg");
        item->setIcon(0, QIcon(pix));

        item->setText(0, QString("%1\n%2").arg(m_frinicknames[acc]).arg(m_friisignatures[acc])); //张三
                                                                                                //个性签名
        //设置提示
        item->setToolTip(0, QString("%1(%2)").arg(m_frinicknames[acc]).arg(acc)); //张三(12345)
        //设置好友行行高
        item->setSizeHint(0, QSize(0, 60)); //树控件会根据内容自动调整列宽（无需手动设置宽度）。 固定高度确保内容完整显示。
        return item;
    }
}

// 删除好友
void MainInterface::DelFri()
{
    if(m_friItem)
    {
        //获取要删除的好友账号
        int targetacc = m_friItem->data(0, Qt::UserRole).toInt();
        emit SendMsgToServer(AddFri, Global::UserAccount(), targetacc, "", "删除好友");
    }
}

// 单击好友栏
void MainInterface::onTreeWidgetClicked(QTreeWidgetItem *item)
{
    // 如果单击的是分组项
    if(item->type() == engroup)
    {
        m_chaggrpitem=item;
        m_chagName= item->text(0); // 储存单击时的分组的名
        if(item->isExpanded())
        {
            ui->treeWidget->collapseItem(item); // 折叠该项包括子项
        }
        else
        {
            ui->treeWidget->expandItem(item); // 展开项
        }
    }
    else if(item->type() == enfriend)
    {

    }
}

void MainInterface::onTreeWidgetDoubleClicked(QTreeWidgetItem *item)
{
    if(item->type() == enfriend)
    {
        qDebug()<<"双击打开聊天界面";
        int acc = item->data(0,Qt::UserRole).toInt();
        showFriChatWindow(acc);
    }
}

void MainInterface::onItemExpended(QTreeWidgetItem *item)
{
    QPixmap pix(":/lib/FDownArrow.png");
    pix.scaled(12,12);
    item->setIcon(0,QIcon(pix));
}

void MainInterface::onItemCollapsed(QTreeWidgetItem *item)
{
    QPixmap pix(":/lib/FLeftArrow.png");
    pix = pix.scaled(12, 12);
    item->setIcon(0, QIcon(pix));
}
// 好友右键自定义菜单
void MainInterface::FriRightBtnMenu(const QPoint &pos)
{
    QTreeWidgetItem *sitem = nullptr;
    sitem = ui->treeWidget->itemAt(pos);

    if(sitem)
    {
        // 右键点击分组
        if(sitem->type() == engroup)
        {
            // //若为默认分组则不可改名和删除
            if(sitem->text(0) == "我的好友")
            {
                m_renamegrp->setEnabled(false);//禁用重命名
                m_removegrp->setEnabled(false);
            }
            else if(!m_renamegrp->isEnabled())
            {
                m_renamegrp->setEnabled(true);
                m_removegrp->setEnabled(true);
            }

            m_chaggrpitem = sitem; // 要更改的item
            m_chagName = sitem->text(0); // 保存要更改的分组名
            m_grpmenu->exec(QCursor::pos());
        }
        else // 右键点击好友
        {
            m_friItem = sitem;
            m_frimenu->exec(QCursor::pos(0));
        }
    }
}

// 移动好友
void MainInterface::MoveFriend()
{
    QAction *act = static_cast<QAction*>(sender()); // 查找用户点击的哪个组

    QString gN=""; // 当前用户在哪个组
    int acc = m_friItem->data(0,Qt::UserRole).toInt(); // 获取当前选择好友item的acc

    if(m_friItem)
    {
        for(auto g : m_groupNames)
        {
            QList<int> flist = m_friends.values(g); // <组名，acc>  ， 遍历所有在分组的acc
            for(auto f : flist)
            {
                if(f==acc)
                {
                    gN = g;
                    break;
                }
            }
            if(gN!="")
                break;
        }

        if(gN=="") return;
        if(act->text() == gN)
        {
            qDebug()<<"当前该好友已在改组，无需移动";
            return;
        }

        //移动到所选分组
        m_friends.remove(gN,acc);
        m_friends.insert(act->text(),acc);
        UpdateTreeWidget();
        FriIsChanged=true;
         qDebug() << "已改变分组，原分组" << gN << "现分组: " << act->text();
    }
}

// 新增分组
void MainInterface::AddGroup()
{
    // 是新增分组 true
    isaddgrp = true;

    QTreeWidgetItem *item = new QTreeWidgetItem(engroup);
    item->setSizeHint(0,QSize(0,36)); // 不强制设置列宽，而是由 QTreeWidget 自动计算列宽

    QPixmap pix(":/lib/FLeftArrow.png");
    pix.scaled(12,12);
    item->setIcon(0,QIcon(pix));

     //设置分组行可编辑 Qt::ItemIsEnabled启用该项。允许用户与该项交互（如点击、选择）
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsEditable);
    ui->treeWidget->addTopLevelItem(item);

    //编辑该新建分组 立即启动对 item 的编辑操作。
    ui->treeWidget->editItem(item);  // 如果该项设置了 Qt::ItemIsEditable 标志：该项的第 0 列（或指定列）会立即进入文本编辑状态。
    connect(ui->treeWidget,&QTreeWidget::itemChanged,this,&MainInterface::ItemNameChanged);

}
// 重命名
void MainInterface::ReNameGroup()
{
    //不是添加分组
    isaddgrp = false;

    m_chaggrpitem->setFlags(Qt::ItemIsEnabled | Qt::ItemIsEditable); // item启用并允许编辑
     //编辑该新建分组 立即启动对 item 的编辑操作。
    ui->treeWidget->editItem(m_chaggrpitem,0);
    connect(ui->treeWidget,&QTreeWidget::itemChanged,this,&MainInterface::ItemNameChanged);

}
// 删除分组
void MainInterface::RemoveGroup()
{
     switch(QMessageBox::warning(this, "警告", "选定的分组将被删除,组内联系人将回移至系统默认分组‘我的好友’,你确认要删除该分组吗?", QMessageBox::Ok | QMessageBox::No))
    {
        case QMessageBox::Ok:
         {
            //好友列表已更改
            FriIsChanged=true;

            // 删除组名
            m_groupNames.removeOne(m_chagName);

            QList<int> moveList = m_friends.values(m_chagName);
            m_friends.remove(m_chagName);

            //好友移动分组菜单中同步删除
            QAction* act = m_movegroups.value(m_chagName);
            m_movegroups.remove(m_chagName);
            delete act;

            //该分组下无好友则直接删除并将更改分组item置空
            if(moveList.isEmpty())
            {
                delete m_chaggrpitem;
                m_chaggrpitem=nullptr;
            }
            //有好友需将好友迁移到默认分组后更新好友列表
            else
            {
                for(auto fri : moveList)
                {
                    m_friends.insert("我的好友",fri);
                }

                delete m_chaggrpitem;
                m_chaggrpitem=nullptr;
                UpdateTreeWidget();
            }
        }
        case QMessageBox::No:
            break;
        default:
            break;
    }
}
// 分组名改变
void MainInterface::ItemNameChanged(QTreeWidgetItem *item)
{
    QString newGN = item->text(0); // 分组名
    // 添加新组 命名
    if(isaddgrp)
    {
        //查找是否已经存在该分组名
        int index = m_groupNames.indexOf(newGN);
        if(newGN.isEmpty() || index !=-1)
        {
            QMessageBox::warning(this,"警告","分组名重复或为空,请重新编辑");
            ui->treeWidget->editItem(item); //立即启动对 item 的编辑操作。
            return;
        }
        else
        {
            //未重复则将该分组名添加进分组名容器中
            m_groupNames.append(newGN);
            FriIsChanged = true; //好友列表已更改
            disconnect(ui->treeWidget,&QTreeWidget::itemChanged,this,&MainInterface::ItemNameChanged);
            item->setFlags(Qt::ItemIsEnabled);

            //同步添加好友移动分组菜单
            QAction * act = new QAction(newGN,this);
            connect(act,&QAction::triggered,this,&MainInterface::MoveFriend);

            m_movegroups.insert(newGN,act);
            m_moveFri->addAction(act);

        }
    }
    // 重命名 ： 将原来组好友的组名改为新名
    else
    {
        /*
         * 用户若在重命名分组未更改时直接左键点击其他分组名那么上一个
         * 分组便依然为可编辑状态，需在此将上一个分组设置回不可编辑
        */
        if(item != m_chaggrpitem)
        {
            qDebug() << "用户取消更改后点击其他item";
            disconnect(ui->treeWidget, &QTreeWidget::itemChanged, this, &MainInterface::ItemNameChanged);
            m_chaggrpitem->setFlags(Qt::ItemIsEnabled);
            return;
        }

        if(newGN != m_chagName)
        {
            //查找是否已经存在该分组名
            int index = m_groupNames.indexOf(newGN);

            if(index != -1)
            {
                QMessageBox::warning(this, "警告", "分组名重复，请重新更改!");
                item->setText(0, m_chagName);
            }
            else
            {

                //获取原分组位置和原分组下好友，之后删除原分组，再将原分组名下好友迁移至新分组名内
                int oldindex = m_groupNames.indexOf(m_chagName);
                m_groupNames.removeOne(m_chagName); // 删除第一个为value的元素

                QList<int> flist = m_friends.values(m_chagName);
                m_friends.remove(m_chagName);

                for(auto f : flist)
                {
                    m_friends.insert(newGN,f);
                }

                //好友列表已更改
                FriIsChanged = true;

                //同步修改好友移动分组菜单
                QAction* act = m_movegroups.value(m_chagName);
                act->setText(newGN);
                m_movegroups.remove(m_chagName);
                m_movegroups.insert(newGN, act);

                qDebug() << "已完成重命名";
            }

        }

        disconnect(ui->treeWidget, &QTreeWidget::itemChanged, this, &MainInterface::ItemNameChanged);
        item->setFlags(Qt::ItemIsEnabled);

    }
}

void MainInterface::on_HeadShotBtn_clicked()
{
    qDebug() << "打开自己的个人资料";
    emit SendMsgToServer(AskForData, Global::UserAccount(), -1, "", "请求自己的");
}


void MainInterface::mouseMoveEvent(QMouseEvent *e)
{
    if (!isPressed)
    {
        ChangeCurSor(e->pos());
    }
    else
    {

        QPoint glbPos = e->globalPos();

        if(m_loc==Center && e->buttons()&Qt::LeftButton && isPressed==true)
        {
            this->move(glbPos-m_point);
            return;
        }

        QRect rect = this->frameGeometry();
        QPoint bottom_right = this->frameGeometry().bottomRight();

        switch (m_loc)
        {
        case Top:
            if (glbPos.y() < rect.bottom() && rect.height() - (glbPos.y() - rect.top()) > minimumHeight())
            {
                rect.setY(glbPos.y());
            }
            break;

        case Bottom:
            if (glbPos.y() > rect.top() && (glbPos.y() - rect.top()) < maximumHeight())
            {
                rect.setHeight(glbPos.y() - rect.top()); // top() 和 y() 是同一个值的两种叫法。都返回矩形左上角顶点的 Y 坐标
            }
            break;

        case Left:
        {
            if(bottom_right.x() - glbPos.x() < this->maximumWidth() && bottom_right.x() - glbPos.x() > this->minimumWidth())
            {
                rect.setX(glbPos.x());
            }

            break;
        }

        case Right:
            if (glbPos.x() > rect.left() && (glbPos.x() - rect.left()) < maximumWidth())
            {
                rect.setWidth(glbPos.x() - rect.x());
            }
            break;

        case Top_Left:
            if(bottom_right.y() - glbPos.y() > this->minimumHeight())
            {
                rect.setY(glbPos.y());
            }

            if(bottom_right.x() - glbPos.x() < this->maximumWidth() && bottom_right.x() - glbPos.x() > this->minimumWidth())
            {
                rect.setX(glbPos.x());
            }
            break;

        case Top_Right:
            if(bottom_right.y() - glbPos.y() > this->minimumHeight())
            {
                rect.setY(glbPos.y());
            }

            rect.setWidth(glbPos.x() - rect.x());
            break;

        case Bottom_Left:
            //if (glbPos.y() > rect.y() && glbPos.x() < rect.x())
            {
                rect.setHeight(glbPos.y()-rect.y());
                rect.setX(glbPos.x());
            }
            break;

        case Bottom_Right:
            rect.setWidth(glbPos.x()-rect.x());
            rect.setHeight(glbPos.y()-rect.y());
            break;

        default:
            break;
        }

        this->setGeometry(rect);

    }

}


// 显示查找好友窗口
void MainInterface::ShowFindFri()
{
    m_FindFri->activateWindow();//将该窗口设置顶层，获取焦点
    m_FindFri->show();
}
// 查找账号信息
void MainInterface::SearchingAcc(QString acc)
{
    int searchAcc = acc.toInt();
    //若查找结果为空则不存在该好友，否则存在
    bool isFri = m_frinicknames.value(searchAcc) == "" ? false :true;

    //若已存在该好友或查找账号为自己则直接返回结果
    if(isFri || Global::UserAccount() == searchAcc)
    {
        qDebug() << searchAcc;
        emit SendReplyToFindFri(true);
        return;
    }

    emit SendMsgToServer(SearchFri, -1, searchAcc);
}
//接收添加好友界面关闭信号
void MainInterface::AddFriendClosed(QString type, int targetacc, QString GpNa, QString yanzheng)
{
    if(type == "完成")
    {
        //将该好友账号和分组信息记录下来
        m_waitFriReply.insert(targetacc,GpNa);
        emit SendMsgToServer(AddFri,Global::UserAccount(),targetacc,yanzheng,"发送好友申请");
    }
    else if(type == "同意")
    {
        //将该好友账号和分组信息记录下来
        m_waitFriReply.insert(targetacc, GpNa);
        emit SendMsgToServer(AddFri, Global::UserAccount(), targetacc, "", "同意好友申请");
    }
    qDebug() << "退出添加好友: " << targetacc << " 界面" ;
    //获得该好友界面指针并退出该界面
    AddFriend* af = qobject_cast<AddFriend*>(sender());
    m_addfri.removeOne(af);  // indexOf(i) 找到的第一个匹配元素的索引；如果没找到，返回 -1
    af->close();
    af->deleteLater();
}
// 显示好友聊天窗口
ChatWindow *MainInterface::showFriChatWindow(int acc)
{
    ChatWindow *ctw =  m_chatWindows.value(acc);

    if(ctw == nullptr)
    {
        ctw = new ChatWindow(acc,m_frinicknames[acc]); // 创建好友窗口
        connect(ctw,&ChatWindow::SendMsgToFri,this,&MainInterface::SendMsgToFri);
        connect(m_mytcp,&TcpThread::SendProgressInfo,ctw,&ChatWindow::GetProgressInfo);
        m_chatWindows.insert(acc, ctw);
    }

    ctw->activateWindow();// 激活该窗口 设置顶层 获取焦点
    ctw->show();
}
//发送信息给好友
void MainInterface::SendMsgToFri(int targetAcc, MsgType type , QString msg)
{
    switch(type)
    {
    case itsMsg:
    {
        emit SendMsgToServer(SendMsg,Global::UserAccount(),targetAcc,msg,"普通信息");
            break;
    }
    case itsPicture:
    {
        emit SendMsgToServer(SendMsg,Global::UserAccount(),targetAcc,msg,"发送图片");
        break;
    }

    case itsFile:
    {
        emit SendMsgToServer(SendFileToFri, Global::UserAccount(), targetAcc, msg, "发送文件");
        break;
    }

    case RecvFile:
    {
        emit SendMsgToServer(SendFileToFri, Global::UserAccount(), targetAcc, msg, "接收文件");
        break;
    }

    default:
        break;
    }

}
//更改登录文件
void MainInterface::ChangingLoginFile(QString NkN, QString pwd)
{
    Q_UNUSED(pwd);

    // 昵称##头像位置##记住或不记住##密码或空

    if(NkN != "") //更改文件中的昵称
    {
        QFile file(Global::UserLoginFile());
        if(! file.open(QFile::ReadOnly |  QFile::Text))
        {
            qDebug()<<"file open error";
            return;
        }

        QByteArray fileData = file.readAll();
        file.close();

        QString str = QString::fromUtf8(fileData);
        QStringList datas = str.split("##");
        datas.removeAt(0);  //删除原来的昵称

        str.clear(); //清空内容
        str+=NkN;
        for(auto d : datas)
        {
            str+="##";
            str+=d;
        }

        //更新文件
        file.open(QIODevice::WriteOnly | QIODevice::Truncate); //每次打开文件时 自动清空文件内容
        file.write(str.toUtf8());
        file.close();

    }
    else
    {

    }

}
// 修改头像
void MainInterface::ChangingHeadShot()
{
    emit SendMsgToServer(UpdateHeadShot, Global::UserAccount());
    //更新主界面头像
    QTimer::singleShot(1000, [ = ]()
                       {
                           QPixmap pix = Global::CreateHeadShot(Global::UserHeadShot());
                          ui->HeadShotBtn->setIcon(QIcon(pix));
                       });
}
// 关闭个人资料窗口
void MainInterface::ClosePerData(int acc)
{
    PersonalData *pd = qobject_cast<PersonalData*>(sender());
    m_PersonData.remove(acc); // QHash 个人资料界面
    pd->close();
    pd->deleteLater();
}
// 修改个人资料
void MainInterface::EditPersonalData(QStringList uD)
{
    if(m_editData==nullptr)
    {
        m_editData = new ChangeData(uD,this);
        connect(m_editData,&ChangeData::CloseEdit,this,&MainInterface::CloseEdit);
        connect(m_editData,&ChangeData::ChangeUserDatas,this,&MainInterface::ChangeUserDatas);
    }

    m_editData->activateWindow();
    m_editData->show();
}
//更改用户资料
void MainInterface::ChangeUserDatas(QString datas)
{
    // 姓名##个性标签##性别##年龄##生日##所在地##血型##工作##学校或公司

    QString nkN = datas.split("##").at(Dnickname);
    QString sig = datas.split("##").at(Dsignature);


    // 主界面只显示了 昵称和个性标签
    //检查 昵称 和 签名 是否 都发生了变化。
    if(nkN != Global::UserNickName() && sig != Global::UserSignature())
    {
        Global::InitUserNameAndSig(nkN, sig); // 更新昵称和个性签名
        ui->NickNameLab->setText(nkN);
        ui->SignatureLine->setText(sig);
        ChangingLoginFile(nkN, "");
        emit SendMsgToServer(UserChangeData, Global::UserAccount(), -1, datas, "");
        return;
    }
    //检查 昵称是否发生了变化。
    if(nkN != Global::UserNickName())
    {
        Global::InitUserNameAndSig(nkN, Global::UserSignature());
        ui->NickNameLab->setText(nkN);
        ChangingLoginFile(nkN, "");
    }
    //检查 签名是否发生了变化
    if(sig != Global::UserSignature())
    {
        Global::InitUserNameAndSig(Global::UserNickName(), sig);
        ui->SignatureLine->setText(sig);
    }

    emit SendMsgToServer(UserChangeData, Global::UserAccount(), -1, datas, "");


}
// 关闭编辑窗口
void MainInterface::CloseEdit()
{
    m_editData->close();
    delete m_editData;
    m_editData = nullptr;
}

void MainInterface::on_CloseBtn_clicked()
{
    qDebug() << "正常退出";
    m_mytcp->isCloseing = true;
    emit MainInterfaceClose(); //发送关闭信号
    QThread::msleep(25); //等待25毫秒等待线程定时器暂停
    QApplication::quit();
}

void MainInterface::on_MiniBtn_3_clicked()
{
    this->showMinimized();
}

