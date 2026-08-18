#include "stusql.h"
#include <QDebug>
#include<QSqlError>
#include<QCoreApplication>
#include<QRandomGenerator>
#include <QMessageBox>
#include <QFile>

stusql::stusql(QWidget *parent)
    : QWidget{parent}
{
    // 添加 200 个名字到 QList<QString> 中   数据库添加一次
   /* m_Name << "张伟" << "王芳" << "李强" << "刘洋" << "陈磊"
           << "杨勇" << "黄娟" << "周杰" << "徐丽" << "吴敏"
           << "赵刚" << "孙婷" << "胡军" << "郭涛" << "何静"
           << "高翔" << "林雪" << "郑浩" << "谢娜" << "韩梅梅"
           << "曹阳" << "彭飞" << "邓超" << "许晴" << "冯磊"
           << "程鹏" << "沈佳" << "苏航" << "卢俊" << "蒋欣"
           << "蔡伟" << "叶琳" << "阎勇" << "于倩" << "陶然"
           << "姜涛" << "唐佳" << "段磊" << "金玲" << "方芳"
           << "白洁" << "夏雨" << "邹凯" << "汪洋" << "潘婷"
           << "丁磊" << "秦雪" << "尹航" << "赖敏" << "文杰"
           << "康宁" << "边疆" << "乔峰" << "柳青" << "常远"
           << "武斌" << "兰兰" << "章宇" << "龚倩" << "倪娜"
           << "汤杰" << "付强" << "祁磊" << "荆芳" << "雷鸣"
           << "莫凡" << "田甜" << "靳东" << "左婷" << "路遥"
           << "席文" << "屈原" << "翁磊" << "池敏" << "郗雪"
           << "宫浩" << "暴雨" << "靳雪" << "姬娜" << "仇飞"
           << "纪伟" << "范冰" << "窦强" << "竺婷" << "邬倩"
           << "花生" << "路人甲" << "慕容云飞" << "欧阳晨" << "段誉"
           << "郭靖" << "黄蓉" << "令狐冲" << "林平之" << "任盈盈"
           << "杨过" << "小龙女" << "张无忌" << "赵敏" << "周芷若"
           << "韦小宝" << "裘千仞" << "洪七公" << "黄药师" << "欧阳锋"
           << "段皇爷" << "虚竹" << "扫地僧" << "周伯通" << "东方不败"
           << "岳不群" << "左冷禅" << "任我行" << "向问天" << "木婉清"
           << "钟灵" << "王语嫣" << "阿紫" << "程灵素" << "苗人凤"
           << "南兰" << "袁紫衣" << "胡斐" << "赵半山" << "苏普"
           << "迪丽热巴" << "杨幂" << "赵丽颖" << "周冬雨" << "李现"
           << "易烊千玺" << "王一博" << "肖战" << "朱一龙" << "杨洋"
           << "陈伟霆" << "黄子韬" << "鹿晗" << "关晓彤" << "周杰伦"
           << "林俊杰" << "陈奕迅" << "张韶涵" << "周笔畅" << "邓紫棋"
           << "朴树" << "许嵩" << "汪苏泷" << "胡夏" << "白举纲"
           << "张碧晨" << "华晨宇" << "张艺兴" << "王源" << "王俊凯"
           << "范丞丞" << "杨超越" << "孟美岐" << "吴宣仪" << "周震南"
           << "刘昊然" << "李沁" << "白鹿" << "任嘉伦" << "成毅"
           << "张哲瀚" << "杨幂" << "李易峰" << "佟丽娅" << "迪丽热巴"
           << "胡歌" << "刘诗诗" << "陈乔恩" << "霍建华" << "赵又廷"
           << "黄晓明" << "Angelababy" << "李晨" << "邓超" << "陈赫"
           << "鹿晗" << "王祖蓝" << "贾玲" << "沈腾" << "岳云鹏"
           << "郭德纲" << "赵本山" << "宋丹丹" << "蔡明" << "冯巩"
           << "牛莉" << "潘长江" << "小沈阳" << "大张伟" << "李荣浩"
           << "王力宏" << "周华健" << "刘欢" << "那英" << "刀郎"; */

    int cnt=getStuCnt();
   QList<StuInfo> l=getPageStu(1,cnt);

    for(int i=0;i<l.size();i++)
   {
       m_Name<<l[i].name;
   }


}

void stusql::init()
{
    // db=QSqlDatabase::addDatabase("QSQLITE");
    // db.setDatabaseName("test.db");

    // if(!db.open())
    // {
    //     qDebug()<<"数据库打开失败"<<db.lastError();
    // }
    // else
    // {
    //     qDebug()<<"连接成功";
    // }


    // 初始化数据库
    db = QSqlDatabase::addDatabase("QSQLITE");

    // 从资源中复制数据库到本地文件系统
    QFile file(":/test.db");
    if (!file.exists()) {// //QFile::exists() 是 Qt 提供的静态方法，用于判断文件是否存在
        qDebug() << "资源中的数据库文件不存在";
        return;
    }

    //QCoreApplication::applicationDirPath() 返回应用程序的可执行文件所在目录。
    QString dbPath = QCoreApplication::applicationDirPath() + "/test.db"; //生成本地文件系统的数据库文件路径
    if (!QFile::exists(dbPath)) {  //QFile::exists(dbPath) 是 Qt 提供的静态方法，用于判断文件是否存在
        if (!file.copy(dbPath)) { //尝试将 Qt 资源中的数据库文件复制到目标路径 dbPath。
            qDebug() << "无法复制数据库到应用目录";
            return;
        }
    }

    db.setDatabaseName(dbPath);//设置数据库连接的目标路径或名称。
    if (!db.open()) {
        qDebug() << "无法打开数据库：" << db.lastError().text();
    }

#if 0
   auto str= QCoreApplication::applicationDirPath()+"test.db";

#endif
    QSqlQuery query(db);
   // query.exec("delete from student;");
   //  query.exec(QString("UPDATE sqlite_sequence SET seq = 0 WHERE name = 'student';"));


#if 0
//    创建表
    QString create = QString("CREATE TABLE IF NOT EXISTS student ("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "name VARCHAR(10),"
                             "age INT,"
                             "grade INT,"
                             "student_class INT,"  // 避免使用保留字
                             "studentid INT,"
                             "phone CHAR(11),"
                             "wechat VARCHAR(15)"
                             ");");

    if(!query.exec(create))
   {
       qDebug()<<"创建表失败"<<query.lastError();
    }

    QString user=QString("CREATE TABLE IF NOT EXISTS userName ("

                           "name VARCHAR(10),"
                          "password varchar(15),"
                          "auth varchar(10)"
                           ");");
    if(!query.exec(user))
    {
        qDebug()<<"创建表失败"<<query.lastError();
    }
#endif
}

//查询所有学生数量
int stusql::getStuCnt()
{
    QSqlQuery query(db);

    if(!query.exec("select count(id) from student;")) //count(id) 返回的是一个整数（例如 10），而不是 10 行数据。
    {
        qDebug()<<"查询报错"<<query.lastError();
    }
    int cnt=0;
    while(query.next())
    {
        //字段顺序决定索引 COUNT(*) 查询的字段顺序:count(id) 返回的是一个整数
        cnt=query.value(0).toInt(); //query.value(0).toInt() 会直接获取 count(id) 的值（例如 10），这是正确的方式。
        // cnt++; //query.next() 只会执行一次（因为只有一行），所以 cnt++ 只会执行一次，导致 cnt = 1。
    }
    qDebug()<<cnt;
    return cnt;
}

// 查询第几页学生数据
QList<StuInfo> stusql::getPageStu(int page, int uiCnt)
{
    QSqlQuery query(db);
    QList<StuInfo>l;
    /* %1（LIMIT）	m	每页显示的记录数
        %2（OFFSET）	(n - 1) * m	要跳过的记录数 */
    QString strSql= QString("select * from student order by id limit %1 offset %2").
                     arg(uiCnt).arg((page-1)*uiCnt);

    if(!query.exec(strSql))
    {
        qDebug()<<"查询出错"<<query.lastError();
    }
    else
    {
        StuInfo info;
        while(query.next())
        {
            info.id=query.value(0).toInt();
            info.name=query.value(1).toString();
            info.age=query.value(2).toInt();
            info.grade=query.value(3).toInt();
            info.student_class=query.value(4).toInt();
            info.studentid=query.value(5).toInt();
            info.phone=query.value(6).toString();
            info.wechat=query.value(7).toString();

            l<<info; //写入  << 和 push_back() 都可以用，
        }
        return l;
    }

}

// 添加学生
bool stusql::addStu(StuInfo info)
{
    if (!db.isOpen()) {
        qDebug() << "数据库未打开！";
        return false;
    }
    //prepare用于预处理SQL语句，防止SQL注入，并且支持参数化查询
    QSqlQuery query(db);
    QString strSql = QString("INSERT INTO student(id, name, age, grade, student_class, studentid, phone, wechat) "
                             "VALUES(null, '%1', %2, %3, %4, %5, '%6','%7');")
                         .arg(info.name)          // %1
                         .arg(info.age)           // %2
                         .arg(info.grade)         // %3
                         .arg(info.student_class) // %4
                         .arg(info.studentid)     // %5
                         .arg(info.phone)         // %6
                         .arg(info.wechat);       // %7
    if(!query.exec(strSql))
    {
        qDebug()<<"添加失败"<<query.lastError();
        return false;
    }

    return true;
}



// 删除学生
bool stusql::delStu(int id)
{
    QSqlQuery query;

    QString del=QString("delete from student where studentid=%1;").arg(id);
    if(!query.exec(del))
    {
        qDebug()<<"删除失败"<<query.lastError();
        return false;
    }

       //    QList
    // removeAt(i)	删除第 i 个元素	✅ 推荐
    // takeAt(i)	删除并返回第 i 个元素	✅ 推荐（需要返回值时）

    return true;
}

// 清空学生表
void stusql::clearStuTeble()
{
    QSqlQuery query;

    QString clear=QString("delete from student");
    if(!query.exec(clear))
    {
        qDebug()<<"清空操作失败"<<query.lastError();
    }

}

//修改学生信息
bool stusql::UpdateStuInfo(StuInfo info)
{
    QSqlQuery query(db);
    QString strUpdate = QString("update student set name='%1', age=%2, grade=%3, student_class=%4, phone='%5', wechat='%6' where studentid=%7 ;")
                            .arg(info.name)          // %1
                            .arg(info.age)           // %2
                            .arg(info.grade)         // %3
                            .arg(info.student_class) // %4
                            .arg(info.phone)          // %5
                            .arg(info.wechat)        // %6
                            .arg(info.studentid);        // %7

    if(!query.exec(strUpdate))
    {
        qDebug()<<"修改失败"<<query.lastError();
        return false;
    }
        return true;

}

//查询所有用户
QList<UserInfo> stusql::getAllUser()
{
    QList<UserInfo>listInfo;
    QSqlQuery query(db);

    QString allUser=QString("select * from userName");
    if(!query.exec(allUser))
    {
        qDebug()<<"查询所有用户失败"<<query.lastError();
    }
    else
    {
        UserInfo info;
        while(query.next())
        {
            info.name=query.value(0).toString();
            info.password=query.value(1).toString();
            info.aut=query.value(2).toString();

            listInfo.push_back(info);
        }

        return listInfo;
    }
}

// 查询用户是否存在
bool stusql::isExit(QString strUser)
{
    QString is=QString("select * from userName where name='%1';").arg(strUser);
    QSqlQuery query(db);

    if(!query.exec(is))
    {
        qDebug()<<"语法错误,查询用户失败"<<query.lastError();
        return false;
    }

    if (query.next()) { // 不为空返回true
        qDebug() << "用户查询成功，用户存在";
        return true; // 查到了数据，用户存在
    } else {
        qDebug() << "用户不存在";
        return false; // 没查到数据，用户不存在
    }
}

// 更新用户
void stusql::updateUser(UserInfo info)
{
    QSqlQuery query(db);
    QString strUpdate = QString("update userName set password='%1',auth='%2 where  name='%%3;")

                            .arg(info.password)           // %1
                            .arg(info.aut)                // %2
                            .arg(info.name) ;         // %3


    if(!query.exec(strUpdate))
    {
        qDebug()<<"修改失败"<<query.lastError();
    }

}

// 添加单个用户
void stusql::addUser(UserInfo info)
{
    QSqlQuery query(db);
    QString strSql = QString("INSERT INTO userName(name,password,auth) "
                             "VALUES('%1','%2','%3');")
                         .arg(info.name)          // %1
                         .arg(info.password)           // %2
                         .arg(info.aut);         // %3

    if(!query.exec(strSql))
    {
        qDebug()<<"添加失败"<<query.lastError();
    }
}
//删除单个用户
void stusql::delUser(QString strUserName)
{
    QSqlQuery query(db);
    QString del=QString("delete from userName where name='%1'; ").arg(strUserName);

    if(!query.exec(del))
    {
        qDebug()<<"用户删除失败"<<query.lastError();
        return;
    }

}

bool stusql::dengluYanzheng(QString Name, QString password)
{
    if(isExit(Name))
    {
        QSqlQuery query(db);
        if(!query.exec(QString("select password from userName where name='%1';").arg(Name)))
        {
            qDebug()<<"查询失败";
            return false;
        }

        if(query.next())
        {
            qDebug()<<query.value(0).toString()<<" "<<password;
            if(query.value(0).toString()==password)
            {
                qDebug()<<"999";
                return true;
            }
            else
            {
                 QMessageBox::warning(this,"错误","密码错误");
                return false;
            }
        }
        else
        {
            QMessageBox::about(this,"提示","未查询到用户");
            return false;
        }
    }
    else
    {
       QMessageBox::warning(this, tr("提示"), tr("未查询到该用户"));// 第一个参数要QWidget指针
        return false;
    }
}

// 数据模拟
void stusql::dataMoNi()
{
    // 可选：清空表
    QSqlQuery query(db);
    // query.exec("DELETE FROM student");
    // query.exec("DELETE FROM sqlite_sequence WHERE name='student'; ");


    StuInfo info;

    for (int i = 0; i < m_Name.size(); ++i)
    {
        info.name = m_Name[i];
        info.age = 18;
        //QRandomGenerator::global() 是获取一个全局的 QRandomGenerator 实例的方法
        //在多线程应用中，直接使用 QRandomGenerator::global() 可以确保每个线程都得到独立的随机数序列，而不需要担心同步问题或不同线程之间随机数序列的相互影响。
        //这是因为 QRandomGenerator 的全局实例内部处理了必要的同步和隔离机制。
        info.grade = QRandomGenerator::global()->bounded(10, 14); // [10, 13]
        info.student_class = QRandomGenerator::global()->bounded(1, 9);
        info.studentid = i+1 ; // 避免从 0 开始
        info.phone = "15612345678";
        info.wechat = "zlgyyds6";

        if (!addStu(info)) {
            qDebug() << "插入第" << i << "个学生失败：" << info.name;
        }
    }
}

// 查询学生
QList<StuInfo> stusql::selectStu(QString stuName)
{
    QList<StuInfo> l;
    QString is=QString("select * from student where name like '%1%';").arg(stuName);
    QSqlQuery query(db);

    if(!query.exec(is))
    {
        qDebug()<<"语法错误,查询用户失败"<<query.lastError();
        return {};
    }
    else
    {
        StuInfo info;
        while(query.next())
        {
            int id=query.value(0).toInt();
            QString name=query.value(1).toString();
             int age=query.value(2).toInt();
             int grade=query.value(3).toInt();
              int student_class=query.value(4).toInt();
              int studentid=query.value(5).toInt();
              QString phone=query.value(6).toString();
             QString wechat=query.value(7).toString();

              info.id=id;
             info.name=name;
              info.age=age;
             info.grade=grade;
              info.student_class=student_class;
             info.studentid=studentid;
              info.phone=phone;
             info.wechat=wechat;

              l<<info;
        }
        return l;

    }


}

// 查询学生是否存在
bool stusql::isStu(StuInfo info)
{
    QSqlQuery query(db);
    int stuid=info.studentid;
    QString is=QString("select * from student where studentid=%1").arg(stuid);

    if(!query.exec(is))
    {
        qDebug()<<"语法错误"<<query.lastError();
        return false;
    }

    if(query.next()==true) // 有
    {
        return true;
    }
    else //没有
    {
        return false;
    }

}


