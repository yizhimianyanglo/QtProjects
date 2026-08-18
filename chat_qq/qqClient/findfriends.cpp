#include "findfriends.h"

#include "ui_findfriends.h"

#include <QRegularExpressionValidator>

FindFriends* FindFriends::m_Fir=nullptr;
QMutex FindFriends::m_mutex;

FindFriends::FindFriends(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FindFriends)
{
    ui->setupUi(this);

    this->setAttribute(Qt::WA_TranslucentBackground);
    ui->btnMin->setAutoRaise(true);
    ui->btnClose->setAutoRaise(true);

    // 设置无边框
    this->setWindowFlag(Qt::FramelessWindowHint);

    //设置窗口图标
    setWindowIcon(QIcon(":/lib/QQ.png"));

    //查找文本栏只能输入数字
    ui->lineEdit_acc->setValidator(new QRegularExpressionValidator(QRegularExpression("[0-9]+$")));

    connect(ui->btnMin,&QToolButton::clicked,this,&FindFriends::showMinimized);
    connect(ui->btnClose,&QToolButton::clicked,this,&FindFriends::hide);
}

FindFriends *FindFriends::createFindFriends()
{
    if(m_Fir==nullptr)
    {
        m_mutex.lock();
        if(m_Fir== nullptr)
        {
            m_Fir = new FindFriends;
        }
        m_mutex.unlock();
    }
    return m_Fir;
}

FindFriends::~FindFriends()
{   
    delete ui;
}

void FindFriends::GetReply(bool type)
{
    //返回正确为已存在该好友，返回错误为该账号未在线或不存在该账号
    if(type)
    {
        MsgBox.setText("您已添加该好友，不能重复添加!");
        MsgBox.exec();
        return;
    }
    else
    {
        MsgBox.setText("该账号未上线或不存在该账号，请确认后重新输入!");
        MsgBox.exec();
        return;
    }
}

void FindFriends::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_OffSet = event->globalPos() - this->pos();
    }
    else
    {
        m_OffSet=QPoint();
        QWidget::mousePressEvent(event);
    }
}

void FindFriends::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons() & Qt::LeftButton && !m_OffSet.isNull())
    {
        this->move(event->globalPos() - m_OffSet);
    }
    else
    {
        QWidget::mousePressEvent(event);
    }
}

void FindFriends::closeEvent(QCloseEvent *event)
{
    //关闭事件改为隐藏此窗口
    hide();
    event->ignore();
}

void FindFriends::on_btnfind_clicked()
{
    //查看是否输入账号
    QString text = ui->lineEdit_acc->text();

    if(text == "")
    {
        MsgBox.setText("未输入账号,请输入账号后再搜索");
        MsgBox.exec();
        return;
    }

    emit SearchingAcc(text);
    ui->lineEdit_acc->clear();
}

