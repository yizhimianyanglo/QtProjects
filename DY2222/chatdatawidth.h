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
    explicit ChatDataWidth(QWidget *parent = nullptr);
    ~ChatDataWidth();

    // // 提供访问 UI 控件的方法
    // QLabel * getQLabel()const;
     QListView* getListView() const; //获取聊天面板
    // QTextEdit* getTextEdit() const; //获取文本输入框
    // QPushButton* getSendButton() const; //发送按钮
    // QToolButton *TBtnBiaoQing()const;
    // QToolButton *TBtnPicture()const;
    // QToolButton* TBtnFile()const;


    // 提供设置 Model 的方法
    void setChatModel(QStandardItemModel *model);

//     // 添加消息的方法
//     void addMessage(const QString &msg, bool isMyMsg = false);

// private slots:
//     void onSendButtonClicked();

private:
    QStandardItemModel *m_chatModel;

private:
    Ui::ChatDataWidth *ui;

    TMyChatDelegate *ChatDelegate;
};

#endif // CHATDATAWIDTH_H
