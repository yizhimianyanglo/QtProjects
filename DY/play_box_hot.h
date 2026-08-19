#ifndef PLAY_BOX_HOT_H
#define PLAY_BOX_HOT_H

#include <QWidget>

#include "recitem.h"
#include "global.h"
#include "video_player_interface/video_data_proxy.h"


class QVBoxLayout;
class QHBoxLayout;
class QPushButton;
class QButtonGroup;

namespace Ui {
class Play_Box_Hot;
}

class Play_Box_Hot : public QWidget
{
    Q_OBJECT

public:
    explicit Play_Box_Hot(QWidget *parent = nullptr);
    ~Play_Box_Hot();

public:

    void initBox();
    void setBox(quint16 rowIndex,quint8 RowCount,InfoType infotype,const QList<fanjuInfo> &listinfo);
    void setOneItem(quint8 rowIndex,quint8 rowCnt,quint8 cnt_i,const fanjuInfo &info ,InfoType infotype);
    void addBox(quint8 rowCount); //添加 占位item

    void initBtnGroup();

    QPushButton* getBtn(QString text);

private:
    Ui::Play_Box_Hot *ui;



    QVBoxLayout *VBLayout = nullptr; //全局垂直布局

    QButtonGroup *btnsGroup = nullptr;


    Video_Data_Proxy *videoDataProxy = Video_Data_Proxy::getVideoDataProxy();

    QList<RecItem*>list_recItems; //存储item
    quint8 colCnt = 4;//一行多少个item (或者说多少列)

    QVector<QHBoxLayout*> list_HLayout;
    QVector<quint8> list_rowIndex; //记录一下每个模块的行号起始下标
    quint32 setBox_Index = 0;

    quint32 setOne_cnti = 0;


};

#endif // PLAY_BOX_HOT_H
