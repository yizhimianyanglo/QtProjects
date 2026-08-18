#ifndef TCPTHREAD_H
#define TCPTHREAD_H

#include <QObject>

#include"global.h"

#include "login.h"
#include <QFile>

class QTimer;
class QTcpSocket;
class QDateTime;


class TcpThread : public QObject
{
    Q_OBJECT
public:
    explicit TcpThread(QObject *parent = nullptr);

    ~TcpThread();


    void StartConnect();//开始连接服务器
    void connectServer();//连接服务器


    void ConnectSuccess();
    void disCon();


    /*消息*/
     void RecvDataFromServer(); //接受来自服务器的数据
    void SendDataToServer(ChatInfo info,quint32 acc,quint32 targetAcc,QString pwd,QByteArray msg);


    // 消息持久化
    void iniMsg();



    /*发送消息给服务器*/
    void sendLoginToServer(ChatInfo info,quint32,QString pwd);

    void AutoConnect(); //自动重连

 public:
     void userLogin();


signals:
     void sendMsgToMain(QString str);
     void sendFileInfoToMain(QString fileName,quint64 fileAllSize,QString filePath);
     void recvWanCheng(MsgType info,Direction dirtion,QString text,bool is_iniMsg = false,QDateTime iniTime = QDateTime());



private:
    QTcpSocket *m_tcp = nullptr;


    QString address = "127.0.0.1";
    qint16 m_port = 8888;

    QTimer *timer =nullptr;


    QByteArray m_buffer = "";

    Login *log = nullptr;

    QFile file;

    /* 接受文件*/
    QFile recvFile;
    qint64 recvAllfileSize=0;
    qint64 recvSize=0;
    QString recvfileName;
};

#endif // TCPTHREAD_H
