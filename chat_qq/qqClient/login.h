#ifndef LOGIN_H
#define LOGIN_H

#include <QMovie>
#include <QSystemTrayIcon>
#include <QWidget>

#include"account.h"
#include <pwderr.h>


namespace Ui {
class Login;
}

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

    void ShowWindow(bool fromAcc=false );//显示主界面
     void closeSystemIcon(); //关闭托盘
    void GetResultFromSer(QString result); //接收服务器传回的结果

protected:
    void mousePressEvent(QMouseEvent* event)override;
    void mouseMoveEvent(QMouseEvent *event)override;

    void InitSysTrayicon(); //初始化系统托盘

    void initUserData();//初始化用户数据
    void initComboBox(); //初始化账户comboBox
    void deleteUserData(QString acc); //删除账号数据

signals:
    void ToAccount(bool); //转到注册界面
    void LoginClose(); //发送关闭信号给tcp线程
    void LoginToServer(); //登录


private slots:
    void on_ToolBtnClose_clicked(); // 关闭


    void on_radioButton_clicked(bool checked); //已阅读信息

    void on_ToolBtnMin_clicked(); // 最小化

    void on_activatedSysTrayIcon(QSystemTrayIcon::ActivationReason reason); //点击托盘图标

    void on_toolBtnWangjimima_clicked();

    void on_btnLogin_clicked();

    void on_comboBox_Acc_currentIndexChanged(int index);

    void on_lineEdit_Account_textChanged(const QString &arg1);

private:
    Ui::Login *ui;

    bool isMainWidget=false; //记录点下时是否在主窗口上而非内部控件上
    QPoint m_offset;// 偏移值
    QMovie *m_movie; //加载动态图
    bool Registering = false; //是否正在注册界面
    bool is_radioBtn=false;  // 是否点击已阅读

    QMenu *m_mu;

    /*托盘功能*/
    QSystemTrayIcon* m_sysIcon; //托盘功能  系统托盘图标的核心类，用于显示图标和处理交互事件。
    QAction* m_quit; //退出
    QAction* m_show; //恢复
    QMenu* m_menu; //托盘菜单

    /* 已保存账号内容 */
    QVector<int> m_dataLoc; //存放添加入comboBox的用户数据标号
    QStringList m_Accs; //存放用户账号
    QStringList m_Names; //存放用户名
    QStringList m_Pwds; //存放用户密码
    QStringList m_Icons; //存放用户头像位置
    QList<bool> isRemember; //记录是否记住密码00

};

#endif // LOGIN_H
