#include "widget.h"
#include "ui_widget.h"
#include<QSlider>
#include<QAbstractSlider>
#include <QPainter>
#include <QTimer>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    this->setLayout(ui->horizontalLayout_9);

// 初始化左边背景色
    redValue_2=0;
    greenValue_2=0;
    blueValue_2=0;
    ui->sliderRed_2->setRange(0,255);
    ui->sliderGreen_2->setRange(0,255);
    ui->sliderBlue_2->setRange(0,255);
    QString color_2=QString("background-color: rgb(%1,%2,%3);").arg(redValue_2).arg(greenValue_2).arg(blueValue_2);
    ui->backColor->setStyleSheet(color_2);

    ui->sliderRed_2->setSingleStep(5);
    ui->sliderGreen_2->setSingleStep(5);
    ui->sliderBlue_2->setSingleStep(5);

    ui->biaoti->setText("Km/h");
    ui->danWei->setText(("这个没用"));

    ui->keMinValue->setText("0");
    ui->keMinValue->setEnabled(false); // 范围最小值固定为0 不能更改

    // 红绿蓝三个信号 绑定一个槽函数
    connect(ui->sliderRed,&QAbstractSlider::valueChanged,this,&Widget::ColorValueChanged);
     connect(ui->sliderGreen,&QAbstractSlider::valueChanged,this,&Widget::ColorValueChanged);
     connect(ui->sliderBlue,&QAbstractSlider::valueChanged,this,&Widget::ColorValueChanged);

     connect(ui->sliderRed_2,&QAbstractSlider::valueChanged,this,&Widget::ColorValueChanged);
     connect(ui->sliderGreen_2,&QAbstractSlider::valueChanged,this,&Widget::ColorValueChanged);
     connect(ui->sliderBlue_2,&QAbstractSlider::valueChanged,this,&Widget::ColorValueChanged);

     // 圆环的宽度改变时
     connect(ui->spinBox_width,&QSpinBox::valueChanged,this,[&](int i)
             {
         yuanvalue=i;
     });

     connect(ui->keMaxValue,&QLineEdit::textChanged,this,[this]()
             {
         update();
     });

     start=new QTimer(this);
     start->setInterval(110);
     mark=true;
     connect(start,&QTimer::timeout,this,[=]()
             {
         if(mark==true)
             {
             ans++;
             if(ans>=60)
             {
                 mark=false;
             }
         }
         else
             {
             ans--;
             if(ans<=0)
             {
                 mark=true;
             }
         }
         update();
     });
     start->start();

    showRight();
     //showLeft();
}

Widget::~Widget()
{
    delete ui;
}

//当圆环颜色改变 修改圆环颜色
void Widget::ColorValueChanged(int value)
{
    QObject* obj = sender();  // 获取发送信号的对象

    if (obj == ui->sliderRed) {
        redValue = value;
       // qDebug() << "Red changed to" << value;
    }
    else if (obj == ui->sliderGreen) {
        greenValue = value;
       // qDebug() << "Green changed to" << value;
    }
    else if (obj == ui->sliderBlue) {
        blueValue = value;
        //qDebug() << "Blue changed to" << value;
    }
    else if(obj==ui->sliderRed_2)
    {
        qDebug()<<"in red";
        redValue_2=value;
    }
    else if(obj==ui->sliderGreen_2)
    {
        qDebug()<<"in green";
        greenValue_2=value;
    }
    else if(obj==ui->sliderBlue_2)
    {
        qDebug()<<"in blue";
        blueValue_2=value;
    }


    QString color=QString("background-color: rgb(%1,%2,%3);").arg(redValue).arg(greenValue).arg(blueValue);
    ui->currentColor->setStyleSheet(color);

    QString color_2=QString("background-color: rgb(%1,%2,%3);").arg(redValue_2).arg(greenValue_2).arg(blueValue_2);
    ui->backColor->setStyleSheet(color_2);

    update();

}


void Widget::showRight()
{
    ui->spinBox_width->setRange(0,10); //圆环最小最大值
    ui->spinBox_width->setValue(0); //初始化值
    ui->keMaxValue->setText("240");
    ui->keMaxValue->setEnabled(false);
    ui->danWei->setEnabled(false);

    //圆环颜色
    ui->sliderRed->setRange(0,255);
    ui->sliderGreen->setRange(0,255);
    ui->sliderBlue->setRange(0,255);

    //设置步长
    ui->sliderRed->setSingleStep(5);
    ui->sliderGreen->setSingleStep(5);
    ui->sliderBlue->setSingleStep(5);

    //初始化3色值
    redValue=255;
    greenValue=0;
    blueValue=0;
    QString color=QString("background-color: rgb(%1,%2,%3);").arg(redValue).arg(greenValue).arg(blueValue);
    ui->currentColor->setStyleSheet(color);
}

//动态更新窗口大小
void Widget::resizeEvent(QResizeEvent *e)
{
    //窗口首次显示或尺寸变化时）获取一次控件尺寸
    //当控件尺寸发生变化时，Qt 会自动调用 resizeEvent(QResizeEvent *event)。

    //左边的宽高
    leftWidth=ui->leftWidget->width();
    leftHeight=ui->leftWidget->height();
    qDebug()<<leftWidth<<" "<<leftHeight;
}

//初始化画布
void Widget::initCanvas(QPainter &painter, int width, int height)
{
    painter.setRenderHint(QPainter::Antialiasing,true); //抗锯齿

    QRect rect_left=QRect(0,0,leftWidth,leftHeight);
    painter.setBrush(QColor(redValue_2,greenValue_2,blueValue_2,255));
    painter.drawRect(rect_left);
    painter.translate(QRect(0,0,leftWidth+10,leftHeight+100).center());//用于将绘图坐标系的原点（0, 0）移动到指定的位置。

}

//画刻度值
void Widget::drawScale(QPainter &painter, int radius)
{
    painter.save(); //保存原坐标轴
    //先旋转
    painter.rotate(-210);// 正值顺时针 负 逆时针
    double valMax=ui->keMaxValue->text().toDouble();
    angle=valMax/60.0; //至少有一个操作数是浮点数,得出的结果才是小数

    painter.setPen(QPen(Qt::white,4));
    QFont font("Arial",15);//字体，字体大小
    //font.setBold(true); //设置粗体黑体
    painter.setFont(font);
    for(int i=0;i<=60;i++)
    {
        if(i>=40)
        {
            painter.setPen(QPen(Qt::red,4));
        }
        if(i%5==0)//长刻度
        {
            painter.drawLine(radius-30,0,radius-50,0);

            if(i<=31)
            {
                   painter.save();
                   painter.rotate(90); //正值顺时针 负 逆时针
                   painter.drawText(QRect(-10-5,-radius+45+5,30,30),Qt::AlignCenter,QString::number(i*angle));//朝着x方向写 x方向是宽y是高
                painter.restore();
            }
            else
            {
                painter.save();
                painter.rotate(90);
                painter.drawText(QRect(-15,-radius+50,30,30),Qt::AlignCenter,QString::number(i*angle));//朝着x方向写 x方向是宽y是高
                painter.restore();
            }
        }
        else
        {
            painter.drawLine(radius-30,0,radius-35,0);
        }
        painter.rotate(angle); //每次转一小个 angle正数 所以顺时针转动
    }
    painter.restore();//恢复坐标轴
}

//画指针
void Widget::drawPointLine(QPainter &painter, int radius)
{
    painter.save();


    QPointF pointF[5]=
    {
        QPointF(0,15),
        QPointF(10,0),
        QPointF(1,-radius+50+30+10),
        QPointF(-1,-radius+50+30+10),
        QPointF(-10,0)
    };


    painter.rotate(-120+angle*ans);

    painter.setBrush(QColor(redValue,greenValue,blueValue,255));
    painter.drawPolygon(pointF,5);
    painter.setBrush(Qt::white);
    painter.drawEllipse(QPoint(0,0),3,3);
    painter.setPen(Qt::NoPen);

    painter.restore();


}

//显示单位和值
void Widget::showDanWeiAndValue(QPainter &painter)
{
    QRect rect_1=QRect(-40,30,80,50);
    QRect rect_2=QRect(-55,80,120,50);
    painter.setPen(Qt::white);
   // painter.drawRect(rect_1);
   // painter.drawRect(rect_2);


    QFont font("Arial",30);//字体，字体大小
    font.setBold(true); //设置粗体黑体
    painter.setFont(font);

    //显示值
    QString conText=ui->biaoti->text();
    painter.drawText(rect_1,Qt::AlignCenter,QString::number(angle*ans));

    painter.drawText(rect_2,Qt::AlignCenter,conText);

}

//画外环
void Widget::drawOuterCircle(QPainter &painter, int radius)
{
    QRect rec=QRect(-radius,-radius,radius*2,radius*2);

    QRadialGradient radialGradient(0,0,radius); //径向渐变
    radialGradient.setColorAt(1.0,QColor(redValue,greenValue,blueValue,255)); //红 绿 蓝 不透明度
    radialGradient.setColorAt(0.97,QColor(redValue,greenValue,blueValue,200));
    radialGradient.setColorAt(0.9,QColor(redValue,greenValue,blueValue,100));
    radialGradient.setColorAt(0.85,QColor(0,0,0,0));
     radialGradient.setColorAt(0.0,QColor(0,0,0,0));

    painter.setPen(Qt::NoPen);

    painter.setBrush(radialGradient);
     painter.drawPie(rec,210*16,-240*16);//正负 表方向 正值为逆时针 负值为顺时针

}

//画图事件
void Widget::paintEvent(QPaintEvent *event)
{

    QPainter painter(this);

    //初始化画布
    initCanvas(painter,leftWidth,leftHeight);

   //画刻度
    drawScale(painter,ui->leftWidget->height()/2-30);

    //画指针
    drawPointLine(painter,ui->leftWidget->height()/2);

    //显示单位和值
    showDanWeiAndValue(painter);

    //画外环
    drawOuterCircle(painter,ui->leftWidget->height()/2-15-10+yuanvalue);


}
