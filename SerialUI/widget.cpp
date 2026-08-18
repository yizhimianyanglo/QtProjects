#include "widget.h"
#include "ui_widget.h"
#include<QList>
#include<QDebug>

#include<QtSerialPort/QSerialPortInfo>
#include<mycombobox.h>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QThread>
#include"customthread.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    serialPort=new QSerialPort(this);  //创建一个串行端口
    writeCntToal=0;
    readCntTotal=0;
    serialStatus=false; //判断是否打开了串口
    ui->btnSendContext->setEnabled(false);//刚开始没打开串口时，不能发送
    ui->checkBSendInTime->setEnabled(false);

    timer=new QTimer(this); //定时器
    connect(timer,&QTimer::timeout,[=]()  //定时发送
            {
                on_btnSendContext_clicked();
            });


    // 获取当前系统时间 并接收
    xianzaiTime=new QTimer(this);
    connect(ui->checkBrevTime,&QCheckBox::stateChanged,[=](int state)
            {
                if(state==Qt::Unchecked) //取消选中
                {
                    xianzaiTime->stop(); //停止计时器
                }
                else if(state==Qt::Checked)
                {
                    xianzaiTime->start(1000); //1秒
                }
            });
    connect(xianzaiTime,&QTimer::timeout,[=]()
            {
                getSysTime();//获取当前系统时间
            });



    /*将 gridLayoutGlobal 布局设置到当前窗口或控件上。
        这行代码的作用是将 Qt Designer 中设计的网格布局应用到当前窗口（this），
    确保所有在布局中添加的控件（如按钮、文本框等）能够按照设计的排列方式显示，并且在窗口大小变化时自动调整。*/
    this->setLayout(ui->gridLayoutGlobal);


    //作用是 设置名为 comboBox_boautrate 的下拉框（QComboBox）的当前选中项为第 7 个选项（因为索引从 0 开始）。
    ui->comboBox_boautrate->setCurrentIndex(6);
    ui->comboBox_databit->setCurrentIndex(3);



    //QList<QSerialPortInfo>	存储多个串口信息的对象列表
    //QSerialPortInfo::availablePorts()	静态方法，用于获取当前系统中所有可用串口
    //获取当前系统中所有可用的串口设备信息，并存储在一个 QList<QSerialPortInfo> 类型的列表中。
    QList<QSerialPortInfo> serialList=QSerialPortInfo::availablePorts();
    for(const QSerialPortInfo &serialInfo:serialList)
    {
        qDebug()<<serialInfo.portName(); //返回这个串口的名称
        //作用是将当前串口设备的名称（由 serialInfo.portName() 返回）作为一个新的选项添加到名为 comboBox_serialNum 的组合框（QComboBox）控件中
        ui->comboBox_serialNum->addItem(serialInfo.portName());
    }

    //QSerialPort::readyRead 是 Qt 框架中 QSerialPort 类提供的一个信号（signal）。当串口检测到有可读数据时，就会发出这个信号
    connect(serialPort,&QSerialPort::readyRead,this,&Widget::on_serialData_rechedToRead);


    // 当comboBox_serialNum 发生鼠标按下事件 发生检测串口槽函数
    connect(ui->comboBox_serialNum,&MyComboBox::refresh,this,&Widget::refreshSerialName);



    for(int i=1;i<=9;i++)
    {
        QString btnName=QString("pushButton_%1").arg(i);
        //findChild：这是一个模板函数，用于在 QObject 树中搜索指定类型的子对象
        //<QPushButton*>：这是模板参数，指定了要查找的对象类型
        //btnName：这是一个字符串变量，表示目标子对象的 objectName。即你想要查找的那个按钮的名字。
        QPushButton* btn=findChild<QPushButton*>(btnName);
        if(btn)
        {
            btn->setProperty("buttonId",i); //给btn设置一个属性 // 设置自定义属性
            Widget::button.append(btn);
            //给每个pushButton绑定信号槽
            connect(btn,&QPushButton::clicked,this,&Widget::on_command_button_clicked);
        }


        QString lineEditName=QString("lineEdit_%1").arg(i);
        QLineEdit* lineEdit=findChild<QLineEdit*>(lineEditName);
        lineEdits.append(lineEdit);


        QString checkBoxName=QString("checkBox_%1").arg(i);
        QCheckBox* checkBox=findChild<QCheckBox*>(checkBoxName);
        checkBoxs.append(checkBox);
    }


    //循环发送 通过定时器完成
    buttonIndex=0;
    //buttonsConTimer=new QTimer(this);
    //connect(buttonsConTimer,&QTimer::timeout,this,&Widget::buttons_handler);

    //循环发送 线程方式
    mythread=new CustomThread(this);
    connect(mythread,&CustomThread::threadTimerout,this,&Widget::buttons_handler);


}

Widget::~Widget()
{
    if (mythread)
    {
        mythread->stopThread();
        mythread->wait();
    }

    delete ui;
}

/*
ConstantValueDescription
QSerialPort::NoParity  0
QSerialPort::EvenParity  2
QSerialPort::OddParity  3
QSerialPort::SpaceParity  4
QSerialPort::MarkParity  5
*/

void Widget::on_btncloseOrOpenSerial_clicked()
{
    if(serialStatus==false)  //没被打开
    {
        //1.选择端口号
        /*ui->comboBox_serialNum->currentText()获取用户从下拉框（QComboBox）中选择的当前文本内容
    serialPort->setPortName(...)将 QSerialPort 对象绑定到指定的串口设备上。这是打开串口前必须执行的操作。*/
        serialPort->setPortName(ui->comboBox_serialNum->currentText());//设置当前选择的串口号
        //2.配置波特率
        serialPort->setBaudRate(ui->comboBox_boautrate->currentText().toInt());
        //3.配置数据位
        //QSerialPort::Data5 5  下拉框添加的是数字 5 6 7等等 要将数字转化为安全的 QSerialPort::Data6 6 将value显式转换
        serialPort->setDataBits(QSerialPort::DataBits(ui->comboBox_databit->currentText().toUInt()));
        //4.校验位（Parity Bit）是用于检测数据传输错误的一种简单机制
        switch(ui->comboBox_jiaoyan->currentIndex())  //与下拉菜单对应
        {
        case 0:
            serialPort->setParity(QSerialPort::NoParity);
            break;
        case 1:
            serialPort->setParity(QSerialPort::EvenParity);
            break;
        case 2:
            serialPort->setParity(QSerialPort::MarkParity);
            break;
        case 3:
            serialPort->setParity(QSerialPort::OddParity);
            break;
        case 4:
            serialPort->setParity(QSerialPort::SpaceParity);
            break;
        default:
            serialPort->setParity(QSerialPort::NoParity);
            break;

        }

        //5.配置停止位 主要用于标记数据帧的结束
/*QSerialPort::OneStop         1
QSerialPort::OneAndHalfStop    3
QSerialPort::TwoStop2          2 */           //下拉框是数字要转化为QSerialPort::OneStop等 显示转换 更安全
        serialPort->setStopBits(QSerialPort::StopBits(ui->comboBox_stopbit->currentText().toUInt()));
        //6.流控即流量控制（Flow Control），是串行通信中用于管理数据传输速率的一种机制，以防止发送方发送数据的速度超过接收方处理数据的能力
        //可能会导致数据丢失或溢出接收缓冲区的问题。
        QString text = ui->comboBox_fileCon->currentText();
        if (text == "无") serialPort->setFlowControl(QSerialPort::NoFlowControl);
        else if (text == "硬件流控") serialPort->setFlowControl(QSerialPort::HardwareControl);
        else if (text == "软件流控") serialPort->setFlowControl(QSerialPort::SoftwareControl);
        else {
            QMessageBox::critical(this, "错误", "流控设置无效！");
            return;
        }


        //打开串口
        if(serialPort->open(QIODevice::ReadWrite)) //可读可写方式打开
        {
            qDebug()<<"serialPort open success";    //笔记本没串口

            //打开成功后 设置的波特率数据为不能更改  不能再更改 // 禁用串口配置控件，防止用户修改已打开的串口参数
            ui->comboBox_databit->setEnabled(false);//用于控制控件是否可用。控件会变灰，并且不会响应用户的交互操作（如点击、输入等）。
            ui->comboBox_fileCon->setEnabled(false);
            ui->comboBox_jiaoyan->setEnabled(false);
            ui->comboBox_stopbit->setEnabled(false);
            ui->comboBox_boautrate->setEnabled(false);
            ui->comboBox_serialNum->setEnabled(false);
            ui->btncloseOrOpenSerial->setText("关闭串口");
            ui->btnSendContext->setEnabled(true);//打开了才能发送
            ui->checkBSendInTime->setEnabled(true);//打开串口之后可以点击定时发送
            serialStatus=true;  //赋值为true 表示打开了

        }
        else
        {
            QMessageBox msgBox;
            msgBox.setWindowTitle("打开串口失败");
            msgBox.setText("打开失败，串口可能被占用或者已占用");
            msgBox.exec();
        }
    }
    else
    {  //关闭串口
        serialPort->close();
        ui->btncloseOrOpenSerial->setText("打开串口");
        ui->comboBox_databit->setEnabled(true);//用于控制控件是否可用。
        ui->comboBox_fileCon->setEnabled(true);
        ui->comboBox_jiaoyan->setEnabled(true);
        ui->comboBox_stopbit->setEnabled(true);
        ui->comboBox_boautrate->setEnabled(true);
        ui->comboBox_serialNum->setEnabled(true);
        serialStatus=false;
        ui->btnSendContext->setEnabled(false);  //关闭串口后 不能发送
        ui->checkBSendInTime->setEnabled(false);
            //Qt::Unchecked：表示“未选中”状态。
        ui->checkBSendInTime->setCheckState(Qt::Unchecked);//setCheckState(...)：这是 QCheckBox 的方法，用来设置其当前的状态。
        timer->stop();//关闭也要停定时器
        ui->lineEditSendContext->setEnabled(true);
        ui->lineEditTimeeach->setEnabled(true);
    }
}

//点击发送 发送按键被按下
void Widget::on_btnSendContext_clicked()
{
    int writeCnt=0;

    QByteArray sendData=ui->lineEditSendContext->text().toUtf8(); //字符串转ByteArray
    //text.toUtf8() 方法会将 QString 转换为 QByteArray，而 QSerialPort::write() 直接接受这个 QByteArray 作为参数，因此这段代码是正确的。
    //如果 ui->lineEditSendContext 上的内容是 “你好这是一行测试”，那么打印出来的将是该字符串的 UTF-8 编码形式的字节表示。
//    "\xe4\xbd\xa0\xe5\xa5\xbd\xe8\xbf\x99\xe6\x98\xaf\xe4\xb8\x80\xe8\xa1\x8c\xe6\xb5\x8b\xe8\xaf\x95"  打印
    if(ui->checkBHexSend->isChecked())
    {
        QString tmp=ui->lineEditSendContext->text(); //获取内容
        //判断是否为偶数
        QByteArray tmpArray=tmp.toLocal8Bit();
        if(tmpArray.size()%2!=0) //不为偶数
        {
            ui->labelSendStatus->setText("Error Input!");
            return;
        }
        //判断是否是符合16进制的表达
        for(char c:tmpArray)
        {
            if(!std::isxdigit(c))//检查给定字符是否为十六进制数字字符
            {
                ui->labelSendStatus->setText("Error Input!");
                return;
            }
        }
        //转换成16进制发送 用户输入1 变成1 拒绝变成字符1，ASSII 49
        QByteArray arraySend=QByteArray::fromHex(tmpArray);
        writeCnt=serialPort->write(sendData);
    }
    else{
        writeCnt=serialPort->write(sendData);

    }
    // 如果返回 -1，表示写入失败（例如串口未打开、设备错误等）。
    //     否则返回的是实际写入的字节数
    if(writeCnt==-1) //写入失败
    {
        ui->labelSendStatus->setText("SendError");
    }
    else
    {
        writeCntToal+=writeCnt;
        qDebug()<<"SendData"<<sendData;
        ui->textEditRecord->append(sendData);
        ui->labelSendStatus->setText("SendOK!");
        ui->labelSendcnt->setNum(writeCntToal);//发送次数 定义一个全局变量
        ui->labelSendcnt->setText("Send:"+QString::number(writeCntToal)); // 显示发送多少数量

        if(sendData!=sendBack)  //如果发送的数据是新的 历史记录
        {
            ui->textEditRecord->append(sendData);
            sendBack=QString::fromUtf8(sendData);
        }
    }
}

//接收槽函数
void Widget::on_serialData_rechedToRead()
{
    QByteArray revData = serialPort->readAll();
    if (!revData.isEmpty())
    {
        if(ui->checkBLine->isChecked()) revData.append("\r\n");
        // 16进制显示
        if(ui->checkBHexDisplay->isChecked()) //如果被勾选
        {
            QByteArray tmpHexString=revData.toHex(); //转化成Hex
            //该方法会在当前光标位置或选中文本的位置插入指定的纯文本
            ui->textEditRev->insertPlainText(QString::fromUtf8(tmpHexString));
        }
        else  //如果不是16进制显示
        {
            QString revMessage = QString::fromUtf8(revData); // 根据实际编码选择 fromUtf8 / fromLatin1 等
            qDebug() << "Received message:" << revMessage;
            ui->textEditRev->insertPlainText(revMessage);

            readCntTotal += revData.size();  // 使用 QByteArray 的 size() 更准确
            ui->labelRevcnt->setNum(readCntTotal);
            ui->labelRevcnt->setText("Received"+QString::number(readCntTotal));
        }
    }


    //不管文字多少，都保证看到的都是末尾新发送的
    ui->textEditRev->moveCursor(QTextCursor::End); //移动光标到末尾
    ui->textEditRev->ensureCursorVisible(); //确保光标是可视的
   // ui->textEditRev->setFocus();//设置光标闪动
}

//定时发送
void Widget::on_checkBSendInTime_clicked(bool checked)
{
    qDebug()<<"check "<<checked;
    if(checked)
    {
        ui->lineEditSendContext->setEnabled(false);
        ui->lineEditTimeeach->setEnabled(false);
        timer->start(ui->lineEditTimeeach->text().toInt());

    }
    else
    {
        timer->stop();
        ui->lineEditSendContext->setEnabled(true);
        ui->lineEditTimeeach->setEnabled(true);
    }
}

//清空接收
void Widget::on_btnrevClear_clicked()
{
    ui->textEditRev->clear();
}

//保存接收
void Widget::on_btnrevSave_clicked()
{
    QString fileName= QFileDialog::getSaveFileName(this,"Save File",tr("D:/qtStudent/QFile"),tr("Text (*.txt *.docx)"));

    if(!fileName.isEmpty())
    {
        QFile file(fileName);
        if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            qDebug()<<"file open error";
            return;
        }

        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);

        out<<ui->textEditRev->toPlainText();
        file.close();
    }
}




//获取当前system 的时间
void Widget::getSysTime()
{
    QDateTime currentTime=QDateTime::currentDateTime();//获取当前系统的时间

    QString str=currentTime.toString("yyyy-MM-dd hh:mm:ss");
    qDebug()<<str;
    ui->labelCurrentTime->setText(str);
}


 //是否16进制显示
void Widget::on_checkBHexDisplay_clicked(bool checked)
{
    if(checked==true)
    {
        qDebug()<<"checkBHexDisplay_clicked true";
        //1.读取textEdit上的内容
        QString tmp=ui->textEditRev->toPlainText();// 从 textEditRev文本编辑控件中读取所有文本内容 并保存为 QString 类型的变量 tmp。
        //2.转换成Hex
        QByteArray qtmp=tmp.toUtf8(); // toUtf8 返回的是 QByteArray，Hex '61' 将 QString 转换为 UTF-8 编码的 QByteArray。
        qtmp=qtmp.toHex(); //QByteArray 的二进制数据转换为十六进制表示的字符串。
        //3.显示
        QString lastShow;
        tmp=QString::fromUtf8(qtmp);
        for(int i=0;i<tmp.size();i+=2)
        {
            lastShow+=tmp.mid(i,2)+" "; //从i位置获取2个
        }
        ui->textEditRev->setText(lastShow.toUpper());  //String "61"
    }
    else
    {
        qDebug()<<"checkBHexDisplay_clicked false";
        //1.读取textEdit上的内容
        QString tmpHexString=ui->textEditRev->toPlainText();  // QString "61"
        QByteArray tmpHexQByteArray=tmpHexString.toUtf8(); //QByteArray 61将 QString 转换成 QByteArray，因为 QByteArray::fromHex() 需要的是字节流。
        QByteArray tmpQByteString=QByteArray::fromHex(tmpHexQByteArray);//QByteArray::fromHex用于将一个表示十六进制的 QByteArray 转换为对应的二进制字节流。。
        ui->textEditRev->setText(QString::fromUtf8(tmpQByteString));//还原后的原始字节数据转回 QString，并设置回 textEditRev，从而显示原始文本内容
    }

    //不管文字多少，都保证看到的都是末尾新发送的
    ui->textEditRev->moveCursor(QTextCursor::End); //移动光标到内容末尾
    ui->textEditRev->ensureCursorVisible(); //确保光标是可视的  在光标被移动到文本末尾后，这行代码确保该位置对用户可见
}


//隐藏拓展面板
void Widget::on_btnHideTable_clicked(bool checked)
{
    if(checked)
    {
        qDebug()<<checked<<"真";
        ui->btnHideTable->setText("拓展面板");
        ui->groupBoxTexts->hide(); //隐藏小组件。此函数等效于 setVisible （false）。
    }
    else
    {
        qDebug()<<checked<<"假";
        ui->btnHideTable->setText("隐藏面板面板");
        ui->groupBoxTexts->show();
    }

}


void Widget::on_btnHideHistory_clicked(bool checked)
{
    if(checked) //点击了隐藏历史
    {
        ui->btnHideHistory->setText("显示历史");
        ui->groupBoxRecord->hide();
    }
    else
    {
        ui->btnHideHistory->setText("隐藏历史");
        ui->groupBoxRecord->show();
    }
}

//刷新串口信息的槽函数
void Widget::refreshSerialName()
{
    qDebug()<<"refresh";
    ui->comboBox_serialNum->clear();
    QList<QSerialPortInfo> serialList=QSerialPortInfo::availablePorts();
    for(const QSerialPortInfo &serialInfo:serialList)
    {
        qDebug()<<serialInfo.portName(); //返回这个串口的名称
        //作用是将当前串口设备的名称（由 serialInfo.portName() 返回）作为一个新的选项添加到名为 comboBox_serialNum 的组合框（QComboBox）控件中
        ui->comboBox_serialNum->addItem(serialInfo.portName());
    }
    ui->labelSendStatus->setText("Com Refresh!");
}

void Widget::on_command_button_clicked()
{
    /*qobject_cast<T*>(obj)	安全地将 obj 转换为 T 类型指针 类似 C++ 的 dynamic_cast，但它是 Qt 自己实现的，专门用于 QObject 派生类之间的转换。
    sender()
        作用：这是 Qt 提供的一个函数，用于在槽函数中获取发出当前信号的 QObject 对象指针。
        返回值：QObject* 类型，表示发送信号的对象。*/
    QPushButton *btn=qobject_cast<QPushButton*>(sender()); //获取谁发出的信号

    if(btn)
    {
        // /调用 Qt 控件的 property() 方法，获取名为 "buttonId" 的属性值。toInt():将属性值转化为int 注意:如果属性值是字符串123,那它转化为int
        int id=btn->property("buttonId").toInt(); //因为开始时设置了该属性 现在通过"buttonId"拿到对应的Id
        QString lineEditName=QString("lineEdit_%1").arg(id); //获取发出信号的lineEdit的Name


        QLineEdit *lineEdit= findChild<QLineEdit*>(lineEditName);
        if(lineEdit)
        {

            QString conText=lineEdit->text();
            if(conText.size()<=0) return;

            ui->lineEditSendContext->setText(conText);
        }

        QString hexName=QString("checkBox_%1").arg(id);
        QCheckBox *hex=findChild<QCheckBox*>(hexName);
        if(hex)
            ui->checkBHexSend->setChecked(hex->isChecked());//如果设置Hex发送 那么hex要打开

        on_btnSendContext_clicked(); //发送
    }

}


void Widget::buttons_handler()
{
    if(buttonIndex<button.size())
    {
        QPushButton *btnTmp=button[buttonIndex];

        emit btnTmp->clicked();  //发出这个按钮的 点击信号
        buttonIndex++;
    }
    else
    {
        buttonIndex=0;
    }

    //     //让当前线程暂停执行一段时间，暂停的时间长度由一个 QSpinBox 控件的值决定
    //     QThread::msleep(ui->spinBox->text().toInt()); //我们不能再qt的UI线程中延时，否则导致页面刷新问题

}


//循环发送
void Widget::on_checkBox_send_clicked(bool checked)
{
    if(checked)  //循环发送被checked的时
    {
        ui->spinBox->setEnabled(false);
        mythread->start(); //启动线程
        // buttonsConTimer->start(ui->spinBox->text().toUInt());
    }
    else
    {
        ui->spinBox->setEnabled(true);
        mythread->terminate(); //延时结束进程
        //buttonsConTimer->stop();
    }
}

//重置
void Widget::on_btnInit_clicked()
{
    QMessageBox msgBox;
    msgBox.setWindowTitle("提示");
    msgBox.setIcon(QMessageBox::Question);
    msgBox.setText("重置列表不可逆，确认是否重置");
    //msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No); //设置按键

    // 自定义选择按钮
    QPushButton *YesButton=msgBox.addButton("是",QMessageBox::YesRole);
    QPushButton *NoButton=msgBox.addButton("否",QMessageBox::NoRole);
    msgBox.exec();
    if(msgBox.clickedButton()==YesButton)
    {
        qDebug()<<"YesButton";
        // 遍历lineEdit 并清空
        for(int i=0;i<lineEdits.size();i++)
        {
            lineEdits[i]->clear();
        }
        //遍历checkBox 并取消勾选
        for(int i=0;i<checkBoxs.size();i++)
        {
            checkBoxs[i]->setChecked(false);
        }
    }
    else
    {
          qDebug()<<"NoButton";
    }
}


//保存
void Widget::on_btnSave_clicked()
{
    int ret=QMessageBox::question(this,tr("询问"),tr("确定保存？"),QMessageBox::Yes | QMessageBox::No,QMessageBox::Yes);
    if(ret==QMessageBox::Yes)
    {

        QString fileName=QFileDialog::getSaveFileName(this,tr("保存文件"),tr("D:/"),tr("文本类型 (*.Txt)"));

        QFile file(fileName);
        if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
        {
            qDebug()<<"file open error";
            return;
        }
        QTextStream out(&file);
        for(int i=0;i<lineEdits.size();i++)
        {
            out<<checkBoxs[i]->isChecked()<<","<<lineEdits[i]->text()<<"\n";
        }
        file.close();
    }
    else if(ret==QMessageBox::No)
    {
        return;
    }
}

//载入
void Widget::on_btnLoad_clicked()
{
    QString fileName=QFileDialog::getOpenFileName(this,tr("打开文件"),tr("D:/"),tr("文本类型 (*.txt)"));

    if(!fileName.isEmpty())
    {
        QFile file(fileName);
        if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            qDebug()<<"file open error";
            return;
        }


        QTextStream in(&file);
        int i=0;
        while(!in.atEnd() && i<=9)
        {
            QString conText=in.readLine(); //一行一行读
            QStringList parts=conText.split(",");
            if(parts.count()==2)
            {
                checkBoxs[i]->setChecked(parts[0].toInt());
                lineEdits[i]->setText(parts[1]);
            }
            i++;
        }
    }
}

