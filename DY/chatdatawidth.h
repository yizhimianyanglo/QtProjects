#ifndef CHATDATAWIDTH_H
#define CHATDATAWIDTH_H

#include <QWidget>

#include "tmychatdelegate.h"

class QListView;
class QTextEdit;
class QPushButton;
class QStandardItemModel;
class QLabel;
class QToolButton;

namespace Ui {
class ChatDataWidth;
}

class ChatDataWidth : public QWidget
{
    Q_OBJECT

public:
    explicit ChatDataWidth(QWidget *parent = nullptr,QString nick= "");
    ~ChatDataWidth();


     QListView* getListView() const; //获取聊天面板



    // 提供设置 Model 的方法
    void setChatModel(QStandardItemModel *model);
     void setChatDelegate(TMyChatDelegate *delegate);

    void iniScrollbar();//初始化 homepage页面的滑动条


    void ScrollBarToBottom();


    /* 接收的文件信息*/
    QString m_fileName;
    quint64 m_fileAllSize;
    QString m_filePath;

signals:
    void sendMsgToServer(ChatInfo typeinfo, quint32 acc, quint32 targetAcc,QString pwd,QByteArray msg);
    void sendMsgToCreate(MsgType type,QString msg);

private slots:
    void on_TBtnPicture_clicked();

    void on_TBtnFile_clicked();

    void on_btnSend_clicked();

private:
    QStandardItemModel *m_chatModel;




private:
    Ui::ChatDataWidth *ui;

  // TMyChatDelegate *ChatDelegate;

    QString m_nick;


    // QObject interface
public:
    bool eventFilter(QObject *watched, QEvent *event) override;
};

#endif // CHATDATAWIDTH_H
