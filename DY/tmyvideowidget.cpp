#include "tmyvideowidget.h"

#include <QMouseEvent>
#include <QWheelEvent>
#include <QKeyEvent>


TMyVideoWidget::TMyVideoWidget(QWidget *parent):QVideoWidget(parent)
{

        //QVideoWidget（以及你继承的 TMyVideoWidget）默认是不接受焦点的，所以你按键盘它根本收不到事件

    //不管全屏还是全屏后，重新获取焦点
    connect(this,&QVideoWidget::fullScreenChanged,this,[=]()
            {
        this->setFocus();//手动获取焦点
    });

      //  this->setStyleSheet("QVideoWidget {border-radius:20px;}");




}

void TMyVideoWidget::mousePressEvent(QMouseEvent *event)
{
    if(event->button()==Qt::LeftButton)
    {
        emit togglePlayPause();
    }

    QVideoWidget::mousePressEvent(event);
}

// 滚轮事件 ， 上一个、下一个
void TMyVideoWidget::wheelEvent(QWheelEvent *event)
{
    QPoint numPixels = event->pixelDelta();   // 高精度设备（如触控板）
    QPoint numDegrees = event->angleDelta();  // 传统鼠标滚轮

    int delta = 0;

    if (!numPixels.isNull())
    {
        delta = numPixels.y();
    } else if (!numDegrees.isNull())
    {
        delta = numDegrees.y() / 8; // 通常每“度”是8个单位
    }

    if (delta > 0)
    {
        // 向上
        emit playerPre();
    }
    else if (delta < 0)
    {
        // 向下
        emit playerNex();
    }

    QVideoWidget::wheelEvent(event);

}

void TMyVideoWidget::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Escape && isFullScreen()) // 如果按键Esc 并且全屏 退出全屏
    {
        //qDebug()<<"键盘事件 全屏";
        setFullScreen(false); // 退出全屏
    }
    else if(event->key() == Qt::Key_Up)
    {
       // qDebug()<<"键盘事件 pre";
        emit playerPre();
    }
    else if(event->key() == Qt::Key_Down)
    {
        //qDebug()<<"键盘事件 nex";
         emit playerNex();
    }
    else if(event->key() == Qt::Key_Space)
    {
       // qDebug()<<"键盘事件：暂停、播放";
        emit togglePlayPause();
    }

    QVideoWidget::keyPressEvent(event);
}





