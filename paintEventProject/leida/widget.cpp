#include "widget.h"
#include "ui_widget.h"

#include <qpainter.h>
#include <QTimer>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    timer =new QTimer(this);
    connect(timer,&QTimer::timeout,[=]()
            {
        startAngle=(startAngle+=30)%360;
        update();
    });
    timer->setInterval(100);
    timer->start();
}

Widget::~Widget()
{
    delete ui;
}


void Widget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    this->setStyleSheet("background-color:black"); //设置样式表 背景色为黑色
    painter.setRenderHint(QPainter::Antialiasing,true); //抗锯齿
    painter.translate(rect().center());//作用是调整 QPainter 的坐标系统，使得新的坐标系原点(0, 0)被移动到当前绘制区域（由 rect() 返回的矩形）的中心位置
    //设置画笔
    QPen pen(Qt::green,3);
    painter.setPen(pen);

    //画圆
    int rEve=height()/2/7;
    int datatmp=rEve*7;
    for(int i=1;i<=7;i++) //一次画出7个圈
    {
        painter.drawEllipse(QPoint(0,0),rEve*i,rEve*i); // 中心点 宽 高
    }

    //画直线
    painter.drawLine(-rEve*7,0,rEve*7,0);
    painter.drawLine(0,-rEve*7,0,rEve*7);


    //锥形渐变
    QConicalGradient conicalGradient(0,0,-startAngle); //中心点和起始角度

    //设置颜色停靠点
    conicalGradient.setColorAt(0.0,QColor(0,255,0,200));
    conicalGradient.setColorAt(0.1,QColor(0,255,0,100));
    conicalGradient.setColorAt(0.2,QColor(0,255,0,0));
    conicalGradient.setColorAt(1,QColor(0,255,0,0));

    QBrush brush(conicalGradient);
    painter.setBrush(brush);
    painter.setPen(Qt::NoPen);

    //画扇形
    painter.drawPie(QRect(-datatmp,-datatmp,datatmp*2,datatmp*2),-startAngle*16,70*16);//最后一个参数是跨度

}


