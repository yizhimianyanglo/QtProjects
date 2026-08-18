#include "global.h"
#include<QDir>
#include<QDebug>

QString Global::WorkPath="";

// 获取工作目录用户数据文件夹  设置工作路径的函数
void Global::GetWorkPath(QString path)
{
    WorkPath=path;
}

//创建工作目录用户数据文件夹  创建工作路径的函数
bool Global::CreateWorkPath()
{
    QDir dir;

    //：检查工作路径是否存在，若不存在则尝试创建。
    if(!dir.exists(WorkPath)) //使用 QDir::exists() 检查 WorkPath 是否存在。
    {
        qDebug() << "未创建用户数据文件夹";

        if(!dir.mkdir(WorkPath))
        {

            qDebug() << "创建用户数据文件夹失败";
            return false;
        }
    }
    return true;
}

//返回该用户数据文件夹位置
QString Global::UserPath(int account)
{
    // 生成用户目录路径的函数:根据用户账号 account 生成用户的主目录路径
    return WorkPath+"/"+QString::number(account);
}

//返回该用户头像位置
QString Global::UserHeadShot(int account)
{
    return UserPath(account)+"/"+QString::number(account)+".jpg";
}

//返回该用户文件接收文件夹位置
QString Global::UserFilePath(int account)
{
    return UserPath(account) + "/FileRecv/";
}



