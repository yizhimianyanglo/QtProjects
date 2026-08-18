#ifndef WIDGET_H
#define WIDGET_H


#include <QUdpSocket>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    //默认参数（default arguments）必须从右向左连续设置。
    //也就是说，一旦某个参数设置了默认值，其右侧的所有参数都必须有默认值，否则会导致编译错误。这是 C++ 的语法规定，目的是避免歧义。

    //写法一：Widget(QString name, QWidget *parent = nullptr); 将没有默认值的参数放在左边，有默认值的参数放在右边：
    //写法二：Widget(QString name = "DefaultName", QWidget *parent = nullptr);
    //写法三：
    Widget(QWidget *parent ,QString name);


public:
    enum Msgtype{Msg,UserEnter,UserLeft};//枚举 分别代表 普通信息 用户进入 用户离开
    void sndMsg(Msgtype type); //广播udp信息
    QString getName();//获取名字
    QString getMsg(); //获取聊天信息
    void userEnter(QString username);//处理用户进入
    void userLeft(QString username,QString time);//处理用户离开
    void ReceiveMessage();//接收udp消息

    ~Widget();

private:
    Ui::Widget *ui;

    QString myName;

    int port;//端口
    QString uName;//名字
    QUdpSocket *udpSocket;// udp套接字

    void closeEvent(QCloseEvent *event) override;

};
#endif // WIDGET_H
