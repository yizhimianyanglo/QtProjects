#ifndef TCPTHREAD_H
#define TCPTHREAD_H

#include"qqsqldata.h"
#include"global.h"
#include <QObject>
#include<QTcpServer>
#include <QTcpSocket>

class TcpThread : public QObject
{
    Q_OBJECT
public:
    explicit TcpThread(QObject *parent = nullptr);

public slots:
    void StartListen(); //开始监听
    void UserOnLine(int acc, quint16 sockport); //用户上线则加入在线哈希表中
    void SendReply(quint16 port, int type, int acc, int targetacc, QByteArray jsondata, QString msgtype, QString fileName); //发送数据给客户端

protected:
    /* 客户端连接和断开连接 */
    void ServerhasNewConnection(); //有新的客户端连接
    void CltDisconnected(); //有客户端断开连接

    /* 读取和发送数据相关 */
    void ReadDataFromClt(); //读取数据
    void SendFile(QTcpSocket* sock, QString fileName, int infotype, int RecvAccount); //发送文件
    void SendJson(QTcpSocket* sock,const QByteArray& jsonData); //发送Json数据


private:
    int m_port=8888;
    QTcpServer *m_ser; //

    /* 在线用户套接字 */
    QHash<quint16, QTcpSocket*> m_sockets; //存储所有已建立的 TCP 连接（无论是否已登录）
    QHash<int, QTcpSocket*> m_onlines; //在线用户哈希表 account socket


    /* 数据操作 */
    QByteArray m_buffer; //保存数据

    /* 数据库操作 */
    Qqsqldata m_sql; //操作数据库


signals:
    void NewCltConnected(quint16); //有客户端连接到服务器
    void CltDisConnected(quint16, int); //客户端断开连接
    void RecvFinished(QByteArray byteArray, quint16 port);// 信息接收完成

};

#endif // TCPTHREAD_H
