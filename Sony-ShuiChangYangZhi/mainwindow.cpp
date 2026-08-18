#include "mainwindow.h"

#include "ui_mainwindow.h"

#include "slidebuttonlib.h"

#include <QThread>
#include <QDockWidget>
#include <QMessageBox>
#include <QListView>
#include <QScrollBar>
#include <QDateTime>
#include <QSqlQuery>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setCentralWidget(ui->centralwidget);
    init();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::init()
{
    // 设置窗口无边框
    this->setWindowFlags(Qt::FramelessWindowHint);
   // this->setAttribute(Qt::WA_TranslucentBackground, true);//设置透明-窗体标题栏不透明,背景透明

    DockWidgetInit();//DockWidget窗口初始化

    RealTimePageInit();//RealTimePage页面初始化

    RecordQueryPageInit();//RecordQueryPage页面初始化

    ControlPageInit();//ControlPage页面初始化

    FaultDetectInit();//FaultDetectPage页面初始化

    ui->stackedWidget->setCurrentIndex(0);

    // tcp连接服务器
    myTcp = new MyTcpSocket;
    connect(myTcp,&MyTcpSocket::connectServerOK,this,[=]()
            {
        qDebug()<<"m_tcp连接成功"<<endl;
    });

     myTcp->initConnect("192.168.230.108",8888);


        //水上水下数据更新事件
     connect(myTcp,&MyTcpSocket::updateData,this,[=](double *Data){
         waterTop->setValue(Data);//更新水上数据
         waterBottom->setValue(Data);//更新水下数据
         graphData->updateDataSlots(ui->Chart);//图表数据更新
         //ControlPage页面数据更新
         ui->tempValue->setText(QString("%1℃").arg(Data[0]));//水上温度
         ui->tempValue_2->setText(QString("%1℃").arg(Data[9]));//水下温度1
         ui->tempValue_4->setText(QString("%1℃").arg(Data[10]));//水下温度2
         ui->waterlevel1Value->setText(QString("%1cm").arg(Data[11]));//水下水位1
         ui->waterlevel2Value->setText(QString("%1cm").arg(Data[12]));//水下水位2
     });

     //故障检测-投喂控制台模块状态
     connect(myTcp,&MyTcpSocket::updateFaultdetectAutoFeedingType,this,[=](int FeedingType){
         myFaultDetect->setTWKZmodelType(FeedingType);
     });


     //监测硬件、PC与服务器间连接状态
      ConnectTypeThred = new QThread;
      ConnectTypeWork=new MyChildThread;
     ConnectTypeWork->moveToThread(ConnectTypeThred);
     ConnectTypeThred->start();
     connect(this,&MainWindow::YJtypeSignal,ConnectTypeWork,&MyChildThread::WorkConnectServerStatus);
     //硬件、PC状态事件
     connect(ConnectTypeWork,&MyChildThread::WorkConnectTypeSignal,systemState,&SystemState::updateYJPCType);

     connect(ConnectTypeWork, &MyChildThread::databaseError, this, [](const QString &msg) {
         QMessageBox::warning(nullptr, "提示", msg);
     });

     // 启动线程，并在 started 后触发任务
     connect(ConnectTypeThred, &QThread::started, this, [this]() {
         emit YJtypeSignal();
     });
     //emit YJtypeSignal();//启动连接状态子线程

}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_offSet = event->globalPos() - this->pos();
        m_bIsPressed = true;
        event->accept();
    }

}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons()&Qt::LeftButton && m_bIsPressed == true)
    {
        this->move(event->globalPos() -m_offSet);
    }
    event->accept();
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    m_offSet = QPoint();// 空
    m_bIsPressed = false;
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    qDebug()<<"窗口关闭"<<endl;
     menu->deleteLater();
    waterTop->deleteLater();
    waterBottom->deleteLater();
     systemState->deleteLater();
     log->deleteLater();
     chart->deleteLater();
     graphData->deleteLater();
     myTcp->deleteLater();

/*
    // 子线程和工作函数
    if(ConnectTypeThred->isRunning())
    {
        ConnectTypeWork->stop();
        ConnectTypeWork->deleteLater();
        ConnectTypeThred->quit();
        ConnectTypeThred->wait();
        ConnectTypeThred->deleteLater();
    }
*/
    Q_UNUSED(event);
}

void MainWindow::DockWidgetInit()
{

    // QDockWidget 是 Qt 中的一个非常有用的类，它允许你创建可以停靠（dock）在主窗口不同位置的面板。这些面板可以被用户拖动、浮动显示或者停靠在主窗口的边缘。

    //--------------------------- Dock_Top-菜单栏 ----------------------------
    {
        QDockWidget *Dock_Top=new QDockWidget(this);
        //隐藏dw_top标题栏
        Dock_Top ->setTitleBarWidget(new QWidget); // 设置一个空的标题栏 替代了默认的标题栏，但自己不显示任何东西

        //实例化菜单界面
        menu=new Menu(this);
        Dock_Top->setWidget(menu);
        Dock_Top->setFeatures(QDockWidget::NoDockWidgetFeatures);//设置不可移动、停靠
        this->addDockWidget(Qt::TopDockWidgetArea, Dock_Top);//设置在顶部
        //菜单界面信号的绑定
        connect(menu,&Menu::showMin,this,&MainWindow::showMinimized);//最小化
        connect(menu,&Menu::showMax,this,&MainWindow::showMaximized);//最大化
        connect(menu,&Menu::showNormal,this,&MainWindow::showNormal);//还原
        connect(menu,&Menu::showClose,this,&MainWindow::close);//关闭
        connect(menu,&Menu::toRealTimePage,this,[=]{ui->stackedWidget->setCurrentIndex(0);});
        connect(menu,&Menu::toRecordQueryPage,this,[=]{ui->stackedWidget->setCurrentIndex(1);});
        connect(menu,&Menu::toControlPage,this,[=]{ui->stackedWidget->setCurrentIndex(2);});
        connect(menu,&Menu::toFaultDetectPage,this,[=]{ui->stackedWidget->setCurrentIndex(3);});
    }

    QString LabelStyleSheet="background:rgb(36,61,91);color: rgb(122, 175, 227);font:14pt '楷体';font-weight:bold";
    QString DockStyleSheet="border:1px solid rgb(19,39,67);";
    //--------------------------- Dock_Left-水上数据 ---------------------------
    {
        QDockWidget *dock_left_top = new QDockWidget(this);
        dock_left_top->setStyleSheet(DockStyleSheet);
        QLabel *title = new QLabel("水上数据");
        title->setStyleSheet(LabelStyleSheet);
        title->setAlignment(Qt::AlignHCenter);

        dock_left_top->setTitleBarWidget(title); // 设置标题栏

        waterTop = new WaterTop;
        dock_left_top->setWidget(waterTop);
        dock_left_top->setFeatures(QDockWidget::NoDockWidgetFeatures);

        this->addDockWidget(Qt::LeftDockWidgetArea,dock_left_top,Qt::Orientation::Vertical);//设置在左侧，第三个参数表示DockWidget的方向是垂直的
        connect(waterTop,&WaterTop::writeLog,this,[=](QString objname,int type){
            QString typeMsg;
            if(objname=="Temp")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水上温度异常%1！").arg(typeMsg));
                appendLog(type,QString("水上温度异常%1！").arg(typeMsg));
            }
            else if(objname=="Humidity")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水上湿度异常%1！").arg(typeMsg));
                appendLog(type,QString("水上湿度异常%1！").arg(typeMsg));
            }
            else if(objname=="Pressure")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水上气压异常%1！").arg(typeMsg));
                appendLog(type,QString("水上气压异常%1！").arg(typeMsg));
            }
            else if(objname=="Voc")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水上VOC异常%1！").arg(typeMsg));
                appendLog(type,QString("水上VOC异常%1！").arg(typeMsg));
            }
            else if(objname=="Light")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水上光照强度异常%1！").arg(typeMsg));
                appendLog(type,QString("水上光照强度异常%1！").arg(typeMsg));
            }
        });
    }

     //--------------------------- Dock_Left-水下数据 ---------------------------
    {
        QDockWidget *dock_left_bottom = new QDockWidget(this);
        dock_left_bottom->setStyleSheet(DockStyleSheet);
        QLabel *dock_left_bottom_title = new QLabel;
        dock_left_bottom_title->setStyleSheet(LabelStyleSheet);
        dock_left_bottom_title->setText("水下数据");
        dock_left_bottom_title->setAlignment(Qt::AlignHCenter);
        dock_left_bottom->setTitleBarWidget(dock_left_bottom_title);

        waterBottom = new WaterBottom;
        dock_left_bottom->setWidget(waterBottom);

        this->addDockWidget(Qt::LeftDockWidgetArea,dock_left_bottom,Qt::Orientation::Vertical);//设置在左侧，第三个参数表示DockWidget的方向是垂直的

        connect(waterBottom,&WaterBottom::writeLog,this,[=](QString objname,int type){
            QString typeMsg;
            if(objname=="PH")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下PH异常%1！").arg(typeMsg));
                appendLog(type,QString("水下PH异常%1！").arg(typeMsg));
            }
            else if(objname=="Tds")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下TDS异常%1！").arg(typeMsg));
                appendLog(type,QString("水下TDS异常%1！").arg(typeMsg));
            }
            else if(objname=="Ec")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下EC异常%1！").arg(typeMsg));
                appendLog(type,QString("水下EC异常%1！").arg(typeMsg));
            }
            else if(objname=="Turbidity")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下浊度异常%1！").arg(typeMsg));
                appendLog(type,QString("水下浊度异常%1！").arg(typeMsg));
            }
            else if(objname=="Temp1")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下温度1异常%1！").arg(typeMsg));
                appendLog(type,QString("水下温度1异常%1！").arg(typeMsg));
            }
            else if(objname=="Temp2")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下温度2异常%1！").arg(typeMsg));
                appendLog(type,QString("水下温度2异常%1！").arg(typeMsg));
            }
            else if(objname=="WaterLevel1")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下水位1异常%1！").arg(typeMsg));
                appendLog(type,QString("水下水位1异常%1！").arg(typeMsg));
            }
            else if(objname=="WaterLevel2")
            {
                if(type==WARN)
                {
                    typeMsg="警告";
                }
                else if (type==PROMPT)
                {
                    typeMsg="提示";
                }
                log->appendLog(QString("水下水位2异常%1！").arg(typeMsg));
                appendLog(type,QString("水下水位2异常%1！").arg(typeMsg));
            }
        });
    }

    //--------------------------- Dock_Right-系统状态 ---------------------------

        QDockWidget *Dock_Right_Top=new QDockWidget("系统状态");
        Dock_Right_Top->setStyleSheet(DockStyleSheet);
        QLabel *Dock_Right_Top_Title=new QLabel;
        Dock_Right_Top_Title->setStyleSheet(LabelStyleSheet);
        Dock_Right_Top_Title->setText("系统状态");
        Dock_Right_Top_Title->setAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
        Dock_Right_Top->setTitleBarWidget(Dock_Right_Top_Title);
        systemState=new SystemState;
        Dock_Right_Top->setWidget(systemState);
        Dock_Right_Top->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
        this->addDockWidget(Qt::RightDockWidgetArea, Dock_Right_Top,Qt::Orientation::Vertical);//设置在右，第三个参数表示DockWidget的方向是垂直的


    //--------------------------- Dock_Left-日志 ---------------------------
    {
        QDockWidget *Dock_Right_Bottom=new QDockWidget("日志");
        Dock_Right_Bottom->setStyleSheet(DockStyleSheet);
        QLabel *Dock_Right_Bottom_Title=new QLabel;
        Dock_Right_Bottom_Title->setStyleSheet(LabelStyleSheet);
        Dock_Right_Bottom_Title->setText("日志");
        Dock_Right_Bottom_Title->setAlignment(Qt::AlignHCenter|Qt::AlignVCenter);
        Dock_Right_Bottom->setTitleBarWidget(Dock_Right_Bottom_Title);
        log=new Log;
        Dock_Right_Bottom->setWidget(log);
       // this->addDockWidget(Qt::RightDockWidgetArea, Dock_Right_Bottom,Qt::Orientation::Vertical);//设置在右，第三个参数表示DockWidget的方向是垂直的

        Dock_Right_Bottom->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
        this->splitDockWidget(Dock_Right_Top,Dock_Right_Bottom,Qt::Vertical);
    }

}

//RealTimePage页面初始化
void MainWindow::RealTimePageInit()
{

    graphData=new GraphData;

    chart = new QChart;
    //设置序列有动画效果
    chart->setAnimationOptions(QChart::AllAnimations);

    // 添加三条曲线
    chart->addSeries(graphData->WaterTopTempSeries);
    chart->addSeries(graphData->WaterBottomTempSeries1);
    chart->addSeries(graphData->WaterBottomTempSeries2);

    //qDebug()<<graphData->WaterBottomTempSeries1->at(4).toPoint()<<endl;

     // 添加坐标轴到图表
    chart->addAxis(graphData->axisX,Qt::AlignBottom);
    chart->addAxis(graphData->axisY,Qt::AlignLeft);

    //把数据系列绑定到某个已添加的轴上
    graphData->WaterTopTempSeries->attachAxis(graphData->axisX);
    graphData->WaterTopTempSeries->attachAxis(graphData->axisY);
    graphData->WaterBottomTempSeries1->attachAxis(graphData->axisX);
    graphData->WaterBottomTempSeries1->attachAxis(graphData->axisY);
    graphData->WaterBottomTempSeries2->attachAxis(graphData->axisX);
    graphData->WaterBottomTempSeries2->attachAxis(graphData->axisY);


    // 设置图表样式
    chart->setBackgroundBrush(QColor(27, 49, 73));
    chart->setTitle("温度趋势图");
    chart->setTitleFont(QFont("楷体", 16, QFont::Bold));// 楷体 16 加粗
    chart->setTitleBrush(QColor(122, 175, 227)); // title字体颜色

    //设置图例样式
    chart->legend()->setVisible(true);//设置图表的图例可见
    chart->legend()->setAlignment(Qt::AlignBottom);//将图例的对齐方式设置为底部居中
    chart->legend()->setFont(QFont("楷体", 14));  // 图例字体
    chart->legend()->setLabelColor(QColor(122, 175, 227)); //图例标签的字体颜色

    //设置坐标轴样式
    chart->axisX()->setLabelsFont(QFont("楷体",12)); // 设置X轴字体和大小
    chart->axisX()->setLabelsColor(QColor(122, 175, 227));// 设置X轴上刻度标签（Labels）的文字颜色
    chart->axisX()->setLinePen(QPen(QColor(14, 26, 50),2)); // 设置X轴颜色和线宽
    chart->axisX()->setGridLinePen(QPen(QColor(4, 26, 50),1,Qt::DotLine));//设置X轴方向的网格颜色和线宽
    chart->axisX()->setLabelsAngle(5); //X 轴下方显示的刻度标签文字的旋转角度
    chart->axisY()->setLabelsFont(QFont("楷体",12)); // 设置X轴字体和大小
    chart->axisY()->setLabelsColor(QColor(122, 175, 227));// 设置X轴上刻度标签（Labels）的文字颜色
    chart->axisY()->setLinePen(QPen(QColor(14, 26, 50),2)); // 设置X轴颜色和线宽
    chart->axisY()->setGridLinePen(QPen(QColor(4, 26, 50),1,Qt::DotLine));//设置X轴方向的网格颜色和线宽
    chart->axisY()->setLabelsAngle(5); //X 轴下方显示的刻度标签文字的旋转角度


    ui->Chart->setChart(chart);
    //设置下拉框视图
    ui->ChartComboBox->setView(new QListView());

}


//RecordQueryPage页面初始化
void MainWindow::RecordQueryPageInit()
{
    QString scrollBarStyle = "QScrollBar {background-color:rgb(14, 26, 50);width:12px;}"
                             "QScrollBar::handle {background-color:rgb(122, 175, 229);border:0px solid rgb(255,255,255); border-radius:5px;}"
                             "QScrollBar::handle:hover {background: rgb(122, 175, 229);border-radius:5px;}"
                             "QScrollBar::sub-line, QScrollBar::add-line { background: rgb(19, 48, 80); }"
                             "QScrollBar::sub-page:vertical, QScrollBar::add-page:vertical { background: rgb(19, 48, 80); }";



    ui->RecordTableView->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);//视图如何在垂直方向滚动其内容物
    //  QAbstractItemView::ScrollPerPixel  1 : 视图将一次滚动一个像素。QAbstractItemView::ScrollPerItem   0: 该视图将一次滚动一个项目。

    ui->RecordTableView->horizontalHeader()->setFixedHeight(25); //设置表头的固定高度为25像素
    ui->RecordTableView->horizontalHeader()->setHighlightSections(false);//设置水平头选中时是否高亮显示

    ui->RecordTableView->verticalHeader()->hide();
    ui->RecordTableView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);//设置水平滑动条策略：根据需要滚动条  其他枚举值 Qt::ScrollBarAlwaysOff   Qt::ScrollBarAlwaysOn

    // 设置选择行为和编辑触发器、选择模式
    ui->RecordTableView->setSelectionBehavior(QAbstractItemView::SelectItems);//选择行为  QAbstractItemView::SelectItems 只能选中单个单元格（默认行为）   QAbstractItemView::SelectRows 整行  QAbstractItemView::SelectColumns  整列
    ui->RecordTableView->setEditTriggers(QAbstractItemView::NoEditTriggers);//设置编辑触发器 关闭表格的所有编辑功能
    ui->RecordTableView->setSelectionMode(QAbstractItemView::ExtendedSelection);// 设置选择模式 单选item

    //设置部分调整大小模式
    ui->RecordTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);//设置大小与行内容匹配且鼠标不可拖拽
    ui->RecordTableView->horizontalHeader()->setStretchLastSection(true);//最后一行拉伸

    // 设置滑动条的样式表
    ui->RecordTableView->horizontalScrollBar()->setStyleSheet(scrollBarStyle);
    ui->RecordTableView->verticalScrollBar()->setStyleSheet(scrollBarStyle);

    qmodelRecoed = new QSqlQueryModel;
    qmodelRecoed->setQuery("select Serial,Time,Type,Msg from record");
    qmodelRecoed->setHeaderData(0,Qt::Horizontal,tr("序号"));
    qmodelRecoed->setHeaderData(1,Qt::Horizontal,tr("时间"));
    qmodelRecoed->setHeaderData(2,Qt::Horizontal,tr("类型"));
    qmodelRecoed->setHeaderData(3,Qt::Horizontal,tr("消息"));

    ui->RecordTableView->setModel(qmodelRecoed);

    //设置下拉框视图
    ui->RQSreachBoxType->setView(new QListView());
    ui->RQSreachBoxTime->setView(new QListView());

    //查询按钮
    connect(ui->RQSreachBtn,&QToolButton::clicked,this,[=]{
        QString type=ui->RQSreachBoxType->currentText();
        QString time=ui->RQSreachBoxTime->currentText();
        if(type=="全部"&&time=="全部")
            qmodelRecoed->setQuery("select *from Record;");
        else if(type=="全部"&&time=="今天")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE DATE(Time)=CURDATE();");
        else if(type=="全部"&&time=="最近三天")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 3 DAY;");
        else if(type=="全部"&&time=="最近七天")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 7 DAY;");
        else if(type=="全部"&&time=="最近一个月")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 1 MONTH;");
        else if(type=="全部"&&time=="最近三个月")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 3 MONTH;");
        else if(type=="全部"&&time=="最近半年")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 6 MONTH;");
        else if(type=="全部"&&time=="最近一年")
            qmodelRecoed->setQuery("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 1 YEAR;");
        else if(type!="全部"&&time=="全部")
            qmodelRecoed->setQuery(QString("select *from Record where Type='%1';").arg(type));
        else if(type!="全部"&&time=="今天")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE DATE(Time)=CURDATE() and Type='%1';").arg(type));
        else if(type!="全部"&&time=="最近三天")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 3 DAY and Type='%1';").arg(type));
        else if(type!="全部"&&time=="最近七天")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 7 DAY and Type='%1';").arg(type));
        else if(type!="全部"&&time=="最近一个月")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 1 MONTH and Type='%1';").arg(type));
        else if(type!="全部"&&time=="最近三个月")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 3 MONTH and Type='%1';").arg(type));
        else if(type!="全部"&&time=="最近半年")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 6 MONTH and Type='%1';").arg(type));
        else if(type!="全部"&&time=="最近一年")
            qmodelRecoed->setQuery(QString("SELECT * FROM Record WHERE Time>=CURDATE()-INTERVAL 1 YEAR and Type='%1';").arg(type));

        //调用 setModel() 后，QTableView 会立即从 qmodelRecoed 中读取数据，并重新绘制表格
        ui->RecordTableView->setModel(qmodelRecoed);
    });


}

void MainWindow::appendLog(int msgtype, QString msg)
{
    QString type;
    if(msgtype==WARN)
    {type="警告";}
    else if (msgtype==PROMPT)
    {type="提示"; }
    QString nowTime=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    int RowCont=qmodelRecoed->rowCount();
    QSqlQuery sql;
    QString sqlexec=QString("insert into Record values(%1,'%2','%3','%4');").arg(RowCont+1).arg(nowTime).arg(type).arg(msg);
    if(!sql.exec(sqlexec))
    {
        qDebug()<<"执行错误的SQL:\n"<<sqlexec<<endl;
        return;
    }
    else
    {
        qmodelRecoed->setQuery("select *from Record;");
        ui->RecordTableView->setModel(qmodelRecoed);
    }
}

void MainWindow::ControlPageInit()
{
    ui->ControlStackedWidget->setCurrentIndex(0);//默认显示投喂控制页面
    //==============视图切换按钮==============
    {
        QString defaultStyleSheet = "QToolButton{color: rgb(122, 175, 227);font: 10pt '楷体';border-radius:6px;}"
                                    "QToolButton:hover{background-color: rgb(19, 48, 80);font: 10pt '楷体';border-radius:6px;border:2px solid rgb(13,39,67);}";
        QString pressedStyleSheet = "QToolButton{background-color: rgb(3, 57, 103);font: 10pt '楷体';border-radius:8px;border:2px solid rgb(13,39,67);}";

        connect(ui->ControlBtnAutoTW,&QToolButton::clicked,this,[=]{
            ui->ControlStackedWidget->setCurrentIndex(0);//投喂控制
            ui->ControlBtnAutoTW->setStyleSheet(pressedStyleSheet);
            ui->ControlBtnAutoWD->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoSW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoHJ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoYQ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoGD->setStyleSheet(defaultStyleSheet);
        });
        connect(ui->ControlBtnAutoWD,&QToolButton::clicked,this,[=]{
            ui->ControlStackedWidget->setCurrentIndex(1);//温度控制
            ui->ControlBtnAutoTW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoWD->setStyleSheet(pressedStyleSheet);
            ui->ControlBtnAutoSW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoHJ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoYQ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoGD->setStyleSheet(defaultStyleSheet);
        });
        connect(ui->ControlBtnAutoSW,&QToolButton::clicked,this,[=]{
            ui->ControlStackedWidget->setCurrentIndex(2);//水位控制
            ui->ControlBtnAutoTW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoWD->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoSW->setStyleSheet(pressedStyleSheet);
            ui->ControlBtnAutoHJ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoYQ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoGD->setStyleSheet(defaultStyleSheet);
        });
        connect(ui->ControlBtnAutoHJ,&QToolButton::clicked,this,[=]{
            ui->ControlStackedWidget->setCurrentIndex(3);//环境控制
            ui->ControlBtnAutoTW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoWD->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoSW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoHJ->setStyleSheet(pressedStyleSheet);
            ui->ControlBtnAutoYQ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoGD->setStyleSheet(defaultStyleSheet);
        });
        connect(ui->ControlBtnAutoYQ,&QToolButton::clicked,this,[=]{
            ui->ControlStackedWidget->setCurrentIndex(4);//氧气控制
            ui->ControlBtnAutoTW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoWD->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoSW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoHJ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoYQ->setStyleSheet(pressedStyleSheet);
            ui->ControlBtnAutoGD->setStyleSheet(defaultStyleSheet);
        });
        connect(ui->ControlBtnAutoGD,&QToolButton::clicked,this,[=]{
            ui->ControlStackedWidget->setCurrentIndex(5);//供电控制
            ui->ControlBtnAutoTW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoWD->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoSW->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoHJ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoYQ->setStyleSheet(defaultStyleSheet);
            ui->ControlBtnAutoGD->setStyleSheet(pressedStyleSheet);
        });
    }




    //============== 投喂控制 ==============
    {
        ui->btn_FeedingAuto->setOnBgBrush(QColor(36,61,91));
        ui->btn_FeedingAuto->setOffBgBrush(QColor(36,61,91));
        //投喂是否开启按钮
        connect(ui->btn_FeedingAuto,&SlideButtonLib::isOffValueState,this,[=](bool isOff){
            if(isOff)
            {
                ui->feedingAutoValue->setText("OFF");
                systemState->setStateFeeding("未开启");
            }
            else
            {
                ui->feedingAutoValue->setText("ON");
                systemState->setStateFeeding("已开启");
            }
        });
        //定次设置
        connect(ui->feedingNumBox_btn,&QPushButton::clicked,this,[=]{
            if(ui->feedingNumBox->currentText()=="一天一次"||ui->feedingNumBox->currentText()=="两天一次")
            {
                ui->feedingValue->setText("0/1");
            }
            else
            {
                ui->feedingValue->setText("0/2");
            }
        });
        //定量设置
        connect(ui->feedingCountBox_btn,&QPushButton::clicked,this,[=]{
            ui->feedingWeightValue->setText(ui->feedingCountBox->currentText().split("占比").at(1));
        });
    }
    //============== 温度控制 ==============
    {
        ui->btn_TempAuto->setOnBgBrush(QColor(36,61,91));
        ui->btn_TempAuto->setOffBgBrush(QColor(36,61,91));
        //自动温度是否开启按钮
        connect(ui->btn_TempAuto,&SlideButtonLib::isOffValueState,this,[=](bool isOff){
            if(isOff)
            {
                ui->tempAutoValue->setText("OFF");
                systemState->setStateTemp("未开启");
            }
            else
            {
                ui->tempAutoValue->setText("ON");
                systemState->setStateTemp("已开启");
            }
        });
    }
    //============== 水位控制 ==============
    {
        ui->btn_WaterlevelAuto->setOnBgBrush(QColor(36,61,91));
        ui->btn_WaterlevelAuto->setOffBgBrush(QColor(36,61,91));
        //自动水位是否开启按钮
        connect(ui->btn_WaterlevelAuto,&SlideButtonLib::isOffValueState,this,[=](bool isOff){
            if(isOff)
            {
                ui->waterlevelAutoValue->setText("OFF");
                systemState->setStateWaterLevel("未开启");
            }
            else
            {
                ui->waterlevelAutoValue->setText("ON");
                systemState->setStateWaterLevel("已开启");
            }
        });
        connect(ui->SuLvBox_btn,&QPushButton::clicked,this,[=]{
            ui->waterflowValue->setText(ui->SuLvBox->currentText());
        });
    }
    //============== 环境控制 ==============
    {
        ui->btn_HJAuto->setOnBgBrush(QColor(36,61,91));
        ui->btn_HJAuto->setOffBgBrush(QColor(36,61,91));
        //自动环境是否开启按钮
        connect(ui->btn_HJAuto,&SlideButtonLib::isOffValueState,this,[=](bool isOff){
            if(isOff)
            {
                ui->hjAutoValue->setText("OFF");
            }
            else
            {
                ui->hjAutoValue->setText("ON");
            }
        });
        //电源供电设置
        connect(ui->dyBox_btn,&QPushButton::clicked,this,[=]{
            ui->dyValue->setText(ui->dyBox->currentText());
            systemState->setStateDianYuan(ui->dyBox->currentText());
        });
        //通信模式设置
        connect(ui->txBox_btn,&QPushButton::clicked,this,[=]{
            ui->txValue->setText(ui->txBox->currentText());
        });
    }
    //============== 氧气控制 ==============
    {
        ui->btn_O2Auto->setOnBgBrush(QColor(36,61,91));
        ui->btn_O2Auto->setOffBgBrush(QColor(36,61,91));
        //自动氧气是否开启按钮
        connect(ui->btn_O2Auto,&SlideButtonLib::isOffValueState,this,[=](bool isOff){
            if(isOff)
            {
                ui->O2AutoValue->setText("OFF");
                systemState->setStateYangQi("未开启");
            }
            else
            {
                ui->O2AutoValue->setText("ON");
                systemState->setStateYangQi("已开启");
            }
        });
        //氧气定时设置
        connect(ui->O2TimeBox_btn,&QPushButton::clicked,this,[=]{
            ui->O2TimeValue->setText(ui->O2TimeBox->currentText());
        });
        //氧气定次设置
        connect(ui->O2NumBox_btn,&QPushButton::clicked,this,[=]{
            ui->O2NumValue->setText(ui->O2NumBox->currentText());
        });
    }
    //============== 电池控制 ==============
    {
        ui->btn_TYNAuto->setOnBgBrush(QColor(36,61,91));
        ui->btn_TYNAuto->setOffBgBrush(QColor(36,61,91));
        //太阳能功能是否开启按钮
        connect(ui->btn_TYNAuto,&SlideButtonLib::isOffValueState,this,[=](bool isOff){
            if(isOff)
            {
                ui->tynAutoValue->setText("OFF");
                ui->tynAutoLogo->setStyleSheet("border-image: url(:/ptr/NOtype.png);");
            }
            else
            {
                ui->tynAutoValue->setText("ON");
                ui->tynAutoLogo->setStyleSheet("border-image: url(:/ptr/OKtype.png);");
            }
        });
    }
}

void MainWindow::FaultDetectInit()
{
    myFaultDetect=new FaultDetect;
    // 设置myFaultDetect的大小策略为扩展，以便它可以调整大小
    myFaultDetect->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 获取BottomWidget4的布局（假设它使用QVBoxLayout）
    QVBoxLayout *layout = qobject_cast<QVBoxLayout *>(ui->BottomWidget4->layout());
    if (layout) {
        // 将myFaultDetect添加到布局中
        layout->addWidget(myFaultDetect);
    } else {
        // 如果BottomWidget4没有布局，则创建一个并设置
        layout = new QVBoxLayout(ui->BottomWidget4);
        layout->addWidget(myFaultDetect);
    }
    // 设置BottomWidget4的布局
    ui->BottomWidget4->setLayout(layout);
}
//RealTimePage页面----ChartComboBox切换数据视图
void MainWindow::on_ChartComboBox_currentIndexChanged(const QString &arg1)
{
    chart->removeAllSeries(); // 移除所有的系列
    chart->setTitle(arg1);
    graphData->updateGrap(arg1,chart,ui->Chart);
}


