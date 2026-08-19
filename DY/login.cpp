#include "login.h"

#include "ui_h/ui_login.h"

#include <QDebug>
#include <QDir>
#include <QListView>
#include <QListWidget>
#include <QSqlError>
#include <QSqlQuery>
#include <QTimer>

#include "global.h"
Login::Login(QWidget *parent): QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);



    qDebug()<< QSqlDatabase::drivers();
    db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("192.168.88.88"); // localhost
    db.setUserName("root");
    db.setDatabaseName("test");
    db.setPassword("123456"); // 868789

    bool is_ok = db.open();

    if(!is_ok)
    {
        qDebug()<<"数据库打开失败："<<db.lastError();
        return;
    }

    ui->widget_10->setVisible(false);

    this->setWindowFlag(Qt::FramelessWindowHint,true);

    iniComboBox();

    connect(ui->lineEdit_Account,&QLineEdit::textChanged,this,&Login::on_textChanged);

    ui->label_touxiang->setPixmap(Global::CreateHeadShot("://C:/Users/22700/Desktop/DY/DY.png"));





}

Login::~Login()
{
    delete ui;
}

void Login::iniComboBox()
{
    // ✅ 1. 使用 QListWidget 代替 QListView
    QListWidget *listWidget = new QListWidget(this);
    listWidget->setEditTriggers(QAbstractItemView::NoEditTriggers); // 禁止编辑
    listWidget->setFocusPolicy(Qt::NoFocus); //设置控件不获取焦点
    listWidget->setStyleSheet("QListWidget{outline:0px;}");//，去除选中时的虚线边框
    // ✅ 3. 正确设置 QComboBox 的视图（使用 listWidget）
    ui->comboBox_Acc->setView(listWidget);
    ui->comboBox_Acc->setModel(listWidget->model()); // ✅ 关联模型

    QDir dir(Global::userPath);
    dir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
    QFileInfoList subDirs = dir.entryInfoList();

    QSqlQuery query(db);

    for (int i = 0; i < subDirs.size(); i++)
    {
        bool ok;
        quint32 acc = subDirs[i].fileName().toUInt(&ok);
        if (!ok) {
            qDebug() << "跳过非数字文件夹:" << subDirs[i].fileName();
            continue;
        }

        query.prepare("SELECT nick FROM DYACC WHERE acc = ?");
        query.addBindValue(acc);
        if (!query.exec()) {
            qDebug() << "数据库查询失败:" << query.lastError().text();
            continue;
        }

        QString path = Global::userPath + QString::number(acc) + "/" + QString::number(acc) + ".png";
        QString nick;
        if (query.next()) {
            nick = query.value(0).toString();
        } else {
            nick = "用户" + QString::number(acc);
        }

        // ✅ 2. 创建 widget 时指定父对象为 listWidget
        QWidget *widget = createWidgetItem(path, nick, listWidget);
        QListWidgetItem *item = new QListWidgetItem;
        item->setSizeHint(QSize(120, 80)); // 与 widget 大小一致
        listWidget->setItemWidget(item, widget); // ✅ 正确使用
    }


    // 可选：设置默认选中项
    if (listWidget->count() > 0) {
        ui->comboBox_Acc->setCurrentIndex(0);
    }
}

QWidget* Login::createWidgetItem(QString TXPath, QString nick, QWidget *parent)
{
    QWidget *widget = new QWidget(parent); // ✅ 父对象是 listWidget

    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(10);

    QLabel *labPix = new QLabel(widget);
    QPixmap pix = Global::CreateHeadShot(TXPath);
    labPix->setPixmap(pix);
    labPix->setFixedSize(60, 60);
    labPix->setScaledContents(true);

    QLabel *labNick = new QLabel(widget);
    labNick->setText(nick);
    labNick->setStyleSheet("font-weight: bold;");

    layout->addWidget(labPix);
    layout->addWidget(labNick);

    widget->setLayout(layout);
    widget->setFixedSize(120, 80);
    return widget;
}

void Login::on_btnLogin_clicked()
{


    quint32 m_acc = ui->lineEdit_Account->text().toInt();
    QString m_pwd = ui->lineEdit_Pwd->text();

    QString sel = QString("select acc,pwd,nick from DYACC where acc = %1").arg(m_acc);
    QSqlQuery query(db);

    if(!query.exec(sel))
    {
        qDebug()<<"查询失败！"<<db.lastError();
        return;
    }

    if(query.next())
    {


         if(!ui->radioButton->isChecked())
        {
            ui->label_tishi->setText("请仔细阅读服务条款");
            ui->widget_10->show();
            QTimer::singleShot(3000,ui->widget_10,&QWidget::hide);
        }
        else if(query.value(0).toInt()==m_acc && query.value(1).toString()==m_pwd)  //登入成功
        {
            qDebug()<<"账号："<<query.value(0).toInt()<<" 密码："<<query.value(1).toString();
            Global::acc = m_acc;
            Global::pwd = m_pwd;
            Global::nick = query.value(2).toString();

            Global::createWorkPath(Global::userPath + QString::number(m_acc)); //创建 个人用户的acc文件夹
            Global::createWorkPath(Global::userPath + QString::number(m_acc) + "/" + "friendsTX");//创建 个人用户的acc的好友头像文件夹
            Global::createWorkPath(Global::userPath + QString::number(m_acc) + "/" +"recvMsg");
            Global::TXPath = Global::userPath + QString::number(m_acc) +"/" + QString("%1").arg(m_acc) + ".png";

            emit UserLogin(login,m_acc,0,m_pwd,"");

        }
        else
        {
            ui->label_tishi->setText("密码错误，请重新输入");
            ui->widget_10->show();
            QTimer::singleShot(3000,ui->widget_10,&QWidget::hide);
        }

    }
    else
    {
        ui->label_tishi->setText("该用户不存在！ 请注册");
        ui->widget_10->show();
        QTimer::singleShot(3000,ui->widget_10,&QWidget::hide);
    }




/*


    quint32 m_acc =111;
    QString m_pwd = "111";

    Global::acc = m_acc;
    Global::pwd = m_pwd;
    Global::nick = "小新";

    Global::createWorkPath(Global::userPath + QString::number(m_acc)); //创建 个人用户的acc文件夹
    Global::createWorkPath(Global::userPath + QString::number(m_acc) + "/" + "friendsTX");//创建 个人用户的acc的好友头像文件夹
    Global::createWorkPath(Global::userPath + QString::number(m_acc) + "/" +"recvMsg");
    Global::TXPath = Global::userPath + QString::number(m_acc) +"/" + QString("%1").arg(m_acc) + ".png";


    emit UserLogin(login,111,0,"111","");

*/

     //emit UserLogin(login,111,0,"111","");
}


void Login::on_ToolBtnClose_clicked()
{
    emit logClose();
}




void Login::on_ToolBtnMin_clicked()
{
    this->showMinimized();
}

void Login::on_textChanged(const QString &text)
{
    quint32 acc = text.toInt();
     ui->label_touxiang->setScaledContents(true);

    QString sel = QString("select acc from dyacc where acc = %1").arg(acc);
    QSqlQuery q(db);
    if(!q.exec(sel))
    {
        ui->label_touxiang->setPixmap(Global::CreateHeadShot("://C:/Users/22700/Desktop/DY/DY.png"));
        return;
    }



    if( q.next())
    {
        QPixmap pix = Global::CreateHeadShot(Global::userPath + QString::number(acc) +"/" + QString("%1").arg(acc) + ".png");
        ui->label_touxiang->setPixmap(pix);
        ui->label_touxiang->setScaledContents(true);
    }
    else
    {
         ui->label_touxiang->setPixmap(Global::CreateHeadShot("://C:/Users/22700/Desktop/DY/DY.png"));
    }
}


void Login::on_radioButton_clicked(bool checked)
{

}

