#include "personaldata.h"

#include "ui_personaldata.h"

#include <QGraphicsDropShadowEffect>
#include<QFileDialog>

PersonalData::PersonalData(bool isMe, int acc, QStringList UserData, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PersonalData)
{
    ui->setupUi(this);


    // 设置无边框
    this->setWindowFlags(Qt::FramelessWindowHint);
    // 设置背景透明
    this->setAttribute(Qt::WA_TranslucentBackground);

    // 若不是自己的则不显示编辑按钮且不能点击头像
    if(!isMe)
    {
          m_isMe = isMe;
        ui->EditBtn->hide();
    }
    else
    {
        m_isMe=true;
    }
    m_acc=acc;
    m_UserData = UserData;

    // 设置窗口信息
    this->setWindowIcon(QIcon(":/lib/QQ.png"));
    this->setWindowTitle(m_UserData[Dnickname]+"的资料");

    //设置阴影边框
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(ui->frame);
    shadow->setOffset(0,0);//设置阴影偏移方向
    shadow->setColor(Qt::black);
    shadow->setBlurRadius(10);
    ui->frame->setGraphicsEffect(shadow);

    /* 目前需要显示的信息并不多,需隐藏滚动条 */
    ui->scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    //设置退出该窗口时不退出主程序
    this->setAttribute(Qt::WA_QuitOnClose,false);

    // 设置头像
    QPixmap pix;
    if(isMe)
    {
        qDebug()<<Global::UserHeadShot();
        pix=Global::CreateHeadShot(Global::UserHeadShot());
    }
    else
    {
        pix = Global::CreateHeadShot(Global::AppAllUserPath()+"/"+QString::number(acc)+".jpg");
    }
    ui->HeadShotBtn->setIcon(pix);
    ui->HeadShotBtn->setIconSize(QSize(65,65));

    //    //设置昵称签名
    ui->label_name->setText(m_UserData.at(Dnickname));
    ui->label_signature->setText(m_UserData.at(Dsignature));

    //设置资料
    ui->label_acc->setText(QString::number(m_acc));
    ui->label_nickname->setText(m_UserData.at(Dnickname));
    QString sex_age_birthday = m_UserData.at(Dsex) + "  " + m_UserData.at(Dage) + "  " + m_UserData.at(Dbirthday);
    ui->label_sex_age_birthday->setText(sex_age_birthday);

    ui->Loc->setText(m_UserData.at(Dlocation));
    ui->blood->setText(m_UserData.at(Dblood_type));
    ui->work->setText(m_UserData.at(Dwork));
    ui->school->setText(m_UserData.at(Dsch_comp));

    connect(ui->MiniBtn, &QToolButton::clicked, this, &PersonalData::showMinimized); // 最小化 官方封装好的
}

PersonalData::~PersonalData()
{
    delete ui;
}

void PersonalData::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        m_offset = event->globalPos() - this->pos();
    }
    else
    {
        m_offset=QPoint();
    }
    QWidget::mousePressEvent(event);
}

void PersonalData::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons()&Qt::LeftButton && !m_offset.isNull())
    {
        this->move(event->globalPos()-m_offset);
    }
}

//剪切图片
void PersonalData::CutPhoto(QString path)
{
    QImage img;

    if(!img.load(path))
    {
        qDebug() << "图片加载失败: " << path;
        return;
    }

    int pwidth = img.width();
    int phigh = img.height();
    qDebug() << "图片高为:" << pwidth << "宽" << phigh;
    QImage cimg;

    if(pwidth == phigh)
    {
        cimg = img.copy();
        qDebug() << "图片宽高:" << cimg.width() << "," << cimg.height();
    }
    else if(pwidth > phigh)
    {
        cimg = img.copy(QRect((pwidth - phigh) / 2, 0, phigh, phigh));
        qDebug() << "截取横屏图片,图片宽高:" << cimg.width() << "," << cimg.height();
    }
    else
    {
        cimg = img.copy(QRect(0, (phigh - pwidth) / 2, pwidth, pwidth));
        qDebug() << "截取竖屏图片,图片宽高:" << cimg.width() << "," << cimg.height();
    }

    //头像统一设置为350*350
    cimg = cimg.scaled(350, 350, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    qDebug() << "图片宽高:" << cimg.width() << "," << cimg.height();

    //更新图片
    QString fileName = Global::UserHeadShot();

    //删除原来的头像
    bool ok = QFile::remove(fileName);

    if(!ok)
    {
        qDebug() << "删除头像失败";
    }

    cimg.save(fileName);//使用指定的图像文件格式和质量因子将pixmap保存到文件中。
}

void PersonalData::on_CloseBtn_clicked()
{
     emit ClosePerData(m_acc);
}

// 编辑
void PersonalData::on_EditBtn_clicked()
{
    emit ChangingData(m_UserData);
    emit ClosePerData(m_acc);
}
// 点击头像
void PersonalData::on_HeadShotBtn_clicked()
{
    if(m_isMe)
    {
        QString hsFile = QFileDialog::getOpenFileName(this, "更改头像", "", "Picture Files(*.jpg;*.jpeg;*.png)");

        if(hsFile == "")
        {
            qDebug() << "未选择图像";
            return;
        }

        //qDebug() << "修改头像; " << hsFile;
        CutPhoto(hsFile);
        emit ChangingHeadShot();
        emit ClosePerData(m_acc);
    }
    else
    {
        //qDebug() << "点击好友头像";
    }
}


