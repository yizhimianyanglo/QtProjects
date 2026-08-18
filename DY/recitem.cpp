#include "recitem.h"
#include "qscreen.h"
#include "ui_h/ui_recitem.h"

#include "global.h"

#include <QPropertyAnimation>


#include <QDebug>
#include <QGraphicsDropShadowEffect>
#include <QPainter>
#include <QPainterPath>
#include <QRect>
#include <QTimeZone>
#include <QTimer>
#include <QWidget>




RecItem::RecItem(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RecItem)
{
    ui->setupUi(this);

    // 设置 label 的尺寸策略
   // ui->label_pixmap->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

   // qDebug()<<"In recItem";
    //事件过滤器安装
    ui->label_pixmap->installEventFilter(this);
    ui->label_pixmap->setAttribute(Qt::WA_Hover,true);
    ui->label_text->installEventFilter(this);
    ui->label_text->setAttribute(Qt::WA_Hover,true);
    ui->widget_2->installEventFilter(this);
    ui->widget_2->setAttribute(Qt::WA_Hover,true);



    setMouseTracking(true);


    m_animation = new QPropertyAnimation(this);//属性动画
    m_animation->setPropertyName("geometry"); // ⚠️ 必须设置属性名
    m_animation->setTargetObject(ui->label_pixmap);
    m_animation->setDuration(200); //设置动画持续时间
   //  m_animation->setEasingCurve(QEasingCurve::OutQuad);//设置宽松曲线

     // m_animation->setStartValue(QRect(0,10,w,h));
     // m_animation->setEndValue(QRect(0,0,w,h));


    ui->label_text->setStyleSheet("QLabel {color:white;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                  "font-weight:550;font-size:10pt;padding-left:0px;padding-top:6px;letter-spacing: 1px;}");

    //setImage(":/C:/Users/22700/Desktop/DY/TX.png");

    //setImage("C:/Users/22700/Desktop/home_video/屏幕截图 2025-09-16 170414.png");

    setImage("C:/Users/22700/Desktop/test/BiliBili/video_source/0/2.png");



   // ui->label_pixmap->setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Ignored);

    initInfo();

}


RecItem::~RecItem()
{
    if (m_animation && m_animation->state() == QAbstractAnimation::Running)
    {
        m_animation->stop(); // 停止动画
    }

    // 安全地移除事件过滤器
    if (ui) {
        if (ui->label_pixmap) {
            ui->label_pixmap->removeEventFilter(this);
        }
        if (ui->label_text) {
            ui->label_text->removeEventFilter(this);
        }
        if (ui->widget_2) {
            ui->widget_2->removeEventFilter(this);
        }
    }

    delete ui;
}

void RecItem::setImage(QString path)
{

/*

     m_roundedPixmap = Global::CreateRadiusborder(path, 20);

    if (m_roundedPixmap.isNull())
    {
        QPixmap original(path);
        if (!original.isNull())
        {
            m_roundedPixmap = original;
             ui->label_pixmap->setScaledContents(true);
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
        ui->label_pixmap->setScaledContents(true);
        ui->label_pixmap->setPixmap(m_roundedPixmap);
    }



   // ui->widget_image->show();

    // 设置透明背景，让自定义绘制生效
    ui->label_pixmap->setStyleSheet("background: transparent;");
    ui->widget_image->setStyleSheet("background: transparent;");


    qDebug()<<"In recitem";
*/


        // 加载原始图片
        QPixmap original(path);
        if (original.isNull()) {
            qDebug() << "Failed to load image:" << path;
            return;
        }

        m_original= original;

        updatePixmapDisplay(); //立即更新显示



        // 设置透明背景
        ui->label_pixmap->setStyleSheet("background: transparent;");
        ui->widget_image->setStyleSheet("background: transparent;");

        //  qDebug()<<"item.size "<<this->width()<<" "<<this->height();
        // qDebug()<<"ui->label_pix.size"<<ui->label_pixmap->size();

}

void RecItem::setImage(QPixmap pix)
{
    if(pix.isNull())
    {
        qDebug()<<"recitem is pix null";
        return;
    }

   // qDebug()<<"pis no null"

    m_roundedPixmap = Global::CreateRadiusboorder(pix,30).scaled(QSize(250,150),Qt::KeepAspectRatio,Qt::SmoothTransformation);



    ui->label_pixmap->setPixmap(m_roundedPixmap);
    ui->label_pixmap->setScaledContents(true);



    // 设置透明背景
    ui->label_pixmap->setStyleSheet("background: transparent;background: qlineargradient(x1:0.5, y1:1, x2:0.5, y2:0.2, " //线性渐变 阴影
    "stop:0 rgba(0,0,0,200),stop:0.5 rgba(0,0,0,120),stop:0.8 rgba(0,0,0,50), stop:1 transparent);");

    ui->widget_image->setStyleSheet("background: transparent;");


}

void RecItem::setText(QString text)
{

    m_title = text;



    int useW = ui->label_pixmap->width()-2;
    QFont font(ui->label_text->font());

    QFontMetrics fm(font);
    int cut = 0;

    for(int i=1;i<=this->m_title.size();++i)
    {
        if(fm.horizontalAdvance(m_title.left(i))>useW )
        {
            cut = i-1;
            break;
        }

        cut = i;
    }



    QString str1 = this->m_title.left(cut);
    QString str2 = fm.elidedText(m_title.mid(cut),Qt::ElideRight,useW);

    ui->label_text->setText(m_title.left(cut)+"\n"+str2);


    //ui->label_text->setText(text.size()>35 ? text.left(35)+"..." : text);
}

void RecItem::setPlayCount(quint64 cnt)
{
    qreal t = cnt/10000.0;
    qreal b = cnt%10000;

    if(t>0)
    {
        play_count->setText(QString::number(t,'f',1)+"万");
    }
    else if(t==0)
    play_count->setText(QString::number(cnt));
}

void RecItem::setPlayDanmu(quint64 cnt)
{

    int t = cnt/10000;
    qreal b = cnt%10000;

    if(t>0)
    {
        danmu_count->setText(QString::number(t,'f',1)+"万");
    }
    else if(t==0)
        danmu_count->setText(QString::number(cnt));

}

// 视频时长
void RecItem::setvideoduration(quint64 duration)
{

    video_durtion->setText(getDurtion(duration));
}

// 发布时间
void RecItem::setDurtime(quint64 time)
{
    ui->label_time->setText(getTime(time));
}

void RecItem::setUPName(QString name)
{
    ui->label_upname->setText(name);
}

QString RecItem::getTime(quint64 time)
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

QString RecItem::getDurtion(quint64 durtion)
{
    if(durtion<=0) return "00:00";

    quint8 h = durtion/3600;
    quint8 m = (durtion%3600)/60;
    quint8 s = durtion%60;

    if(h>0)
    {
        return QString("%1:%2:%3").arg(h,2,10,QChar('0')).arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
    }
    else
    {
        return QString("%1:%2").arg(m,2,10,QChar('0')).arg(s,2,10,QChar('0'));
    }
}

void RecItem::initInfo()
{

    VideoInfo info;
    widget = new QWidget(ui->label_pixmap);
    widget->setFixedHeight(30);

    widget->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);

    QHBoxLayout *layout = new QHBoxLayout;
    layout->setContentsMargins(10,5,10,0); // 左上右下
    layout->setSpacing(4);

    {
        play_btn = new QLabel(widget);
        play_btn->setFixedSize(QSize(16,18));
        play_btn->setStyleSheet("QLabel{border:none;background-color:transparent;}");
        play_btn->setPixmap(QPixmap("://images/play-btn.png"));
        play_btn->setScaledContents(true);
        play_btn->setCursor(Qt::PointingHandCursor);  // 将 play_btn（一个 QLabel 控件）的鼠标光标设置为"指向手"的样式
        layout->addWidget(play_btn,0,Qt::AlignLeft);


        play_count = new QLabel(widget);
        play_count->setFixedHeight(16);
        play_count->setCursor(Qt::PointingHandCursor);
        play_count->setStyleSheet("QLabel{border:none;background-color:transparent;color:rgb(255,255,255);font-size:12px;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';}");
        info.play_count = 5201314;
        play_count->setText(QString::number(info.play_count));
        layout->addWidget(play_count,0,Qt::AlignLeft);



        layout->addSpacing(6);



        danmu_btn = new QLabel(widget);
        danmu_btn->setFixedSize(QSize(18,18));
        danmu_btn->setStyleSheet("QLabel{border:none;background-color:transparent;}");
        danmu_btn->setPixmap(QPixmap("://images/G-O.png"));
        danmu_btn->setScaledContents(true);
        danmu_btn->setCursor(Qt::PointingHandCursor);
        layout->addWidget(danmu_btn,0,Qt::AlignLeft);


        danmu_count = new QLabel(widget);
        danmu_count->setFixedHeight(16);
        danmu_count->setCursor(Qt::PointingHandCursor);
        danmu_count->setStyleSheet("QLabel{border:none;background-color:transparent;color:rgb(255,255,255);font-size:12px;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';}");
        info.danmu_count=12345;
        danmu_count->setText(QString::number(info.danmu_count));
        layout->addWidget(danmu_count,0,Qt::AlignLeft);

        layout->addStretch();


        video_durtion = new QLabel(widget);
        video_durtion->setFixedHeight(16);
        video_durtion->setCursor(Qt::PointingHandCursor);
        video_durtion->setStyleSheet("QLabel{border:none;background-color:transparent;color:rgb(255,255,255);font-size:12px;font-style:bold;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';}");
        info.videoDurtion = 123456;
        video_durtion->setText(QString::number(info.videoDurtion));
        layout->addWidget(video_durtion,0,Qt::AlignLeft);


        widget->setLayout(layout);

    }


    QTimer::singleShot(0,[this]()
                       {
        int x = 0;
        int y = ui->label_pixmap->height()-widget->height();

        //widget->move(x,y);
        widget->setGeometry(x,y,ui->label_pixmap->width(),30);
        widget->show();
    });


  //  ui->label_pixmap->installEventFilter(this);

}


void RecItem::updatePixmapDisplay()
{
    if(m_original.isNull()) {
        qDebug() << "updatePixmapDisplay: m_original is null";
        return;
    }

    if(!ui->label_pixmap) {
        qDebug() << "updatePixmapDisplay: label_pixmap is null";
        return;
    }



    m_roundedPixmap = Global::CreateRadiusboorder(m_original,20).scaled(QSize(250,180),Qt::KeepAspectRatio,Qt::SmoothTransformation);

    ui->label_pixmap->setPixmap(m_roundedPixmap);
    ui->label_pixmap->setScaledContents(true);


}


bool RecItem::eventFilter(QObject *w, QEvent *e)
{
    if(w==ui->label_text)
    {
        if(e->type()==QEvent::Enter)
        {
           // qDebug()<<"In RecvIten eventFilter Enter";
            // #6f82da 蓝紫色  #ff69b4 粉红色
            ui->label_text->setStyleSheet("QLabel {color:#ff69b4;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                         "font-weight:550;font-size:10pt;padding-left:0px;padding-top:6px;letter-spacing: 1px;}");
            return true;
        }
        else if(e->type()==QEvent::Leave)
        {
            ui->label_text->setStyleSheet("QLabel {color:white;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                          "font-weight:550;font-size:10pt;padding-left:0px;padding-top:6px;letter-spacing: 1px;}");
            return true;
        }
    }
    else if(w==ui->label_pixmap)
    {
        if(e->type()==QEvent::Enter)
        {

            if(m_animation->state()==QPropertyAnimation::Running)
            {
                return true;
            }

            /*
            特性	       rect()  	  geometry()
            坐标系统	   相对于自身	  相对于父部件
            原点	总是    0, 0)	  在父部件坐标系中的位置
                    */
            QRect startRect = ui->label_pixmap->geometry();
            QRect endRect(startRect.left(),startRect.top()-10,startRect.width(),startRect.height());

            // 设置动画的起始和结束值
            m_animation->setStartValue(startRect);
            m_animation->setEndValue(endRect);
            m_animation->setDirection(QAbstractAnimation::Forward);

             //m_animation->stop();
            // if(!m_roundedPixmap.isNull())
            // {
            //     ui->label_pixmap->setPixmap(m_roundedPixmap);
            //     update();
            // }

             m_animation->start();
            return true;

        }
        else if(e->type()==QEvent::Leave)
        {
            // if(m_animation->state()==QPropertyAnimation::Running)
            // {
            //     return true;
            // }

            // if(!m_roundedPixmap.isNull())
            // {
            //     ui->label_pixmap->setPixmap(m_roundedPixmap);
            //     update();
            // }
            m_animation->setDirection(QAbstractAnimation::Backward);
            m_animation->start();

            return true;

        }
        else if(e->type() == QEvent::Resize)
        {
            // 确保 widget 已创建
            if (widget!=nullptr) {

              //  ui->widget_image->setGeometry(0,0,ui->widget_image->width(),ui->widget_image->width()*0.7);
              //  this->setGeometry(0,0,this->width(),this->height()+)

                int x = 0;
                int y = ui->label_pixmap->height() - widget->height() ;
                //widget->move(x, y);
                widget->setGeometry(x,y,ui->label_pixmap->width(),30);
                // qDebug()<<"IN resize widget"<<" "<<widget->size();
                // qDebug()<<ui->label_pixmap->width()<<" "<<ui->label_pixmap->height();
                return true;
            }
        }
    }
    else if(w == ui->widget_2)
    {
        if(e->type() == QEvent::Enter)
        {
            ui->label_upname->setStyleSheet("QLabel {color:#ff69b4;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                          "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;}");

            ui->label_time->setStyleSheet("QLabel {color:#ff69b4;font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                          "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;padding-right:10px;}");

            ui->label_up->setPixmap(QPixmap("://images/up_select.png"));
            ui->label_pixmap->setScaledContents(true);
            return true;
        }
        else if(e->type()==QEvent::Leave)
        {
            ui->label_upname->setStyleSheet("QLabel {color:rgb(150,150,150);font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                            "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;}");

            ui->label_time->setStyleSheet("QLabel {color:rgb(150,150,150);font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';"
                                          "font-weight:500;font-size:10pt;padding-left:0px;padding-top:6px;padding-right:10px;}");

            ui->label_up->setPixmap(QPixmap("://images/up.png"));
            ui->label_pixmap->setScaledContents(true);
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




/*
基本视频信息
{
    "id": 115508766706823,                    // 视频唯一ID
    "bvid": "BV1z72gByEuQ",                   // B站视频ID（新版）
    "cid": 33797310033,                       // 分集ID
    "goto": "av",                            // 内容类型（av=普通视频）
    "uri": "https://www.bilibili.com/video/BV1z72gByEuQ", // 视频链接
    "title": "户晨风功过几何？",              // 视频标题
    "duration": 468,                          // 视频时长（秒）
    "pubdate": 1762574400                     // 发布时间戳
}

 封面图片信息
{
    "pic": "http://i1.hdslb.com/bfs/archive/770aed12d36ef616c006a7918eb770c4471e913c.jpg",
    "pic_4_3": ""  // 4:3比例封面（空表示没有）
}

UP主信息
{
    "owner": {
        "mid": 3546781006694901,                // UP主ID
        "name": "玉玉__",                       // UP主昵称
        "face": "https://i0.hdslb.com/bfs/face/cc515923daf9a49fba6031c54e09bca8a073935d.jpg" // UP主头像
    }
}


统计数据
{
    "stat": {
        "view": 316719,     // 播放量
        "like": 27718,      // 点赞数
        "danmaku": 953,     // 弹幕数
        "vt": 0             // 未知字段
    }
}

. 其他功能字段
{
    "av_feature": null,           // 视频特征（通常为null）
    "is_followed": 0,             // 是否已关注UP主（0=未关注）
    "rcmd_reason": null,          // 推荐理由（null表示无特殊理由）
    "show_info": 0,               // 展示信息
    "track_id": "",               // 追踪ID（用于推荐算法）
    "room_info": null,            // 直播间信息（非直播视频为null）
    "ogv_info": null,             // OGV信息（正版影片信息）
    "business_info": null,        // 商业信息
    "is_stock": 0,                // 是否股票相关
    "enable_vt": 0,               // 是否启用VT功能
    "vt_display": "",             // VT展示信息
    "dislike_switch": 0,          // 不喜欢按钮开关
    "dislike_switch_pc": 0        // PC端不喜欢按钮开关
}
*/



void RecItem::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);


    ui->label_pixmap->setFixedHeight(ui->label_pixmap->width()*0.60);

    setText(this->m_title);


   // qDebug()<<this->size();
    QWidget::resizeEvent(event);

}



void RecItem::mousePressEvent(QMouseEvent *event)
{

    //qDebug()<<"In RecItem clicked";

    emit recItemClicked(); //发送被点击信号
    emit recItemClicked_2(RecItem::getRow(),RecItem::getCol());

    QWidget::mousePressEvent(event);
}




