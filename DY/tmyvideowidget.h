#ifndef TMYVIDEOWIDGET_H
#define TMYVIDEOWIDGET_H

#include <QVideoWidget>
#include <QWidget>

class TMyVideoWidget : public QVideoWidget
{
    Q_OBJECT
public:
    TMyVideoWidget(QWidget *parent=nullptr);


signals:
    void togglePlayPause(); // 鼠标左键单击
    void playerPre(); // 上一个
    void playerNex(); //下一个


    // QWidget interface
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override; // 滚轮事件
    void keyPressEvent(QKeyEvent *event) override; // 按键暂停、全局、上一个、下一个


};




#endif // TMYVIDEOWIDGET_H
