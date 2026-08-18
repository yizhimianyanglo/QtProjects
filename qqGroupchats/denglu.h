#ifndef DENGLU_H
#define DENGLU_H

#include "qtoolbutton.h"
#include"widget.h"
#include <QWidget>
#include<QVector>

namespace Ui {
class denglu;
}

class denglu : public QWidget
{
    Q_OBJECT

public:
    explicit denglu(QWidget *parent = nullptr);
    ~denglu();

private:
    Ui::denglu *ui;
     QVector<QToolButton*>vector; //存储用户
    QVector<bool>IsShow;//用于判断当前窗口是否显示

     QVector<Widget*> widgetList; //储存创建的窗口的地址，关闭时方便销毁 防止内存泄露
};

#endif // DENGLU_H
