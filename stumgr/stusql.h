#ifndef STUSQL_H
#define STUSQL_H

#include <QWidget>
#include <QObject>
#include<QSqlDatabase>
#include<QSqlQuery>

struct StuInfo
{
    int id; //唯一标识 主键自增
    QString name;
    int age;
    int grade; //年级
    int student_class; //班级
    int studentid;
    QString phone; //电话号码
    QString wechat; //微信
};
struct UserInfo
{
    QString name;
    QString password;
    QString aut;
};

class stusql : public QWidget
{
    Q_OBJECT
public:
    explicit stusql(QWidget *parent = nullptr);

    void init();
    // 查询所有学生数量
    int getStuCnt();

    //查询第几页学生数据
    QList<StuInfo> getPageStu(int page,int uiCnt);// 第几页 每一页有多少个

    // 查询学生
    QList<StuInfo> selectStu(QString stuName);

    // 查询学生是否存在
    bool isStu(StuInfo info);

    //增加学生
    bool addStu(StuInfo info);

    //删除学生
    bool delStu(int id);// 通过唯一的id进行删除

    //清空学生表
    void clearStuTeble();

    //修改学生信息
    bool UpdateStuInfo(StuInfo info);

    // 查询所有用户
    QList<UserInfo>getAllUser();

    //查询用户名是否存在
    bool isExit(QString strUser);

    //更新用户信息
    void updateUser(UserInfo info);

    //添加单个用户
    void addUser(UserInfo info);

    //删除单个用户
    void delUser(QString strUserName);

private:
    QSqlDatabase db;//直接对未初始化的指针调用 -> 操作符会导致 空指针访问，从而引发程序崩溃。
public:
     QList<QString>m_Name;

    bool dengluYanzheng(QString Name,QString password);

public slots:
    // 数据模拟
     void dataMoNi();


signals:
};

#endif // STUSQL_H
