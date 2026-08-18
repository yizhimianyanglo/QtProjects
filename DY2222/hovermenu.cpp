#include "hovermenu.h"

#include <QEvent>
#include <QTimer>
#include <QMenu>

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

bool HoverMenu::eventFilter(QObject *watched, QEvent *event)
{
    if(watched == this && event->type()==QEvent::Enter)
    {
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
        // 设置菜单样式表 👇
        m_menu->setStyleSheet(
            "QMenu {"
            "   background-color: #222222;"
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
            "   background-color: #00a1d6;"
            "   color: white;"
            "   border-radius: 8px;"
            "   selection-color: white;"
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
      // QPoint pos(QCursor::pos().x()-30,QCursor::pos().y()-190);
      // m_menu->setFixedWidth(80);
      // m_menu->exec(pos);

        // 获取控件全局坐标（左上角）  获取控件左上角在屏幕坐标系中的位置
        QPoint topLeft = mapToGlobal(QPoint(0, 0));

        // 计算菜单弹出位置：在控件正上方，水平居中
        quint32 menuWidth = m_menu->sizeHint().width(); // 或 setFixedWidth(80) 后直接用 80
        QPoint menuPos(
            topLeft.x() + (width() - menuWidth) / 2, // 水平居中
            topLeft.y() - m_menu->sizeHint().height() - 5 // 在控件上方，留 5px 间距
            );

        m_menu->exec(menuPos);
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
