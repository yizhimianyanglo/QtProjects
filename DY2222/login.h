#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QObject>

#include <QSqlDatabase>

#include "global.h"




namespace Ui {
class Login;
}

class Login : public QWidget
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();


signals:
    void UserLogin(ChatInfo info,quint32 acc,quint32 targetAcc , QString pwd,QByteArray msg);
private slots:
    void on_btnLogin_clicked();

private:
    Ui::Login *ui;

    QSqlDatabase db;
};

#endif // LOGIN_H
