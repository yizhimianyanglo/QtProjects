#ifndef MYCOMBOBOX_H
#define MYCOMBOBOX_H

#include <QComboBox>
#include <QWidget>

class MyComboBox : public QComboBox
{
    Q_OBJECT
public:
    MyComboBox(QWidget *parent);

protected:
    void mousePressEvent(QMouseEvent *event) override;//去检测鼠标按下事件

signals:
    void refresh();
};

#endif // MYCOMBOBOX_H
