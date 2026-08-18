#include "play_box_tv.h"

#include "ui_h/ui_play_box_tv.h"


#include <QGraphicsScene>
#include <QGraphicsView>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QShowEvent>
#include<QTimer>
#include <QMutexLocker>
#include <QMutex>
#include <QLabel>
#include <QPushButton>


static const qreal PIXMAP_RATIO = 2.68; //图片宽高比


Play_Box_TV::Play_Box_TV(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Play_Box_TV)

{
    ui->setupUi(this);

    initBox();

}

Play_Box_TV::~Play_Box_TV()
{


    delete ui;
}

void Play_Box_TV::initBox()
{



    list_recItems.clear();
    list_HLayout.clear();
    list_rowIndex.clear();


    VLayout_All = ui->verticalLayout;
    VLayout_All->addSpacing(40);
    VLayout_All->setContentsMargins(30,0,30,0);


    initTVCurrHot();

    initMovieHot();

    initDocumentaryHot();

    initMore();


    connect(videoDataProxy,&Video_Data_Proxy::signal_TV_ScrollBarMax,this,[=]()
            {
                addBox(5);
                quint8 rowIndex = list_rowIndex.size()-1;
                quint8 rowCnt = 5;
                InfoType infotype = InfoType::TV;

                if(videoDataProxy->list_loveInfo.size() >= (setBox_Index+(rowCnt*colCnt)))
                {
                    QList<fanjuInfo> listInfo = videoDataProxy->list_loveInfo.mid(setBox_Index,rowCnt*colCnt);

                    setBox(rowIndex,rowCnt,infotype,listInfo);
                }
            });


    connect(videoDataProxy,&Video_Data_Proxy::signal_finshed_info,this,[=](const QList<fanjuInfo> &listinfo,InfoType infotype)
            {
                if(infotype == InfoType::TV || infotype == InfoType::Movie || infotype == InfoType::Documentary || infotype == InfoType::TVMore)
                {
                    quint8 rowIndex = 0 , rowCnt = 1;
                    if(infotype == InfoType::Fanju)
                    {
                        rowIndex = 1; //后期更改
                        rowCnt = 5;
                    }
                    else if(InfoType::GuoChuang == infotype)
                    {
                        rowIndex = 0;
                        rowCnt = 1;
                    }



                    switch(infotype)
                    {
                    case InfoType::TV:
                    {
                        rowIndex = 0;
                        rowCnt = 1;
                        break;
                    }
                    case InfoType::Movie:
                    {
                        rowIndex = 1;
                        rowCnt =1;
                        break;
                    }
                    case InfoType::Documentary:
                    {
                        rowIndex = 2;
                        rowCnt = 1;
                        break;
                    }
                    case InfoType::TVMore:
                    {
                        rowIndex = 3;
                        rowCnt = 5;
                        break;
                    }
                    default:
                        break;
                    }

                    setBox(list_rowIndex[rowIndex],rowCnt, infotype,listinfo); //设置第0行开始 共5行
                }
            });





    connect(videoDataProxy,&Video_Data_Proxy::signal_info_cnt_i,this,[=](quint16 cnt_i,const fanjuInfo& info ,InfoType infotype){

        if(infotype == InfoType::TV)
        {
            int rowIndex  = 0;
            quint8 rowCnt = 1;
            if(infotype == InfoType::Fanju)
            {
                rowIndex = 1; //后期更改
                rowCnt = 5;
            }
            else if(InfoType::GuoChuang == infotype)
            {
                rowIndex = 0;
                rowCnt = 1;
            }



            setOneItem(list_rowIndex[rowIndex],rowCnt,cnt_i,info,infotype); //
        }
    });

}



QLabel *Play_Box_TV::initLabel(QString text)
{
    QLabel *lab = new QLabel(text);
    lab->setFixedWidth(100);
    lab->setStyleSheet(R"(
        color:rgb(255,255,255);
        border-radius:12px;
        background-color: transparent;
        font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';

        font-weight: 551; /* 中等字重，非粗非细 */
        font-size: 14pt;
        letter-spacing: 1px;  /*设置字体间的间距*/
        border:none;
            )");

    return lab;
}

QPushButton *Play_Box_TV::initBtn(QString text)
{
    QPushButton *btn = new QPushButton();
    btn->setText(text);
    btn->setFixedSize(QSize(100,35));
    btn->setStyleSheet(R"(
QPushButton
{
border-radius:10px;
background-color:#242628;
color:rgb(150,150,150);
font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';
font-size:10pt;
font-weight:400;

border:none;
}
QPushButton:hover
{
background-color:rgba(200,200,200,100);
}

            )");

    return btn;
}

void Play_Box_TV::initTVCurrHot()
{
    try {
        QLabel * lab = initLabel("电视剧热播");
        QPushButton *btn = initBtn("查看全部 >");

        QWidget *widget = new QWidget(this);
        QHBoxLayout * HLayout = new QHBoxLayout();
        HLayout->setContentsMargins(10,0,0,0);

        HLayout->addWidget(lab);
        HLayout->addStretch();
        HLayout->addWidget(btn);
        HLayout->addSpacing(15);

        widget->setLayout(HLayout);

        VLayout_All->addWidget(widget);
        VLayout_All->addSpacing(10);

        addBox(1);
    } catch (...) {
        qDebug()<<"Play_Box_TV::initTVCurrHot error";
    }

}

void Play_Box_TV::initMovieHot()
{
    try {
        QLabel * lab = initLabel("电影热播");
        QPushButton *btn = initBtn("查看全部 >");

        QWidget *widget = new QWidget(this);
        QHBoxLayout * HLayout = new QHBoxLayout();
        HLayout->setContentsMargins(10,0,0,0);

        HLayout->addWidget(lab);
        HLayout->addStretch();
        HLayout->addWidget(btn);
        HLayout->addSpacing(15);

        widget->setLayout(HLayout);

        VLayout_All->addWidget(widget);
        VLayout_All->addSpacing(10);

        addBox(1);
    } catch (...) {
        qDebug()<<"Play_Box_TV::initMovieHot error";
    }

}

void Play_Box_TV::initDocumentaryHot()
{
    try {
        QLabel * lab = initLabel("纪录片热播");
        QPushButton *btn = initBtn("查看全部 >");

        QWidget *widget = new QWidget(this);
        QHBoxLayout * HLayout = new QHBoxLayout();
        HLayout->setContentsMargins(10,0,0,0);

        HLayout->addWidget(lab);
        HLayout->addStretch();
        HLayout->addWidget(btn);
        HLayout->addSpacing(15);

        widget->setLayout(HLayout);

        VLayout_All->addWidget(widget);
        VLayout_All->addSpacing(10);

        addBox(1);
    } catch (...) {
        qDebug()<<"Play_Box_TV::initDocumentaryHot error";
    }

}

void Play_Box_TV::initMore()
{
    try {
        QLabel * lab = initLabel("更多推荐");
        QPushButton *btn = initBtn("查看全部 >");

        QWidget *widget = new QWidget(this);
        QHBoxLayout * HLayout = new QHBoxLayout();
        HLayout->setContentsMargins(10,0,0,0);

        HLayout->addWidget(lab);
        HLayout->addStretch();
        HLayout->addWidget(btn);
        HLayout->addSpacing(15);

        widget->setLayout(HLayout);

        VLayout_All->addWidget(widget);
        VLayout_All->addSpacing(10);

        addBox(5);
    } catch (...) {
        qDebug()<<"Play_Box_TV::initMore error";
    }

}

void Play_Box_TV::setBox(quint16 rowIndex, quint8 rowcnt, InfoType infotype, const QList<fanjuInfo> &listinfo)
{
    if(infotype == InfoType::Fanju)
    {
        if(videoDataProxy->list_loveInfo.isEmpty())
        {
            return;
        }
    }
    else if(infotype == InfoType::GuoChuang)
    {
        if(videoDataProxy->list_GuocInfo.isEmpty())
        {
            return;
        }
    }

    //qDebug()<<"追番 info is finshed";
    //设置从rowIndex开始  共cnt行
    quint8 j =0;
    for(int row=rowIndex;row<rowIndex+rowcnt;row++)
    {
        for(int col=0;col<colCnt;col++)
        {
            fanjuInfo info;



            info = listinfo[j++];
            setBox_Index++;//记录访问的索引到哪了

            if(!list_recItems.isEmpty() && list_recItems.size()>0 && list_recItems.size()>(row*colCnt+col))
            {
                RecItem_2 *item = list_recItems[row*colCnt+col];

                if(info.cover_pix.isNull())
                {
                    qDebug()<<"cover_pix is null";
                }

                item->setOriginalImage(info.cover_pix);
                item->setHoverOriginalImage(info.hover_cover_pix);
                item->setText(info.text);
                item->setTitle(info.title);
            }
        }
    }
}

void Play_Box_TV::setOneItem(quint8 rowIndex, quint8 rowCnt, quint8 cnt_i, const fanjuInfo &info, InfoType infotype)
{
    if(list_recItems.size()<=rowIndex*colCnt+cnt_i) return;


    //if(rowIndex*colCnt>cnt_i || cnt_i >= rowIndex*colCnt+rowCnt*colCnt) return ;


    int count = rowCnt*colCnt;
    if(cnt_i>=count) return;


    RecItem_2 *item = list_recItems[rowIndex*colCnt+cnt_i];


    item->setOriginalImage(info.cover_pix);
    item->setHoverOriginalImage(info.hover_cover_pix);
    item->setText(info.text);
    item->setTitle(info.title);
}

void Play_Box_TV::addBox(quint8 rowCount)
{
    list_rowIndex.append(list_HLayout.size());
    qreal defaultStretch = 1.0;
    for(int row = 0 ;row<rowCount; row++)
    {
        QWidget *widget = new QWidget();

        QHBoxLayout *layout = new QHBoxLayout(widget);
        layout->setSpacing(20);
        layout->setContentsMargins(10,10,10,10);
        for(int col =0 ; col < colCnt; col++)
        {

            RecItem_2 *item = new RecItem_2(widget);


            list_recItems.append(item);
            hashStretch.insert(item,defaultStretch);

            item->setCurrentStretch(defaultStretch);
            item->setRow(list_HLayout.size());
            item->setCol(col);

            connect(item,&RecItem_2::hovered,this,&Play_Box_TV::do_hovered);
            connect(item,&RecItem_2::leaved,this,&Play_Box_TV::do_leave);
            connect(item,&RecItem_2::currentStretchChanged,this,&Play_Box_TV::do_StretchChanged);

            layout->addWidget(item);

        }
        list_HLayout.append(layout);

        widget->setLayout(layout);

        VLayout_All->addWidget(widget);
        VLayout_All->addSpacing(20);

    }
}

void Play_Box_TV::do_hovered(RecItem_2 *item)
{
    quint8 row = item->getRow();
    //  qDebug()<<"In row"<<row;

    qreal hoverStretch = 2.5;
    qreal defaultStretch = 1.0;
    qreal bian = 0.5;


    for(int col=0;col<colCnt;col++)
    {

        if(row >= list_HLayout.size() || (row*colCnt+col) >= list_recItems.size())
        {
            continue;
        }
        RecItem_2 *aitem = list_recItems[row*colCnt+col];
        if(aitem==nullptr) continue;
        if(aitem == item)
        {
            aitem->setTargetStretch(hoverStretch);
        }
        else if(col==0 || col==colCnt-1)
        {
            aitem->setTargetStretch(bian);
        }
        else
        {
            aitem->setTargetStretch(defaultStretch);
        }
    }
}

void Play_Box_TV::do_leave(RecItem_2 *item)
{
    qreal defaultStretch = 1.0;

    quint8 row = item->getRow();
    for(int col=0;col<colCnt;col++)
    {
        if(row >= list_HLayout.size() || (row*colCnt+col) >= list_recItems.size()) continue;
        RecItem_2 *aitem = list_recItems[row*colCnt+col];
        aitem->setTargetStretch(defaultStretch);

    }
}

void Play_Box_TV::do_StretchChanged(RecItem_2 *item, qreal stretch, quint8 row)
{
    hashStretch[item] = stretch;

    updateStretch(row);
}

void Play_Box_TV::updateStretch(quint8 row)
{
    if(list_HLayout.size()<=row) return;

    QHBoxLayout *layout = list_HLayout[row];
    //   qDebug()<<"update row "<<row;

    for(int col =0; col<colCnt;col++)
    {
        RecItem_2 *item = list_recItems[row*colCnt+col];

        quint16 index = layout->indexOf(item);
        if(index!=-1)
            layout->setStretch(index,hashStretch[item]*1000);
    }
}

void Play_Box_TV::resizeEvent(QResizeEvent *event)
{



    QWidget::resizeEvent(event);
}

void Play_Box_TV::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);


}










