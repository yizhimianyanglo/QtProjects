#include "play_box_hot.h"
#include "ui_h/ui_play_box_hot.h"

#include <QButtonGroup>
#include <QPushButton>
#include <QVBoxLayout>


Play_Box_Hot::Play_Box_Hot(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Play_Box_Hot)
{
    ui->setupUi(this);


    initBox();


}

Play_Box_Hot::~Play_Box_Hot()
{
    delete ui;
}

void Play_Box_Hot::initBox()
{
    VBLayout = ui->verticalLayout;
    VBLayout->addSpacing(0);
    VBLayout->setContentsMargins(6,10,6,6);




    initBtnGroup();

    addBox(5);


    connect(videoDataProxy,&Video_Data_Proxy::signal_finshed_info,this,[=](const QList<fanjuInfo> &listinfo,InfoType infotype)
            {
                if(infotype == InfoType::Hot)
                {

                    quint8 rowIndex =  0;
                    if(list_rowIndex.size()>0)
                    {
                        rowIndex = list_rowIndex.size()-1;
                    }



                   quint8 rowCnt = 5;


                    setBox(list_rowIndex[rowIndex],rowCnt, infotype,listinfo); //设置第0行开始 共5行
                }
            });


    connect(videoDataProxy,&Video_Data_Proxy::siganl_Hot_ScrollBarMax,this,[=]()
            {
                addBox(5);
                quint8 rowIndex = list_rowIndex.size()-1;
                quint8 rowCnt = 5;
                InfoType infotype = InfoType::Fanju;

                if(videoDataProxy->list_hot.size() >= (setBox_Index+(rowCnt*colCnt)))
                {
                    QList<fanjuInfo> listInfo = videoDataProxy->list_hot.mid(setBox_Index,rowCnt*colCnt);

                    setBox(rowIndex,rowCnt,infotype,listInfo);
                }
            });

    connect(videoDataProxy,&Video_Data_Proxy::signal_info_cnt_i,this,[=](quint16 cnt_i,const fanjuInfo& info ,InfoType infotype){


            setOneItem(list_rowIndex[0],1,cnt_i,info,infotype); //

    });

}

void Play_Box_Hot::setBox(quint16 rowIndex, quint8 RowCount, InfoType infotype, const QList<fanjuInfo> &listinfo)
{

    if(infotype == InfoType::Hot)
    {
        if(videoDataProxy->list_hot.isEmpty()) return;
    }

    if(infotype !=InfoType::Hot) return;



    //qDebug()<<"追番 info is finshed";
    //设置从rowIndex开始  共cnt行
    quint8 j =0;
    for(int row=rowIndex;row<rowIndex+RowCount;row++)
    {
        for(int col=0;col<colCnt;col++)
        {
            fanjuInfo info;



            info = listinfo[j++];
            setBox_Index++;//记录访问的索引到哪了

            if(!list_recItems.isEmpty() && list_recItems.size()>0 && list_recItems.size()>(row*colCnt+col))
            {
                RecItem *item = list_recItems[row*colCnt+col];

                if(info.cover_pix.isNull())
                {
                    qDebug()<<"cover_pix is null";
                }


                item->setImage(info.cover_pix);
                item->setText(info.title);
                item->setPlayCount(info.play_count);
                item->setPlayDanmu(info.danmu_count);
                item->setUPName(info.UPName);
                item->setvideoduration(info.videoDurtion);
                item->setDurtime(info.videoTime);

            }
        }
    }
}

void Play_Box_Hot::setOneItem(quint8 rowIndex, quint8 rowCnt, quint8 cnt_i, const fanjuInfo &info, InfoType infotype)
{

    if(infotype ==InfoType::Hot)
    {
        if(list_recItems.size()<=setOne_cnti) return;


        //if(rowIndex*colCnt>cnt_i || cnt_i >= rowIndex*colCnt+rowCnt*colCnt) return ;



        RecItem *item = list_recItems[setOne_cnti++];

        item->setImage(info.cover_pix);
        item->setText(info.title);
        item->setPlayCount(info.play_count);
        item->setPlayDanmu(info.danmu_count);
        item->setUPName(info.UPName);
        item->setvideoduration(info.videoDurtion);
        item->setDurtime(info.videoTime);
    }

}



void Play_Box_Hot::addBox(quint8 rowCount)
{
    list_rowIndex.append(list_HLayout.size());


    for(int row = 0 ;row<rowCount; row++)
    {
        QWidget *widget = new QWidget();

        QHBoxLayout *layout = new QHBoxLayout(widget);
        layout->setSpacing(4);
        layout->setContentsMargins(0,0,0,0);
        for(int col =0 ; col < colCnt; col++)
        {

            RecItem *item = new RecItem(widget);


            list_recItems.append(item);

            item->setRow(list_HLayout.size());
            item->setCol(col);

            item->setText("标题文本1111111111111111111111111111111111111111111111123223333");

            connect(item,&RecItem::recItemClicked_2,this,[=](quint16 row,quint16 col)
                    {
                qDebug()<<"item 被点击了： "<<row<<" "<<col;
            });


            layout->addWidget(item);

        }
        list_HLayout.append(layout);

        widget->setLayout(layout);

        VBLayout->addWidget(widget);
        VBLayout->addSpacing(20);

    }

}

void Play_Box_Hot::initBtnGroup()
{
    QWidget *widget = new QWidget();
    QHBoxLayout *HLayout = new QHBoxLayout();
    HLayout->setContentsMargins(10,0,10,0);
    HLayout->setSpacing(20);

    btnsGroup = new QButtonGroup(this);
    QStringList strs;
    strs<<"综合热门"<<"每周必看"<<"入站必刷"<<"排行榜";
    for(int i =0;i<4;i++)
    {
        QPushButton *btn_i = Play_Box_Hot::getBtn(strs[i]);
        btn_i->setCheckable(true);  //启用选中属性
        btnsGroup->addButton(btn_i,i);
        HLayout->addWidget(btn_i);
    }


    btnsGroup->button(0)->click();

    HLayout->addStretch();

    widget->setLayout(HLayout);
    VBLayout->addWidget(widget);
}

QPushButton *Play_Box_Hot::getBtn(QString text)
{
    QPushButton *btn = new QPushButton();
    btn->setText(text);
    btn->setFixedSize(QSize(90,40));
    btn->setStyleSheet(R"(
QPushButton
{
border-radius:10px;
background-color:transparent;
color:rgb(255,255,255);
font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';
font-size:11pt;
font-weight:400;

border:none;
}
QPushButton:hover
{
background-color:transparent;
color: rgb(212, 78, 125);
}

QPushButton:checked
{
background-color:#2f1a22;
color: rgb(212, 78, 125);
}

            )");

    return btn;
}

