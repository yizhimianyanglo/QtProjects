#include "global.h"

#include <QString>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <QDebug>

#include <QMediaPlayer>
#include <QTimer>
#include <QVideoFrame>
#include <QVideoSink>
#include <QDir>
#include <qpainter.h>



bool Global::is_connectToHost = false;
quint32 Global::acc =0;
QString Global::pwd = "";
quint32 Global::targetAcc = 123456;
quint32 Global::msgFromacc;
QString Global::TXPath= "";
QString Global::userPath ="";
QString Global::nick= "一只眠羊咯";


Global::Global(QWidget *parent):QWidget(parent)
{
    m_player = new QMediaPlayer(this);
    sink = new QVideoSink(this); //接收器

    m_player->setVideoSink(sink);

    // 连接帧变化信号
    connect(sink,&QVideoSink::videoFrameChanged,this,[this](const QVideoFrame &frame)
            {
                if(!frame.isValid()) //判断是否有效
                    return;


                QImage image = frame.toImage();
                if(image.isNull()) return;

                emit firstFrameCaptured(image);

                m_player->stop();
            });
}

QPixmap Global::CreateHeadShot(QString pixPath)
{
    QPixmap src(pixPath);
    if(src.isNull())
    {
        qDebug()<<"in src is null";
        return QPixmap();
    }
    QPixmap pix(src.width(), src.height());

    //设置图片透明
    pix.fill(Qt::transparent);

    QPainter painter(&pix);
    //设置图片边缘抗锯齿，指示引擎应使用平滑像素图变换算法绘制图片
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    QPainterPath path;
    //设置圆形半径，取图片较小边长作为裁切半径
    int radius = src.width() > src.height() ? src.height() / 2 : src.width() / 2;
    //绘制裁切区域的大小
    path.addEllipse(src.rect().center(), radius, radius);
    //设置裁切区域
    painter.setClipPath(path);
    //把源图片的内容绘制到创建的pixmap上，非裁切区域内容不显示
    painter.drawPixmap(pix.rect(), src);

    return pix;
}

QPixmap Global::CreateHeadShot2(QPixmap pixmap)
{
    QPixmap src(pixmap);
    if (src.isNull()) return QPixmap(); // 防止图片加载失败

    int radius = src.width() > src.height() ? src.height() / 2 : src.width() / 2;
    // 优化: 仅当需要时创建圆角
    if (pixmap.size().width() < radius * 2 || pixmap.size().height() < radius * 2) {
        // 如果图片太小，直接返回原始图片
        return pixmap;
    }

    QPixmap pix(src.size());
    if (pix.isNull()) {
        qDebug() << "创建目标pixmap失败";
        return QPixmap();
    }

    pix.fill(Qt::transparent); // 透明背景

    QPainter painter(&pix);
    if (!painter.isActive()) {
        qDebug() << "QPainter初始化失败";
        return QPixmap();
    }

    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing );

    // 创建圆角路径
    QPainterPath path;
    path.addRoundedRect(pix.rect(), radius, radius); // 圆角半径 10

    // 设置裁剪路径，后续绘制只在圆角区域内生效
    painter.setClipPath(path);

    // 绘制原图（超出圆角区域的部分会被裁剪掉）
    painter.drawPixmap(pix.rect(), src);

    //  painter.end(); // 可选，但推荐显式结束绘制

    return pix;
}

//创建圆角图片
QPixmap Global::CreateRadiusborder(QString pixPath,int radius)
{

        QPixmap src(pixPath);
        if (src.isNull()) return QPixmap(); // 防止图片加载失败

        QPixmap pix(src.size());
        pix.fill(Qt::transparent); // 透明背景

        QPainter painter(&pix);
        painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

        // 创建圆角路径
        QPainterPath path;
        path.addRoundedRect(pix.rect(), radius, radius); // 圆角半径 10

        // 设置裁剪路径，后续绘制只在圆角区域内生效
        painter.setClipPath(path);

        // 绘制原图（超出圆角区域的部分会被裁剪掉）
        painter.drawPixmap(pix.rect(), src);

      //  painter.end(); // 可选，但推荐显式结束绘制

        return pix;

}

QPixmap Global::CreateRadiusboorder(QPixmap pixmap, int radius)
{

    QPixmap src(pixmap);
    if (src.isNull()) return QPixmap(); // 防止图片加载失败

    // 优化: 仅当需要时创建圆角
    if (pixmap.size().width() < radius * 2 || pixmap.size().height() < radius * 2) {
        // 如果图片太小，直接返回原始图片
        return pixmap;
    }

    QPixmap pix(src.size());
    if (pix.isNull()) {
        qDebug() << "创建目标pixmap失败";
        return QPixmap();
    }
    
    pix.fill(Qt::transparent); // 透明背景

    QPainter painter(&pix);
    if (!painter.isActive()) {
        qDebug() << "QPainter初始化失败";
        return QPixmap();
    }
    
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing );

    // 创建圆角路径
    QPainterPath path;
    path.addRoundedRect(pix.rect(), radius, radius); // 圆角半径 10

    // 设置裁剪路径，后续绘制只在圆角区域内生效
    painter.setClipPath(path);

    // 绘制原图（超出圆角区域的部分会被裁剪掉）
    painter.drawPixmap(pix.rect(), src);

    //  painter.end(); // 可选，但推荐显式结束绘制

    return pix;


}

QPixmap Global::CreateCreateRadiusboorder(QPixmap &pixmap, int w, int h, int radius)
{
    QPixmap src(pixmap);
    if (src.isNull() || w <= 0 || h <= 0 || radius < 0) {
        return QPixmap();  // 返回空QPixmap
    }



    QPixmap pix(QSize(w,h));
    pix.fill(Qt::transparent);
    QPainter painter(&pix);


   //  //将原图片压缩一下
   src =  src.scaled(
        pix.size(),
        Qt::KeepAspectRatioByExpanding,
        Qt::SmoothTransformation
        );



    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);


       // 创建圆角路径
    QPainterPath path;
    path.addRoundedRect(pix.rect(),radius,radius);

    painter.setClipPath(path);


    // 绘制并缩放原图
    painter.drawPixmap(pix.rect(),src,src.rect()); //目标矩形（在哪里画） 源 QPixmap（画什么） 源矩形（画源图片的哪一部分）

    return pix;


}



void Global::iniFrameCp()
{


}

void Global::captureFirstFrame(const QString &videoPath)
{
    if(videoPath.isNull()) return;


    if(m_player->isPlaying()) m_player->stop();

    //设置新的视频源
    m_player->setSource(QUrl::fromLocalFile(videoPath));


    // 开始播放以触发帧捕获
    m_player->play();

    // 设置超时保护（3秒）
    QTimer::singleShot(3000, this, [this]() {
        if (m_player->playbackState() != QMediaPlayer::StoppedState) {
            qDebug() << "Capture timeout for:" << m_player->source().toString();
            m_player->stop();
        }
    });
}

QPixmap Global::getPixmap(const QImage &image, int width, int height)
{
    if (image.isNull()) {
        return QPixmap();
    }

    // Qt::KeepAspectRatio保持长宽比例  SmoothTransformation
    // QPixmap pix = QPixmap::fromImage(image);

    return QPixmap::fromImage(image.scaled(width, height,Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
}

void Global::setAcc(QString path)
{
   // path = (QApplication::applicationDirPath()+"/userdata/");

    createWorkPath(path); //创建userdata

    userPath = path;
}

void Global::createWorkPath(QString path)
{
    QDir dir;
    if(!dir.exists(path)) //如果不存在userdata文件夹 则创建
    {
        if(!dir.mkdir(path))
        {
            qDebug()<<"创建文件夹失败。Global::createWorkPath(QString path)";
            return;
        }
    }
}





