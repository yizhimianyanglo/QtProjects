#include "faultdetect.h"
#include "ui_faultdetect.h"

#include <QMessageBox>
#include <QPainter>
#include <QPoint>

FaultDetect::FaultDetect(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FaultDetect)
{
    ui->setupUi(this);

     timer=new QTimer;
    connect(ui->btnFaultDetect,&QPushButton::clicked,this,[=]{
        ui->btnFaultDetect->setText("自检中");
        ui->btnFaultDetect->setEnabled(false); // 是否启用
        ui->XTQ->setColorType("灰色");
        ui->autoSZJCmodule->setColorType("灰色");
        ui->ZYKZmodule->setColorType("灰色");
        ui->DJLXJmodule->setColorType("灰色");
        ui->autoSWKZmodule->setColorType("灰色");
        ui->autoSWKZmodule_2->setColorType("灰色");
        ui->autoTWmodule->setColorType("灰色");
        ui->KQHJJCmodule->setColorType("灰色");
        ui->SDsensor1->setColorType("灰色");
        ui->WDKZmodule->setColorType("灰色");
        ui->SDsensor2->setColorType("灰色");
        ui->CSBsensor->setColorType("灰色");
        ui->SWsensor->setColorType("灰色");
        ui->JSSB->setColorType("灰色");
        ui->CSSB->setColorType("灰色");
        ui->ZLsensor->setColorType("灰色");
        ui->autoFM->setColorType("灰色");
        ui->TWKZTmodule->setColorType("灰色");
        paintType=1;
        timer->start(500);
    });

     connect(timer,&QTimer::timeout,this,[=]{
         faultDetect();
     });
}

FaultDetect::~FaultDetect()
{
    delete ui;
}

QPoint FaultDetect::getPosition(QWidget * widget, int x, int y)
{/*
    QPoint centerPos(widget->pos().x()+x , widget->pos().y()+y);

    return widget->mapToGlobal(centerPos);// 把这个控件的某个局部坐标转化成全局坐标*/


    QPoint centerPoint(widget->pos().x()+x,widget->pos().y()+y);
    return this->parentWidget()->mapFromGlobal(widget->parentWidget()->mapToGlobal(centerPoint));
}

void FaultDetect::setTWKZmodelType(int type)
{
    if(1==type)
    {
        ui->TWKZTmodule->setColorType("绿色");
        TWKZtype=1;
    }
    else
    {
        ui->TWKZTmodule->setColorType("红色");
        TWKZtype=0;
    }
}

void FaultDetect::faultDetect()
{
    switch(timerCount)
    {
        case 1:
        {
            drawColor=QColor(18, 134, 190);
            ui->XTQ->setColorType("绿色");
            timerCount++;
            break;
        }
        case 2:
        {
            ui->autoSZJCmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 3:
        {
            ui->ZYKZmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 4:
        {
            ui->DJLXJmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 5:
        {
            ui->autoSWKZmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 6:
        {
            ui->autoSWKZmodule_2->setColorType("绿色");
            timerCount++;
            break;
        }
        case 7:
        {
            ui->autoTWmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 8:
        {
            ui->KQHJJCmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 9:
        {
            ui->SDsensor1->setColorType("绿色");
            timerCount++;
            break;
        }
        case 10:
        {
            ui->WDKZmodule->setColorType("绿色");
            timerCount++;
            break;
        }
        case 11:
        {
            ui->SDsensor2->setColorType("绿色");
            timerCount++;
            break;
        }
        case 12:
        {
            ui->CSBsensor->setColorType("绿色");
            timerCount++;
            break;
        }
        case 13:
        {
            ui->SWsensor->setColorType("绿色");
            timerCount++;
            break;
        }
        case 14:
        {
            ui->JSSB->setColorType("绿色");
            timerCount++;
            break;
        }
        case 15:
        {
            ui->CSSB->setColorType("绿色");
            timerCount++;
            break;

        }
        case 16:
        {
            ui->ZLsensor->setColorType("绿色");
            timerCount++;
            break;
        }
        case 17:
        {
            ui->autoFM->setColorType("绿色");
            timerCount++;
            break;
        }
        case 18:
        {
            //判断
            if(TWKZtype==1)
                ui->TWKZTmodule->setColorType("绿色");
            else if(TWKZtype==0)
                ui->TWKZTmodule->setColorType("红色");
            timerCount++;
            break;
        }
        case 19:
        {
            paintType=0;
            timer->stop();
            ui->btnFaultDetect->setText("点击检测");
            ui->btnFaultDetect->setEnabled(true);
            QMessageBox::information(0,"故障检测提示","检测完成");
            timerCount=1;
            break;
        }
    }
}

// 每个点连线
void FaultDetect::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing,true);// 抗锯齿

    QPen pen;
    pen.setStyle(Qt::SolidLine); // 设置实线
    pen.setColor(drawColor);
    pen.setWidth(4);
    painter.setPen(pen);

    QPoint XTQpoint(getPosition(ui->XTQ,30,30));

    QPoint autoSZJCpoint(getPosition(ui->autoSZJCmodule,25,25));
    QPoint ZYKZpoint(getPosition(ui->ZYKZmodule,25,25));
    QPoint DJLXJpoint(getPosition(ui->DJLXJmodule,20,20));

    QPoint autoSWKZpoint(getPosition(ui->autoSWKZmodule,25,25));
    QPoint autoSW2KZpoint(getPosition(ui->autoSWKZmodule_2,25,25));
    QPoint autoTWpoint(getPosition(ui->autoTWmodule,25,25));
    QPoint KQHJJCpoint(getPosition(ui->KQHJJCmodule,25,25));

    QPoint SDsensor1Point(getPosition(ui->SDsensor1,20,20));
    QPoint WDKZmodulePoint(getPosition(ui->WDKZmodule,20,20));
    QPoint SDsensor2Point(getPosition(ui->SDsensor2,20,20));

    QPoint CSBsensorPoint(getPosition(ui->CSBsensor,20,20));
    QPoint SWsensorPoint(getPosition(ui->SWsensor,20,20));
    QPoint JSSBpoint(getPosition(ui->JSSB,20,20));
    QPoint CSSBpoint(getPosition(ui->CSSB,20,20));

    QPoint ZLsensorPoint(getPosition(ui->ZLsensor,20,20));
    QPoint autoFMpoint(getPosition(ui->autoFM,20,20));
    QPoint TWKZTmodulePoint(getPosition(ui->TWKZTmodule,20,20));



    painter.drawLine(XTQpoint,autoSZJCpoint);
    painter.drawLine(XTQpoint,ZYKZpoint);
    painter.drawLine(XTQpoint,autoSWKZpoint);
    painter.drawLine(XTQpoint,autoSW2KZpoint);
    painter.drawLine(XTQpoint,autoTWpoint);
    painter.drawLine(XTQpoint,KQHJJCpoint);
    painter.drawLine(autoSZJCpoint,DJLXJpoint);
    painter.drawLine(autoSZJCpoint,autoSWKZpoint);
    painter.drawLine(autoSWKZpoint,autoSW2KZpoint);
    painter.drawLine(autoSWKZpoint,SDsensor1Point);
    painter.drawLine(autoSW2KZpoint,autoTWpoint);

    painter.drawLine(autoSWKZpoint,SDsensor1Point);
    painter.drawLine(autoSWKZpoint,WDKZmodulePoint);
    painter.drawLine(autoSWKZpoint,SDsensor2Point);

    painter.drawLine(autoSW2KZpoint,CSBsensorPoint);
    painter.drawLine(autoSW2KZpoint,SWsensorPoint);
    painter.drawLine(autoSW2KZpoint,JSSBpoint);
    painter.drawLine(autoSW2KZpoint,CSSBpoint);

    painter.drawLine(autoTWpoint,ZLsensorPoint);
    painter.drawLine(autoTWpoint,autoFMpoint);
    painter.drawLine(autoTWpoint,TWKZTmodulePoint);



}

void FaultDetect::init()
{
    ui->XTQ->setRectType("大"); // 协调器
    ui->XTQ->setColorType("绿色");
    ui->autoSZJCmodule->setRectType("中"); // 自动水质检测模块
    ui->autoSZJCmodule->setColorType("绿色");
    ui->ZYKZmodule->setRectType("中"); //增氧控制模块
    ui->ZYKZmodule->setColorType("绿色");
    ui->DJLXJmodule->setColorType("绿色"); //电机螺旋桨模块
    ui->autoSWKZmodule->setRectType("中");//自动水温控制模块
    ui->autoSWKZmodule->setColorType("绿色");
    ui->autoSWKZmodule_2->setRectType("中");//自动水位控制模块
    ui->autoSWKZmodule_2->setColorType("绿色");
    ui->autoTWmodule->setRectType("中");// 自动投喂模块
    ui->autoTWmodule->setColorType("绿色");
    ui->KQHJJCmodule->setRectType("中");//空气环境监测模块
    ui->KQHJJCmodule->setColorType("绿色");
    ui->WDKZmodule->setColorType("绿色"); //温度控制模块
    ui->SDsensor1->setColorType("绿色"); //温度传感器1
    ui->SDsensor2->setColorType("绿色"); //温度传感器2
    ui->CSBsensor->setColorType("绿色"); //超声波传感器
    ui->SWsensor->setColorType("绿色");   // 水位传感器
    ui->JSSB->setColorType("绿色");//进水水泵
    ui->CSSB->setColorType("绿色"); //出水水泵
    ui->ZLsensor->setColorType("绿色"); //重力传感器
    ui->autoFM->setColorType("绿色"); //自动控制阀门
    ui->TWKZTmodule->setColorType("绿色"); //投喂控制台模块
}
