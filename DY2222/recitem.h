#ifndef RECITEM_H
#define RECITEM_H

#include <QWidget>

class QPropertyAnimation;

namespace Ui {
class RecItem;
}

class RecItem : public QWidget
{
    Q_OBJECT

public:
    explicit RecItem(QWidget *parent = nullptr);
    ~RecItem();


public:
    void setImage(QString path); // 设置图片
    void setText(QString text); // 设置文字

    void setupRoundedMask();

    int h=0;
    int w=0;


signals:
    void recItemClicked();


protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
     void resizeEvent(QResizeEvent *event) override;
     void mousePressEvent(QMouseEvent *event) override;


private:
    Ui::RecItem *ui;
    QPropertyAnimation *m_animation;




    QString m_imagePath;
    QPixmap m_roundedPixmap;




};




#endif // RECITEM_H
