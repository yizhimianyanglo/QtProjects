#ifndef WIDGET_H
#define WIDGET_H

#include<QtSerialPort/QSerialPort>
#include <QTimer>
#include <QWidget>
#include<QPushButton>
#include <QLineEdit>
#include <QCheckBox>
#include"customthread.h"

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

private slots:
    //
    void on_btncloseOrOpenSerial_clicked();
    //发送槽函数
    void on_btnSendContext_clicked();
    //接收槽函数
    void on_serialData_rechedToRead();
    //发送是否带时间
    void on_checkBSendInTime_clicked(bool checked);
    //清空接收区
    void on_btnrevClear_clicked();
    //保存接收记录到文件
    void on_btnrevSave_clicked();


    //是否16进制显示
    void on_checkBHexDisplay_clicked(bool checked);

    void on_btnHideTable_clicked(bool checked);

    void on_btnHideHistory_clicked(bool checked);

    void refreshSerialName();//刷新串口信息槽函数

  void on_command_button_clicked();

    void on_checkBox_send_clicked(bool checked);

  void buttons_handler();

    void on_btnInit_clicked();

  void on_btnSave_clicked();

    void on_btnLoad_clicked();

private:
    Ui::Widget *ui;
    QSerialPort *serialPort;

    int writeCntToal;
    int readCntTotal;
    QString sendBack;
    QString myTime;

    bool serialStatus; //判断串口是否打开

    QTimer *timer;
    QTimer *xianzaiTime;

    QList<QPushButton *> button; //定义一个QList 存储 按钮 1 2 3 4 5 6 7 8 9
    QList<QLineEdit*>lineEdits;
    QList<QCheckBox*>checkBoxs;

    void getSysTime();


    QTimer *buttonsConTimer; //循环发送创建的定时器

    int buttonIndex; //

    CustomThread *mythread; //定义一个线程的全局变量
};
#endif // WIDGET_H
