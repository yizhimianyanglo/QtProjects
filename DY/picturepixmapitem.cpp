#include "picturepixmapitem.h"

#include <QGraphicsSceneMouseEvent>
#include <QPainter>

static const qreal PIXMAP_RATIO = 2.68; //图片宽高比

PicturePixmapItem::PicturePixmapItem(const QPixmap &pixmap, QGraphicsObject *parent):QGraphicsObject(parent)
{
    m_pixmap = pixmap;

    this->setAcceptedMouseButtons(Qt::LeftButton);
}

void PicturePixmapItem::setType(int type)
{
    this->m_type = type;
}

int PicturePixmapItem::getType() const
{
    return this->m_type;
}

void PicturePixmapItem::setPixmap(const QPixmap &pixmap)
{
    m_pixmap = pixmap;
    // 通知场景准备几何变化
    prepareGeometryChange();
    update();
}

QPixmap PicturePixmapItem::pixmap() const
{
    return m_pixmap;
}



void PicturePixmapItem::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // 发送点击信号
        emit clickedId(m_type);
        event->accept();
    } else {
        event->ignore();
    }

    // 调用基类处理
    QGraphicsObject::mousePressEvent(event);
}

QRectF PicturePixmapItem::boundingRect() const
{
    if (m_pixmap.isNull()) {
        return QRectF(0, 0, 100, 100); // 默认大小
    }

    // 返回图片的边界矩形（考虑设备像素比）
    QSizeF size = m_pixmap.size() / m_pixmap.devicePixelRatio();
    return QRectF(QPointF(0, 0), size);
}

void PicturePixmapItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);


    // 设置渲染提示
    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter->setRenderHint(QPainter::Antialiasing, true);

    if (!m_pixmap.isNull()) {
        // 获取实际大小（考虑设备像素比）
        QSizeF size = m_pixmap.size() / m_pixmap.devicePixelRatio();
        //m_pixmap.size() 返回QPixmap的实际像素尺寸  m_pixmap.devicePixelRatio() 返回设备像素比（Device Pixel Ratio, DPR）常见值：
         //  普通屏幕：1.0  Retina屏幕（MacBook）：2.0  高DPI Windows屏幕：1.25、1.5、2.0等

        QPainterPath path;
        path.addRoundedRect(0,0,size.width(),size.height(),10,10);

        painter->setClipPath(path);

        // 绘制图片，保持宽高比
        QRectF targetRect(0, 0, size.width(), size.height());
        QRectF sourceRect(0, 0, m_pixmap.width(), m_pixmap.height());

        painter->drawPixmap(targetRect, m_pixmap, sourceRect);
    } else {
        // 如果没有图片，绘制一个占位矩形
        painter->setBrush(QColor(100, 100, 100, 100));
        painter->setPen(QPen(Qt::gray, 1));
        painter->drawRect(boundingRect());

        painter->setPen(Qt::white);
        painter->drawText(boundingRect(), Qt::AlignCenter, "No Image");
    }

}
