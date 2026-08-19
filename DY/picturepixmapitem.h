#ifndef PICTUREPIXMAPITEM_H
#define PICTUREPIXMAPITEM_H

#include <QObject>

#include <QGraphicsItem>
#include <QGraphicsObject>

class PicturePixmapItem : public QGraphicsObject
{
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)  // 已有方法 pos() 和 setPos()
    Q_PROPERTY(qreal scale READ scale WRITE setScale)  // 已有方法 scale() 和 setScale()
public:
    explicit PicturePixmapItem(const QPixmap& pixmap , QGraphicsObject *parent = nullptr);

    void setType(int type);
    int  getType() const;

    void setPixmap(const QPixmap &pixmap);
    QPixmap pixmap() const;


protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;


signals:
    void clickedId(int type);
private:
    int m_type = 0;
    bool m_pressed = false;

    QPixmap m_pixmap;

    // QGraphicsItem interface
public:
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

#endif // PICTUREPIXMAPITEM_H
