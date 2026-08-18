#include "widget.h"
#include "ui_widget.h"

#include"denglu.h"

#include<QDataStream>
#include<QIODevice>
#include <QMessageBox>
#include<QDateTime>
#include<QColorDialog>
#include<QFileDialog>


Widget::Widget(QWidget *parent ,QString name)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    myName=name;

    this->port=9999;
    this->udpSocket=new QUdpSocket(this);//创建套接字

    //绑定端口
    //QUdpSocket::ShareAddress	允许其他套接字绑定到相同的地址和端口（允许多个程序监听同一个 UDP 端口）
    //特别是用在多客户端监听通过一个服务器端口等特别有效)
    //UdpSocket::ReuseAddressHint	提示操作系统允许重用地址，即使之前还有连接在使用它（有助于快速重启服务）（重新连接服务器）
    udpSocket->bind(this->port,QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint);

    // bind(...) 是 QUdpSocket 的成员函数，用于将套接字绑定到特定的 IP 地址和端口。如果不指定 IP 地址，默认绑定到 QHostAddress::Any，即监听所有网络接口。

    //检测到有可读信号 调用
    connect(udpSocket,&QUdpSocket::readyRead,this,&Widget::ReceiveMessage);

    //连接发送按钮
    connect(ui->sendBtn,&QPushButton::clicked,this,[=]()
            {
                sndMsg(Msg);
            });

    sndMsg(UserEnter);

    connect(this,&QWidget::destroyed,[=]() //destroyed 信号 仅在对象被 delete 时触发。
            {
                sndMsg(UserLeft);
            });
    // 退出按钮
    connect(ui->exitBtn,&QPushButton::clicked,this,[=]()
            {
                udpSocket->close();
                this->close();
                this->deleteLater();
            });

    //改变字体
    connect(ui->fontCbx,&QFontComboBox::currentFontChanged,[=](const QFont &font)
            {
                //setFont 为控件设置完整的字体对象（QFont），包括字体家族、大小、粗细、斜体等所有属性
                //setFontFamily 仅设置字体的 家族名称（如 "Arial", "Times New Roman" 等），不影响其他属性（如大小、粗细）。
                ui->msgTxEdit->setFontFamily(font.family());

                //将 键盘输入焦点 设置到 msgTxEdit 控件（通常是一个 QLineEdit 或 QTextEdit）上。用户可以直接通过键盘输入内容，而无需手动点击该控件。
                ui->msgTxEdit->setFocus();
            });

    //改变字体大小
    connect(ui->sizeCbx,&QComboBox::currentTextChanged,[=](const QString text)
            {
                ui->msgTxEdit->setFontPointSize(text.toDouble());
                ui->msgTxEdit->setFocus();
            });

    //字体加粗
    connect(ui->boldTBtn,&QToolButton::clicked,[=](bool checked)
            {
                if(checked)
                {
                    ui->msgTxEdit->setFontWeight(QFont::Bold);// 设置粗体
                }
                else
                {
                    ui->msgTxEdit->setFontWeight(QFont::Normal);
                }
            });

    //字体倾斜
    connect(ui->italicTBtn,&QToolButton::clicked,[=](bool checked)
            {
                ui->msgTxEdit->setFontItalic(checked);
                ui->msgTxEdit->setFocus();
            });

    //设置下划线
    connect(ui->underlineTBtn,&QToolButton::clicked,[=](bool checked)
            {
                ui->msgTxEdit->setFontUnderline(checked);
            });

    //设置文本颜色
    connect(ui->colorTBtn,&QPushButton::clicked,this,[=]()
            {
        //功能是打开颜色选择对话框，并将选定的颜色设置为文本编辑控件中文本的颜色。
        //调用静态函数 QColorDialog::getColor() 打开颜色选择对话框
                QColor color=QColorDialog::getColor(color,this);
                ui->msgTxEdit->setTextColor(color);
            });

    connect(ui->clearTBtn,&QPushButton::clicked,[=]()
            {
                ui->msgBrowser->clear();
            });


    // 保存
    connect(ui->saveTBtn,&QPushButton::clicked,this,[=]()
            {
        if(ui->msgBrowser->toPlainText().isEmpty())
                {
                    QMessageBox::warning(this,"提醒","内容为空");
                    return;
                }
                else
                {
                  QString filename=  QFileDialog::getSaveFileName(this,"保存","D:/qtStudent/QFile","*.text");

                    QFile file(filename);
                  if(file.open(QIODevice::WriteOnly | QIODevice::Text))
                    {
                        QTextStream in(&file);
                      in<<ui->msgBrowser->toHtml();
                        file.close();
                  }
                }
            });
}

// 发送广播信息
void Widget::sndMsg(Msgtype type)
{
    QByteArray array;
    QDataStream stream(&array,QIODevice::WriteOnly);//创建数据流 仅写方式

    //QDataStream 把数据写入 QByteArray，
    //是因为它背后绑定了一个隐式的 QBuffer，而 QBuffer 是基于内存的 QIODevice，
    //  它的作用就是让 QDataStream 可以把数据“写”到内存中 —— 也就是 QByteArray 中。
    stream<<type<<this->getName();

    switch (type) {
    case Msg:
    {
        if(ui->msgTxEdit->toPlainText().isEmpty()) //发送的聊天内容为空
        {
            QMessageBox::warning(this,"警告","发送内容为空");
            return;
        }
        stream<<this->getMsg();
        break;
    }
    case UserEnter: //用户进入
        stream<<getName();
        break;
    case UserLeft:
        stream<<getName();
        break;
    default:
        break;
    }
    //QHostAddress::Broadcast 表示目标地址是 广播地址
    // udp 书写报文 将一个 UDP 数据报（datagram）发送到广播地址（broadcast address），端口为 this->port。
    udpSocket->writeDatagram(array.data(),array.size(),QHostAddress::Broadcast,this->port);

}

QString Widget::getName()
{
    return this->myName;
}

//获取聊天信息
QString Widget::getMsg()
{
    //toHtml()它会返回当前文本编辑框中全部内容的 HTML 格式字符串。
    //这个 HTML 字符串包含了用户输入的所有富文本格式信息（比如字体、颜色、加粗、斜体、图片等）。
    QString msg=ui->msgTxEdit->toHtml();
    ui->msgTxEdit->clear();
    ui->msgBrowser->setFocus(); //让这个控件获得输入焦点，即接下来用户敲键盘时，输入的内容会被发送给这个控件。
    return msg;

    /* toPlainText()
    它会返回当前文本编辑框中的纯文本内容，即不带任何格式。
        所有富文本格式都会被去除，只保留原始字符内容。   */
}

//用户进入
void Widget::userEnter(QString username)
{    /*用于判断某个用户名是否存在于 QTableWidget 控件中
    如果表格中有这个用户名 → isEmpty == false
        如果表格中没有这个用户名 → isEmpty == true
    findItems ：这是 QTableWidget 提供的一个查找函数username 要查找的字符串   Qt::MatchExactly 匹配方式：完全匹配（默认） */
    bool isEmpty=ui->usertable->findItems(username,Qt::MatchExactly).isEmpty();

    if(isEmpty)
    {
        QTableWidgetItem *user=new QTableWidgetItem(username);
        ui->usertable->insertRow(0); //将新用户插入第0行
        ui->usertable->setItem(0,0,user); // 0行0列 插入对象
        ui->msgBrowser->setTextColor(Qt::gray);
        ui->msgBrowser->append(username+"已上线");
        ui->userNumLbl->setText(QString("当前在线人数:%1").arg(ui->usertable->rowCount()));//rowCount()/columnCount()	获取当前行数/列数

        sndMsg(UserEnter);
    }

}
//用户离开
void Widget::userLeft(QString username, QString time)
{
    //findItems(...) 返回的是一个 QList<QTableWidgetItem*>。 如果找到了多个匹配项，这个列表里就会有多个元素。
    bool isEmpty=ui->usertable->findItems(username,Qt::MatchExactly).isEmpty();

    if(!isEmpty)
    {
       /* Qt::MatchExactly	完全匹配（默认），即字符串必须完全相同
        Qt::MatchFixedString	将搜索字符串视为固定字符串，不使用通配符
        Qt::MatchContains	匹配包含搜索字符串的项
        Qt::MatchStartsWith	匹配以搜索字符串开头的项
        Qt::MatchEndsWith	匹配以搜索字符串结尾的项
        Qt::MatchCaseSensitive	匹配时区分大小写*/
        //  在 QTableWidget 中查找某个用户名 username，并获取它所在的行号（row）。
        int row=ui->usertable->findItems(username,Qt::MatchExactly).first()->row();//取出第一个匹配项

        // 删除
        ui->usertable->removeRow(row);
        //提示已经下线
        ui->msgBrowser->setTextColor(Qt::gray);
        ui->msgBrowser->append(time+": "+username+"已下线");
        //更改在线人数
        ui->userNumLbl->setText(QString("当前在线人数：%1").arg(ui->usertable->rowCount()));
    }
}

//接收通过 UDP 协议发送来的数据报文，并根据数据类型（聊天消息、用户加入、用户离开）进行相应的处理。
void Widget::ReceiveMessage()
{
    int mysize=udpSocket->pendingDatagramSize();//获取 数据报文长度
    QByteArray *array=new QByteArray(mysize,0);
    udpSocket->readDatagram(array->data(),mysize);
    QDataStream stream(array,QIODevice::ReadOnly);//创建一个 QDataStream 对象，将 QByteArray 封装成可读流。

    // 因为发送来的数据顺序是 stream<<type<<getName()<<getMsg(),收到的也是这个顺序
    int msgtype;
    stream>>msgtype;//读取数据 从流中读取第一个值作为 msgtype，表示消息的类型。
    //类型可能包括：普通聊天消息、用户进入、用户离开等

    QString name,msg;//用户名 和 聊天信息
    QString time=QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    switch(msgtype)
    {
    case Msg: //普通聊天

        stream>>name>>msg; // 从流中读取用户名 name 和消息内容 msg。

        //增加聊天记录
        ui->msgBrowser->setTextColor(Qt::blue);
        ui->msgBrowser->setCurrentFont(QFont("Times New Roman",12));
        ui->msgBrowser->append("["+name+"]"+time);
        ui->msgBrowser->append(msg);
        break;

    case UserEnter: //用户进入
        stream>>name;
        userEnter(name);
        break;
    case UserLeft: //用户离开
        stream>>name;
        userLeft(name,time);
        break;
    }
}

Widget::~Widget()
{
    delete ui;
}

// 重写关闭窗口事件
void Widget::closeEvent(QCloseEvent *event)
{
    sndMsg(UserLeft);
    udpSocket->close();
    // udpSocket->deleteLater(); //指定了父对象 不能重复删除
    // this->close(); closeEvent 已经由 this->close() 触发，再次调用 this->close() 会导致 无限递归，引发崩溃
    this->deleteLater(); //当前窗口触发destroyed 信号
}
