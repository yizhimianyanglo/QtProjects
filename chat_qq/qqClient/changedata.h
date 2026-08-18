#ifndef CHANGEDATA_H
#define CHANGEDATA_H

#include <QWidget>


#include <QDate>  // 已添加
#include<QMouseEvent>
#include "global.h"

namespace Ui {
class ChangeData;
}

class ChangeData : public QWidget
{
    Q_OBJECT

public:
    explicit ChangeData(QStringList uD,QWidget *parent = nullptr);
    ~ChangeData();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;

signals:
    void ChangeUserDatas(QString); //更改用户资料
    void CloseEdit(); //关闭更改窗口
public slots:
    void TextChanged(); //文本改变
private slots:

    void on_btnMin_clicked();

    void on_save_clicked();


private:
    Ui::ChangeData *ui;

    bool isChanged; //是否更改信息

    QPoint m_OffSet;

};

#endif // CHANGEDATA_H
