#ifndef WIDGET_H
#define WIDGET_H

//#include "my_woring.h"
#include "qlineedit.h"
#include <QWidget>
#include<QtSerialPort/QSerialPort>
#include <QCheckBox>
#include<QDateTime>
#include <QPushButton>
#include<QLineEdit>
#include"mythraed.h"


class My_Woring;  // 前向声明 解决循环依赖问题 当两个类互相引用时 直接互相包含头文件会导致循环依赖。前向声明可以打破这种循环。
// /减少编译依赖 前向声明只需知道类名存在即可，不需要知道类的完整定义

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE


class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

    QList<QPushButton *> button; //定义一个QList 存储 按钮 1 2 3 4 5 6 7 8 9
    QList<QLineEdit*>lineEdits;
    QList<QCheckBox*>checkBoxs;
    Ui::Widget *ui;

private slots:
    void on_pushButton_SerialOpenClose_clicked();

    void on_pushButton_Send_clicked();

    void on_pushButton_RevClear_clicked();


    void on_checkBox_CurrentDataTime_clicked(bool checked);

    void on_checkBox_TimeOutSend_clicked(bool checked);

    void on_pushButton_SaveRev_clicked();

    void on_command_button_clicked();

protected:

private:
//Ui::Widget *ui;
    QSerialPort *serialPort;

    bool serialStatus; //判断串口是否被打开
    QString backs;


    QTimer *currTimer;
    QTimer *Timelysend;//定时发送

    MyThraed *my_thread;
    QThread *t1;

    int index=1;

signals:
    void starting();
    void stoping();
};
#endif // WIDGET_H
