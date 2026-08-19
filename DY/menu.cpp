#include "menu.h"


#include <QToolButton>
#include <QHBoxLayout>


Menu::Menu(QWidget *parent)
    : QWidget{parent}
{

}

Menu::~Menu()
{

}

void Menu::initMenu()
{

}

QWidget *Menu::getWidgetMenu()
{
    QWidget* Widget_Menu = new QWidget();
    Widget_Menu->setFixedHeight(30);
    Widget_Menu->setContentsMargins(0,5,0,5);//left top right bottom


    QHBoxLayout *layout = new QHBoxLayout(Widget_Menu);
    layout->setContentsMargins(0,0,0,0);

    QToolButton* TBtnMin = new QToolButton;
    QToolButton* TBtnMax = new QToolButton;
    QToolButton* TBtnClose = new QToolButton;

    TBtnMin->setMinimumSize(15,15);
    TBtnMin->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/zuixiaohua.png"));
    TBtnMin->setIconSize(QSize(20,20));
    TBtnMin->setAutoRaise(true);

    TBtnMax->setMinimumSize(20,20);
    TBtnMax->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/Big.png"));
    TBtnMax->setIconSize(QSize(12,12));
    TBtnMax->setAutoRaise(true);

    TBtnClose->setMinimumSize(20,20);
    TBtnClose->setIcon(QIcon(":/C:/Users/22700/Desktop/DY/guanbi.png"));
    TBtnClose->setIconSize(QSize(15,15));
    TBtnClose->setAutoRaise(true);

    layout->addStretch();
    layout->addWidget(TBtnMin);
    layout->addSpacing(10);
    layout->addWidget(TBtnMax);
    layout->addSpacing(10);
    layout->addWidget(TBtnClose);
    layout->addSpacing(10);



    Widget_Menu->setLayout(layout);


    Widget_Menu->setStyleSheet(R"(
            QToolButton{
                background-color:transparent;
                border:none;
            }
            QToolButton:hover{
                background-color:rgba(200,200,200,100);
                border:none;
                border-radius:6px;
            }
)");

    return Widget_Menu;
}
