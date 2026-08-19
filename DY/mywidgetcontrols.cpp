#include "mywidgetcontrols.h"

#include <QHBoxLayout>
#include <QMenu>
#include <QMutex>
#include <QSlider>
#include <QToolButton>

MyWidgetControls::MyWidgetControls(QWidget *parent)
    : QWidget{parent}

{
    initControls();
}


// 这个函数 只负责创建 管理容器 。 信号槽之类的到时候看怎么改
void MyWidgetControls::initControls()
{
    // 创建控制条容器 - 关键：设置为独立窗口以确保在视频渲染表面之上
    m_widgetControls = new QWidget(this);

    m_widgetControls->setContentsMargins(0,0,0,10);

    // 设置窗口标志：
    // Qt::Tool - 将窗口设置为工具窗口，通常不会在任务栏显示，并且有较小的标题栏（如果显示的话）
    // Qt::FramelessWindowHint - 无边框窗口，去掉窗口的标题栏和边框
    // Qt::WindowStaysOnTopHint - 窗口始终置顶，确保它显示在其他窗口之上
    m_widgetControls->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);//
    m_widgetControls->setAttribute(Qt::WA_TranslucentBackground);// 设置窗口属性为透明背景，这样只有控件的内容会被绘制，背景透明可以看到后面的内容
    m_widgetControls->setAttribute(Qt::WA_ShowWithoutActivating);// 设置窗口属性为显示时不激活，即显示这个窗口时不会让窗口获得焦点，不会打断用户当前的操作



    // 设置窗口属性为不透明于鼠标事件，即这个窗口可以接收鼠标事件，不会将鼠标事件传递给下面的窗口
    // 注意：如果设置为true，则鼠标事件会穿透，这里设置为false表示控件可以接收鼠标事件
    m_widgetControls->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    m_widgetControls->installEventFilter(this);
    m_widgetControls->setMouseTracking(true);

    // // 确保父控件存在
    // if (!ui->widget_left) {
    //     qDebug() << "ERROR: widget_left is null!";
    //     return;
    // }


    m_widgetControls->setObjectName("widget_Controls");
    m_widgetControls->setFixedHeight(40);
    m_widgetControls->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    // 创建控制条的垂直布局
    QVBoxLayout *controlsLayout = new QVBoxLayout(m_widgetControls);
    controlsLayout->setSpacing(0);
    controlsLayout->setContentsMargins(10, 2, 10, 15);

    // 创建进度条 - 仿哔哩哔哩样式
    m_progressBar = new QSlider(m_widgetControls);
    m_progressBar->setObjectName("ProgressBar");
    m_progressBar->setOrientation(Qt::Horizontal);
//     m_progressBar->setStyleSheet(R"(
//     QSlider {
//         height: 20px;
//         background: transparent;
//         padding-top: 8px;
//         padding-bottom: 8px;
//     }
//     QSlider::groove:horizontal {
//         height: 4px;
//         background: rgba(255, 255, 255, 0.3);
//         border-radius: 2px;
//     }
//     QSlider::groove:horizontal:hover {
//         height: 6px;
//         background: rgba(255, 255, 255, 0.4);
//         border-radius: 3px;
//     }
//     QSlider::handle:horizontal {
//         width: 10px;
//         height: 10px;
//         margin: -5px 0;  /* 调整为滑块高度的一半的负数 */
//         background: #ff6699;
//         border: 2px solid #ffffff;
//         border-radius: 5px;  /* 高度/2 确保完美圆形 */
//     }
//     QSlider::handle:horizontal:hover {
//         width: 14px;
//         height: 14px;
//         margin: -7px 0;  /* 调整为滑块高度的一半的负数 */
//         background: #ff80b3;  /* 鼠标进入颜色变为 #ff80b3 */
//         border: 2px solid #ffffff;
//         border-radius: 7px;  /* 高度/2 确保完美圆形 */
//     }
//     QSlider::handle:horizontal:pressed {
//         width: 16px;
//         height: 16px;
//         margin: -8px 0;  /* 调整为滑块高度的一半的负数 */
//         background: #ff4d94;
//         border: 3px solid #ffffff;
//         border-radius: 8px;  /* 高度/2 确保完美圆形 */
//     }
//     QSlider::sub-page:horizontal {
//         background: #ff6699;
//         border-radius: 2px;
//     }
//     QSlider::sub-page:horizontal:hover {
//         background: #ff80b3;  /* 与滑块悬停颜色保持一致 */
//         border-radius: 3px;
//     }
//     QSlider::add-page:horizontal {
//         background: rgba(255, 255, 255, 0.3);
//         border-radius: 2px;
//     }
//     QSlider::add-page:horizontal:hover {
//         background: rgba(255, 255, 255, 0.4);
//         border-radius: 3px;
//     }
// )");
    m_progressBar->setStyleSheet(R"(
QSlider {
    height: 20px;
    background: transparent;
    padding-top: 8px;
    padding-bottom: 8px;
}

/* 滑槽 */
QSlider::groove:horizontal {
    height: 4px;
    background: rgba(255, 255, 255, 0.3);
    border-radius: 2px;
}

/* 滑槽悬停 */
QSlider::groove:horizontal:hover {
    height: 6px;
    background: rgba(255, 255, 255, 0.4);
    border-radius: 3px;
}

/* ===== 默认隐藏滑块 ===== */
QSlider::handle:horizontal {
    width: 10px;
    height: 10px;
    margin: -4px 0;              /* (10 - 4) / 2 */
    background: #ff6699;
    border: none;
    border-radius: 5px;
    opacity: 0;                 /* 默认透明，滑块不可见 */
}

/* 悬停时显示滑块 */
QSlider::handle:horizontal:hover {
    width: 14px;
    height: 14px;
    margin: -5px 0;              /* (14 - 4) / 2 */
    background: #ff80b3;
    border: none;
    border-radius: 7px;
    opacity: 1;                  /* 悬停时滑块可见 */
}

/* 按下时显示滑块 */
QSlider::handle:horizontal:pressed {
    width: 16px;
    height: 16px;
    margin: -6px 0;              /* (16 - 4) / 2 */
    background: #ff4d94;
    border: none;
    border-radius: 8px;
    opacity: 1;                  /* 按下时滑块可见 */
}

/* 已滑过部分 */
QSlider::sub-page:horizontal {
    background: #ff6699;
    border-radius: 2px;
}

/* 已滑过部分悬停时 */
QSlider::sub-page:horizontal:hover {
    background: #ff80b3;
    border-radius: 3px;
}

/* 未滑过部分 */
QSlider::add-page:horizontal {
    background: rgba(255, 255, 255, 0.3);
    border-radius: 2px;
}

/* 未滑过部分悬停时 */
QSlider::add-page:horizontal:hover {
    background: rgba(255, 255, 255, 0.4);
    border-radius: 3px;
}
)");


    controlsLayout->addWidget(m_progressBar);

    // 创建控制按钮容器
    QWidget *buttonContainer = new QWidget(m_widgetControls);
    buttonContainer->setObjectName("buttonContainer");
    buttonContainer->setFixedHeight(40);
    buttonContainer->setContentsMargins(0,0,0,10);
    buttonContainer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    // 创建水平布局用于按钮
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setSpacing(10);
    buttonLayout->setContentsMargins(0, 0, 0, 0);

    // 创建播放/暂停按钮
    m_btnStPause = new QToolButton(buttonContainer);
    m_btnStPause->setObjectName("TBtnStPause");
    m_btnStPause->setFixedSize(QSize(30, 30));
    m_btnStPause->setAutoRaise(true);
    m_btnStPause->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/pause.png"));
    buttonLayout->addWidget(m_btnStPause, 0, Qt::AlignLeft);





    // 创建进度标签
    m_labProgress = new QLabel (buttonContainer);
    m_labProgress->setObjectName("labProgress");
    m_labProgress->setMinimumSize(QSize(80, 0));
    m_labProgress->setText("进度");

    buttonLayout->addWidget(m_labProgress, 0, Qt::AlignLeft);

    // 添加弹簧
    QSpacerItem *horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    buttonLayout->addItem(horizontalSpacer);

    // 创建播放模式标签
    m_labPlayerMode = new HoverMenu (buttonContainer);
    m_labPlayerMode->setObjectName("labPlayerMode");
    m_labPlayerMode->setMinimumSize(QSize(70, 0));
    m_labPlayerMode->setText("单集播放");
    iniPlayerMode(*m_labPlayerMode);
    m_labPlayerMode->raise();
    buttonLayout->addWidget(m_labPlayerMode, 0, Qt::AlignLeft);

    // 创建倍速标签
    m_labSpeed = new HoverMenu (buttonContainer);
    m_labSpeed->setObjectName("labSpeed");
    m_labSpeed->setMinimumSize(QSize(50, 0));
    m_labSpeed->setText("倍速");
    m_labSpeed->raise();
    iniSpeedMenu(*m_labSpeed);
    buttonLayout->addWidget(m_labSpeed, 0, Qt::AlignLeft);

    // 创建全屏按钮
    m_btnFull = new QToolButton(buttonContainer);
    m_btnFull->setObjectName("TBtnFull");
    m_btnFull->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/quanPing.png"));
    m_btnFull->setFixedSize(QSize(30,30));
    m_btnFull->setIconSize(QSize(22 ,22));
    m_btnFull->setAutoRaise(true);
    buttonLayout->addWidget(m_btnFull, 0, Qt::AlignLeft);



    // 将按钮容器添加到控制布局
    controlsLayout->addWidget(buttonContainer);


    m_widgetControls->setStyleSheet("QWidget{background-color:transparent; border:none;}"
                                    "#TBtnFull{background-color:rgba(200,200,200,10); border-radius:11px;}"
                                    "#TBtnFull:hover{background-color:rgba(200,200,200,100);border-radius:11px;}"
                                    "#TBtnStPause{background-color:rgba(200,200,200,10); border-radius:15px;}"
                                    "#TBtnStPause:hover{background-color:rgba(200,200,200,100);border-radius:15px;}"
                                    "QLabel{background-color:rgba(255,255,255,3); font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Helvetica Neue', Helvetica, Arial, sans-serif;"
                                    "font-weight:600;font-size:10pt;color:white;}"
                                    "QLabel:hover{color:#ff80b3;}"
                                    );





}

void MyWidgetControls::initControls_signals()
{

    // // 暂停、播放 信号
    // connect(m_btnStPause,&QToolButton::clicked,this,&MyWidgetControls::togglePlayPause);


    // //全局信号
    // connect(m_btnFull,&QToolButton::clicked,this,&MyWidgetControls::toggleFullScreen);


    // //滑动条
    // connect(m_progressBar,&QSlider::sliderReleased,this,[=]()
    //         {
    //     emit CurrSliderValue(m_progressBar->value());
    // });


}


QWidget *MyWidgetControls::getVideoSlider()
{

    if(widget_Slider == nullptr)
     widget_Slider = new QWidget();
    widget_Slider->setObjectName("widget_Slider");

     widget_Slider->setWindowFlags(Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
     widget_Slider->setAttribute(Qt::WA_ShowWithoutActivating);// 设置窗口属性为显示时不激活，即显示这个窗口时不会让窗口获得焦点，不会打断用户当前的操作
     widget_Slider->setAttribute(Qt::WA_TranslucentBackground);

     widget_Slider->setStyleSheet("QWidget{background-color:rgba(200,200,200,200); border:none;}");


    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(6,0,6,0);

    QSlider *slider = new QSlider(widget_Slider);
    slider->setOrientation(Qt::Horizontal);
    slider->setObjectName("OneSlider");


//     slider->setStyleSheet(R"(
// QSlider {
//     background: transparent;
//     padding-top: 12px;
//     padding-bottom: 12px;
// }

// /* 滑槽 */
// QSlider::groove:horizontal {
//     height: 2px;
//     background: rgba(255, 255, 255, 0.25);
//     border-radius: 1px;
// }

// /* 已滑过部分 */
// QSlider::sub-page:horizontal {
//     background: #ff6699;
//     border-radius: 1px;
// }

// /* 未滑过部分 */
// QSlider::add-page:horizontal {
//     background: rgba(255, 255, 255, 0.25);
//     border-radius: 1px;
// }

// /* ===== 更小的圆形滑块 ===== */
// QSlider::handle:horizontal {
//     width: 8px;
//     height: 8px;
//     margin: -3px 0;      /* (8 - 2) / 2 */
//     background: #ff6699;
//     border: none;
//     border-radius: 4px;
// }

// QSlider::handle:horizontal:hover {
//     background: #ff80b3;
// }

// QSlider::handle:horizontal:pressed {
//     background: #ff4d94;
// }
// )");

    slider->setStyleSheet(R"(
QSlider {
    background: transparent;
    padding-top: 12px;
    padding-bottom: 12px;
}

/* 滑槽 */
QSlider::groove:horizontal {
    height: 3px;
    background: rgba(255, 255, 255, 0.25);
    border-radius: 1px;
}

/* 已滑过部分 */
QSlider::sub-page:horizontal {
    background: #ff6699;
    border-radius: 1px;
}

/* 未滑过部分 */
QSlider::add-page:horizontal {
    background: rgba(255, 255, 255, 0.25);
    border-radius: 1px;
}

/* 移除滑块样式 */
QSlider::handle:horizontal {
    width: 0px;   /* 通过设置为 0 移除滑块 */
    height: 0px;
    background: transparent; /* 确保滑块透明 */
    border: none;
}
)");





    layout->addStretch();
    layout->addWidget(slider);
    widget_Slider->setLayout(layout);
    widget_Slider->setContentsMargins(0,0,0,0);

    m_slider = slider;


    return widget_Slider;
}

void MyWidgetControls::iniSpeedMenu(HoverMenu &lab)
{
    QMenu * menu_speed = new QMenu(this);

    QAction *ac0_75 = new QAction("0.75x",menu_speed);
    QAction *ac1_0 = new QAction("1.0x",menu_speed);
    QAction *ac1_25 = new QAction("1.25x",menu_speed);
    QAction *ac1_5 = new QAction("1.5x",menu_speed);
    QAction *ac1_75 = new QAction("1.75x",menu_speed);
    QAction *ac2_0 = new QAction("2.0x",menu_speed);
    QAction *ac3_0 = new QAction("3.0x",menu_speed);

    menu_speed->addAction(ac0_75);
    menu_speed->addAction(ac1_0);
    menu_speed->addAction(ac1_25);
    menu_speed->addAction(ac1_5);
    menu_speed->addAction(ac1_75);
    menu_speed->addAction(ac2_0);
    menu_speed->addAction(ac3_0);


    lab.setMenu(menu_speed);



    //connect(&lab,&HoverMenu::menuActionTriggered,this,&MyWidgetControls::menuActionTriggered);

}

void MyWidgetControls::iniPlayerMode(HoverMenu &lab)
{
    QMenu *m_playerMode = new QMenu(this);

    QAction *actionDanji = new QAction("单集循环",this);
    QAction *actionList = new QAction("列表循环",this);
    m_playerMode->addAction(actionDanji);
    m_playerMode->addAction(actionList);

    lab.setMenu(m_playerMode);



    // 改变播放模式
   /// connect(&lab,&HoverMenu::menuActionTriggeredModel,this,&MyWidgetControls::menuActionTriggeredModel);
}
