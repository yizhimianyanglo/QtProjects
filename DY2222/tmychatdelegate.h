#ifndef TMYCHATDELEGATE_H
#define TMYCHATDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>

#include "global.h"

class TMyChatDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    explicit TMyChatDelegate(QObject *parent = nullptr);



    // QAbstractItemDelegate interface
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

    void setImageSize(const QSize& size);
    QSize imageSize()const;

    QString formatFileSize(qint64 size) const;

private:
    QSize m_image;
};



#endif // TMYCHATDELEGATE_H
