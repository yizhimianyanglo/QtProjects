#ifndef RECITEM_H
#define RECITEM_H

#include <QWidget>


class QPropertyAnimation;
class QLabel;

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
    void setImage(QPixmap pix);
    void setText(QString text); // 设置文字
    void setPlayCount(quint64 cnt);//设置播放量
    void setPlayDanmu(quint64 cnt); //弹幕
    void setvideoduration(quint64 duration); // 视频时长
    void setDurtime(quint64 time);//发布时间
    void setUPName(QString name);

    QString getTime(quint64 time); //发布时间

    QString getDurtion(quint64 durtion); //视频时长

    void initInfo(); // 初始化信息

    void updatePixmapDisplay();

    void setupRoundedMask();

    int h=0;
    int w=0;

    void setRow(quint16 row){this->m_row = row;}
    void setCol(quint16 col){this->m_col = col;}
    quint16 getRow(){return this->m_row;}
    quint16 getCol(){return this->m_col;}

signals:
    void recItemClicked();
    void recItemClicked_2(quint16 row,quint16 col);


protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
     void resizeEvent(QResizeEvent *event) override;
     void mousePressEvent(QMouseEvent *event) override;


private:
    Ui::RecItem *ui;
    QPropertyAnimation *m_animation;

    QString m_imagePath;
    QPixmap m_roundedPixmap;
    QPixmap m_original;

    QString m_title ="";

    // 视频 信息
    QLabel *play_btn;
    QLabel *play_count;
    QLabel *danmu_btn;
    QLabel *danmu_count;
    QLabel *video_durtion; //视频时长
    QLabel *video_time; //视频发布时间
    QWidget *widget = nullptr; //视频信息 widget


    //追番信息
    bool is_first = true;
    bool is_Heng = true; //是否是横


    quint16 m_row = 0;
    quint16 m_col = 0;
};




#endif // RECITEM_H
