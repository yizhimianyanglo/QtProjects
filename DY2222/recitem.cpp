#include "recitem.h"
#include "ui_recitem.h"

#include "global.h"

#include <QPropertyAnimation>


#include <QDebug>
#include <QPainter>
#include <QPainterPath>
#include <QRect>

RecItem::RecItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RecItem)
{
    ui->setupUi(this);

    w = ui->widget->width();
    h = ui->widget->height();

    //事件过滤器安装
    ui->label_pixmap->installEventFilter(this);
    ui->label_text->installEventFilter(this);
    ui->widget_image->installEventFilter(this);

    setMouseTracking(true);


    m_animation = new QPropertyAnimation(this);//属性动画
    m_animation->setPropertyName("geometry"); // ⚠️ 必须设置属性名
    m_animation->setTargetObject(ui->widget_image);
    m_animation->setDuration(200); //设置动画持续时间
   //  m_animation->setEasingCurve(QEasingCurve::OutQuad);//设置宽松曲线

     m_animation->setStartValue(QRect(0,10,w,h));
     m_animation->setEndValue(QRect(0,0,w,h));


    ui->label_text->setStyleSheet("QLabel {color:white;font-family:微软雅黑, Microsoft YaHei, 苹方, PingFang SC, Helvetica, Arial, sans-serif;"
                                  "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;}");

    //setImage(":/C:/Users/22700/Desktop/DY/TX.png");

    //setImage("C:/Users/22700/Desktop/home_video/屏幕截图 2025-09-16 170414.png");

    setImage("C:/Users/22700/Desktop/home_video/11.png");

}


RecItem::~RecItem()
{
    if (m_animation && m_animation->state() == QAbstractAnimation::Running)
    {
        m_animation->stop(); // 停止动画
    }

    // 移除事件过滤器
    ui->label_pixmap->removeEventFilter(this);
    ui->label_text->removeEventFilter(this);
    ui->widget_image->removeEventFilter(this);

    delete ui;
}

void RecItem::setImage(QString path)
{

     m_roundedPixmap = Global::CreateRadiusborder(path, 20);

    if (m_roundedPixmap.isNull())
    {
        QPixmap original(path);
        if (!original.isNull())
        {
            m_roundedPixmap = original;
            ui->label_pixmap->setPixmap(original);
        }
    }
    else
    {
        // // 👇 关键：先缩放到 QLabel 的当前尺寸，再设置
        //         QPixmap scaled = m_roundedPixmap.scaled(
        //         ui->label_pixmap->size(),
        //         Qt::KeepAspectRatioByExpanding, // 或 Qt::IgnoreAspectRatio
        //         Qt::SmoothTransformation
        //         );
        ui->label_pixmap->setPixmap(m_roundedPixmap);
    }

    ui->label_pixmap->setScaledContents(true);


    ui->widget_image->show();

    // 设置透明背景，让自定义绘制生效
    ui->label_pixmap->setStyleSheet("background: transparent;");
    ui->widget_image->setStyleSheet("background: transparent;");

}

void RecItem::setText(QString text)
{
    ui->label_text->setText(text);
}


bool RecItem::eventFilter(QObject *w, QEvent *e)
{

    if(w==ui->label_text)
    {
        if(e->type()==QEvent::Enter)
        {
           // qDebug()<<"In RecvIten eventFilter Enter";
            // #6f82da 蓝紫色  #ff69b4 粉红色
            ui->label_text->setStyleSheet("QLabel {color:#ff69b4;font-family:微软雅黑, Microsoft YaHei, 苹方, PingFang SC, Helvetica, Arial, sans-serif;"
                                         "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;}");
            return true;
        }
        else if(e->type()==QEvent::Leave)
        {
            ui->label_text->setStyleSheet("QLabel {color:white;font-family:微软雅黑, Microsoft YaHei, 苹方, PingFang SC, Helvetica, Arial, sans-serif;"
                                          "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;}");
            return true;
        }
    }
    else if(w==ui->label_pixmap)
    {
        if(e->type()==QEvent::Enter)
        {
             m_animation->stop();
            if(!m_roundedPixmap.isNull())
            {
                ui->label_pixmap->setPixmap(m_roundedPixmap);
                update();
            }
             m_animation->setDirection(QAbstractAnimation::Forward);
             m_animation->start();
            return true;

        }
        else if(e->type()==QEvent::Leave)
        {
            //qDebug()<<"Out 图片";
            m_animation->stop();

            if(!m_roundedPixmap.isNull())
            {
                ui->label_pixmap->setPixmap(m_roundedPixmap);
                update();
            }
            m_animation->setDirection(QAbstractAnimation::Backward);
            m_animation->start();





            // connect(m_animation,&QPropertyAnimation::finished,this,[this]()
            //         {
            //     if(!m_roundedPixmap.isNull())
            //         {
            //         ui->label_pixmap->setPixmap(m_roundedPixmap);
            //     }

            // });


            return true;

        }
    }

    return QWidget::eventFilter(w,e);

}

void RecItem::setupRoundedMask()
{
    ui->widget_image->setStyleSheet(
        "background: transparent; "
        "border-radius: 30px; "
        "overflow: hidden;"
        );
}

void RecItem::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);

    //qDebug()<<"in resize";
    w = ui->widget->width();
    h = ui->widget->height();

    m_animation->setStartValue(QRect(0,0,w,h));
    m_animation->setEndValue(QRect(0,-10,w,h));

}



void RecItem::mousePressEvent(QMouseEvent *event)
{

    //qDebug()<<"In RecItem clicked";

    emit recItemClicked(); //发送被点击信号

    QWidget::mousePressEvent(event);
}




