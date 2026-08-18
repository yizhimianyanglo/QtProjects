#ifndef TMYFRINENDSSTYLEDITEMDELEGATE_H
#define TMYFRINENDSSTYLEDITEMDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>

class TMyFrinendsStyleditemDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit TMyFrinendsStyleditemDelegate(QObject *parent = nullptr);



    // QAbstractItemDelegate interface
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;


    void setImageSize(const QSize& size);
    QSize imageSize()const;

private:
    QSize m_image;

};


#endif // TMYFRINENDSSTYLEDITEMDELEGATE_H
