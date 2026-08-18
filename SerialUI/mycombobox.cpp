#include "mycombobox.h"
#include<QMouseEvent>


MyComboBox::MyComboBox(QWidget *parent):QComboBox(parent)
{

}

void MyComboBox::mousePressEvent(QMouseEvent *event)
{
    // 发出一个信号
    if(event->button() == Qt::LeftButton){
    emit refresh();
    }
    else
    {
        QComboBox::mousePressEvent(event);
    }

}
