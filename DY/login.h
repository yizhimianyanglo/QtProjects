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

    void iniComboBox();
    QWidget* createWidgetItem(QString TXPath,QString nick, QWidget *parent);




signals:
    void UserLogin(ChatInfo info,quint32 acc,quint32 targetAcc , QString pwd,QByteArray msg);

    void logClose();
private slots:
    void on_btnLogin_clicked();

    void on_ToolBtnClose_clicked();



    void on_ToolBtnMin_clicked();

    void on_textChanged(const QString& text);


    void on_radioButton_clicked(bool checked);

private:
    Ui::Login *ui;

    QSqlDatabase db;
};

#endif // LOGIN_H
