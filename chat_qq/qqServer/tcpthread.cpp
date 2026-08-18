#include "tcpthread.h"

#include <QFile>

TcpThread::TcpThread(QObject *parent)
    : QObject{parent}
{}

// 开始监听
void TcpThread::StartListen()
{
    m_ser = new QTcpServer;
    if(! m_ser->listen(QHostAddress::Any,m_port))
    {
        qDebug()<<"服务端监听打开失败";
        return;
    }

    connect(m_ser,&QTcpServer::newConnection,this,&TcpThread::ServerhasNewConnection);
}

//用户上线则加入在线哈希表中
void TcpThread::UserOnLine(int acc, quint16 sockport)
{
   QTcpSocket *sock = m_sockets[sockport];
    m_onlines.insert(acc,sock);
   qDebug() << "账号" << acc << "成功加入在线用户哈希表";
}



//有新的客户端连接
void TcpThread::ServerhasNewConnection()
{
    if(m_ser->hasPendingConnections()==true)
    {
        QTcpSocket *m_soc = m_ser->nextPendingConnection();
        m_sockets.insert(m_soc->peerPort(),m_soc); // 套接字放入哈希表

        connect(m_soc,&QTcpSocket::disconnected,this,&TcpThread::CltDisconnected);
        connect(m_soc,&QTcpSocket::readyRead,this,&TcpThread::ReadDataFromClt);
        emit NewCltConnected(m_soc->peerPort());
    }
}

//有客户端断开连接
void TcpThread::CltDisconnected()
{
    QTcpSocket *m_soc = qobject_cast<QTcpSocket*>(sender());
    int acc = m_onlines.key(m_soc,-1) ;   // key(value)：根据值查找对应的键。
    // m_sockets 删除该套接字
    m_sockets.remove(m_soc->peerPort());

    //m_onlines 删除该用户 //从在线用户哈希表中删除
    if(acc!=-1)
    {
        m_onlines.remove(acc);
    }

    emit CltDisConnected(m_soc->peerPort(),acc);
    m_soc->close();
    m_soc->deleteLater();
}

// 服务端读取客户端发来的数据  解决tcp粘包分包问题的方法一：包封装成固定大小
void TcpThread::ReadDataFromClt()
{
    QTcpSocket * sock = qobject_cast<QTcpSocket*>(sender());

    //读取包头或若仍有未读取完毕的数据则跳过直接读取数据
    //返回值：当前 socket 缓冲区中可供读取的数据字节数（即还未被 read() 或 readAll() 读走的数据量）。
    // 如果缓冲区中有数据（即 > 0），说明客户端发送了消息过来。
    if(sock->bytesAvailable()) //返回接收缓冲区中当前可供读取的数据字节数。  如果返回值 > 0，表示有数据可读。如果返回值 == 0，表示当前没有数据可读
    {
        quint16 port = sock->peerPort();
        QByteArray RecvData = sock->readAll(); // 接收的数据包
        int dataSize = RecvData.size(); // 数据包大小
        //qDebug() << "当前已存储数据大小: " << m_buffer.size() << "此次读取数据大小: " << dataSize;

        //刚好接收到数据包大小数据，且之前无未组成数据包的数据
        if(dataSize == BufferSize && m_buffer.size() == 0) //完整数据包直接处理 当前接收的 RecvData 大小刚好等于 BufferSize（1024字节），且缓冲区 m_buffer 中没有残留数据。
        {
            emit RecvFinished(RecvData, port);
            //qDebug() << "直接收到数据包，处理...";
            return;
        }
        //刚好收到数据包大小数据但已保存有数据则拼接处理后再拼接
        else if(dataSize == BufferSize && m_buffer.size() > 0)//当前接收的 RecvData 大小等于 BufferSize，但缓冲区 m_buffer 中已有部分残留数据。
        {
            int MergeSize = BufferSize - m_buffer.size(); //计算需要从 RecvData 中截取的字节数
            QByteArray MergeData = RecvData.left(MergeSize);//从最左边开始的前 MergeSize 个字节数据。 它不会修改原始的 RecvData，而是复制一部分出来
            RecvData.remove(0, MergeSize);

            m_buffer.append(MergeData);

            if(m_buffer.size() == BufferSize)
            {
                emit RecvFinished(m_buffer, port);
                m_buffer.clear();
                //qDebug() << "已拼接数据，处理中...";
            }

            m_buffer.append(RecvData);
            //qDebug() << "拼接后余下数据为: " << m_buffer.size();
            return;
        }

        //两次数据拼接后刚好够数据包大小
        if((m_buffer.size() + dataSize) == BufferSize)
        {
            m_buffer.append(RecvData);
            emit RecvFinished(m_buffer, port);
            m_buffer.clear();
            //qDebug() << "拼接后刚好够数据包大小";
            return;
        }

        //两次数据相加不够一个数据包大小,直接拼接
        if((m_buffer.size() + dataSize) < BufferSize)
        {
            m_buffer.append(RecvData); //将当前数据拼接到缓冲区中，等待后续数据继续拼接。
            //qDebug() << "拼接";
            return;
        }

        //若两次数据相加超过单个数据包大小则分包处理
        if((m_buffer.size() + dataSize) > BufferSize)
        {
            //若无已保存数据且本次读取数据大于单个数据包大小则直接分包处理
            if((dataSize > BufferSize) && (m_buffer.size() == 0))
            {
                while(dataSize >= BufferSize)
                {
                    QByteArray package = RecvData.left(BufferSize);
                    RecvData.remove(0, BufferSize);

                    emit RecvFinished(package, port);
                    dataSize = RecvData.size();

                    if(dataSize<BufferSize)
                    {
                        m_buffer.append(RecvData);
                    }
                }

                return;
            }
            //若本次读取数据大于单包大小且有已保存数据则先合并之前保存的数据后再分包处理
            else if(dataSize>BufferSize && m_buffer.size()>0)
            {
                m_buffer.append(RecvData);

                while(m_buffer.size() >= BufferSize)
                {
                    QByteArray array = m_buffer.left(BufferSize);
                    m_buffer.remove(0,BufferSize);

                    emit RecvFinished(array,port);
                }
                return;
            }
        }
    }
    else
    {
        return;
    }
}

//发送数据给客户端
      // JSON数据：用于传输结构化信息（如聊天消息、好友列表等）
     //   文件数据：支持小文件和大文件的分包传输
void TcpThread::SendReply(quint16 port, int type, int acc, int targetacc, QByteArray jsondata, QString msgtype, QString fileName)
{
    // 发送文件数量
    int fileNum=0;
    //发送的账号，接收端依据账号和信息类型判断文件存放的文件夹
    int sendAcc=-1;

    QTcpSocket *sock;

    //这段代码的作用是根据消息类型确定目标客户端套接字并设置文件传输参数  msgtype 根据类型特判发送的账号
    if(msgtype == "发送好友申请" || msgtype == "成功删除好友" || type == SendMsg || msgtype == "发送文件")
    {
        sock = m_onlines[targetacc]; // 在线用户
    }
    else
    {
        sock = m_sockets[port];

        // 特殊消息处理
        if(msgtype=="第一次登录")
        {
            sendAcc=acc;  // 设置发送账号为当前用户
            fileNum=2;  // 需要发送2个文件（头像+好友列表）
        }
        if(msgtype == "接收文件")
        {
            sendAcc=targetacc;
        }
    }

    if(sock == nullptr)
    {
        qDebug()<<"好友未上线";
        return;
    }
    if(msgtype=="需更新头像")
    {
        sendAcc=acc;
    }

    // 如果文件名不为空就发送文件
    if(!fileName.isEmpty())
    {
        if(fileNum>1)
        {
            //用?号分割文件名,因为?号不能作为文件名
            QStringList files = fileName.split("?");
            for(auto file :files)
            {
                SendFile(sock,file,type,sendAcc);
            }
        }
        else
        {
            SendFile(sock,fileName,type,sendAcc);
        }
    }

    if(!jsondata.isEmpty())
    {
        SendJson(sock,jsondata);
    }
}

// 发送文件
void TcpThread::SendFile(QTcpSocket *sock, QString fileName, int infotype, int RecvAccount)
{

    QByteArray dataPackage;
    QDataStream out(&dataPackage,QIODevice::WriteOnly);

    // 获取文件总大小
    QFile file(fileName);
    int fileSize=file.size();

    //获取文件名
    QString fName = fileName.split("/").last();
    qDebug() << "正在发送文件, 文件名: " << fName << ", 接收方账号: " << RecvAccount;

    //发送的文件头包大小   保持协议跨平台一致性
    int size = sizeof(infotype)       // int类型固定大小（通常4字节）
                   + sizeof(RecvAccount)   // int类型固定大小（通常4字节）
                   + sizeof(fileSize)       // qint64类型固定大小（8字节）
                   + fName.size() * 2       // 文件名UTF-16编码的字节数  UTF-16编码数据：每个字符占用2字节（即使ASCII字符也占2字节）
                   + 4;                     // 文件名字段长度前缀（quint32）
      //+4 的来源:Qt在序列化QString时，总会先写入一个quint32（4字节）表示字符串长度。


    // 头包：文件信息标志 预留字段 size 信息类型  接收账号 文件大小 文件名
    out<<quint16(FileInfoHead);
    out<<quint32(0);
    out<<size;
    out<<infotype<<RecvAccount<<fileSize<<fName;
    dataPackage.resize(BufferSize); // 固定大小，防止粘包

    sock->write(dataPackage); // 将数据放入Qt的发送缓冲区
    sock->waitForBytesWritten();// 阻塞直到数据写入系统套接字缓冲区
    dataPackage.clear();

    file.open(QIODevice::ReadOnly);

    // 小文件
    if(fileSize<NoHeadBufSize)
    {
        qDebug()<<"发送小文件";
        // 读取文件数据
        QByteArray fileData = file.readAll();
        file.close();

        QDataStream fileEndOut(&dataPackage,QIODevice::WriteOnly);
        fileEndOut.device()->seek(0);               // 显式定位到起始位置

        // 头结构：  文件结束数据包  预留字段，通常用于后续扩展或CRC校验等  包中实际数据的长度
        fileEndOut<<quint16(FileEndDataHead)<<quint32(0)<<quint32(fileData.size());
        dataPackage.append(fileData);
        dataPackage.resize(BufferSize);

        sock->write(dataPackage);
        sock->waitForBytesWritten();

    }
    else   // 大文件
    {
        int lastPackSize = fileSize % NoHeadBufSize;
        int SendTimes = fileSize / NoHeadBufSize;

        if(lastPackSize == 0)
        {
            //如果文件大小刚好为BufferSize的整数倍
            //将普通文件数据包发送次数减一，最后一次改为发送文件包尾，将最后一次发送数据的大小设置为数据包的包大小
            SendTimes -= 1;
            lastPackSize = NoHeadBufSize;
            qDebug() << "文件总大小: " << fileSize << "总共需要发送" << SendTimes << "个数据包,文件尾数据包大小为: " << lastPackSize;
        }
        else
        {
            qDebug() << "文件总大小: " << fileSize << "总共需要发送" << SendTimes + 1 << "个数据包,文件尾数据包大小为: " << lastPackSize;
        }



        for(int i=0;i<SendTimes;i++)
        {
            QByteArray fileData = file.read(NoHeadBufSize);//通过 file.read(NoHeadBufSize)，从文件中读取最多 NoHeadBufSize 字节的数据（如果文件剩余数据不足，则读取剩余部分）。
            QDataStream fileDataOut(&dataPackage,QIODevice::WriteOnly);
            fileDataOut.device()->seek(0);// 显式定位到起始位置

            // 头结构  数据包类型标识  保留字段  数据块大小
            fileDataOut<<quint16(FileDataHead)<<quint32(0)<<quint32(NoHeadBufSize);

            dataPackage.append(fileData);

            sock->write(dataPackage);
            sock->waitForBytesWritten();

            dataPackage.clear();
        }

        //发送后一次发送数据  包头要有末尾白标志
        // 文件指针的移动机制     QIODevice::read() 方法会根据当前文件指针的位置读取数据，并在读取后自动移动文件指针。
        QByteArray fileEnd = file.read(lastPackSize);//读取文件中剩余的最后一部分数据
        QDataStream fileEndOut(&dataPackage,QIODevice::WriteOnly);
        fileEndOut.device()->seek(0);// 显式定位到起始位置

        file.close();

        // 头结构  数据包类型标识  保留字段  数据块大小
        fileEndOut<<quint16(FileEndDataHead)<<quint32(0)<<quint32(fileEnd.size());
        dataPackage.append(fileEnd);

        if(fileEnd.size()<=BufferSize)
        {
            dataPackage.resize(BufferSize);
        }

        sock->write(dataPackage);
        sock->waitForBytesWritten();

    }
}


// 发送json数据
void TcpThread::SendJson(QTcpSocket *sock,const  QByteArray &jsonData)
{
   //   [ 2字节协议头 | 4字节预留字段 | 4字节数据长度 | JSON数据 ]

    qDebug() << "正在发送Json数据";
    QByteArray dataPackage;
    QDataStream out(&dataPackage, QIODevice::WriteOnly);
    out << quint16(JsonDataHead);
    out << quint32(0);
    out << quint32(jsonData.size());
    dataPackage.append(jsonData);
    dataPackage.resize(BufferSize);

    sock->write(dataPackage);
    sock->waitForBytesWritten();//  10. 阻塞等待直到所有数据写入底层套接字
}
