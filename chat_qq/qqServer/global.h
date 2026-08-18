#ifndef GLOBAL_H
#define GLOBAL_H

#include<QString>

#define BufferSize 1024
#define HeadSize 10
#define NoHeadBufSize 1014

/*
文件取消传送可添加一个文件取消包头，收到后删除该端口号已接收的文件数据
或者直接发送文件尾，判断如果接收文件大小不等于客户端发送来的文件总大小也可
*/
//包头类型
enum RecvType
{
    JsonDataHead = 50,
    FileInfoHead,
    FileDataHead,
    FileEndDataHead
};

//Json数据中信息类型
enum InforType
{
    Registration = 1125, // 注册
    FindPwd,   // 找回密码
    LoginAcc, // 登录
    SearchFri, // 用户查找好友
    AddFri,  // 收到好友申请
    ChangeOnlSta, // 改变在线状态
    SendMsg, // 转发信息
    AskForData, // 请求个人资料
    UserChangeData, // 更改用户资料
    UpdateHeadShot, // 更新头像
    SendFileToFri  // 转发文件
};

// 通过枚举值的名称（如 enwork），代码能更直观地表达意图，而不是用数字 7 来表示“工作”字段。
enum UserMsg {
    ennickname = 0,    // 昵称  //手动指定起始值：
    ensignature,       // 个性签名
    ensex,             // 性别
    enage,             // 年龄
    enbirthday,        // 生日
    enlocation,        // 位置
    enblood_type,      // 血型
    enwork,            // 工作
    ensch_comp         // 学校/公司
};


class Global
{
public:
    static void GetWorkPath(QString path); //获取工作目录用户数据文件夹
    static bool CreateWorkPath(); //创建工作目录用户数据文件夹
    static QString UserPath(int account); //返回该用户数据文件夹位置
    static QString UserHeadShot(int account); //返回该用户头像位置
    static QString UserFilePath(int account); //返回该用户文件接收文件夹位置
private:
    static QString WorkPath; //工作目录用户数据文件夹
};
#endif // GLOBAL_H
