#include "widget.h"
#include "ui_widget.h"

#include <QFile>
#include <QFileDialog>
#include<QDebug>
#include <QMessageBox>
#include <QStringDecoder>
#include<QFont>
#include <QShortcut>
#include <QKeyEvent>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    ui->textEdit->installEventFilter(this);

    //映射表
    mp.insert("UTF-8",QStringConverter::Utf8);
    mp.insert("UTF-16",QStringConverter::Utf16);
    mp.insert("UTF-16BE",QStringConverter::Utf16BE);
    mp.insert("UTF-16LE",QStringConverter::Utf16LE);

    //当编码格式变化时
    connect(ui->comboBox,QOverload<int>::of(&QComboBox::currentIndexChanged),this,&Widget::oncurrentIndexChanged);


    //当光标发生变化是
    connect(ui->textEdit,&QTextEdit::cursorPositionChanged,this,&Widget::onCursorPositionChanged);


   QShortcut *shortcutOpen=new QShortcut(QKeySequence(tr("Ctrl+O", "File|Open")),this);
    QShortcut *shortcutSave=new QShortcut(QKeySequence(tr("Ctrl+S","File|Save")),this);

   QShortcut *shortcutZoonIn=new QShortcut(QKeySequence(tr("Ctrl+Shift+=","File|zoomIn")),this);
    QShortcut *shortcutZoomOut=new QShortcut(QKeySequence(tr("Ctrl+Shift+-","File|zoomOut")),this);


   connect(shortcutOpen,&QShortcut::activated,[=]() //快捷方式
            {
        on_btnOpenfile_clicked();
    });

    connect(shortcutSave,&QShortcut::activated,[=]()
           {
       on_btnSaveFile_clicked();
   });

   connect(shortcutZoonIn,&QShortcut::activated,[=]()
            {
        zoomIn();
    });

    connect(shortcutZoomOut,&QShortcut::activated,[=]()
            {
                zoomOut();
            });


}

Widget::~Widget()
{
    delete ui;
}

void Widget::oncurrentIndexChanged()
{
    if(file.isOpen() || !ui->textEdit->toPlainText().isEmpty()) //文件打开或者textEdit上内容不为空
    {

        ui->textEdit->clear();  //把原来的内容清空

        QTextStream out(&file);
        out.setEncoding(mp.value(ui->comboBox->currentText()));//获取comboBox上的编码格式 进行转换
        out.seek(0);//重新让光标回到开始位置  因为打开读取完之后光标已经在最后位置 当你切换编码格式时光标还在末尾重新读取不了
        while(!out.atEnd())
        {
            QString conText=out.readLine();
            ui->textEdit->append(conText);
        }
    }
}

void Widget::onCursorPositionChanged()
{
    QTextCursor cursor=ui->textEdit->textCursor();//获取文本光标位置

    //获取光标的位置
    QString blockNum=QString::number(cursor.blockNumber()+1); //返回块位置
    QString columnNum=QString::number(cursor.columnNumber()+1);

    const QString labelMes="行号:"+blockNum+ ",列号:"+columnNum+"  ";
    ui->labelPosition->setText(labelMes); //参数为 const QString

}

void Widget::zoomIn()
{
    //获得字体信息
    QFont font=ui->textEdit->font();

    //获得字体大小
    int st=font.pointSize();

    //void QFont::setPointSize(int pointSize)

    //设置字体大小
    int newSt=st+2;
    font.setPointSize(newSt);
    ui->textEdit->setFont(font);
}

void Widget::zoomOut()
{
    //获得字体信息
    QFont font=ui->textEdit->font();

    //获得字体大小
    int st=font.pointSize();

    //void QFont::setPointSize(int pointSize)

    //设置字体大小
    int newSt=st-2;
    font.setPointSize(newSt);
    ui->textEdit->setFont(font);
}

bool Widget::eventFilter(QObject *watched, QEvent *event)
{

    if(event->type()== QEvent::Wheel)
    {
        if(QGuiApplication::keyboardModifiers()==Qt::ControlModifier)
        {
            QWheelEvent *wheelEvent=(QWheelEvent*)event;
            if(wheelEvent->angleDelta().ry()>0)
            {
                zoomIn();
            }
            else if(wheelEvent->angleDelta().ry()<0)
            {
                zoomOut();
            }
        }
        return true;
    }

    return false;
}




//打开文件
void Widget::on_btnOpenfile_clicked()
{
   QStringList fileNames= QFileDialog::getOpenFileNames(this,tr("打开文件"),tr("D:/qtStudent/QFile"),tr("Text (*.txt *.docx)"));

    ui->textEdit->clear();
   if(!fileNames.empty())
    {
        for(QString &fileName:fileNames)
       {
           file.setFileName(fileName);

               if(! file.open(QIODevice::ReadOnly | QIODevice::Text)) //打开失败
                {
                    qDebug()<<"file open error";
               }

               this->setWindowTitle(fileName+" -周良根的记事本"); //每次打开提示文件路径和标题信息
               QTextStream in(&file); //文本流
               in.setEncoding(mp.value(ui->comboBox->currentText()));
               while(!in.atEnd())
               {
                   QString str=in.readLine();
                   ui->textEdit->append(str);
               }

               //file.close();
        }
   }
   else
   {
       qDebug()<<"无选中文件";
   }
}


//保存文件
void Widget::on_btnSaveFile_clicked()
{
    //没打开了的 写了
    if(!file.isOpen())
    {
        QString fileName=QFileDialog::getSaveFileName(this,tr("Save File"),
                                                        tr("D:/qtStudent/QFile"),
                                                        tr("Text (*.txt *.docx)"));

        file.setFileName(fileName);

        if(!file.open(QIODevice::Append | QIODevice::Text))
        {
            qDebug()<<"file open error";
        }

        this->setWindowTitle(fileName+" -周良根的记事本");
    }

    QTextStream out(&file);
    out.setEncoding(mp.value(ui->comboBox->currentText()));//comboBox->currentText()Qt 中 QComboBox 类的一个常用方法，用于获取当前选中的项的文本内容。
    QString conText=ui->textEdit->toPlainText();
    out<<conText;

    QMessageBox::information(this,tr("Save File"),tr("保存成功"));

}

//关闭
void Widget::on_btnCloseFile_clicked()
{
    // isEmpty()如果字符串长度为 0（即没有字符），则返回 true；如果有任何字符（包括空白字符，如空格、制表符或换行符），则返回 false。
    if(file.isOpen() || !ui->textEdit->toPlainText().isEmpty()) //textEdit有内容
    {
        int ret=QMessageBox::warning(this,tr("提醒"),tr("你还有文件未保存"),QMessageBox::Save |
                                                                                     QMessageBox::Discard|QMessageBox::Cancel,QMessageBox::Save);


        switch(ret)
        {
        case QMessageBox::Save:
        {
            on_btnSaveFile_clicked();//调用自己已完成的保存函数
            break;
        }
        case QMessageBox::Discard: //丢弃
        {
            if(file.isOpen())//打开成功 返回true
            {
                file.close();
            }
            this->setWindowTitle("周良根的记事本"); //重新设置窗口的标题
            ui->textEdit->clear();
            break;
        }
        case QMessageBox::Cancel: //取消
        {
            break;
        }
        }
    }
    else
        ui->textEdit->clear();
}


