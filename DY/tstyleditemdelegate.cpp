#include "tstyleditemdelegate.h"

#include "global.h"
#include "qapplication.h"

#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>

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
  //  QApplication::style()->drawPrimitive(QStyle::PE_PanelItemViewItem, &opt, painter);


    QVariant data = index.data(Qt::UserRole);
    if (data.canConvert<VideoInfo>())
    {
        VideoInfo info = data.value<VideoInfo>();

        QRect rect = option.rect; //当前项的矩形

        // 检查整体悬停状态
        bool isHovered = (option.state & QStyle::State_MouseOver);
        bool isSelected = (option.state & QStyle::State_Selected); //判断当前正在绘制的这个 item 是否处于“选中状态”


     //  qDebug()<<"paint 函数当前初始化： "<<info.index;


        if(isHovered)
        {
            painter->save();
            painter->setPen(Qt::NoPen);
            painter->fillRect(rect,QBrush(QColor(255,255,255,20)));
            painter->restore();
        }

        if(isSelected)
        {


            //painter->fillRect(rect,QBrush(QColor(3,57,103)));
           //  painter->save();

           // painter->setPen(Qt::NoPen);
           //  painter->setBrush(QColor(212, 78, 125,100));
           // painter->drawRect(rect);
           // painter->restore();

            painter->fillRect(rect,QBrush(QColor(200,200,200,50)));
        }


        //绘制图片

        QPixmap pix = info.cover_pix;
        QRect pixRect;

        pixRect.setRect(rect.left()+5,rect.top()+10,m_thumbnailSize.width(),m_thumbnailSize.height());//图片的矩形位置
        int radius = qMin(pixRect.width(), pixRect.height()) / 8;

        {
        painter->save();
        // 圆角半径基于最终尺寸

        QPainterPath path;
        path.addRoundedRect(pixRect,radius,radius);
        painter->setClipPath(path);
        painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        painter->drawPixmap(pixRect,pix);

        painter->restore();
        }


        int w = rect.width() - m_thumbnailSize.width()-20;
        int h = m_thumbnailSize.height()-20;
        //绘制标题文字
        QRect titleRect(pixRect.right()+10,pixRect.y()+3,w,h);
        QString title = info.title.size()>=24 ? info.title.left(24)+"..." : info.title;






        QFont font;
        font.setFamilies(QStringList{
            "Microsoft YaHei UI",
            "微软雅黑",
            "PingFang SC",
            "Arial"
        });
        font.setPointSize(10);


        /*
        enum SpacingType {
            PercentageSpacing = 0,  // 百分比间距（默认）  150 1.5倍间距     80 0.8倍间距
            AbsoluteSpacing = 1     // 绝对间距（像素） 指定固定的像素值  5.0  5像素间距    -2.0 -2像素间距（字符重叠）
        };  */


        font.setLetterSpacing(QFont::AbsoluteSpacing,1);

        painter->setFont(font);
       // painter->setPen(Qt::white);

        //判单鼠标当前的悬停的位置
        bool titleHover =
            ( hover_modelIndex.isValid()&&index == hover_modelIndex && hoverpart == HoverTitle);
        bool upHover =
            (hover_modelIndex.isValid()&&index == hover_modelIndex && hoverpart == HoverUp);



        painter->setPen(titleHover
                            ? QColor(212, 78, 125)
                            : Qt::white);


        painter->drawText(titleRect,title);




        //绘制视频信息


        //绘制play图片
        QPixmap pix_play("://images/play.png");
        QRect rect_pixplay(pixRect.right()+10,pixRect.bottom()-15,14,14);
        painter->drawPixmap(rect_pixplay,pix_play);


        //绘制playcount
        font.setPointSize(8);
        painter->setFont(font);
        painter->setPen(QPen(QColor(150,150,150)));
        QFontMetrics fm(painter->font());
        QRect rect_labPlayCount = fm.boundingRect(QRect(rect_pixplay.right()+2,rect_pixplay.top(),60,16),Qt::AlignLeft,formatCount(info.play_count));
        painter->drawText(rect_labPlayCount,formatCount(info.play_count));


        //绘制弹幕图片
        QPixmap pix_Danmu("://images/danmu.png");
        QRect rect_pixDanmu(rect_labPlayCount.right()+8,rect_labPlayCount.top(),14,14);
        painter->drawPixmap(rect_pixDanmu,pix_Danmu);

        //绘制弹幕Count
        QRect rect_labDanmuCount(rect_pixDanmu.right()+2,rect_pixDanmu.top(),60,16);
        font.setPointSize(8);
        painter->setFont(font);
        painter->setPen(QPen(QColor(150,150,150)));
        painter->drawText(rect_labDanmuCount,formatCount(info.danmu_count));



        //绘制up图片
       // QPixmap pix_up("://images/up.png");


        QPixmap pix_up = upHover
                             ? QPixmap("://images/up_select.png")
                             : QPixmap("://images/up.png");

        QRect rect_pixUP(pixRect.right()+10,rect_labDanmuCount.top()-17,16,16);
        painter->drawPixmap(rect_pixUP,pix_up);

        //绘制upN
        QRect rect_upN(rect_pixUP.right()+2,rect_pixUP.top(),100,16);
        painter->setPen(upHover
                            ? QColor(212, 78, 125)
                            : QColor(150,150,150));
      //  painter->setPen(Qt::white);

        painter->drawText(rect_upN,info.UPName);



        //在封面图片上绘制视频时长信息
        painter->save();
        QRect rect_black(pixRect.left(),pixRect.bottom()-20,pixRect.width(),22);
        QLinearGradient linearGradient(rect_black.left()+rect_black.width()/2,rect_black.bottom(),rect_black.left()+rect_black.width()/2,rect_black.bottom()-20);
        linearGradient.setColorAt(0.0,QColor(0,0,0,200));
        linearGradient.setColorAt(1.0,Qt::transparent);

        QBrush brush(linearGradient);
        painter->setBrush(brush);
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(rect_black,radius,radius);
        painter->restore();

        painter->setPen(Qt::white);
        painter->setFont(font);
        painter->drawText(rect_black,Qt::AlignRight | Qt::AlignVCenter,formatDuration(info.videoDurtion)+"  ");




    }

    painter->restore();


}


QSize TStyledItemDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(index)
   // return QSize(option.widget->width(), m_thumbnailSize.height() + 10); // 留出上下边距

    return QSize(0, m_thumbnailSize.height() + 20); // 宽度设为0让ListView自动计算
}


//  这是“Item 自己处理鼠标/键盘事件”的入口函数
bool TStyledItemDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
{

    Q_UNUSED(model)

    if (!index.isValid())
        return false;

    QRect rect = option.rect;

    QRect pixRect(rect.left()+5,
                  rect.top()+10,
                  m_thumbnailSize.width(),
                  m_thumbnailSize.height());

    QFont font;
    font.setFamilies(QStringList{
        "Microsoft YaHei UI",
        "微软雅黑",
        "PingFang SC",
        "Arial"
    });
    font.setPointSize(10);
    font.setLetterSpacing(QFont::AbsoluteSpacing,1); //字体间的间隔


    QFontMetrics fm(font);



    int w = rect.width() - m_thumbnailSize.width()-20;
    int h = m_thumbnailSize.height()-35;
    QString text = index.data(Qt::UserRole).value<VideoInfo>().title;
    text = text.size()>=24 ? text.left(24) : text;
    QRect titleRect = fm.boundingRect(QRect(pixRect.right()+10,pixRect.y()+3,w,h),Qt::TextWordWrap,text);



    QRect rect_pixUP(pixRect.right()+10,
                     pixRect.bottom()-32,
                     16,
                     16);

    QRect rect_upN(rect_pixUP.right()+2,
                   rect_pixUP.top(),
                   100,
                   16);

    if (event->type() == QEvent::MouseMove)
    {
        auto *e = static_cast<QMouseEvent*>(event);
        QPoint pos = e->pos();

        HoverPart newPart = HoverNone;

        if (titleRect.contains(pos))
            newPart = HoverTitle;
        else if (rect_upN.contains(pos) || rect_pixUP.contains(pos))
            newPart = HoverUp;

        if (hover_modelIndex != index || hoverpart != newPart)
        {
            hover_modelIndex = index;
            hoverpart = newPart;

            if (option.widget)
            {
                QWidget *w = const_cast<QWidget *>(option.widget);
                w->update(option.rect); //触发重绘
            }


        }

      //  qDebug()<<"鼠标移动事件 ， 索引："<<index.data(Qt::UserRole).value<VideoInfo>().index;
    }
    else if (event->type() == QEvent::Leave)
    {
        hover_modelIndex = QModelIndex();
        hoverpart = HoverNone;

        if (option.widget)
        {
            QWidget *w = const_cast<QWidget *>(option.widget);
            w->update(option.rect);
        }

    }

   return false;  // 不拦截事件，允许 selection
}



void TStyledItemDelegate::setThumbnailSize(const QSize &size)
{
    m_thumbnailSize = size;
}

QSize TStyledItemDelegate::thumbnailSize() const
{
    return m_thumbnailSize;
}

// 格式化持续时间为 "HH:MM:SS" 或 "MM:SS"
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

QString TStyledItemDelegate::formatCount(quint64 cnt) const
{
    int t = cnt/10000;
    int b = cnt%10000;

    if(t>0)
    {
        return QString("%1.%2万").arg(t).arg(QString::number(b).left(1));
    }
    else if(t==0)
        return QString::number(cnt);
}
