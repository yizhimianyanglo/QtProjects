#include "tstyleditemdelegate.h"

#include "global.h"
#include "qapplication.h"

#include <QPainter>

TStyledItemDelegate::TStyledItemDelegate(QObject *parent):QStyledItemDelegate(parent)
{

}

//paint函数的作用是绘制列表中的每一个项。当列表视图（如QListView、QTableView等）需要重绘一个项时，就会调用这个函数
//  const 函数只能调用其他 const 函数 !!!
void TStyledItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    //qDebug()<<"In paint";

    QStyleOptionViewItem opt = option; //复制样式选项

    /*从模型读取数据：获取 index 对应的模型数据
        填充样式选项：将数据填充到 opt 结构体中
            不进行任何绘制：只是准备数据*/
    initStyleOption(&opt, index);

    painter->save();

    // 让 Qt 绘制默认背景（包括 hover 和 selected 状态） listVIew样式表
    QApplication::style()->drawPrimitive(QStyle::PE_PanelItemViewItem, &opt, painter);


    QVariant data = index.data(Qt::UserRole);
    if (data.canConvert<VideoInfo>())
    {
        VideoInfo info = data.value<VideoInfo>();

        QRect rect = option.rect; //当前项的矩形

        // 检查整体悬停状态
        bool isHovered = (option.state & QStyle::State_MouseOver);
        bool isSelected = (option.state & QStyle::State_Selected);


        if(isHovered)
        {
            painter->fillRect(rect,QBrush(QColor(255,255,255,50)));
        }

        if(isSelected)
        {
            //background-color: rgb(3, 57, 103);

            painter->fillRect(rect,QBrush(QColor(3,57,103)));
        }


        //绘制图片
        QPixmap pix = Global::CreateRadiusborder(info.thumbnail,30);
        QRect pixRect;
        if(!isHovered)
        {

            pixRect.setRect(rect.left()+5,rect.top()+10,m_thumbnailSize.width(),m_thumbnailSize.height());//图片的矩形位置
        }
        else
        {
            pixRect.setRect(rect.left()+1,rect.top()+5,m_thumbnailSize.width()+10,m_thumbnailSize.height()+10);//图片的矩形位置
        }

        painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        painter->drawPixmap(pixRect,pix);

        int w = rect.width() - m_thumbnailSize.width()-20;
        int h = m_thumbnailSize.height()-20;
        //绘制标题文字
        QRect titleRect(pixRect.right()+10,pixRect.y()+3,w,h);
        QString title = info.title;
        painter->setFont(QFont("微软雅黑",10));

        if(!isSelected)
        painter->setPen(Qt::white);
        else
            painter->setPen(QColor(255, 105, 180));

        painter->drawText(titleRect,title);


        //绘制视频信息

        QString fileSize = formatFileSize(info.fileSize);
        QRect sz(titleRect.x(),titleRect.bottom(),w,20);
        painter->drawText(sz,Qt::AlignVCenter,fileSize);

    }

    painter->restore();


}


QSize TStyledItemDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(index)
   // return QSize(option.widget->width(), m_thumbnailSize.height() + 10); // 留出上下边距

    return QSize(0, m_thumbnailSize.height() + 20); // 宽度设为0让ListView自动计算
}

void TStyledItemDelegate::setThumbnailSize(const QSize &size)
{
    m_thumbnailSize = size;
}

QSize TStyledItemDelegate::thumbnailSize() const
{
    return m_thumbnailSize;
}

QString TStyledItemDelegate::formatDuration(qint64 seconds)const
{
    if (seconds <= 0) return "00:00";

    int hours = seconds / 3600;
    int minutes = (seconds % 3600) / 60;
    int secs = seconds % 60;

    if (hours > 0) {
        return QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
            .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    } else {
        return QString("%1:%2")
        .arg(minutes, 2, 10, QChar('0'))
            .arg(secs, 2, 10, QChar('0'));
    }

}

QString TStyledItemDelegate::formatFileSize(qint64 size)const
{
    if (size <= 0) return "0 B";

    QStringList units = {"B", "KB", "MB", "GB", "TB"};
    int unitIndex = 0;
    double fileSize = size;

    while (fileSize >= 1024 && unitIndex < units.size() - 1) {
        fileSize /= 1024;
        unitIndex++;
    }

    return QString("%1 %2")
        .arg(fileSize, 0, 'f', unitIndex > 0 ? 1 : 0)
        .arg(units[unitIndex]);
}
