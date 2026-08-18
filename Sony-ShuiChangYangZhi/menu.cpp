#include "menu.h"

#include "ui_menu.h"

#include <QDate>
#include <QDateTime>

Menu::Menu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Menu)
{
    ui->setupUi(this);

    // 最小化
    connect(ui->widget_top_btn_Min,&QPushButton::clicked,this,&Menu::showMin);
    //最大化和正常化
    connect(ui->widget_top_btn_Max,&QPushButton::clicked,this,[=](bool ok)
            {
                if(ok)
                {
            emit showMax();
                    ui->widget_top_btn_Max->setIcon(QIcon("://ptr/Max1-1.png"));
                }
                else
                    {
                    emit showNormal();
                    ui->widget_top_btn_Max->setIcon(QIcon("://ptr/Max1.png"));
                }
            });

    // 关闭
    connect(ui->widget_top_btn_Close,&QPushButton::clicked,this,&Menu::showClose);


    QString defaultStyle = "QToolButton {color:rgb(122,175,227); font: 10pt '楷体'; border-radius:6px;}"
                           "QToolButton:hover {background-color:rgb(19,48,80);background-color:rgb(3,57,103);font:10pt '楷体';border-radius:6px;border:2px solid rgb(13,39,67);}";
    QString pressedStyleSheet = "QToolButton{background-color: rgb(19, 48, 80);background-color: rgb(3, 57, 103);font: 10pt '楷体';border-radius:6px;border:2px solid rgb(13,39,67);}";

    //实时数据
    connect(ui->btn_Real_time,&QToolButton::clicked,this,[=]()
            {
        emit toRealTimePage();
        ui->btn_Real_time->setStyleSheet(pressedStyleSheet);
        ui->btn_Record_query->setStyleSheet(defaultStyle);
        ui->btn_Control->setStyleSheet(defaultStyle);
        ui->btn_Fault_detect->setStyleSheet(defaultStyle);
    });


    // 记录查询
    connect(ui->btn_Record_query,&QToolButton::clicked,this,[=]()
            {
        emit toRecordQueryPage();
        ui->btn_Real_time->setStyleSheet(defaultStyle);
        ui->btn_Record_query->setStyleSheet(pressedStyleSheet);
        ui->btn_Control->setStyleSheet(defaultStyle);
        ui->btn_Fault_detect->setStyleSheet(defaultStyle);
    });

    // 控制管理
    connect(ui->btn_Control,&QToolButton::clicked,this,[=]()
            {
                emit toControlPage();
                ui->btn_Real_time->setStyleSheet(defaultStyle);
                ui->btn_Record_query->setStyleSheet(defaultStyle);
                ui->btn_Control->setStyleSheet(pressedStyleSheet);
                ui->btn_Fault_detect->setStyleSheet(defaultStyle);
            });

    //故障检测
    connect(ui->btn_Fault_detect,&QToolButton::clicked,this,[=]()
            {
                emit toFaultDetectPage();
                ui->btn_Real_time->setStyleSheet(defaultStyle);
                ui->btn_Record_query->setStyleSheet(defaultStyle);
                ui->btn_Control->setStyleSheet(defaultStyle);
                ui->btn_Fault_detect->setStyleSheet(pressedStyleSheet);
            });


    UpdataTime = new QTimer(this);
    connect(UpdataTime,&QTimer::timeout,this,[=]()
            {
        QString date = QDate::currentDate().toString("yyyy-MM-dd");
        QString time = QTime::currentTime().toString("HH:mm:ss");
        ui->widget_top_time->setText(time);
        ui->widget_top_year->setText(date);
    });
    UpdataTime->setTimerType(Qt::CoarseTimer); // 设置定时器精度
    UpdataTime->start(1000);
}

Menu::~Menu()
{
    delete ui;
}
