#include "changedata.h"
#include "ui_changedata.h"

#include <QLineEdit>
#include <QComboBox>
#include <QDateEdit>
#include <QGraphicsDropShadowEffect>
#include <QMessageBox>

ChangeData::ChangeData(QStringList uD, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ChangeData)
{
    ui->setupUi(this);

    //初始未更改
    isChanged = false;

    //设置窗口无边框
    setWindowFlags(Qt::FramelessWindowHint);

/*
    //设置背景透明
    setAttribute(Qt::WA_TranslucentBackground);
    //设置阴影边框
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(ui->frame);//创建阴影效果对象
    shadow->setOffset(0, 0);//设置阴影偏移方向
    shadow->setColor(Qt::black);//设置阴影颜色
    shadow->setBlurRadius(10);//设置模糊程度
    ui->frame->setGraphicsEffect(shadow);//应用效果到控件  */

    //初始化窗口信息
    setWindowTitle("修改资料");
    setWindowIcon(QIcon(":/lib/QQ.png"));
    // 设置退出该窗口不影响主界面
    this->setAttribute(Qt::WA_QuitOnClose,false);

   // 控制按钮是否在鼠标悬停时自动“浮起”（即显示为立体边框或高亮效果），但默认情况下不绘制背景。
    ui->btnMin->setAutoRaise(true); //默认隐藏背景，只有鼠标悬停或按下时才显示浮起效果   false:始终显示完整按钮外观（带背景色和边框）
    ui->btnClose->setAutoRaise(true);

    //初始化用户资料
    ui->nickname->setText(uD.at(Dnickname));
    ui->sex->addItem("男");
    ui->sex->addItem("女");
    ui->sex->setCurrentText(uD.at(Dsex));
    QDate date = QDate::fromString(uD.at(Dbirthday), "yyyy-MM-dd");
    ui->birthday->setDate(date );
    ui->signature->setText(uD.at(Dsignature));

    ui->location->setText(uD.at(Dlocation));
    ui->work->setText(uD.at(Dwork));
    ui->school->setText(uD.at(Dsch_comp));

    ui->blood->addItem("A型");
    ui->blood->addItem("B型");
    ui->blood->addItem("O型");
    ui->blood->addItem("AB型");
    ui->blood->addItem("未知");
    ui->blood->setCurrentText(uD.at(Dblood_type));



    // 限制用户输入 #
    QRegularExpression rx("[^#]*"); // 正则表达式  匹配除#之外的字符
    //用于根据正则表达式检查字符串   //用于验证输入值是否匹配指定的正则表达式模式
    QRegularExpressionValidator* validator = new QRegularExpressionValidator(rx, this);
    ui->nickname->setValidator(validator); // 将 的验证器设置为v
    ui->signature->setValidator(validator);
    ui->work->setValidator(validator);
    ui->school->setValidator(validator);
    ui->location->setValidator(validator);


    connect(ui->nickname,&QLineEdit::textChanged,this,&ChangeData::TextChanged);
    connect(ui->sex,&QComboBox::currentTextChanged,this,&ChangeData::TextChanged);
    connect(ui->birthday,&QDateEdit::dateChanged,this,&ChangeData::TextChanged);
    connect(ui->signature,&QLineEdit::textChanged,this,&ChangeData::TextChanged);
    connect(ui->work,&QLineEdit::textChanged,this,&ChangeData::TextChanged);
    connect(ui->school,&QLineEdit::textChanged,this,&ChangeData::TextChanged);
    connect(ui->blood,&QComboBox::currentTextChanged,this,&ChangeData::TextChanged);
    connect(ui->location,&QLineEdit::textChanged,this,&ChangeData::TextChanged);


    connect(ui->close,&QPushButton::clicked,this,&ChangeData::CloseEdit);
    connect(ui->btnClose,&QToolButton::clicked,this,&ChangeData::CloseEdit);

    //未更改时 禁用
    ui->save->setEnabled(false);
}

ChangeData::~ChangeData()
{
    delete ui;
}


void ChangeData::mousePressEvent(QMouseEvent* e)
{
    if(e->button() == Qt::LeftButton)
    {
        if(e->pos().rx()<398 && e->pos().ry()<67)
        {
            m_OffSet = e->globalPos() - this->frameGeometry().topLeft();
        }
        else
        {
            m_OffSet=QPoint();
        }
    }
    else
    {
        QWidget::mousePressEvent(e);
    }
}

void ChangeData::mouseMoveEvent(QMouseEvent* e)
{
    if(e->buttons() & Qt::LeftButton && !m_OffSet.isNull())
    {
        move(e->globalPos() - m_OffSet);
    }
    else
    {
        QWidget::mousePressEvent(e);
    }
}

void ChangeData::TextChanged()
{
    qDebug() << "已更改资料";
    isChanged = true;
    ui->save->setEnabled(true);
}


void ChangeData::on_btnMin_clicked()
{
    this->showMinimized();
}

//保存
void ChangeData::on_save_clicked()
{
    //输入有效性检查
    if(ui->nickname->text().length() > 15)
    {
        QMessageBox::warning(this, "警告", "昵称不能超过15个字!");
        return;
    }

    if(ui->signature->text().length() > 25)
    {
        QMessageBox::warning(this, "警告", "个性签名不能超过25个字!");
        return;
    }

    // 姓名##个性标签##性别##年龄##生日##所在地##血型##工作##学校或公司

    QString uDatas = ui->nickname->text() + "##";
    uDatas += ui->signature->text() + "##";
    uDatas += ui->sex->currentText() + "##";
    QString birthday = ui->birthday->text();
    //当前年份减去生日年份,计算用户年龄
    int age = QDate::currentDate().toString("yyyy/MM/dd").split("/").at(0).toInt() - birthday.split("/").at(0).toInt();
    uDatas += QString::number(age) + "##";
    uDatas += birthday + "##";
    uDatas += ui->location->text() + "##";
    uDatas += ui->blood->currentText() + "##";
    uDatas += ui->work->text() + "##";
    uDatas += ui->school->text();

    qDebug() << "Datas: " << uDatas;

    // 发送信号 会被发送给服务端
    emit ChangeUserDatas(uDatas);
    emit CloseEdit();
}



