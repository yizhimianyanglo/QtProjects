#ifndef ADDFRIEND_H
#define ADDFRIEND_H

#include <QMouseEvent>
#include <QWidget>

namespace Ui {
class AddFriend;
}

class AddFriend : public QWidget
{
    Q_OBJECT

public:
    explicit AddFriend(bool type, QStringList gn, QStringList umsg, QString yanzheng = "", QWidget* parent = nullptr);
    ~AddFriend();

protected:
    void initShadow();//初始化窗口边框阴影

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
private slots:
    void on_toBtnClose_clicked();

    void on_toBtnMin_clicked();

    void on_OkBtn_clicked();

    void on_NoBtn_clicked();
signals:
    void CloseAddFriend(QString type = "", int acc = -1, QString GpNa = "", QString yanzheng = ""); //向主窗口发送好友申请操作信息

private:
    Ui::AddFriend *ui;

    // 添加好友窗口用户资料
    enum umsg {enacc=0, ennickname, ensex, enage, enlocation };
     bool m_type; //true为发送好友申请界面，false为接收界面

    /* 想添加的用户信息 */
    int m_acc; //账号
    QString m_nickname; //昵称
    QString m_sex; //性别
    QString m_age; //年龄
    QString m_location; //所在地

    QPoint m_SOff;
};

#endif // ADDFRIEND_H
