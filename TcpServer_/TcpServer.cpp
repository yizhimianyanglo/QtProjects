#include "TcpServer.h"

#include <QTcpSocket>

/*==============================================================*/
TcpServer::TcpServer(QObject *parent):QTcpServer(parent)
{
      connect(this, SIGNAL(newConnection()), this, SLOT(acceptNewClient()));
}

/*==============================================================*/
//accept a new client and set the SIGNAL and SLOT
void TcpServer::acceptNewClient()
{
    int socketDescriptor;
   QTcpSocket *tcpClientSocket=nextPendingConnection();

   //每个 TCP 套接字都有一个唯一的标识符，在操作系统层面称为 socket descriptor（套接字描述符) 可以用于识别不同的客户端连接
   socketDescriptor  = tcpClientSocket->socketDescriptor();

   connect(tcpClientSocket,SIGNAL(disconnected()),this,SLOT(clientDisconnected()));
   connect(tcpClientSocket, SIGNAL(disconnected()), tcpClientSocket, SLOT(deleteLater()));
   connect(tcpClientSocket,SIGNAL(readyRead()),this,SLOT(clientDataReceived()));

   tcpClientSocketList.append(tcpClientSocket);   //add client

   //将客户端地址和描述符发送到mnetassistwidget
   QString peerPortStr = QString::number(tcpClientSocket->peerPort());
   QString rdClientAddress_Port =  tcpClientSocket->peerAddress().toString()+":"+peerPortStr;
   emit addClientLink(rdClientAddress_Port,socketDescriptor);
}

/*==============================================================*/
//将数据发送给客户或所有客户
void TcpServer::sendDataToClient(char *msg,int length,int socketDescriptor,int socketDescriptorEx)
{
    //socketDescriptorEx 这个参数的作用是“排除某个客户端不发送数据”。如果这个参数设置为 0，意味着：不进行排除，即允许向所有客户端发送数据
    for(int i=0;i<tcpClientSocketList.count();i++)
    {
        QTcpSocket *item = tcpClientSocketList.at(i);  // 获取当前客户端 socket


        if(socketDescriptor == 0){// 广播模式（发送给所有客户端，排除 socketDescriptorEx）
            if(item->socketDescriptor() != socketDescriptorEx){
               if(item->write(msg,length)!=length)
               {
                     continue; // 发送失败则跳过该客户端
                }
            }
        }else{ // 单播模式（发送给指定 socketDescriptor 的客户端
            if(item->socketDescriptor() == socketDescriptor){
                if(item->write(msg,length)!=length)
                {
                    break; // 发送失败则提前退出循环
                }
            }
        }
    }

}

/*==============================================================*/
//send disconnect a valid client tcpsocket
void TcpServer::clientDisconnected()
{
    for(int i=0;i<tcpClientSocketList.count();i++)
    {
        QTcpSocket *item = tcpClientSocketList.at(i);
        if(item->state() == 0)
        {
            QString peerPortStr = QString::number(item->peerPort());
            QString rdClientAddress_Port = item->peerAddress().toString()+":"+peerPortStr;
             //send the client address and descriptor to mNetAssistWidget
            emit removeClientLink(rdClientAddress_Port,item->socketDescriptor());

            tcpClientSocketList.removeAt(i); //remove Client

            break;
        }
    }
}

/*==============================================================*/
//处理客户数据 服务端接收客户端发来的数据
void TcpServer::clientDataReceived()
{
    for(int i=0;i<tcpClientSocketList.count();i++)
    {
    // tcpClientSocketList: 是一个 QList<QTcpSocket*> 类型的成员变量，保存了当前所有连接到服务器的客户端 socket。
        QTcpSocket *item = tcpClientSocketList.at(i);
        while(item->bytesAvailable()>0) //bytesAvailable()：返回当前 socket 缓冲区中待读取的数据字节数。
        {
            QByteArray datagram;
            datagram.resize(item->bytesAvailable());
            item->read(datagram.data(),datagram.size());

            //emit updateTcpServer(...): 发送信号，把收到的数据、长度和来源 socket descriptor 通知给其他组件（比如 UI 层）。
            emit updateTcpServer((char *)datagram.data(),datagram.size(),item->socketDescriptor());
        }
    }
}
