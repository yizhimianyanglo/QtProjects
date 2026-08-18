#include "global.h"

#include<QDir>
#include <QPainter>
#include <QPainterPath>





bool Global::isFirstLogin = false;
bool Global::isRemember = false;
bool Global::isConnecting = false;
QString Global::WorkPath = "";
QString Global::AllUserPath = "";

QString Global::LoginUserPath = "";
QString Global::LoginUserFileRecvPath = "";

int Global::m_UserAccount = -1;
QString Global::m_UserPwd = "";
QString Global::m_UserHeadShot = "";
QString Global::m_nickName = "";
QString Global::m_signature = "";
QString Global::scrollbarStyle = "QScrollBar{width:8px;background:white;margin:0px,0px,0px,0px;}"
                                 "QScrollBar::handle{width:8px;background:rgb(235,235,235);border-radius:4px;height:20px;}"
                                 "QScrollBar::handle:hover{width:8px;background:rgb(139,139,139);border-radius:4px;height:20px;}";



//获取工作目录用户数据文件夹
void Global::GetWorkPath(QString path)
{
    WorkPath = path;
    AllUserPath = path + "/allusers";
}
//返回工作目录
QString Global::AppWorkPath()
{
    return WorkPath;
}
//返回好友头像目录
QString Global::AppAllUserPath()
{
    return AllUserPath;
}

//创建工作目录用户数据文件夹
bool Global::CreateWorkPath()
{
    QDir dir;
    if(!dir.exists(WorkPath))
    {
        qDebug()<<"未创建用户数据文件夹";
        if(!dir.mkdir(WorkPath))
        {
            qDebug() << "创建用户数据文件夹失败";
            return false;
        }
    }

    if(!dir.exists(AllUserPath))
    {
        qDebug() << "allusers数据文件夹未创建";
        if(!dir.mkdir(AllUserPath))
        {
            qDebug() << "allusers数据文件夹创建失败!";
            return false;
        }
    }

    return true;
}
//设置用户数据
void Global::InitLoginUserInfo(int account, QString pwd)
{
    LoginUserPath = WorkPath + "/" + QString::number(account);
    LoginUserFileRecvPath = LoginUserPath + "/FileRecv/";

    m_UserAccount = account;
    m_UserPwd = pwd;
    m_UserHeadShot = LoginUserPath + "/" + QString::number(account) + ".jpg";
}
//设置用户名和个签
void Global::InitUserNameAndSig(QString name, QString sig)
{
    m_nickName=name; //昵称
    m_signature=sig;//个性标签
}

QString Global::UserPath()
{
    return LoginUserPath;
}

QString Global::UserLoginFile()
{
    return LoginUserPath + "/login.txt";
}

QString Global::UserHeadShot()
{
    return m_UserHeadShot;
}

QString Global::UserFileRecvPath()
{
    return LoginUserFileRecvPath;
}

int Global::UserAccount()
{
    return m_UserAccount;
}

QString Global::UserPwd()
{
    return m_UserPwd;
}

QString Global::UserNickName()
{
    return m_nickName;
}

QString Global::UserSignature()
{
    return m_signature;
}

//返回无锯齿圆形头像
QPixmap Global::CreateHeadShot(QString picPath)
{
    QPixmap src(picPath); // 头像路径
    int targetSize = 130; // 目标尺寸（QLabel 的固定大小）
    // 1. 将源图片缩放为正方形（保持宽高比）    Qt::KeepAspectRatioByExpanding 是 Qt 中用于控制图像缩放时保持宽高比的一种 枚举值,同时通过扩展填充整个目标区域
    QPixmap scaledSrc = src.scaled(targetSize, targetSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);


    QPixmap pix(targetSize,targetSize);

    //设置图片透明
    pix.fill(Qt::transparent);

    QPainter painter(&pix);

    //设置图片边缘抗锯齿，指示引擎应使用平滑像素图变换算法绘制图片
    //   启用抗锯齿，使绘制的线条、图形更平滑（适用于矢量图形）  使用高质量的图像缩放算法（如双线性插值），适合旋转或缩放图片。
    painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    QPainterPath path;
    int radius = targetSize;
    //绘制裁切区域的大小
    path.addEllipse(0,0,radius,radius); // 创建一个椭圆路径
    painter.setClipPath(path);// 设置裁剪路径
     //把源图片的内容绘制到创建的pixmap上，非裁切区域内容不显示
    painter.drawPixmap(
        (targetSize - scaledSrc.width()) / 2,  // x 偏移
        (targetSize - scaledSrc.height()) / 2, // y 偏移
        scaledSrc
        );
    return pix;


   //  QPixmap src(picPath);
   // src=src.scaled(130,130,Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
   // return src;

}
//查看文件是否存在，不存在直接返回，存在则添加后缀
QString Global::IsFileExist(QString filepath)
{
    QFileInfo info;
    if(!info.exists(filepath))
    {
        return filepath; // 不存在直接返回
    }
  /*
    若文件存在：
        解析文件名和扩展名。
        生成带数字后缀的新文件名（如 example(1).txt）。
        循环尝试数字后缀，直到找到未被占用的文件名。*/

    else
    {
        int num=1;
        // 存在则添加后缀
        QString fName = filepath.split(".").first(); // 文件名
        QString fBack = filepath.split(".").last(); // 文件后缀名

        while(true)
        {
            QString fileP = fName +"(" +QString::number(num)+")" + "." + fBack;
            if(!info.exists(fileP))
            {
                qDebug() << "接收重复文件,文件名为: " << fileP;
                return fileP;
            }
            num++;
        }

    }
}

