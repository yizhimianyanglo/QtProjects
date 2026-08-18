#include "widget.h"
#include "mythraed.h"
#include "ui_widget.h"

#include<QtSerialPort/QSerialPortInfo>
#include<QList>
#include <QMessageBox>
#include<QDebug>
#include <QTimer>
#include<QFileDialog>
#include <QThread>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    backs=" ";

    this->setLayout(ui->verticalLayout_All);

    serialPort=new QSerialPort(this);  //创建一个QSerialPort
    serialStatus=false;

    //返回系统上可用串行端口的列表。
    QList<QSerialPortInfo> serialName=QSerialPortInfo::availablePorts();
    for(int i=0;i<serialName.size();i++)
    {
        QString portName=serialName[i].portName();//获取串行端口的名称
        ui->comboBox_SerialPort->addItem(portName); //添加到组合框中
    }

    //接收时间的定时器
    currTimer=new QTimer(this);
    //接收时间
    connect(currTimer,&QTimer::timeout,[=]() //每次定时器发出信号重新更改时间
            {

                QDateTime getSystemTime=QDateTime::currentDateTime();
                QString get=getSystemTime.toString("yyyy-MM-dd hh:mm:ss");
                ui->label_CurrentTime->setText(get);
            });


    //定时发送
    Timelysend=new QTimer(this);
    connect(Timelysend,&QTimer::timeout,[=]()
            {
                //发送内容
                on_pushButton_Send_clicked();
            });


    for(int i=1;i<=4;i++)
    {
        QString btnName=QString("pushButton_%1").arg(i);
        QPushButton *btn=findChild<QPushButton*>(btnName); //查找
        if(btn) //如果存在
        {
            btn->setProperty("btnId",i);
            button.append(btn);

            //给每个btn绑定信号槽
            connect(btn,&QPushButton::clicked,this,&Widget::on_command_button_clicked);
        }

        QString lineName=QString("lineEdit_%1").arg(i);
        QLineEdit *lineEdit=findChild<QLineEdit*>(lineName);
        if(lineEdit)
        {
            lineEdits.append(lineEdit);
        }

        QString checkBoxName=QString("checkBox_%1").arg(i);
        QCheckBox* checkBox=findChild<QCheckBox*>(checkBoxName);
        if(checkBox)
            checkBoxs.append(checkBox);
    }

    // 循环发送时 设置一个默认时间间隔
    ui->spinBox->setValue(1000); //1秒
    ui->spinBox->setSuffix("ms/次");//设置后缀
    ui->spinBox->setMaximum(100000);//设置最大时间间隔
    ui->spinBox->setMinimum(0);//设置最小
    ui->spinBox->setSingleStep(100);//设置步长
    ui->spinBox->setAccelerated(true);//设置加速
    ui->spinBox->setWrapping(true);//设置循环


    qDebug()<<"主线程的线程地址："<<QThread::currentThreadId();
    //用线程的方式循环发送
    t1=new QThread(this);
    my_thread=new MyThraed;
    my_thread->moveToThread(t1);

    connect(ui->checkBox_xunhuanfasong,&QCheckBox::stateChanged,[&](int state)
            {
        if(state==Qt::Unchecked) //取消勾选
            {
            emit stoping();
            // t1->quit();  //在主线程调用 t1->wait() 会导致主线程阻塞，可能引发死锁。应使用信号槽机制通知线程退出。
            // t1->wait();
        }
        else if(state==Qt::Checked) //勾选
        {
            emit starting();
            //t1->start();
        }
    });

    connect(this, &Widget::starting, my_thread, &MyThraed::doWork, Qt::QueuedConnection);
    connect(this, &Widget::stoping, my_thread, &MyThraed::stop, Qt::QueuedConnection);

    index=0;
    connect(my_thread,&MyThraed::finsh,this,[=]()
            {
        QLineEdit *lineEdit=lineEdits[index];
        ui->textEdit_Rev->append(lineEdit->text());
        if(backs!=lineEdit->text())
            {
            ui->textEdit_LiShiJiLu->append(lineEdit->text());
            backs=lineEdit->text();
        }
        index++;
        if(index>=4)
            {
            index=0;
        }
    }, Qt::QueuedConnection);

    //内存释放
    connect(this,&Widget::destroyed,[=]()
            {
        my_thread->deleteLater();
    });

}

Widget::~Widget()
{
    if (my_thread) {
        emit stoping(); // 先通知线程停止
        t1->quit();
        t1->wait();
        my_thread->deleteLater();
        t1->deleteLater();
    }
    delete ui;
}

void Widget::on_pushButton_SerialOpenClose_clicked()
{
    qDebug()<<"Open or close";
    if(serialStatus==false) //没被打开
    {
        //设置串口
        serialPort->setPortName(ui->comboBox_SerialPort->currentText()); //设置当前选择的串口

        //设置波特率 波特率表示每秒传输的符号数 决定了数据传输的速度。例如，9600 Baud 表示每秒传输 9600 个符号（包括所有控制位）
        serialPort->setBaudRate(ui->comboBox_BaudRate->currentText().toInt());

        //设置数据位
        serialPort->setDataBits(QSerialPort::DataBits(ui->comboBox_DataBits->currentText().toInt()));

        //设置检验位
        int ret=ui->comboBox_Parity->currentIndex();
        switch (ret)
        {
        case 0:
            serialPort->setParity(QSerialPort::NoParity);
        case 1:
            serialPort->setParity(QSerialPort::EvenParity);
        case 2:
            serialPort->setParity(QSerialPort::MarkParity);
        }

        //设置停止位
        serialPort->setStopBits(QSerialPort::StopBits(ui->comboBox_StopBits->currentText().toInt()));

        //设置流控
        serialPort->setFlowControl(QSerialPort::FlowControl(ui->comboBox_FlowControl->currentText().toInt()));


        //打开串口
        if(!serialPort->open(QIODevice::ReadWrite | QIODevice::Text))
        {
            QMessageBox::warning(this,tr("错误"),tr("串口打开失败"),QMessageBox::Ok);
            return;
        }

        //打开成功
        ui->pushButton_SerialOpenClose->setText("关闭串口");
        serialStatus=true;


    }
    else if(serialStatus==true) //串口被打开
    {
        ui->pushButton_SerialOpenClose->setText("打开串口");
        serialStatus=false;
    }
}

//点击发送
void Widget::on_pushButton_Send_clicked()
{
    int write=0;
    QByteArray lineText=ui->lineEdit_SendText->text().toUtf8();//获取的内容
    write=serialPort->write(lineText); //如果写入失败 返回-1
    if(write==-1) //写入失败
    {
        QMessageBox::warning(this,tr("失败"),tr("写入失败"),QMessageBox::Ok);
        return;
    }

    // 写入成功
    QString conText=QString::fromUtf8(lineText); //转化为QString
    ui->textEdit_Rev->append(conText);
    if(conText!=backs)// 发送的内容与上一个不同
    {
        ui->textEdit_LiShiJiLu->append(conText);
        backs=conText;
    }

    ui->textEdit_Rev->moveCursor(QTextCursor::End); //移动鼠标到末尾
    ui->textEdit_Rev->ensureCursorVisible();//确保光标是可视的  在光标被移动到文本末尾后，这行代码确保该位置对用户可见
}


//清空接收
void Widget::on_pushButton_RevClear_clicked()
{
    int ret= QMessageBox::question(this,tr("清空"),tr("确认清空后无法撤回，确认清空吗"),QMessageBox::Yes | QMessageBox::No);
    if(ret==QMessageBox::Yes)
    {
        ui->textEdit_Rev->clear();
    }
    else
    {
        return;
    }
}


//接收时间
void Widget::on_checkBox_CurrentDataTime_clicked(bool checked)
{
    if(checked) //点击
    {
        qDebug()<<"time is clied";
        currTimer->start(1000);
    }
    else  //取消勾选
    {
        currTimer->stop();
        //接收时间关闭
        ui->label_CurrentTime->clear();
    }
}


//定时发送
void Widget::on_checkBox_TimeOutSend_clicked(bool checked)
{
    if(checked)
    {
        Timelysend->start(ui->lineEdit_TimeText->text().toInt()); //启动定时发送
    }
    else //取消勾线定时发送
    {
        Timelysend->stop();
    }
}

//保存接收
void Widget::on_pushButton_SaveRev_clicked()
{
    //获取路径名
    QString fileName=QFileDialog::getSaveFileName(this,"保存文件",tr("D:/"),tr("Text (*.txt *.docx))"));

    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly| QIODevice::Text))
    {
        qDebug()<<"file open error";
        QMessageBox::warning(this,tr("打开文件"),tr("打开文件失败"),QMessageBox::Ok);
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);
    out<<ui->textEdit_Rev->toPlainText();
    file.close();
}

//right的text  内容发送
void Widget::on_command_button_clicked()
{
    QPushButton *btn=qobject_cast<QPushButton*>(sender());//获取谁发出的信号

    int id=btn->property("btnId").toInt(); //获取属性值
    QString sendName=QString("lineEdit_%1").arg(id);

    QLineEdit *lineEdit=findChild<QLineEdit*>(sendName);
    QString conText=lineEdit->text();

    ui->lineEdit_SendText->setText(conText);
    on_pushButton_Send_clicked();//发送
}

