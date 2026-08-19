#include "tmychatdelegate.h"
#include "qpainterpath.h"

#include <QEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QDesktopServices>

TMyChatDelegate::TMyChatDelegate(QObject *parent)
    : QStyledItemDelegate{parent}
{}


void TMyChatDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QStyleOptionViewItem opt = option;

    initStyleOption(&opt,index);// 初始化样式选项数据

    // 移除焦点状态，避免蓝色边框
    opt.state &= ~QStyle::State_HasFocus;

    painter->save();

    painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    QVariant data = index.data(Qt::UserRole);
    if(data.canConvert<MsgSendorRecv>())
    {
        MsgSendorRecv info = data.value<MsgSendorRecv>();//获取数据


        QRect rectTime;
        // 总是留出时间气泡区域，高度为32像素（12文字+20间隔）
        rectTime.setRect(option.rect.left() + option.rect.width()/2 - 50, option.rect.top(), 100, 12);

        bool showTime = false;
        QString timeStr;

        // 使用智能时间显示逻辑
        qint64 diffSeconds = info.time1Totime2; // 秒数差

        // 获取当前日期和消息日期
        QDateTime currentTime = QDateTime::currentDateTime();
        QDateTime msgTime = info.time;
        QDate currentDate = currentTime.date();
        QDate msgDate = msgTime.date();

        // 判断日期差
        int daysDiff = currentDate.daysTo(msgDate); // 注意：如果msgDate更早，daysDiff是负数
        daysDiff = qAbs(daysDiff); // 取绝对值

        if(msgDate == currentDate) // 今天
        {
            showTime = true;
            timeStr = msgTime.toString("HH:mm");
        }
        else if(msgDate == currentDate.addDays(-1)) // 昨天
        {
            showTime = true;
            timeStr = QString("昨天 %1").arg(msgTime.toString("HH:mm"));
        }
        else if(msgDate == currentDate.addDays(-2)) // 前天
        {
            showTime = true;
            timeStr = QString("前天 %1").arg(msgTime.toString("HH:mm"));
        }
        else if(msgDate.year() == currentDate.year()) // 同一年但不是昨天/前天
        {
            showTime = true;
            timeStr = msgTime.toString("M月d日");
        }
        else // 不同年
        {
            showTime = true;
            timeStr = msgTime.toString("yyyy年M月d日");
        }


        if(showTime)
        {
            painter->setPen(QColor(142, 142, 142));
            painter->setFont(QFont("微软雅黑",8));
            painter->drawText(rectTime, Qt::AlignCenter, timeStr);  // 居中对齐
        }

        // 消息内容从时间气泡下方20像素开始，即从option.rect.top()+32开始
        QRect optRect(option.rect.x(), option.rect.top() + 32, option.rect.width(), option.rect.height()-32);


        MsgType type = info.msgtype;
        Direction dirtion = info.dirtion; //方向


        if(type == itsMsg)
        {
            if(dirtion == In) //接收信息
            {

                // 绘制头像
                QRect rect_tx(QRect(optRect.left()+10, optRect.top()+10, m_image.width(), m_image.height()));
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(rect_tx, info.TX);


                QFont font;
                font.setFamilies(QStringList{
                    "Microsoft YaHei UI",
                    "微软雅黑",
                    "PingFang SC",
                    "Arial"
                });
                font.setPointSize(12);
                painter->setFont(font);
              //  painter->setFont(QFont("微软雅黑", 12));
                painter->setPen(QPen(Qt::white));

                QFontMetrics fm(painter->font());

                // 定义内边距
                const quint16 horizontalPadding = 10;  // 水平内边距
                const quint16 verticalPadding = 8;     // 垂直内边距

                // 计算可用的文本宽度
                quint16 availableWidth = optRect.width()/2 - rect_tx.width() - 20 - 2*horizontalPadding;
                QRect availableRect(rect_tx.right() + 10 + horizontalPadding,
                                    optRect.top() + verticalPadding+8,
                                    availableWidth,
                                   optRect.height() - 2*verticalPadding);

                // 计算文本边界
                QRect textRect = fm.boundingRect(availableRect, Qt::TextWordWrap, info.text);

                // 创建气泡矩形（包含内边距）  外边框
                QRect bubbleRect(textRect.left() - horizontalPadding,
                                 textRect.top() - verticalPadding,
                                 textRect.width() + 2 * horizontalPadding,
                                 textRect.height() + 2 * verticalPadding);

                // 绘制气泡背景
                painter->setPen(Qt::NoPen);
                painter->setBrush(QColor(46,46,46));
                painter->drawRoundedRect(bubbleRect,5,5);


                // 绘制文本
                painter->setPen(Qt::white);
               painter->setFont(QFont("微软雅黑",11));
                font.setPointSize(11);

               // painter->setFont(font);
                painter->drawText(textRect, Qt::TextWordWrap, info.text);

            }//62, 181, 117
            else if(dirtion == Out)
            {

                // 定义内边距
                const quint16 horizontalPadding = 10;  // 水平内边距
                const quint16 verticalPadding = 8;     // 垂直内边距

                // 绘制头像
                QRect rect_tx(QRect(optRect.right()-10-m_image.width(),
                                    optRect.top()+10,
                                    m_image.width(),
                                    m_image.height()));
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(rect_tx, info.TX);

                painter->setFont(QFont("微软雅黑", 12));
                painter->setPen(QPen(Qt::white));

                // 计算文本区域
                QFontMetrics fm(painter->font());
                quint16 maxTextWidth = optRect.width()/2 - rect_tx.width() - 20 - 2*horizontalPadding;

                // 计算文本边界
                QRect textRect = fm.boundingRect(0, 0, maxTextWidth, 999999, Qt::TextWordWrap, info.text);

                // 计算气泡位置（在头像左边）
                QRect bubbleRect(rect_tx.left() - textRect.width() - 20 - 2*horizontalPadding,
                                 rect_tx.top(),  // 调整垂直位置
                                 textRect.width() + 2 * horizontalPadding,
                                 textRect.height() + 2 * verticalPadding);

                // 确保气泡不会超出左边界
                if (bubbleRect.left() < optRect.left() + 10) {
                    bubbleRect.setLeft(optRect.left() + 10);
                }


                // 绘制圆角边框
                painter->setPen(Qt::NoPen);
                painter->setBrush(QColor(62, 181, 117));
                painter->drawRoundedRect(bubbleRect,5,5);

                // 用fill 会填充圆角成直角
               // painter->fillRect(bubbleRect, QBrush(QColor(62, 181, 117)));

                // 绘制文本
                QRect textDrawRect = bubbleRect.adjusted(horizontalPadding, verticalPadding,
                                                         -horizontalPadding, -verticalPadding);
                painter->setPen(QPen(Qt::white));


                QFont font;
                font.setFamilies(QStringList{
                    "Microsoft YaHei UI",
                    "微软雅黑",
                    "PingFang SC",
                    "Arial"
                });
                font.setPointSize(11);
                //painter->setFont((font));

               painter->setFont(QFont("微软雅黑",11));

                painter->drawText(textDrawRect, Qt::TextWordWrap, info.text);

            }
        }
        else if(type == itsImage)
        {
            if(dirtion==In)
            {
                // 绘制头像
                QRect rect_tx(QRect(optRect.left()+10, optRect.top()+10, m_image.width(), m_image.height()));
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(rect_tx, info.TX);

                painter->setFont(QFont("微软雅黑", 12));
                painter->setPen(QPen(Qt::white));

                //绘制图片
                quint32 pixWidth = info.cachedImageSize.width();
                quint32 pixHeight = info.cachedImageSize.height();
                QRect imageRect(rect_tx.right()+10,rect_tx.top()+2,pixWidth,pixHeight);
                painter->setPen(Qt::NoPen);
                painter->drawPixmap(imageRect,info.pix);
            }
            else if(dirtion == Out)
            {
                // 绘制头像
                QRect rect_tx(QRect(optRect.right()-10-m_image.width(), optRect.top()+10, m_image.width(), m_image.height()));
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(rect_tx, info.TX);

                // painter->setFont(QFont("微软雅黑", 12));
                // painter->setPen(QPen(Qt::white));


                //绘制图片
                quint32 pixWidth = info.cachedImageSize.width();
                quint32 pixHeight = info.cachedImageSize.height();
                QRect imageRect(rect_tx.left()-10-pixWidth,rect_tx.top()+2,pixWidth,pixHeight);
                painter->setPen(Qt::NoPen);
                painter->drawPixmap(imageRect,info.pix);
            }
        }
        else if(type == itsFile)
        {
            if(dirtion == In)
            {
                // 绘制头像（在左侧）
                QRect rect_tx(optRect.left() + 10, optRect.top() + 10, m_image.width(), m_image.height());
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(rect_tx, info.TX);

                // 定义内边距
                const int horizontalPadding = 10;
                const int verticalPadding = 8;

                // 定义气泡宽度（可调整）
                const int width = 250;

                // 计算可用宽度（确保不为负）
                int availableWidth = qMax(0, optRect.width() - rect_tx.width() - 40 - 2 * horizontalPadding);
                availableWidth = qMin(availableWidth, width); // 限制最大宽度

                // 为文件图标预留空间（40px）
                const int iconWidth = 40;

                // 内矩形（文本区域） - 减去图标宽度
                QRect rect_All(rect_tx.right() + 10 + horizontalPadding,
                               optRect.top() + verticalPadding,
                               availableWidth - iconWidth, // 减去图标宽度
                               optRect.height() - 2 * verticalPadding);

                // 外层气泡矩形（包含内边距）
                QRect rect_Out = rect_All.adjusted(-horizontalPadding, -verticalPadding, horizontalPadding, verticalPadding);

                // 绘制气泡背景（圆角）
                painter->setPen(Qt::NoPen);
                painter->setBrush(QColor(46, 46, 46));
                painter->drawRoundedRect(rect_Out, 10, 10);

                // 修复1：正确转换文件名编码
                QString fileName = info.fileName;

                // 绘制文件名
                painter->setFont(QFont("微软雅黑", 10));
                painter->setPen(Qt::white);
                QFontMetrics fm(painter->font());

                // 计算文本边界（自动换行）
                QRect availableRect = fm.boundingRect(
                    QRect(0, 0, rect_All.width(), rect_All.height()),
                    Qt::TextWordWrap,
                    fileName
                    );

                // 垂直居中计算
                int textY = rect_All.top() + (rect_All.height() - availableRect.height()) / 2;
                QRect textRect(rect_All.left(), textY-5, rect_All.width()-iconWidth-10, availableRect.height());

                // 绘制文件名
               // qDebug()<<"In paint 文件名: "<<fileName;
                fileName = fileName.size()>33 ? fileName.left(33)+"..." : fileName;
                painter->drawText(textRect, Qt::TextWordWrap, fileName);

                // 绘制文件图标（在文件名右侧预留空间）
                //quint16 iconHeight = QPixmap(info.pix).scaledToWidth(40,Qt::SmoothTransformation).height();
                quint16 iconHeight = info.pix.height();
                QRect iconRect(rect_All.right()-iconWidth-5,
                               rect_All.top() + (rect_All.height() - iconWidth) / 2,
                               iconWidth, iconHeight);
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(iconRect,info.pix);
                //painter->fillRect(iconRect,QColor(255,255,255));

                // 绘制文件大小
                painter->setPen(QColor(148, 148, 148));
                painter->setFont(QFont("微软雅黑", 8));
                QString fileSize = formatFileSize(info.fileAllSize);
                QRect sizeRect(textRect.left(), textRect.bottom() + 6, textRect.width(), 12);
                painter->drawText(sizeRect, fileSize);

            }
            else if(dirtion == Out)
            {
                // 绘制头像（在右侧）
                QRect rect_tx(optRect.right() - 10-m_image.width(),optRect.top() + 10, m_image.width(), m_image.height());
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(rect_tx, info.TX);

                // 定义内边距
                const int horizontalPadding = 10;
                const int verticalPadding = 8;

                // 定义气泡宽度（可调整）
                const int width = 250;

                // 计算可用宽度（确保不为负）
                int availableWidth = qMax(0, optRect.width() - rect_tx.width() - 40 - 2 * horizontalPadding);
                availableWidth = qMin(availableWidth, width); // 限制最大宽度

                // 为文件图标预留空间（40px）
                const int iconWidth = 40;

                // 内矩形（文本区域） - 减去图标宽度
                QRect rect_All(rect_tx.left() - 10 - horizontalPadding-(availableWidth - iconWidth),
                              optRect.top() + verticalPadding,
                               availableWidth - iconWidth, // 减去图标宽度
                               optRect.height() - 2 * verticalPadding);

                // 外层气泡矩形（包含内边距）
                QRect rect_Out = rect_All.adjusted(-horizontalPadding, -verticalPadding, horizontalPadding, verticalPadding);

                // 绘制气泡背景（圆角）
                painter->setPen(Qt::NoPen);
                painter->setBrush(QColor(46, 46, 46));
                painter->drawRoundedRect(rect_Out, 10, 10);


                QString fileName = info.fileName;

                // 绘制文件名
                painter->setFont(QFont("微软雅黑", 10));
                painter->setPen(Qt::white);
                QFontMetrics fm(painter->font());

                // 计算文本边界（自动换行）
                QRect availableRect = fm.boundingRect(
                    QRect(0, 0, rect_All.width(), rect_All.height()),
                    Qt::TextWordWrap,
                    fileName
                    );

                // 垂直居中计算
                int textY = rect_All.top() + (rect_All.height() - availableRect.height()) / 2;
                QRect textRect(rect_All.left(), textY-5, rect_All.width()-iconWidth-10, availableRect.height());

                // 绘制文件名
                // qDebug()<<"In paint 文件名: "<<fileName;
                fileName = fileName.size()>33 ? fileName.left(33)+"..." : fileName;
                painter->drawText(textRect, Qt::TextWordWrap, fileName);

                // 绘制文件图标（在文件名右侧预留空间）
                quint16 iconHeight = info.pix.height();
                QRect iconRect(rect_All.right()-iconWidth-5,
                               rect_All.top() + (rect_All.height() - iconWidth) / 2,
                               iconWidth, iconHeight);
                painter->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
                painter->drawPixmap(iconRect,info.pix);
                //painter->fillRect(iconRect,QColor(255,255,255));

                // 绘制文件大小
                painter->setPen(QColor(148, 148, 148));
                painter->setFont(QFont("微软雅黑", 8));
                QString fileSize = formatFileSize(info.fileAllSize);
                QRect sizeRect(textRect.left(), textRect.bottom() + 6, textRect.width(), 12);
                painter->drawText(sizeRect, fileSize);

            }

        }
    }

    painter->restore();

}


bool TMyChatDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
{
    if (event->type() == QEvent::MouseButtonPress) {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            // 获取消息数据
            QVariant data = index.data(Qt::UserRole);
            if (!data.canConvert<MsgSendorRecv>()) {
                return QStyledItemDelegate::editorEvent(event, model, option, index);
            }

            MsgSendorRecv msgInfo = data.value<MsgSendorRecv>();

            // 重新计算点击区域（必须在editorEvent中重新计算，不能使用全局变量）
            Direction dir = msgInfo.dirtion;
            QRect opt(option.rect);
            QRect clickableRect;
            quint32 w,h;
            if(msgInfo.msgtype == itsImage && !msgInfo.filePath.isEmpty())
            {
                w = msgInfo.cachedImageSize.width();
                h = msgInfo.cachedImageSize.height();
            }
            else if(msgInfo.msgtype == itsFile && !msgInfo.filePath.isEmpty())
            {
                w = 220;
                h = opt.height()-20;
            }
            if(dir == In)
            {
                clickableRect.setRect(opt.left()+60,opt.top()+11,w,h);
            }
            else if(dir == Out)
            {
                clickableRect.setRect(opt.right()-60-w,opt.top()+10,w,h);
            }



            // 检查点击是否在气泡区域内
            if (clickableRect.contains(mouseEvent->pos()))
            {
                // 处理点击
                if (msgInfo.msgtype == itsImage && !msgInfo.filePath.isEmpty())
                {
                    // 使用系统默认图片查看器打开
                    QDesktopServices::openUrl(QUrl::fromLocalFile(msgInfo.filePath));
                    return true;
                }
                else if (msgInfo.msgtype == itsFile && !msgInfo.filePath.isEmpty())
                {
                    // 使用系统默认程序打开文件
                    QDesktopServices::openUrl(QUrl::fromLocalFile(msgInfo.filePath));
                    return true;
                }
            }
        }
    }
    return QStyledItemDelegate::editorEvent(event, model, option, index);
}



QSize TMyChatDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(option);
    QVariant data = index.data(Qt::UserRole);

    if(data.canConvert<MsgSendorRecv>())  //检查当前 QVariant 是否可以转换为指定的目标类型。
    {
        MsgSendorRecv info = data.value<MsgSendorRecv>();//转换

        const quint8 MARGIN = 10 ; //上下边距
        const quint16 AVATAR_SIZE = 40;//头像尺寸
        const quint16 MAX_IMAGE_WIDTH = 300; //图片最大的尺寸

        if(info.msgtype==itsMsg) // 文字消息
        {
            //计算文字的高度
            QFontMetrics f(option.font);//QFontMetrics 是 Qt 中用于获取字体度量信息的类。
            quint16 textWidth = option.rect.width()-AVATAR_SIZE-200;
            if(textWidth<=0)
            {
                textWidth= 60;
            }

            // boundingRect() 是 QFontMetrics 的一个关键方法，用于计算文本的边界矩形。
            QRect rect = f.boundingRect(QRect(0,0,textWidth,0),Qt::TextWordWrap,info.text);

            return QSize(0,rect.height()+2*MARGIN+32);

        }
        else if(info.msgtype==itsFile)
        {
            return QSize(0,60+2*MARGIN+32);
        }
        else if(info.msgtype == itsImage)
        {
            if(info.cachedImageSize.isValid())
            {
              //  qDebug()<<"In sizeHint item的高为："<<info.cachedImageSize.height();
                return QSize(0,info.cachedImageSize.height()+2*MARGIN+32);
            }
            else
            {
                QImage image(info.filePath);
                if(!image.isNull())
                {
                    const int MAX_WIDTH = 300;
                    if(image.width()>MAX_WIDTH)
                    {
                        //将图像按原始宽高比（aspect ratio）缩放，使其宽度等于指定值，高度自动按比例调整。
                        info.cachedImageSize = image.scaledToWidth(300,Qt::SmoothTransformation).size();
                        return QSize(0,info.cachedImageSize.height()+2*MARGIN+32);
                    }
                    else
                    {
                        info.cachedImageSize = image.size();
                        return QSize(0,info.cachedImageSize.height()+2*MARGIN+32);
                    }
                }
                else
                {
                    info.cachedImageSize = QSize(100,100);
                    return QSize(0,info.cachedImageSize.height()+2*MARGIN+32);
                }
            }
        }

    }
}

void TMyChatDelegate::setImageSize(const QSize &size)
{
    m_image = size;
}

QSize TMyChatDelegate::imageSize() const
{
    return m_image;
}

QString TMyChatDelegate::formatFileSize(qint64 size) const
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
