#ifndef HOVERMENU_H
#define HOVERMENU_H

#include <QLabel>
#include <QWidget>

// 视频播放模式 ，
enum PlaybackMode
{
    CurrentItemOnce=0,      // 只播放当前项目一次
    CurrentItemInLoop,    // 循环播放当前项目
    Sequential,           // 顺序播放，播放到末尾停止
    Loop,                 // 循环播放整个列表
    Random                // 随机播放
};

class QMenu;

class HoverMenu : public QLabel
{
    Q_OBJECT
public:
    HoverMenu(QWidget *parent=nullptr);
    ~HoverMenu() override ;
    // QObject interface

    bool eventFilter(QObject *watched, QEvent *event) override;

public:
    void setMenu(QMenu *menu);
    void showMenu();
     void onActionTriggered();

signals:
    void menuActionTriggered(qreal speed); // 选中倍速时发出信号
    void menuActionTriggeredModel(PlaybackMode playbackMode);

private:
    QMenu *m_menu;
    QTimer *m_timer;

    bool m_menuIsVisible = false;
};



#endif // HOVERMENU_H
