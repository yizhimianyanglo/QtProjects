#ifndef FINDFRIENDS_H
#define FINDFRIENDS_H

#include <QMutex>
#include <QWidget>
#include<QMouseEvent>
#include <QMessageBox>

namespace Ui {
class FindFriends;
}

class FindFriends : public QWidget
{
    Q_OBJECT

public:
    static FindFriends *createFindFriends(); // 单例模式
    FindFriends(FindFriends&)=delete; // 删除拷贝构造和赋值构造
    FindFriends operator=(FindFriends&)=delete;

    ~FindFriends();

public slots:
    void GetReply(bool type); //返回搜索结果

signals:
     void SearchingAcc(QString acc); //发送要查找的好友账号

protected:
    void mousePressEvent(QMouseEvent* event)override;
    void mouseMoveEvent(QMouseEvent *event)override;

    void closeEvent(QCloseEvent* event) override;

private slots:
    void on_btnfind_clicked();

private:
    Ui::FindFriends *ui;

    explicit FindFriends(QWidget *parent = nullptr);
    static FindFriends *m_Fir;
    static QMutex m_mutex;

    QMessageBox MsgBox;

    QPoint m_OffSet;

};

#endif // FINDFRIENDS_H
