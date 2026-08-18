#include "chatdatawidth.h"
#include "ui_chatdatawidth.h"


#include <QStandardItemModel>

ChatDataWidth::ChatDataWidth(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ChatDataWidth)
{
    ui->setupUi(this);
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

    ChatDelegate = new TMyChatDelegate(this);

    ChatDelegate->setImageSize(QSize(40,40));//设置头像的size

    ui->listView_chat->setModel(model);
    ui->listView_chat->setItemDelegate(ChatDelegate);

    ui->listView_chat->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->listView_chat->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->listView_chat->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->listView_chat->setSelectionMode(QAbstractItemView::NoSelection);


    ui->listView_chat->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);

    // 确保 ListView 内容不会影响 Splitter
    ui->listView_chat->setSizeAdjustPolicy(QAbstractScrollArea::AdjustToContents);

    ui->listView_chat->setSpacing(15);
}


