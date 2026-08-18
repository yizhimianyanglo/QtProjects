#include "addfriend.h"
#include "global.h"
#include "ui_addfriend.h"

#include <QGraphicsDropShadowEffect>
#include <QMessageBox>
#include <QPainter>

AddFriend::AddFriend(bool type, QStringList gn, QStringList umsg, QString yanzheng, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AddFriend)
    ,m_SOff(0,0)
{
    ui->setupUi(this);

    m_type=type;

    //设置背景透明
    setAttribute(Qt::WA_TranslucentBackground);
    //设置阴影边框
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(ui->frame);//创建阴影效果对象
    shadow->setOffset(0, 0);//设置阴影偏移方向
    shadow->setColor(Qt::black);//设置阴影颜色
    shadow->setBlurRadius(10);//设置模糊程度
    ui->frame->setGraphicsEffect(shadow);//应用效果到控件

    //true为发送好友申请界面，false为接收界面
    if(type == false)
    {
        //若有验证消息则添加验证消息
        if(yanzheng != "")
        {
            ui->Yanzheng->setPlainText(yanzheng);
        }

        //更改按钮文字及提示信息
        ui->YanzhengLab->setText("验证信息");
        ui->Yanzheng->setReadOnly(true); // 设置为只读模式
        ui->OkBtn->setText("同意");
        ui->NoBtn->setText("拒绝");
    }

    //设置分组名
    ui->FriCombo->addItems(gn);

    //设置用户信息
    m_acc = umsg.at(enacc).toInt();
    m_nickname = umsg.at(ennickname);
    m_sex = umsg.at(ensex);
    m_age = umsg.at(enage);
    m_location = umsg.at(enlocation);

    //将用户信息显示到界面上
    QPixmap pix = Global::CreateHeadShot(Global::AppAllUserPath() + "/" + QString::number(m_acc) + ".jpg");
    setWindowTitle("添加好友 " + m_nickname);
    ui->label_touxiang->setPixmap(pix);
    ui->AccLab->setText(QString::number(m_acc));
    ui->NickNameLab->setText(m_nickname);
    ui->SexLab->setText("性别:" + m_sex);
    ui->AgeLab->setText("年龄:" + m_age);
    ui->LocLab->setText("所在地:" + m_location);

    //设置窗口图标
    setWindowIcon(QIcon(":/lib/QQ.png"));
    //设置窗口无边框
    setWindowFlags(Qt::FramelessWindowHint);
    //设置退出该窗口时不退出主程序  子窗口关闭不影响主界面
    setAttribute(Qt::WA_QuitOnClose, false); //“用户关闭这个窗口时，程序不退出，回到主界面继续运行。”

}

AddFriend::~AddFriend()
{
    delete ui;
}
// 初始化窗口边框阴影
void AddFriend::initShadow()
{

    //QPainter painter(ui->AddFriend);
}

void AddFriend::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_SOff = event->globalPos()-this->pos();
    }

}

void AddFriend::mouseMoveEvent(QMouseEvent *event)
{

   if (event->buttons() & Qt::LeftButton) // 检查是否按住左键移动
    {
        this->move(event->globalPos() - m_SOff);
    }
}

void AddFriend::on_toBtnClose_clicked()
{
     //若为收到好友申请则关闭等同忽略该好友申请
    emit CloseAddFriend();
    this->close();
}


void AddFriend::on_toBtnMin_clicked()
{
    this->showMinimized();
}


void AddFriend::on_OkBtn_clicked()
{
    if(ui->OkBtn->text() == "完成")
    {
         QMessageBox::information(this, "提示", "您的好友添加请求已发送，请等待对方确认");
        emit CloseAddFriend("完成", m_acc, ui->FriCombo->currentText(), ui->Yanzheng->toPlainText());
    }
    else
    {
        emit CloseAddFriend("同意", m_acc, ui->FriCombo->currentText());
    }
}


void AddFriend::on_NoBtn_clicked()
{
    emit CloseAddFriend();
}

