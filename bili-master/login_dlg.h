#ifndef LOGIN_DLG_H
#define LOGIN_DLG_H

#include <QDialog>
#include <QObject>
#include <QWidget>
#include <QPaintEvent>
class MyLineEdit2;
class QStackedLayout;
class LoginDlg : public QDialog
{
    Q_OBJECT
public:
    LoginDlg(QWidget *parent);
    void paintEvent(QPaintEvent *);
public:
    void init();
    QWidget* createPanel();
private:
    QPushButton *bk_;
    MyLineEdit2 *password_edit_;
    MyLineEdit2 *checkcode_edit_;
    QStackedLayout *login_panels_;
    QPushButton *get_check_code_btn_;
};

#endif // LOGIN_DLG_H
