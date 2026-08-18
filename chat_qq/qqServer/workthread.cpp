#include "workthread.h"

#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

WorkThread::WorkThread(QObject *parent)
    : QObject{parent}
{}

WorkThread::~WorkThread()
{
}

// 拆分数据包
void WorkThread::SplitDataPackAge(QByteArray data, quint16 port)
{
    // 取出包头并从数据包中删除包头
    QByteArray head = data.left(10);
    data.remove(0,10);
    QDataStream headD(&head,QIODevice::ReadOnly);

    // 取出包头内容
    quint16 headType;
    quint32 Empty;
    quint32 totalBytes;
    headD>>headType>>Empty>>totalBytes;
     //qDebug() << "接收到数据的包头类型" << headType << "总字节数:" << totalBytes;

    switch (headType)
    {
    case JsonDataHead:
    {
        emit ParseMsg(port,data.left(totalBytes));
        break;
    }
    case FileInfoHead:
    {
        QByteArray filehead = data.left(totalBytes);
        QDataStream fHead(&filehead,QIODevice::ReadOnly);
        quint32 infotype;
        int RecvAccount;
        qint64 fSize;
        QString fName;
        fHead >> infotype >> RecvAccount >> fSize >> fName;
        qDebug() << "接收类型: " << infotype << "接收方账号: " << RecvAccount
                 << "接收文件大小: " << fSize << "接收文件名称: " << fName;
        m_FileSizes.insert(port,fSize); // 文件大小
        FilePackAgeCount[port]++; // 已收到的数据包
        QString SaveFilePath;

        switch(infotype)
        {
        case SendMsg:
        {
            SaveFilePath = Global::UserFilePath(RecvAccount) + fName;
            QFile* file = new QFile(SaveFilePath);
            m_RecvFiles.insert(port, file); //加入文件操作哈希表
            file->open(QFile::WriteOnly | QFile::Truncate);
        }
        break;

        case UpdateHeadShot:
        {
            SaveFilePath = Global::UserHeadShot(RecvAccount);
            QFile* file = new QFile(SaveFilePath);
            m_RecvFiles.insert(port, file);

            //：打开时删除文件中原有的所有内容。
            file->open(QFile::Truncate | QFile::WriteOnly); //QFile::Truncate:如果文件已经存在，就将它的内容清空为空。
        }
        break;

        case SendFileToFri:
        {
            SaveFilePath = Global::UserFilePath(RecvAccount) + fName;
            QFile* file = new QFile(SaveFilePath);
            m_RecvFiles.insert(port, file); //加入文件操作哈希表
            file->open(QFile::WriteOnly | QFile::Truncate); //创建 QFile 对象并打开文件，准备写入数据
        }
        break;

        default:
            break;
        }

            break;

    }
    case FileDataHead:
    {
        FilePackAgeCount[port]++;
        m_RecvFiles[port]->write(data); // 写入file里
        /*
            if(FilePackAgeCount % 1000 == 0)
            {
                qDebug() << "已接收的文件数据大小: " << m_RecvFiles[port]->size()
                         << "文件总大小: " << m_fileSize << "已接收数据包个数: " << FilePackAgeCount;
            }
            */
    }
    break;
    case FileEndDataHead:
    {
        QFile *file = m_RecvFiles[port]; // 得到接收的文件
        file->write(data.left(totalBytes));
        QString result = file->size()== m_FileSizes[port] ? "文件接收成功" : "文件接收失败";
        qDebug() << "接收文件包尾数据: " << totalBytes << "接收文件总大小: " << file->size()
                 << "已接收数据包个数: " << FilePackAgeCount[port] + 1 << ", " << result;
        file->close();
        m_RecvFiles.remove(port);
        m_FileSizes.remove(port);
        FilePackAgeCount.remove(port);
        file->deleteLater();

    }
    break;
    default:
        break;
    }
}

// 解析收到的数据
void WorkThread::ParseMsg(quint16 port, QByteArray data)
{
    m_port=port;
    QJsonObject rootObj = QJsonDocument::fromJson(data).object();


    int type = rootObj.value("type").toInt();
    int acc;
    int targetAcc;

    switch(type)
    {
    case Registration: // 注册
    {
        acc = rootObj.value("account").toInt();
        QString pwd = rootObj.value("pwd").toString();
        qDebug()<<"客户端注册，注册账号："<<acc<<"密码："<<pwd;
        recvRegistered(acc,pwd);
        break;
    }
    case FindPwd:
    {
        acc = rootObj.value("account").toInt();
        recvFind(acc);
        break;
    }
    case LoginAcc:
    {
        acc = rootObj.value("account").toInt();
        bool isFrist = rootObj.value("isfirstlogin").toBool();
        QString pwd = rootObj.value("pwd").toString();
        CltLogin(acc,pwd,isFrist);
        break;
    }
    case SearchFri: // 用户查找好友
    {
        acc = rootObj.value("account").toInt();
        SearchingFri(acc);
        break;
    }
    case AddFri:// 收到好友申请
    {
        acc = rootObj.value("account").toInt();
        int targetacc = rootObj.value("targetaccount").toInt();
        QString msgType = rootObj.value("msgtype").toString();
        QString yanzheng = rootObj.value("yanzheng").toString();
        CltAddFri(acc, targetacc, msgType, yanzheng);
        break;
    }
    case ChangeOnlSta: //改变在线状态
    {
        acc = rootObj.value("account").toInt();
        QString onlsta = rootObj.value("onlinestatus").toString();
        CltChangeOnlSta(acc, onlsta);
        break;
    }
    case SendMsg: //转发信息
    {
        qDebug()<<"转发信息";
        acc = rootObj.value("account").toInt();
        int targetacc = rootObj.value("targetacc").toInt();
        QString msgType = rootObj.value("msgtype").toString();

        if(msgType == "发送图片")
        {
            QString fileN = rootObj.value("msg").toString();
            QString filePath = Global::UserFilePath(targetacc)+fileN;
            qDebug() << "转发图片中...文件路径: " << filePath << "文件名: " << fileN;
            ReplyToJson(SendMsg, fileN, msgType, acc, targetAcc, filePath);
            break;
        }
        QString msg = rootObj.value("msg").toString();
        ReplyToJson(SendMsg,msg,msgType,acc,targetacc);
        break;
    }
    case AskForData:// 请求个人资料
    {
        qDebug()<<"请求个人资料";
         acc = rootObj.value("account").toInt();
          QString isSelf = rootObj.value("msgtype").toString();

         if(isSelf =="请求自己的")
          {
             AskForUserData(acc, isSelf);
         }
         //若请求的好友的则需查看该用户本地的好友头像是否和服务器端好友大小相同
         //相同即为好友未更改头像，不相同则需更新好友头像
         else
         {
             int size = rootObj.value("headSize").toInt();
             AskForUserData(acc, isSelf, size);
         }

         break;
    }
    case UserChangeData: //更改用户资料
    {
        qDebug()<<"更改用户资料";
        acc = rootObj.value("account").toInt();
        QString datas =  rootObj.value("userdatas").toString();
        ChangingUserDatas(acc,datas);
        break;
    }
    case SendFileToFri: //转发文件
    {
        acc = rootObj.value("account").toInt();
        int targetacc = rootObj.value("targetaccount").toInt();
        QString msgType = rootObj.value("msgtype").toString();
        QString fName = rootObj.value("fileName").toString();

        if(msgType == "发送文件")
        {
            ReplyToJson(SendFileToFri,fName,msgType,acc,targetacc);
        }
        else
        {
            //获取该用户请求的文件路径,仅发送文件即可，不发送数据
            QString filePath = Global::UserFilePath(acc) + fName;
            ReplyToJson(SendFileToFri, "", "接收文件", acc, targetAcc, filePath);
        }
        break;
    }
    }
}

// 回复信息转为json格式 ,发送信号给客户端
void WorkThread::ReplyToJson(InforType type, QString Msg, QString MsgType, int acc, int targetacc, QString fileName)
{
    QJsonObject obj;
    obj.insert("type",type);

    switch(type)
    {
    case FindPwd:
        obj.insert("pwd",Msg);
        break;
    case Registration: //注册
        obj.insert("result",Msg);
        break;
    case LoginAcc:
    {
        obj.insert("isfirstlogin", MsgType);
        obj.insert("result", Msg);

        if(Msg == "登录成功")
        {
            obj.insert("signature", m_userDatas.at(ensignature));

            if(MsgType == "第一次登录")
            {
                //如果为第一次登录则发送账号昵称，头像和好友信息
                obj.insert("nickname", m_userDatas.at(ennickname));
            }
        }

        break;
    }
    case SearchFri: // 用户查找好友
    {
        obj.insert("result", Msg);

        //如果查找成功则添加用户信息及头像
        if(Msg == "查找成功")
        {
            //将需要的几个用户资料添加到字符串中并用##隔开
            QString uData = QString::number(targetacc) + "##" + m_userDatas.at(ennickname) + "##" +
                            m_userDatas.at(ensex) + "##" + m_userDatas.at(enage) + "##" + m_userDatas.at(enlocation);

            obj.insert("userData", uData);
        }

        break;
    }
    case AddFri:
    {
        if(Msg == "该好友已下线")
        {
            obj.insert("result", Msg);
            obj.insert("targetaccount", targetacc);
        }
        else
        {
            if(MsgType == "发送好友申请")
            {
                //将需要的几个用户资料添加到字符串中并用##隔开
                QString uData = QString::number(acc) + "##" + m_userDatas.at(ennickname) + "##" +
                                m_userDatas.at(ensex) + "##" + m_userDatas.at(enage) + "##" + m_userDatas.at(enlocation);

                obj.insert("userData", uData);
                obj.insert("msgtype", MsgType);
                obj.insert("yanzheng", Msg);
            }
            else if(MsgType == "成功删除好友")
            {
                obj.insert("friacc", acc);
                obj.insert("msgtype", MsgType);
            }
        }

        break;
    }
    case SendMsg:
    {
        obj.insert("acc", acc);
        obj.insert("msgType", MsgType);
        obj.insert("msg", Msg);

        if(MsgType == "添加好友成功")
        {
            qDebug() << acc << "添加" << targetacc << "成功!";
            QStringList userDatas = sql.UserMessages(acc);
            QString uD = userDatas.at(ennickname) + "##" + userDatas.at(ensignature);
            obj.insert("userData", uD);
        }

        break;
    }
    case AskForData:
    {
        if(MsgType == "请求自己的")
        {
            obj.insert("account", acc);
            obj.insert("msgtype", MsgType);
            obj.insert("userdatas", Msg);
        }
        else
        {
            obj.insert("account", acc);
            obj.insert("userdatas", Msg);

            //将拼接的查找类型和是否更新头像结果拆分
            QStringList res = MsgType.split("##");
            QString isSelf = res.at(0);
            QString result = res.at(1);

            obj.insert("msgtype", isSelf);
            obj.insert("result", result);

            //将信息类型赋值为,需更新头像/不更新头像
            MsgType = result;
            qDebug() << MsgType;
        }

        break;
    }
    case SendFileToFri:
    {
        if(MsgType == "发送文件")
        {
            obj.insert("friacc", acc);
            obj.insert("msgType", MsgType);

            //获取文件大小添加在文件名后
            QFileInfo info(Global::UserFilePath(targetacc) + Msg);
            QString fileInfo = Msg + "?" + GetFileSize(info.size()); //此处用?隔开文件名和大小，方便接收端取出文件名
            obj.insert("fileInfo", fileInfo);
        }

        break;
    }
    default:
        break;
    }

    QJsonDocument doc(obj);
    QByteArray reply = doc.toJson();

    emit SendMsgToClt(m_port, (int)type, acc, targetacc, reply, MsgType, fileName);
}

// 查找注册结果
void WorkThread::recvRegistered(int acc, QString pwd)
{
    QString iconName = sql.Addaccount(acc,pwd);

    if(iconName.isEmpty())
    {
        emit ThreadbackMsg((int)Registration,acc,"注册失败");
        ReplyToJson(Registration,"注册失败");
        return;
    }

    ReplyToJson(Registration, "注册成功");
    emit ThreadbackMsg((int)Registration, acc, "注册成功");

    //如果注册成功则创建以该用户账号为名的文件夹与好友列表文件和头像
    QString path = Global::UserPath(acc);
    QDir dir;
    dir.mkdir(path);
    //创建文件接收文件夹
    dir.mkdir(path + "/FileRecv");
    //创建好友列表文件
    QString pathJ = path + "/friends.json";
    QFile file(pathJ);
    file.open(QFile::WriteOnly);

    //创建默认好友分组
    QJsonArray jsarr;
    QJsonObject obj1;
    obj1.insert("name", "我的好友");
    QJsonObject obj2;
    obj2.insert("name", "朋友");
    QJsonObject obj3;
    obj3.insert("name", "家人");
    QJsonObject obj4;
    obj4.insert("name", "同学");
    jsarr.append(obj1);
    jsarr.append(obj2);
    jsarr.append(obj3);
    jsarr.append(obj4);

    QJsonDocument doc(jsarr);
    file.write(doc.toJson());
    file.close();

    //读取服务器随机分配的头像图片
    file.setFileName(iconName);
    file.open(QFile::ReadOnly);
    QByteArray pic = file.readAll();
    file.close();
    //创建用户头像
    file.setFileName(Global::UserHeadShot(acc));
    file.open(QFile::WriteOnly);
    file.write(pic);
    file.close();
}

// 查找密码
void WorkThread::recvFind(int acc)
{
   QString pwd =  sql.FindPwd(acc);
    if(pwd.isEmpty())
   {
       qDebug()<<"无该账号！密码找回失败";
        ReplyToJson(FindPwd,"");
    }
    else
    {
        qDebug()<<"密码找回成功！";
        ReplyToJson(FindPwd,"pwd");
    }

    emit ThreadbackMsg((int)FindPwd,acc,pwd);

}

// 客户端登录
void WorkThread::CltLogin(int acc, QString pwd, bool isFrist)
{
   int ret = sql.LoginVerification(acc,pwd);

    if(ret==-1) // 登录错误
   {
       qDebug()<<"账号或密码错误";
        ReplyToJson(LoginAcc,"账号密码错误");
       emit ThreadbackMsg(int(LoginAcc),acc,"账号或密码错误");
    }
    else if(ret == 0) //重复登录
    {
        qDebug()<<"已登录成功";
        ReplyToJson(LoginAcc,"重复登录"); // 打包成json发给客户端
        emit ThreadbackMsg(int(LoginAcc),acc,"重复登录");// 传消息给服务端
    }
    else if(ret == 1) // 登录成功
    {
        qDebug()<<"登录成功";
         m_userDatas = sql.UserMessages(acc); //获取用户昵称和个性签名
        emit UserOnLine(acc,m_port);
        emit ThreadbackMsg(int(LoginAcc),acc,"登录成功");

        if(isFrist)
        {
            //发送头像和好友信息
            QString fileN1 = Global::UserHeadShot(acc);
            QString fileN2 = Global::UserFilePath(acc)+"/"+"friends.json";

            //用 ？ 分割文件地址
            QString fPath = fileN1 + "?" + fileN2;

            ReplyToJson(LoginAcc, "登录成功", "第一次登录", acc, -1, fPath);
            return;
        }
        ReplyToJson(LoginAcc,"登录成功","",acc);
    }
}

// 查找好友
void WorkThread::SearchingFri(int acc)
{
  QString zhuangtai =   sql.OnLineSta(acc); // 好友在线状态

    if(zhuangtai.isEmpty() || zhuangtai=="离线")
    {
        qDebug() << "查找好友失败，该账号不存在或未上线";
        ReplyToJson(SearchFri, "查找失败");
    }
    else
    {
         m_userDatas = sql.UserMessages(acc); // 保存用户资料

        ReplyToJson(SearchFri,"查找成功","",-1,acc,Global::UserHeadShot(acc));
    }
}
//改变用户状态
void WorkThread::CltChangeOnlSta(int acc, QString onlsta)
{
    QString str = sql.OnLineSta(acc);//返回该用户的在线状态
    if(str == "离线")
    {
        qDebug()<<"用户掉线重连";
        emit UserOnLine(acc,m_port);
    }
    sql.ChangeOnlineSta(acc,onlsta);
}

// 请求资料
void WorkThread::AskForUserData(int acc, QString isSelf, int HeadShotSize)
{
    m_userDatas = sql.UserMessages(acc);

    QString datas;

    for(const auto& data : datas)
    {
        datas.append(data);
        datas.append("##");
    }

    if(isSelf == "请求自己的")
    {
        ReplyToJson(AskForData,datas,isSelf,acc,-1);
    }
    else
    {
        QString hsPath = Global::UserHeadShot(acc);
        QFileInfo info(hsPath);
        int fHs = info.size();
        qDebug() << "服务器保存的好友头像大小: " << HeadShotSize << "该用户本地的好友头像大小: " << fHs;

        if(HeadShotSize!=fHs)  //头像大小不同即为好友已更改头像 如果本地头像大小 fHs 与服务器记录的 HeadShotSize 不一致，说明用户可能在服务器上更新了头像。
        {
            qDebug()<<"需要更新头像";
            ReplyToJson(AskForData,datas,isSelf+"##"+"需更新头像",acc,-1,hsPath);
            return;
        }

        ReplyToJson(AskForData,datas,isSelf+"不更新头像",acc,-1);
    }
}

// 修改个人资料
void WorkThread::ChangingUserDatas(int acc, QString datas)
{

    QStringList dataList = datas.split("##");
    bool is_ok = sql.ChangeUserMessages(acc,dataList);
    if(!is_ok)
    {
        qDebug()<<"更改资料失败";
    }
}

// 获取文件字符串大小
QString WorkThread::GetFileSize(const qint64 &size)
{
    int integer = 0; //整数
    int decimal = 0; //小数
    QString unit = "B";

    qint64 RealSize = size; //换算后大小
    qint64 dSize = size; //取小数位

    integer = RealSize;

    if(RealSize > 1024)
    {
        dSize = RealSize * 1000 / 1024;
        integer = dSize / 1000; //整数位
        decimal = dSize % 1000; //小数位
        RealSize /= 1024;
        unit = "KB";

        if(RealSize > 1024)
        {
            dSize = RealSize * 1000 / 1024;
            integer = dSize / 1000;
            decimal = dSize % 1000;
            RealSize /= 1024;
            unit = "MB";

            if(RealSize > 1024)
            {
                dSize = RealSize * 1000 / 1024;
                integer = dSize / 1000;
                decimal = dSize % 1000;
                RealSize /= 1024;
                unit = "GB";
            }
        }
    }

    QString dec = "";
    decimal /= 10;

    //保留两位小数
    if(decimal < 10)
    {
        dec = "0" + QString::number(decimal);
    }
    else
    {
        dec = QString::number(decimal);
    }

    QString FileSize = "(" + QString::number(integer) + "." + dec + unit + ")";
    return FileSize;

}

// 处理好友申请
void WorkThread::CltAddFri(int acc, int targetacc, QString msgType, QString yanzheng)
{
    QString res = sql.OnLineSta(targetacc);

    if(res == "离线")
    {
        qDebug()<<"添加/删除好友失败，该好友已下线";
        ReplyToJson(AddFri,"该好友已下线","",-1,targetacc);
        return;
    }

    // 若为发送好友申请则需要发送申请方头像和申请方资料
    if(msgType == "发送好友申请")
    {
        qDebug()<<"正在添加用户头像和资料";
        m_userDatas = sql.UserMessages(acc);
        ReplyToJson(AddFri,yanzheng,msgType,acc,targetacc,Global::UserHeadShot(acc));
    }
    else if(msgType == "同意好友申请")
    {
          //在数据库中更新这两个用户的好友列表
        sql.AddFriend(acc,targetacc);
          ReplyToJson(SendMsg,"我们已经是好友啦，快来聊天吧！","添加好友成功",acc,targetacc);
        ReplyToJson(SendMsg,"我们已经是好友啦，快来聊天吧！","添加好友成功",targetacc,acc);
    }
    else if(msgType=="删除好友")
    {
        //在数据库中更新这两个用户的好友列表
        sql.DelFriend(acc,targetacc);

        ReplyToJson(AddFri, "", "成功删除好友", acc, targetacc);
        ReplyToJson(AddFri, "", "成功删除好友", targetacc, acc);
    }

}
