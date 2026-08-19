#ifndef TSTYLEDITEMDELEGATE_H
#define TSTYLEDITEMDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>

enum HoverPart {
    HoverNone,
    HoverTitle,
    HoverUp
};




class TStyledItemDelegate : public QStyledItemDelegate
{
    Q_OBJECT
public:
    TStyledItemDelegate(QObject *parent = nullptr);

    // QAbstractItemDelegate interface
public:
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;

    //设置缩略图大小
    void setThumbnailSize(const QSize &size);
    QSize thumbnailSize() const;


    QString formatDuration(qint64 seconds)const;
    QString formatFileSize(qint64 size) const;
    QString formatCount(quint64 cnt)const;

private:
    QSize m_thumbnailSize;

    QModelIndex hover_modelIndex{};
     HoverPart hoverpart = HoverNone;

};






#endif // TSTYLEDITEMDELEGATE_H
