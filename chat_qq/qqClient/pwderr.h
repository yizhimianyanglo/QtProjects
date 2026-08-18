#ifndef PWDERR_H
#define PWDERR_H

#include <QWidget>



namespace Ui {
class pwdErr;
}

class pwdErr : public QWidget
{
    Q_OBJECT

public:
    explicit pwdErr(QWidget *parent = nullptr);
    ~pwdErr();



private slots:
    void on_pushButton_2_clicked();

private:
    Ui::pwdErr *ui;

};

#endif // PWDERR_H
