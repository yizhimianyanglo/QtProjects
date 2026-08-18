#include "tcpthread.h"

#include <QThread>
#include <QTcpSocket>
#include <QTimer>
#include "global.h"

#include "login.h"

#include <QDebug>

#include <QFileInfo>
#include <QMessageBox>
#include <QSqlQuery>

#include <QSqlError>


TcpThread::TcpThread(QObject *parent)
    : QObject{parent}
{




}

TcpThread::~TcpThread()
{
    // if(log==nullptr)
    // {
    //     log->deleteLater();
    // }
}

void TcpThread::StartConnect()
{
    connectServer();

    if(Global::is_connectToHost == false)
    {
        if(timer==nullptr)
        {
            timer = new QTimer(this);
            timer->setInterval(200);
            connect(timer,&QTimer::timeout,this,&TcpThread::AutoConnect); //自动重连
        }
        timer->start();
    }

}

void TcpThread::connectServer()
{
    if(m_tcp==nullptr)
    {
        m_tcp = new QTcpSocket(this);

        connect(m_tcp,&QTcpSocket::readyRead,this,&TcpThread::RecvDataFromServer);
        connect(m_tcp,&QTcpSocket::disconnected,this,&TcpThread::disCon);
        connect(m_tcp,&QTcpSocket::connected,this,&TcpThread::ConnectSuccess);
    }

    m_tcp->connectToHost(QHostAddress(address),m_port);


}

// 接收信息
void TcpThread::RecvDataFromServer()
{

    // 1. 读取所有可用数据并累积到缓冲区
    QByteArray package = m_tcp->readAll();
    m_buffer+=package;

    // 2. 循环拆包，直到缓冲区数据不足
    while(true)
    {
        if (m_buffer.size() < 10) break; // 至少要有 10 字节头部

        quint16 infoType=0;
        quint32 empty=0;
        quint32 size=0;

        // 解析头部
        QByteArray head;
        QDataStream InHead(&m_buffer,QIODevice::ReadOnly);

        InHead>>infoType>>empty>>size;

        // 4. 检查数据体是否完整
        if (m_buffer.size() < 10 + size) break;


        // 5. 提取数据体
        QByteArray data = m_buffer.mid(10, size);
        m_buffer.remove(0, 10 + size); // 移除已处理数据


        switch(infoType)
        {
        case msgDatas:
        {

            // indoType acc(谁发来的消息) size  data

            //qDebug()<<"empty： "<<empty;
            Global::msgFromacc = empty; //empty是 acc

            QString str = QString::fromUtf8(data);
            qDebug()<<"子线程接收到了来自 "<<Global::msgFromacc<<" 信息："<<str<<"正在发信号给main";


            emit sendMsgToMain(str);
            emit recvWanCheng(itsMsg,In,str);

            break;
        }
        case fileDatas:
        {
            // fileDatas 0 size data

            // 检查文件是否打开，同时检查文件名是否匹配（防止旧文件数据包）
            if (!recvFile.isOpen() || recvfileName.isEmpty()) {
                qDebug() << "WARNING: File already closed or not initialized, ignoring data!";
                qDebug() << "File name:" << recvfileName << "File open:" << recvFile.isOpen();
                break;
            }
            recvSize += size;

            recvFile.write(data);

            // // 正确计算百分比
            // double progress = (double)recvfileSize / fileSize * 100.0;
            // ui->progressBar->setValue(qRound(progress)); // 四舍五入到整数

            if(recvSize >= recvAllfileSize)
            {
               // QMessageBox::information(nullptr,"文件","文件接收完成");
                qDebug()<<"文件接收完成";
               QStringList str = recvfileName.split(".");
               if(str[1]=="png" || str[1]=="jpg" || str[1]=="jpeg")
               {
                   emit recvWanCheng(itsImage,In,"");
               }
               // else if(str[1]== "mp4" )
               // {
               //     emit recvWanCheng(itsVideo,In,"");
               // }
               else
               {
                   emit recvWanCheng(itsFile,In,"");
               }

                recvFile.close();

               // 清空状态
               recvfileName.clear();
               recvAllfileSize = 0;
               recvSize = 0;
            }


            break;
        }
        case fileHead:
        {

            //fileHead acc(谁发来的消息) size fileName fileSize

            Global::msgFromacc = empty;
            qDebug()<<"子线程接收到了 "<<empty<<" 文件："<<"正在发信号给main";


            QDataStream in(&data,QIODevice::ReadOnly);
            in.setVersion(QDataStream::Qt_6_5);

            in>>recvfileName>>recvAllfileSize;

            recvSize=0;

            if (recvFile.isOpen())
            {
                recvFile.close();
            }


            // 清理文件名（关键！）
           // recvfileName = recvfileName.replace(QChar::Null, QString()); //清理空格
            QString fileName = recvfileName;
            recvfileName = Global::userPath +QString::number(Global::acc)+"/recvMsg/"+recvfileName;
            recvFile.setFileName(recvfileName);//设置要操作的文件名为当前目录下的 test4.txt
            bool is_ =  recvFile.open(QIODevice::WriteOnly);//QIODevice::WriteOnly 文件不存在时的行为: 自动创建新文件（空文件）
            if(!is_)
            {
                qDebug()<<"文件打开失败"<<file.errorString();
                break;
            }

            // 3. 获取实际路径
            QString actualPath = QFileInfo(recvFile).absoluteFilePath();
            qDebug() << "实际文件路径：" << actualPath;

            qDebug()<<"用户接收到了文件头信息,文件总大小："<<recvAllfileSize<<" 文件名："<<QString(recvfileName);

            emit sendFileInfoToMain(fileName,recvAllfileSize,actualPath);

            break;
        }
        }

    }
}

//发送数据包给服务器
void TcpThread::SendDataToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg)
{
    // login 0 size acc targetAcc
    //msgHead 0 size acc targetAcc   msgData 0 size msg
    //fileHead 0 size acc targetAcc fileName fileSize      fileDatas 0 filesize  fileData

    switch(typeinfo)
    {
    case login:
    {
        sendLoginToServer(typeinfo,acc,pwd);
        // log->close();
        // log->deleteLater();
        break;
    }
    case msgHead:
    {
        quint16 info =typeinfo;
        quint32 empty =0;
        quint32 size = sizeof(quint32)+sizeof(quint32);

        QByteArray head;
        QDataStream InHead(&head,QIODevice::WriteOnly);

        InHead<<quint16(msgHead)<<quint32(0)<<quint32(size)<<quint32(acc)<<quint32(targetAcc);
        m_tcp->write(head);
        break;
    }
    case msgDatas:
    {
        //这里的msg是消息内容
        quint16 info = typeinfo;
        quint32 empty =0;
        quint32 size = msg.size();

        QByteArray package ;
        QDataStream out(&package,QIODevice::WriteOnly);
        out<<quint16(msgDatas)<<quint32(0)<<quint32(size);
        // out << msg; 包含了长度信息，所以msg.size()不准确 。 << 写入后 尽量用>> 读取
        package.append(msg); // 这个是直接追加字节，msg.size 准确

        m_tcp->write(package);
        break;
    }
    //fileHead 0 size acc targetAcc fileName fileSize      fileDatas 0 filesize  fileData
    // file 的 msg 是路径
    case fileHead:
    {
        quint16 info = fileHead;
        quint32 empty =0;
        quint32 size =0;

        QFileInfo fileInfo = QFileInfo(QString::fromUtf8(msg)); //msg 是文件路径
        QByteArray fileName = fileInfo.fileName().toUtf8();
        quint64 filesize = fileInfo.size();

        //size = sizeof(quint32(acc))+sizeof(quint32(targetAcc))+ fileName.size()+sizeof(quint64(filesize));

        QByteArray package;
        QDataStream out(&package,QIODevice::WriteOnly);
        // out<<quint16(fileHead)<<quint32(empty)<<quint32(size)<<quint32(acc)<<quint32(targetAcc);
        // package.append(fileName);
        // out<<quint64(filesize);

        out<<quint16(fileHead)<<quint32(empty)<<quint32(0);//占位符

        quint64 startPos = out.device()->pos();
        out<<quint32(acc)<<quint32(targetAcc)<<fileName<<quint64(filesize);
        size = out.device()->pos() - startPos;
        out.device()->seek(sizeof(quint16(fileHead))+sizeof(quint32(empty)));
        out<<size;

        m_tcp->write(package);
        break;
    }
    case fileDatas:
    {
        //    fileDatas 0 filesize  fileData
        //quint16 info = fileDatas;
        quint32 empty =0;
        QFileInfo fileInfo(msg);

        file.setFileName(QString::fromUtf8(msg));

        bool is_open = file.open(QIODevice::ReadOnly);
        if(is_open == false)
        {
            qDebug()<<"file open  error";
            return;
        }

        quint64 fileSize = fileInfo.size();

        //file.open(QIODevice::ReadOnly);

        if(fileSize<=1024)
        {
            QByteArray data = file.readAll();
            QByteArray pack;
            QDataStream out(&pack,QIODevice::WriteOnly);
            out<<quint16(fileDatas)<<quint32(empty)<<quint32(data.size());
            pack.append(data);

            m_tcp->write(pack);
        }
        else
        {
            quint32 lastPackSize = fileSize%1024; //包尾大小
            quint32 sendCnt = fileSize/1024; //发送次数
            qDebug()<<"总发送次数为："<<sendCnt<<Qt::endl;

            for(quint32 i =0;i<sendCnt;i++)
            {
                qDebug()<<"正在发送第："<<i+1<<"次";

                QByteArray data = file.read(1024);
                QByteArray pack;
                QDataStream out(&pack,QIODevice::WriteOnly);

                out<<quint16(fileDatas)<<quint32(0)<<quint32(data.size());
                pack.append(data);

                m_tcp->write(pack);
            }

            if(lastPackSize!=0)
            {
                qDebug()<<"正在发送第："<<sendCnt+1<<"次";

                QByteArray data = file.read(lastPackSize); //每次读取  ，内部有指针的每次读取都会从之后开始读取
                QByteArray pack;
                QDataStream out(&pack,QIODevice::WriteOnly);

                out<<quint16(fileDatas)<<quint32(0)<<quint32(data.size());
                pack.append(data);

                m_tcp->write(pack);
            }
        }

        break;
    }
    default:
        break;
    }
}

void TcpThread::iniMsg()
{


    QSqlDatabase m_db = QSqlDatabase::addDatabase("QMYSQL","MsginiDatabase");
    m_db.setHostName("192.168.88.88"); //现在这个是linux的数据库。本地的： localhost
    m_db.setUserName("root");
    m_db.setDatabaseName("test");
    m_db.setPassword("123456"); //linux的：123456 本地的：868789

    bool is_ok = m_db.open();

    if(!is_ok)
    {
        qDebug()<<"数据库打开失败："<<m_db.lastError();
        return;
    }

    // 发送方或接收方 是自己
    QString selMsg = QString("select * from accmsg where acc = %1").arg(Global::acc);

    QSqlQuery q(m_db);
    if(!q.exec(selMsg))
    {
        qDebug()<<"In iniMsg select error"<<q.lastError();
        return;
    }

    quint32 ziji_acc = Global::acc;



    while(q.next())
    {
        quint32 acc = q.value("acc").toInt();
        quint32 acc2 = q.value("acc2").toInt();
        Direction dir = q.value("dirtion").toString() == "In" ? In : Out;
        QDateTime time = q.value("time").toDateTime();
        if(dir==In)
        {
            if(acc != Global::acc)
            {
                continue;
            }

           // qDebug()<<"Dir:"<<QString(dir==In?"In":"Out")<<" 自己Acc:"<<acc<<" 对方Acc:"<<acc2;
            Global::msgFromacc = acc2;

        }
        else if(dir == Out)
        {
            if(acc != Global::acc) // 发送方必须是自己
            {
                continue;
            }
           // qDebug()<<"Dir:"<<QString(dir==In?"In":"Out")<<" 自己Acc:"<<acc<<" 对方Acc:"<<acc2;
            Global::targetAcc = acc2;
        }




        MsgType msgtype = static_cast<MsgType>(q.value("MsgType").toInt());

        switch(msgtype)
        {
            case itsMsg:
            {
            QString text = q.value("text").toString();
            if(!text.isNull())
            emit sendMsgToMain(q.value("text").toString());
            emit recvWanCheng(itsMsg,dir,text,true,time);

                break;
            }
            case itsImage:
            {
                QString fileName = q.value("fileName").toString();
                quint64 recvAllfileSize = q.value("recvAllfileSize").toULongLong();
                QString actualPath = q.value("filePath").toString();
                emit sendFileInfoToMain(fileName,recvAllfileSize,actualPath);
                emit recvWanCheng(itsImage,dir,"",true,time);

                break;
            }
            case itsFile:
            {
                QString fileName = q.value("fileName").toString();
                quint64 recvAllfileSize = q.value("fileAllSize").toULongLong();
                QString actualPath = q.value("filePath").toString();
                emit sendFileInfoToMain(fileName,recvAllfileSize,actualPath);
                 emit recvWanCheng(itsFile,dir,"",true,time);
                break;
            }
            default :
                break;
        }

    }


    m_db.close();


}

void TcpThread::sendLoginToServer(ChatInfo info, quint32 acc, QString pwd)
{
    quint16 typeinfo = info;
    quint32 empty =0;
    quint32 size =0;

    QByteArray pwdUtf8 = pwd.toUtf8();

    QByteArray Head;
    QDataStream InHead(&Head,QIODevice::WriteOnly);
    //包头写入时用固定0占位，不是size变量
    InHead<<quint16(login)<<quint32(empty)<<quint32(0); // 用0占位

    quint64 startPos = InHead.device()->pos();
    InHead<<quint32(acc)<<pwdUtf8;

    size = InHead.device()->pos()-startPos;

    InHead.device()->seek(sizeof(quint16)+sizeof(quint32));
    InHead<<size;

    m_tcp->write(Head);
}



void TcpThread::AutoConnect()
{
    connectServer();
    m_tcp->waitForConnected(100);

    if(Global::is_connectToHost == true)
    {
        timer->stop();
    }
}



void TcpThread::userLogin()
{

}

void TcpThread::ConnectSuccess()
{
    qDebug()<<"服务器连接成功，线程id为：连接服务器的线程ID为:" << QThread::currentThreadId();

    Global::is_connectToHost = true;
    //第一次就连接成功则直接返回
    if(timer == nullptr)
    {
        return;
    }
    else if(timer->isActive()) //否则关闭定时器
    {
        timer->stop();
    }
}

void TcpThread::disCon()
{
    //发送断开连接信号
}
