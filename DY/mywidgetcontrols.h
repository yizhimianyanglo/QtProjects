#ifndef MYWIDGETCONTROLS_H
#define MYWIDGETCONTROLS_H


#include <QWidget>

#include "hovermenu.h"

class QSlider;
class QToolButton;
class QLabel;

class MyWidgetControls : public QWidget
{
    Q_OBJECT
public:
    explicit MyWidgetControls(QWidget *parent = nullptr);

    void initControls(); // 初始化控制条控件
    void initControls_signals();//初始化 管理控件的信号

    QWidget *getVideoSlider();
    QSlider * getSlider() const {return m_slider;} //获取单个滑动条





    void iniSpeedMenu(HoverMenu& lab); //初始化倍速
    void iniPlayerMode(HoverMenu & lab);//初始化播放模式

    // 获取各个控件的公共接口
    QSlider* getProgressBar() const { return m_progressBar; }
    QToolButton* getPlayPauseButton() const { return m_btnStPause; }
    QToolButton* getFullScreenButton() const { return m_btnFull; }
    QLabel* getProgressLabel() const { return m_labProgress; }
    QWidget* getControlsWidget() const { return m_widgetControls; }
    HoverMenu* getLabSpeed()const {return m_labSpeed;}
    HoverMenu* getLabPlayerMode()const {return m_labPlayerMode;}



signals:
    void togglePlayPause();
    void toggleFullScreen();

    void menuActionTriggered(qreal speed); // 选中倍速时发出信号
    void menuActionTriggeredModel(PlaybackMode playbackMode);//选择播放模式

    void CurrSliderValue(quint64 currPos);



private:
    int m_w = 0;

    // 控件成员变量
    QWidget *m_widgetControls;
    QSlider *m_progressBar;
    QToolButton *m_btnStPause;
    QLabel  *m_labProgress;
    HoverMenu  *m_labPlayerMode;
    HoverMenu  *m_labSpeed;
    QToolButton *m_btnFull;



     QWidget *widget_Slider = nullptr;
     QSlider *m_slider = nullptr;


};

#endif // MYWIDGETCONTROLS_H
