#ifndef PLAY_BOX_TV_H
#define PLAY_BOX_TV_H

#include <QWidget>
#include "picturepixmapitem.h"
#include "global.h"
#include "recitem_2.h"
#include "video_player_interface/video_data_proxy.h"

#include <QMutex>



class QVBoxLayout;
class QHBoxLayout;
class QGraphicsScene;
class QGraphicsView;
class QParallelAnimationGroup;
class QLabel;
class QTimer;
class QPushButton;

namespace Ui {
class Play_Box_TV;
}

class Play_Box_TV : public QWidget
{
    Q_OBJECT

public:
    explicit Play_Box_TV(QWidget *parent = nullptr);
    ~Play_Box_TV();



public:
    void initBox();
    QLabel* initLabel(QString text);
    QPushButton* initBtn(QString text);

    void initTVCurrHot(); //电视剧正在热播
    void initMovieHot(); // 电影热播
    void initDocumentaryHot();//纪录片热播
    void initMore(); //更多推荐

public:
    void setBox(quint16 rowIndex,quint8 cnt,InfoType infotype,const QList<fanjuInfo> &listinfo);
    void setOneItem(quint8 rowIndex,quint8 rowCnt,quint8 cnt_i,const fanjuInfo &info ,InfoType infotype);
    void addBox(quint8 rowCount); //添加 占位item

public slots:
    void do_hovered(RecItem_2* item);
    void do_leave(RecItem_2 *item);
    void do_StretchChanged(RecItem_2* ,qreal stretch , quint8 row);
    void updateStretch(quint8 row);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;


private:
    Ui::Play_Box_TV *ui;


    QVBoxLayout *VLayout_All = nullptr;


    /*########################################################################*/

    Video_Data_Proxy *videoDataProxy = Video_Data_Proxy::getVideoDataProxy();

    QList<RecItem_2*>list_recItems; //存储item
    quint8 colCnt = 6;//一行多少个item (或者说多少列)
    QHash<RecItem_2*,qreal> hashStretch; //每个item的缩放因子
    QVector<QHBoxLayout*> list_HLayout;
    QVector<quint8> list_rowIndex; //记录一下每个模块的行号起始下标
    quint32 setBox_Index = 0;


};

#endif // PLAY_BOX_TV_H
