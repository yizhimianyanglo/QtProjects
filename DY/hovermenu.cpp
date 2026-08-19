#include "hovermenu.h"
#include "qscreen.h"

#include <QEvent>
#include <QTimer>
#include <QMenu>
#include <QGuiApplication>

HoverMenu::HoverMenu(QWidget *parent):QLabel(parent)
{
    //给自己安装过滤器
    installEventFilter(this);

    m_timer = new QTimer(this);
    m_menu =nullptr;

    m_timer = new QTimer(this);
    m_timer->setInterval(300);
    m_timer->setSingleShot(true); //单次计时器
    connect(m_timer,&QTimer::timeout,this,&HoverMenu::showMenu);

}

HoverMenu::~HoverMenu()
{
    if(!m_menu->isEmpty())
    {
        m_menu->deleteLater();
        m_menu = nullptr;
    }
}

bool HoverMenu::eventFilter(QObject *watched, QEvent *event)
{
    if(watched == this && event->type()==QEvent::Enter)
    {
        // 重新启动定时器，确保每次进入都能触发菜单
        // if (m_timer->isActive()) {
        //     m_timer->stop();
        // }

      //  qDebug()<<"In enter lab menu";
        m_timer->start();
        return true;
    }
    else if(watched==this && event->type()==QEvent::Leave)
    {
        m_timer->stop();
        return true;
    }





    return QLabel::eventFilter(watched,event);
}

void HoverMenu::setMenu(QMenu *menu)
{
    m_menu = menu;

    if(!m_menu->isEmpty())
    {
        // 设置菜单样式表
        // 设置菜单样式表
        m_menu->setStyleSheet(
            "QMenu {"
            "   background-color: rgba(43, 43, 43,100);" //color: rgb(43, 43, 43);  #2b2b2b
            "   border: none;"
            "   border-radius: 12px;"
            "   padding: 6px 0px;"
            "   font-family: 'HarmonyOS Sans', 'Microsoft YaHei';"
            "   font-size: 10pt;"
            "   color: white;"
            "}"
            "QMenu::item {"
            "   padding: 8px 24px;"
            "   icon-size: 0px;"
            "   background-color: transparent;"
            "}"

            "QMenu::item:selected {"
            "   background-color: rgba(255,255,255,50);"  //#00a1d6
            "   color: #ff6699;"
            "   border-radius: 8px;"
            "   selection-color: #d44e7d;"
            "}"
            "QMenu::separator {"
            "   height: 1px;"
            "   background: #444444;"
            "   margin: 4px 0px;"
            "}"
            );



         // 自动连接菜单里所有 QAction 的 triggered 信号
        for(auto *action : m_menu->actions())
        {
             connect(action,&QAction::triggered,this,&HoverMenu::onActionTriggered);
        }
    }
}

void HoverMenu::showMenu()
{
  //  QPoint curPos = QCursor::pos();

    if(m_menu)
     {

      // 获取控件在屏幕中的绝对位置（关键：使用全局坐标）
      QPoint topLeft = mapToGlobal(QPoint(0, 0));
      int controlWidth = width();  // 控件宽度
      int menuWidth = m_menu->sizeHint().width();

      // 计算菜单的X坐标（确保不超出屏幕边界）
      int menuX = topLeft.x() + (controlWidth - menuWidth) / 2;
      // 修正：确保菜单左边缘不超出屏幕左边
      menuX = qMax(0, menuX);
      // 修正：确保菜单右边缘不超出屏幕右边（可选但推荐）
      int screenWidth = QGuiApplication::primaryScreen()->geometry().width();
      menuX = qMin(menuX, screenWidth - menuWidth);

      // Y坐标计算保持不变（在控件正上方）
      int menuY = topLeft.y() - m_menu->sizeHint().height() - 5;

    //  m_menuIsVisible = true;
      // 执行菜单弹出
      m_menu->exec(QPoint(menuX, menuY));
      // exec() 返回后，菜单已关闭
     // m_menuIsVisible = false;
      }

}

void HoverMenu::onActionTriggered()
{
    QAction *action = static_cast<QAction*>(sender());
    if(!action) return;

    // 从 "1.5x" 提取数字
    QString text =  action->text();

    if(text.right(1)=="x")
    {

         m_menu->setFixedWidth(80); // 可选：固定宽度
        qreal sped = text.left(text.size()-1).toDouble();
        emit menuActionTriggered(sped);

    }
    else
    {
         m_menu->setFixedWidth(100); // 可选：固定宽度
        if(text=="单集循环")
            emit menuActionTriggeredModel(CurrentItemInLoop);
        else
            emit menuActionTriggeredModel(Loop);

    }

     this->setText(text);
}
