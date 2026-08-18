#include "login.h"
#include "ui_login.h"



#include <QMenu>
#include<QPainter>
#include <QThread>
#include<QTimer>
#include<QSystemTrayIcon>
#include <QDir>
#include<QMessageBox>
#include <QListWidget>

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    // 设置透明背景 当前空间透明
    this->setAttribute(Qt::WA_TranslucentBackground);
    // 设置无边框
    this->setWindowFlag(Qt::FramelessWindowHint);

    //添加文本框图标   为 QLineEdit 输入框（AccountLine 和 PwdLine）添加左侧图标（LeadingPosition）
    QAction* AcAction = new QAction(ui->lineEdit_Account);
    AcAction->setIcon(QIcon(":/lib/Accont.png"));
    ui->lineEdit_Account->addAction(AcAction, QLineEdit::LeadingPosition);

    QAction* PwdAction = new QAction(ui->lineEdit_Pwd);
    PwdAction->setIcon(QIcon(":/lib/pwd.png"));
    ui->lineEdit_Pwd->addAction(PwdAction, QLineEdit::LeadingPosition);

    // 设置检查其 正则表达式
    //账户AccountLine只能输入数字
    ui->lineEdit_Account->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]+$")));
        //密码PwdLineEdit不能输入#
    ui->lineEdit_Pwd->setValidator(new QRegularExpressionValidator(QRegularExpression("[^#]*")));
    //密码PwdLineEdit输入时显示密码文
    ui->lineEdit_Pwd->setEchoMode(QLineEdit::Password);

    //设置账号密码栏通过鼠标单击和tab键获取焦点
    // setFocusPolicy(Qt::FocusPolicy policy) 是 Qt 中用于设置控件如何获取焦点的函数。
    // ui->lineEdit_Account->setFocus();
    ui->lineEdit_Account->setFocusPolicy(Qt::StrongFocus); //Qt::StrongFocus	可以通过 Tab 键和鼠标点击 获取焦点，是功能最全的选项
    ui->lineEdit_Pwd->setFocusPolicy(Qt::StrongFocus);

    // 给ToolButton 设置呃呃呃 平滑?
    ui->ToolBtnMin->setAutoRaise(true);
    ui->ToolBtnClose->setAutoRaise(true);

    // 没连接服务提示信息
    ui->widget_10->hide();

    // 初始化用户数据
    initUserData();


    // 设置样式表（可复制粘贴）
    QString styleSheet = R"(
    QLineEdit {
        border: none;                  /* 移除所有默认边框 */
        background-color: transparent; /* 输入框背景透明 */
        padding-left: 30px;            /* 为左侧图标留出空间 */
        color: #333333;                /* 输入文本颜色 */
        font-size: 14px;               /* 输入字体大小 */
        selection-color: white;        /* 文本选中时颜色 */
        selection-background-color: #007BFF; /* 选中文本背景色 */
    }

    QLineEdit:focus {
        border-bottom: 2px solid #007BFF; /* 聚焦时显示蓝色下划线 */
    }

    QLineEdit:!focus {
        border-bottom: 1px solid #CCCCCC; /* 非聚焦时显示灰色下划线 */
    }
)";


    // 应用样式表
    ui->lineEdit_Account->setStyleSheet(styleSheet);
    ui->lineEdit_Pwd->setStyleSheet(styleSheet);


    m_mu =  new QMenu(this);
    QAction *m_action = new QAction("注册",this);
    m_mu->addAction(m_action);
    connect(ui->TBtnMore,&QToolButton::clicked,[=]()
            {
                m_mu->exec(QCursor::pos());
            });
    // 点击选项注册
    connect(m_action,&QAction::triggered,[this]()
            {
                // qDebug()<<"In 82";
                if(Global::isConnecting== false) //没有来连接服务器
                {
                    //qDebug()<<"In 85";
                    if(ui->widget_10->isHidden()) // 是否当前处于隐藏状态。
                    {
                        // qDebug()<<"In 88";
                        ui->widget_7->hide();
                        ui->label_tishi->setText("登陆超时，请检查网络或本机防火墙设置");

                        ui->widget_10->show();
                        QTimer::singleShot(5000,this,[=]()
                                           {
                                               ui->widget_10->hide();
                                               ui->widget_7->show();
                                           });
                    }
                }
                else
                {
                    emit ToAccount(false);
                    Registering = true;
                }

            });


    //初始化系统托盘
    InitSysTrayicon();

   // ui->btnLogin->setEnabled(false);
}

Login::~Login()
{
    delete ui;
}

// 显示主界面
void Login::ShowWindow(bool fromAcc)
{
    //判断是否是从注册界面发回的信号
    if(Registering==false)
    {
        //如果正在注册则不返回
        if(Registering == true)
        {
            qDebug() << "请从注册/找回窗口返回!";
            return;
        }
        else
        {
            this->show();
        }
    }
    else
    {
        Registering=false;
        this->show();
    }
}

void Login::closeSystemIcon()
{
    m_sysIcon->hide();
}

// 接收服务器传回的结果
void Login::GetResultFromSer(QString result)
{
    if(result == "账号密码错误")
    {
        qDebug() << "账号密码错误";
       // ui->PwdErr->show();
        pwdErr err; err.show();
    }
    else if(result == "重复登录")
    {
        qDebug() << "重复登录";

        if(ui->label_tishi->isHidden())
        {
            qDebug() << "changing tips text";
            ui->label_tishi->setText("你已在QQ登录了" + ui->lineEdit_Account->text() + "，不能重复登录。");
            ui->label_tishi->show();
            QTimer::singleShot(5000, ui->label_tishi, SLOT(hide()));
        }
    }
}

void Login::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_offset = event->globalPos() - this->pos();
    }
    else
    {
        m_offset = QPoint();
    }
    QWidget::mousePressEvent(event);
}

void Login::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons() & Qt::LeftButton && !m_offset.isNull())
    {
        this->move(event->globalPos()-m_offset);
    }
}

//初始化系统托盘
void Login::InitSysTrayicon()
{
    //创建托盘菜单
    m_show = new QAction("打开主面板", this);
    connect(m_show, &QAction::triggered, this, &Login::ShowWindow);

    m_quit = new QAction("退出", this);
    connect(m_quit, &QAction::triggered, this, &Login::on_ToolBtnClose_clicked);
    m_menu = new QMenu(this);

    m_menu->addAction(m_show);
    m_menu->addSeparator(); // 添加一个**分隔线
    m_menu->addAction(m_quit);

    //初始化系统托盘
    m_sysIcon = new QSystemTrayIcon(QIcon("://lib/QQ.png"),this);
    m_sysIcon->setToolTip("QQ");
    m_sysIcon->setContextMenu(m_menu);// 设置上下文菜单 ，右键单击操作不用在写了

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
    connect(m_sysIcon,&QSystemTrayIcon::activated,this,&Login::on_activatedSysTrayIcon);
    m_sysIcon->show();
}

// 关闭窗口
void Login::on_ToolBtnClose_clicked()
{
    emit LoginClose(); //发送关闭信号 ，通知其他对象（比如主窗口或其他组件）当前登录窗口即将关闭。
    QThread::msleep(100); //等待100毫秒等待线程定时器暂停  让当前线程休眠 25 毫秒。
    QApplication::quit();  //退出整个 Qt 应用程序。 立即的
}




void Login::on_radioButton_clicked(bool checked)
{
    is_radioBtn=checked;
}


void Login::on_ToolBtnMin_clicked()
{
    this->hide();
}

// 点击托盘图表 slots
void Login::on_activatedSysTrayIcon(QSystemTrayIcon::ActivationReason reason)
{
    //show()	显示窗口，窗口恢复为原来的状态（可能是最大化、最小化或正常）
    //showNormal()	显示窗口，并强制恢复为“正常状态”（非最小化）
    //如果窗口之前是最小化状态，调用 show() 后窗口仍然最小化，不会出现在前台
    switch(reason)
    {
    case QSystemTrayIcon::Trigger: // 左键单击
    {
        if (this->isMinimized() || !this->isVisible())
        {
            qDebug() << "IN 251: 窗口最小化或隐藏，恢复窗口";
            this->showNormal();     // 恢复为正常状态
            this->activateWindow(); // 激活窗口
            this->raise();          // 置顶
        }
        else
        {
            this->showMinimized();
        }
        break;
    }
    case QSystemTrayIcon::DoubleClick: // 左键双击
    {
        this->show();
        break;
    }
    default:
        break;
    }
}

// 忘记密码 找回
void Login::on_toolBtnWangjimima_clicked()
{
    if(!Global::isConnecting)
    {
        ui->label_tishi->setText("登录超时，请检查网络或本机防火墙设置。");
        ui->widget_10->show();
        QTimer::singleShot(5000, ui->widget_10,&QWidget::hide);
    }
    else
    {
        emit ToAccount(true);
        Registering=true;
    }
}


// 初始化用户数据
void Login::initUserData()
{
    QDir dir;
    QFile file;
    //查找本地保存账号
    dir.setPath(Global::AppWorkPath());
    QStringList dirNames = dir.entryList(QDir::Dirs); //获取该目录下的所有“目录名”；
    dirNames.removeOne("."); //移除当前目录
    dirNames.removeOne("..");//移除上级目录
    dirNames.removeOne("allusers"); // 移除所有保存用户头像文件夹

    //若无已保存账号则头像显示默认头像
    if(dirNames.isEmpty())
    {
        QPixmap pix = Global::CreateHeadShot("://lib/QQ.png");
        ui->label_touxiang->setPixmap(pix);
    }

    for(auto dirName : dirNames)
    {
        m_Accs.append(dirName); // 存放用户账号
        file.setFileName(Global::AppWorkPath() + "/" + dirName + "/login.txt");

        //qDebug() << file.fileName() << file.exists();
        if(!file.open(QFile::ReadOnly))
        {
            qDebug() << "打开用户login文件失败";
            continue;
        }

        QByteArray data = file.readLine();
        file.close();
        QString userMsg = QString(data);
        //逗号拆分用户登录信息
        /*
         * 用户登录文件格式
         * 昵称     头像位置     记住/不记住     记住为密码，不记住则为空
         */
        QStringList Msgs = userMsg.split("##");
        if (Msgs.size() <=3) { // 增加健壮性检查
            qDebug() << "用户login文件格式错误:" << file.fileName();
            // 可以选择删除这个损坏的配置或者跳过
            m_Accs.removeLast(); // 从账号列表中移除刚刚添加的无效账号
            continue;
        }
        m_Names.append(Msgs.at(0));//存放用户名
        m_Icons.append(Global::AppWorkPath() + "/" + dirName + "/" + Msgs.at(1));
        QString isRem = Msgs.at(2);

        if(isRem == "记住")
        {
            isRemember.append(true);//记录是否记住密码00
            m_Pwds.append(Msgs.at(3));//存放用户密码
        }
        else
        {
            isRemember.append(false);
            m_Pwds.append("");
        }
    }

    initComboBox();

}

// 初始化账号comboBox
void Login::initComboBox()
{
    /* Model（模型）	负责存储和管理数据
    View（视图）	负责显示数据
    Controller（控制器）	控制用户交互（通常由 Qt 控件内部处理） */

    //加载自定义的下拉列表框
    QListWidget* lwidget = new QListWidget(this);
    //不获得焦点，删除虚线边框
    lwidget->setFocusPolicy(Qt::NoFocus); //设置控件不获取焦点
    lwidget->setStyleSheet("QListWidget{outline:0px;}");//，去除选中时的虚线边框
    ui->comboBox_Acc->setModel(lwidget->model()); //设置数据源 ,获取lwidget的模型中的数据源
    ui->comboBox_Acc->setView(lwidget);//将 QComboBox的下拉菜单显示为 lwidget 这个控件。  comboBox默认视图控件是QListView
    //设置comboBox最大项数
    ui->comboBox_Acc->setMaxVisibleItems(3);

    for(int i = 0; i < m_Accs.size(); i++)
    {
        //存放此用户数据的标号
        m_dataLoc.push_back(i);

        QHBoxLayout* layout = new QHBoxLayout;

        //设置头像
        QLabel* label1 = new QLabel;
        QPixmap pix = Global::CreateHeadShot(m_Icons.at(i));
        label1->setPixmap(pix);
        label1->setFixedSize(40, 40);
        label1->setScaledContents(true);//当设置为 true 时，QLabel 会自动缩放其内容（通常是图片），以适应 QLabel 的大小。

        //设置用户名和账号
        QVBoxLayout* vlayout = new QVBoxLayout;
        QLabel* label2 = new QLabel;
        label2->setText(QString("%1").arg(m_Names.at(i)));
        label2->setStyleSheet("QLabel{color:black;font-size:13pt;}");
        QLabel* label3 = new QLabel;
        label3->setText(QString("%2").arg(m_Accs.at(i)));
        label3->setStyleSheet("QLabel{color:grey;font-size:10pt;}");
        vlayout->addWidget(label2);
        vlayout->addWidget(label3);

        //添加删除按钮
        QPushButton* btn = new QPushButton;
        btn->setFixedSize(32, 32);
        btn->setStyleSheet("QPushButton{background-color:transparent;border-image:url(:/lib/guanbi.png);}"
                           "QPushButton:hover{background-color:transparent;border-image:url(:/lib/guanbi2.png);}");

        layout->addWidget(label1);
        layout->addLayout(vlayout);
        layout->addWidget(btn);
        QWidget* widget = new QWidget(this);
        widget->setLayout(layout);
        QListWidgetItem* lwitem = new QListWidgetItem(lwidget);
        //绑定删除按钮信号槽
        connect(btn, &QPushButton::clicked, this, [ = ]()
                {
                    switch(QMessageBox::warning(this, "警告", "确认要删除该账号吗?", QMessageBox::Ok | QMessageBox::No))
                    {
                    case QMessageBox::Ok:
                    {
                        /*
                     * 由于此处删除后容器会重新排序,因此如果直接使用标号删除只有第一次删除能够正常删除，
                     * 之后标号则会大于容器的大小，不与容器内容相对应了，所以此处将标号放入QVector容器中
                     * 查找QVector容器中该标号的位置，用这个位置来删除用户数据，并同步删除QVector中的标号,
                     * 才能够与要删除的用户数据同步
                     */
                        deleteUserData(m_Accs.at(m_dataLoc.indexOf(i))); //m_dataLoc.indexOf(value)查找某个值在 QVector 中第一次出现的位置（索引）
                        m_Accs.removeAt(m_dataLoc.indexOf(i));
                        m_Pwds.removeAt(m_dataLoc.indexOf(i));
                        m_Icons.removeAt(m_dataLoc.indexOf(i));
                        isRemember.removeAt(m_dataLoc.indexOf(i));
                        m_dataLoc.removeOne(i); // 删除第一个等于i的
                        lwidget->removeItemWidget(lwitem);
                        delete lwitem;

                        //如果将账号全部删除则设置为初始状态
                        if(m_dataLoc.length() == 0)
                        {
                            QPixmap pix = Global::CreateHeadShot(":/lib/default.jpg");
                            ui->label->setPixmap(pix);
                            ui->lineEdit_Account->setText("");
                            ui->lineEdit_Pwd->setText("");
                            ui->checkBox_jizhumima->setChecked(false);
                        }

                        break;
                    }

                    case QMessageBox::No:
                        break;

                    default:
                        break;
                    }
                });
        lwidget->setItemWidget(lwitem, widget);
    }
}

// 删除账号数据
void Login::deleteUserData(QString acc)
{
    QDir dir;
    QString path = Global::AppWorkPath()+"/"+acc;
    dir.setPath(path);

    if(!dir.removeRecursively())//删除目录，包括所有内容
    {
        qDebug()<<"删除文件夹失败";
    }
}



// 登录
void Login::on_btnLogin_clicked()
{

    //获取用户输入账号密码
    QString acc = ui->lineEdit_Account->text();
    QString pwd = ui->lineEdit_Pwd->text();
    qDebug() << acc << pwd;

    //检查是否输入账号
    if(acc == "")
    {
        if(ui->widget_10->isHidden())
        {
             ui->label_tishi->setText("请输入账号后再登录");
            ui->widget_10->show();
            QTimer::singleShot(3000, ui->widget_10, &QWidget::hide);
        }

        return;
    }

    //检查是否输入密码
    if(pwd == "")
    {
        if(ui->widget_10->isHidden())
        {

            ui->widget_10->show();
             ui->label_tishi->setText("请输入密码后再登录");
            QTimer::singleShot(3000, ui->widget_10, SLOT(hide()));
        }

        return;
    }
    // 判断是否已阅读
    if(ui->radioButton->isChecked()==false)
    {
        ui->label_tishi->setText("请仔细阅读服务条款");
        ui->widget_10->show();
        QTimer::singleShot(3000,ui->widget_10,&QWidget::hide);
        return;
    }

    //检查账号密码合法性
    if(acc.length() < 4 || acc.length() > 9)
    {
        QMessageBox::information(this, "提示", "账号为4至9位!");
        return;
    }

    if(pwd.length() < 6)
    {
        QMessageBox::information(this, "提示", "密码至少6位");
        return;
    }


    //检查是否登录服务器
    if(!Global::isConnecting)
    {
        if(ui->widget_10->isHidden())
        {
            ui->label_tishi->setText("登录超时，请检查网络或本机防火墙设置。");
            ui->widget_10->show();
            QTimer::singleShot(5000, ui->widget, SLOT(hide()));
        }

        return;
    }

    //如果用户数据中无该账号记录则为第一次登录
    if(m_Accs.indexOf(acc) == -1)
    {
        Global::isFirstLogin = true;
    }

    //设置账号密码和是否记住密码
    Global::isRemember = ui->checkBox_jizhumima->isChecked();
    Global::InitLoginUserInfo(acc.toInt(), pwd);

    emit LoginToServer();
}

// 改变conboBox 时，改变基本信息
void Login::on_comboBox_Acc_currentIndexChanged(int index)
{
    if(index >= 0)
    {
        //点击已存储账号后设置为非第一次登录
        Global::isFirstLogin = false;

        //qDebug() << index;
        QPixmap pix = Global::CreateHeadShot(m_Icons.at(index));
        ui->label_touxiang->setPixmap(pix);
        ui->label_touxiang->setScaledContents(true);//当设置为 true 时，QLabel 会自动缩放其内容（通常是图片），以适应 QLabel 的大小。
        ui->lineEdit_Account->setText(m_Accs.at(index));
        ui->lineEdit_Pwd->setText(m_Pwds.at(index));
        ui->checkBox_jizhumima->setChecked(isRemember.at(index));
    }
}


void Login::on_lineEdit_Account_textChanged(const QString &arg1)
{
   int ret = m_Accs.indexOf(arg1);
    if(ret!=-1)
   {
       QPixmap pix= Global::CreateHeadShot(m_Icons[ret]);
        ui->label_touxiang->setPixmap(pix);
       ui->label_touxiang->setScaledContents(true);
   }
    else
    {
        QPixmap pix = Global::CreateHeadShot(":/lib/default.jpg");
        ui->label_touxiang->setPixmap(pix);
    }
}

