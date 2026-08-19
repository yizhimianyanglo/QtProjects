#include "chatdatawidth.h"
#include "ui_h/ui_chatdatawidth.h"


#include <QDir>
#include <QFileDialog>
#include <QScrollBar>
#include <QStandardItemModel>
#include <QWheelEvent>

ChatDataWidth::ChatDataWidth(QWidget *parent, QString nick)
    : QWidget(parent),ui(new Ui::ChatDataWidth)
    , m_nick(nick)
{
    ui->setupUi(this);

    ui->btnSend->setEnabled(false);
    connect(ui->textEdit,&QTextEdit::textChanged,[=]()
            {
                //qDebug()<<"textEdit 文本发生变化";
                if(ui->textEdit->toPlainText().size()==0)
                {
                    ui->btnSend->setEnabled(false);
                }
                else
                {
                    ui->btnSend->setEnabled(true);
                }
            });

    iniScrollbar();

    ui->label->setText(m_nick); //昵称


    ui->listView_chat->scrollToBottom();



    ui->listView_chat->installEventFilter(this);



}

ChatDataWidth::~ChatDataWidth()
{
    delete ui;
}

QListView *ChatDataWidth::getListView() const
{
    return ui->listView_chat;
}

void ChatDataWidth::setChatModel(QStandardItemModel *model)
{
    if(ui->listView_chat)
    {
        ui->listView_chat->setModel(model);
    }


    //ChatDelegate->setImageSize(QSize(40,40));//设置头像的size

    ui->listView_chat->setModel(model);
    //ui->listView_chat->setItemDelegate(ChatDelegate);

    ui->listView_chat->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->listView_chat->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->listView_chat->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->listView_chat->setSelectionMode(QAbstractItemView::NoSelection);


    ui->listView_chat->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    // 确保 ListView 内容不会影响 Splitter
    ui->listView_chat->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);

    ui->listView_chat->setSpacing(15);

}

void ChatDataWidth::setChatDelegate(TMyChatDelegate *delegate)
{

    ui->listView_chat->setItemDelegate(delegate);
}

void ChatDataWidth::iniScrollbar()
{
    QString scrollBarStyle =
        "QScrollBar:vertical {"
        "background-color: rgb(14, 26, 50);"
        "width: 6px;"
        "border: none;"
        "}"
        "QScrollBar::handle:vertical {"
        "background-color: rgb(122, 175, 229);"
        "border-radius: 3px;"
        "min-height: 20px;"
        "}"
        "QScrollBar::handle:vertical:hover {"
        "background-color: rgb(150, 195, 255);"
        "border-radius: 3px;"
        "}"
        "QScrollBar::handle:vertical:pressed {"
        "background-color: rgb(100, 150, 200);"
        "}"
        "QScrollBar::sub-line:vertical, "
        "QScrollBar::add-line:vertical {"
        "height: 0px;"
        "background: none;"
        "}"
        "QScrollBar::sub-page:vertical, "
        "QScrollBar::add-page:vertical {"
        "background: none;"
        "}"
        "QScrollBar::up-arrow:vertical, "
        "QScrollBar::down-arrow:vertical {"
        "width: 0px;"
        "height: 0px;"
        "background: none;"
        "}";

    QString chatStyle = ui->listView_chat->styleSheet();
    ui->listView_chat->setStyleSheet(chatStyle+scrollBarStyle);

}

void ChatDataWidth::ScrollBarToBottom()
{
    ui->listView_chat->scrollToBottom();
}




void ChatDataWidth::on_TBtnPicture_clicked()
{
    QString dir = QDir::home().absolutePath();


    QString fileName = QFileDialog::getOpenFileName(this, "选择文件", dir, tr("Text video (*.png *.jpg *.jepg *.xpm *.mp4 *.mp3)"));

    if(!fileName.isNull())
    {
        //  void sendMsgToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg);
        emit sendMsgToServer(fileHead,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径

        //fileHead 0 size acc targetAcc fileName fileSize      fileDatas 0 filesize  fileData

        emit sendMsgToServer(fileDatas,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径

        // 记得赋值
        m_filePath = fileName;
        m_fileName = QFileInfo(m_filePath).fileName();
        m_fileAllSize = QFileInfo(fileName).size();

        emit  sendMsgToCreate(itsImage,fileName);
    }
}


void ChatDataWidth::on_TBtnFile_clicked()
{
    QString dir = QDir::home().absolutePath();


    QString fileName = QFileDialog::getOpenFileName(this, "选择文件", dir, tr("Text video (*)"));

    if(!fileName.isNull())
    {
        //  void sendMsgToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg);
        emit sendMsgToServer(fileHead,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径

        //fileHead 0 size acc targetAcc fileName fileSize      fileDatas 0 filesize  fileData

        emit sendMsgToServer(fileDatas,Global::acc,Global::targetAcc,"",fileName.toUtf8()); //msg传过去的时路径


        // 记得赋值
        m_filePath = fileName;
        m_fileName = QFileInfo(m_filePath).fileName();
        m_fileAllSize = QFileInfo(fileName).size();

        emit  sendMsgToCreate(itsFile,fileName);
    }
}


void ChatDataWidth::on_btnSend_clicked()
{
    QByteArray text = ui->textEdit->toPlainText().toUtf8();

    if(text.isNull())
    {
        return;
    }
    emit sendMsgToServer(msgHead,Global::acc,Global::targetAcc,"","");
    emit sendMsgToServer(msgDatas,Global::acc,Global::targetAcc,"",text);
    emit sendMsgToCreate(itsMsg,QString::fromUtf8(text));

    ui->textEdit->clear();
}

bool ChatDataWidth::eventFilter(QObject *w, QEvent *e)
{
    if(w == ui->listView_chat)
    {
        if(e->type() == QEvent::Wheel)
        {
            QWheelEvent  * event = static_cast<QWheelEvent*>(e);
            int delta = event->angleDelta().y();

            int step = delta / 120 * 10;
            QScrollBar *bar = ui->listView_chat->verticalScrollBar();


            if(bar)
            {bar->setValue(bar->value()-delta);qDebug()<<"IN chat wheel";}



            return true;
        }
    }


    return QWidget::eventFilter(w, e);
}

