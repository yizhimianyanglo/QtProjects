#include "tmyfrinendsstyleditemdelegate.h"

#include "friends.h"
#include "global.h"

#include <QApplication>
#include <QPainter>

TMyFrinendsStyleditemDelegate::TMyFrinendsStyleditemDelegate(QObject *parent)
    : QStyledItemDelegate{parent}
{

}

//paint函数的作用是绘制列表中的每一个项。当列表视图（如QListView、QTableView等）需要重绘一个项时，就会调用这个函数
//  const 函数只能调用其他 const 函数 !!!

void TMyFrinendsStyleditemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{

    //qDebug()<<"In friends paint";
    QStyleOptionViewItem opt = option;

    initStyleOption(&opt,index);// 初始化样式选项数据

    // 移除焦点状态，避免蓝色边框
    opt.state &= ~QStyle::State_HasFocus;
    painter->save();

    // 让 Qt 绘制默认背景（包括 hover 和 selected 状态） listVIew样式表
   // QApplication::style()->drawPrimitive(QStyle::PE_PanelItemViewItem, &opt, painter);

    painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    QVariant data = index.data(Qt::UserRole);
    if(data.canConvert<FriendInfo>()) //判断能否转换
    {
        FriendInfo info = data.value<FriendInfo>(); //转换

        QRect rect = opt.rect; //总大的边框

        bool isHovered = (option.state & QStyle::State_MouseOver); //判断鼠标是否悬停
        bool isSelected = (option.state & QStyle::State_Selected);

        painter->setPen(Qt::NoPen);

        if(isHovered)
        {
            painter->fillRect(rect,QBrush(QColor(255,255,255,50)));
        }

        if(isSelected)
        {
            painter->fillRect(rect,QBrush(QColor(255,255,255,70)));
        }

       // QPixmap TX = Global::CreateRadiusborder(info.TouXiang,20);
        QPixmap TX = info.TouXiang.scaled(QSize(40,40),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);

        // 绘制头像
        QRect rect_TX;
        rect_TX.setRect(rect.left()+10,rect.top()+10,m_image.width(),m_image.width());

        painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        painter->drawPixmap(rect_TX,TX);


        // 绘制昵称
        QString m_nick = info.nickName;
        quint8 w = rect.width() - rect_TX.right() - 15;
        quint8 h = m_image.height()/2;
        QRect rect_nick(rect_TX.right()+10,rect_TX.top()+1,w,h);

        painter->setFont(QFont("微软雅黑",10));
        painter->setPen(Qt::white);
        painter->drawText(rect_nick,m_nick);

        // 消息
        quint16 width = option.rect.right() - rect_nick.left()-10;
        QRect TextRect(rect_nick.left(),rect_nick.bottom()+5,width,12);
        painter->setFont(QFont("微软雅黑",8));
        QString text = info.lastStr.size()>10 ? info.lastStr.left(10)+ "..." : info.lastStr.left(info.lastStr.size());
        painter->drawText(TextRect,text);

        //时间
        QRect rect_time(rect.right()-10,rect.top()-5,10,10);
        painter->setFont(QFont("微软雅黑",6));
        painter->drawText(rect_time,info.lastMessageTime.toString("mm:ss"));
    }


    painter->restore();



}

QSize TMyFrinendsStyleditemDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(index);
    Q_UNUSED(option);

    return QSize(0,m_image.height()+20); // 宽度设为0让ListView自动计算
}

void TMyFrinendsStyleditemDelegate::setImageSize(const QSize &size)
{
    m_image = size;
}



QSize TMyFrinendsStyleditemDelegate::imageSize() const
{
    return m_image;
}
