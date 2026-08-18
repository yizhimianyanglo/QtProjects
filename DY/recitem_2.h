#ifndef RECITEM_2_H
#define RECITEM_2_H


#include "global.h"

#include <QWidget>

class QPropertyAnimation;

namespace Ui {
class RecItem_2;
}

class RecItem_2 : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal currentStretch READ currentStretch WRITE setCurrentStretch )

public:
    explicit RecItem_2(QWidget *parent = nullptr);
    ~RecItem_2();

    void setImage(QPixmap pix);
    void setTitle(QString title);
    void setText(QString text);

    void setOriginalImage(QPixmap pix);
    void setHoverOriginalImage(QPixmap pix);
    qreal currentStretch();
    void setCurrentStretch(qreal stretch);
    void setTargetStretch(qreal stretch);

    void setRow(quint8 row);
    void setCol(quint8 col);
    quint8 getRow();
    quint8 getCol();

private:
    Ui::RecItem_2 *ui;

    QString m_title ="";
    QString m_text = "";
    QPixmap m_img = QPixmap();
    quint8 m_row = 0;
    quint8 m_col =0;


    QPropertyAnimation *m_animation;

    QPixmap m_originalImage = QPixmap();
    QSize m_originalSize = QSize(0,0);
    QPixmap m_originalImage_hover = QPixmap();
    QSize m_originalSize_hover = QSize(0,0);
    QPixmap m_cacheImage = QPixmap();
    QSize m_cacheSize = QSize(0,0);
    qreal m_currentStretch = 1.0;

signals:
    void hovered(RecItem_2*);
    void leaved(RecItem_2*);
    void currentStretchChanged(RecItem_2* ,qreal stretch , quint8 row);

    // QWidget interface
protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;


    // QObject interface
public:
//    bool eventFilter(QObject *watched, QEvent *event) override;

    // QWidget interface
protected:
    void paintEvent(QPaintEvent *event) override;
};





#endif // RECITEM_2_H
