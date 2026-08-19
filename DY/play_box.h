#ifndef PLAY_BOX_H
#define PLAY_BOX_H


#include "recitem_2.h"

#include "video_player_interface/video_data_proxy.h"

#include <QWidget>




class QVBoxLayout;
class QHBoxLayout;


namespace Ui {
class Play_box;
}

class Play_box : public QWidget
{
    Q_OBJECT

public:
    explicit Play_box(QWidget *parent = nullptr);
    ~Play_box();

public:
    void initBox();
    void initGuoChuang();//初始化国创推荐
    void initCainixihuan();//初始化猜你喜欢
    void setBox(quint16 rowIndex,quint8 cnt,InfoType infotype,const QList<fanjuInfo> &listinfo);
    void setOneItem(quint8 rowIndex,quint8 rowCnt,quint8 cnt_i,const fanjuInfo &info ,InfoType infotype);
    void addBox(quint8 rowCount); //添加 占位item



public slots:
    void do_hovered(RecItem_2* item);
    void do_leave(RecItem_2 *item);
    void do_StretchChanged(RecItem_2* ,qreal stretch , quint8 row);
    void updateStretch(quint8 row);


private:
    Ui::Play_box *ui;

    Video_Data_Proxy *videoDataProxy = Video_Data_Proxy::getVideoDataProxy();

    QList<RecItem_2*>list_recItems; //存储item
    quint8 colCnt = 6;//一行多少个item (或者说多少列)
    QHash<RecItem_2*,qreal> hashStretch; //每个item的缩放因子
    QVector<QHBoxLayout*> list_HLayout;
    QVector<quint8> list_rowIndex; //记录一下每个模块的行号起始下标
    quint32 setBox_Index = 0;


    QVBoxLayout *layout_All;

    // QWidget interface
protected:
    void resizeEvent(QResizeEvent *event) override;
};



#endif // PLAY_BOX_H
