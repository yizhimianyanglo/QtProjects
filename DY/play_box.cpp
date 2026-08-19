#include "play_box.h"
#include "ui_h/ui_play_box.h"



#include <QDir>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

Play_box::Play_box(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Play_box)


{
    //创建和设置用户界面的所有控件。
    ui->setupUi(this);


    layout_All = ui->verticalLayout;
    layout_All->setContentsMargins(30,0,30,0);



    initBox();
    qDebug()<<"IN play_box IN play_box IN play_boxIN play_boxIN play_boxIN play_boxIN play_boxIN play_boxIN play_boxIN play_boxIN play_boxIN play_box";



    //initBox();

}

Play_box::~Play_box()
{


    delete ui;
}



void Play_box::initBox()
{
    layout_All->addSpacing(40);

    list_recItems.clear();
    list_HLayout.clear();
    list_rowIndex.clear();



    initGuoChuang();

    layout_All->addSpacing(40);

    initCainixihuan(); //初始化猜你喜欢

    connect(videoDataProxy,&Video_Data_Proxy::signal_finshed_info,this,[=](const QList<fanjuInfo> &listinfo,InfoType infotype)
            {
         if(infotype == InfoType::Fanju || infotype==InfoType::GuoChuang)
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

            setBox(list_rowIndex[rowIndex],rowCnt, infotype,listinfo); //设置第0行开始 共5行
        }
            });


    connect(videoDataProxy,&Video_Data_Proxy::signal_ZhuiFanScrollBar_max,this,[=]()
            {
        addBox(5);
        quint8 rowIndex = list_rowIndex.size()-1;
        quint8 rowCnt = 5;
        InfoType infotype = InfoType::Fanju;

        if(videoDataProxy->list_loveInfo.size() >= (setBox_Index+(rowCnt*colCnt)))
        {
            QList<fanjuInfo> listInfo = videoDataProxy->list_loveInfo.mid(setBox_Index,rowCnt*colCnt);

            setBox(rowIndex,rowCnt,infotype,listInfo);
        }
    });

    connect(videoDataProxy,&Video_Data_Proxy::signal_info_cnt_i,this,[=](quint16 cnt_i,const fanjuInfo& info ,InfoType infotype){

        if(infotype == InfoType::Fanju || infotype==InfoType::GuoChuang)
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

void Play_box::initGuoChuang()
{
    QLabel *lab_CaiNiXihuan = new QLabel("国创推荐");
    lab_CaiNiXihuan->setFixedWidth(100);
    lab_CaiNiXihuan->setStyleSheet(R"(
        color:rgb(255,255,255);
        border-radius:12px;
        background-color: transparent;
        font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';

        font-weight: 551; /* 中等字重，非粗非细 */
        font-size: 14pt;
        letter-spacing: 1px;  /*设置字体间的间距*/
        border:none;
            )");


    QPushButton *btn_chakan = new QPushButton();
    btn_chakan->setText("查看全部 >");
    btn_chakan->setFixedSize(QSize(100,35));
    btn_chakan->setStyleSheet(R"(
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


    QWidget *widget = new QWidget();
    QHBoxLayout *hLayout_ = new QHBoxLayout();
    hLayout_->setContentsMargins(10,0,0,0);//左上右下
    hLayout_->addWidget(lab_CaiNiXihuan);
    hLayout_->addStretch();
    hLayout_->addWidget(btn_chakan);
    hLayout_->addSpacing(20);


    widget->setLayout(hLayout_);


    layout_All->addWidget(widget);
    layout_All->addSpacing(10);


    addBox(1); // 参数是 需要添加的行数


}

void Play_box::initCainixihuan()
{
    QWidget *widget_ = new QWidget();
    QLabel *lab_CaiNiXihuan = new QLabel("猜你喜欢");
    lab_CaiNiXihuan->setStyleSheet(R"(
        color:rgb(255,255,255);
        border-radius:12px;
        background-color: transparent;
        font-family: 'Microsoft YaHei UI', '微软雅黑', 'PingFang SC', 'Arial';

        font-weight: 551; /* 中等字重，非粗非细 */
        font-size: 14pt;
        letter-spacing: 1px;  /*设置字体间的间距*/
        border:none;
            )");

    QPushButton *btn_chakan = new QPushButton();
    btn_chakan->setText("查看全部 >");
    btn_chakan->setFixedSize(QSize(100,35));
    btn_chakan->setStyleSheet(R"(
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
    QHBoxLayout *hlayout  = new QHBoxLayout();
    hlayout->setContentsMargins(10,0,0,0);//左上右下
    hlayout->addWidget(lab_CaiNiXihuan);
    hlayout->addStretch();
    hlayout->addWidget(btn_chakan);
    hlayout->addSpacing(20);
    widget_->setLayout(hlayout);

    layout_All->addWidget(widget_);
    layout_All->addSpacing(10);



    addBox(5);




}

//  int cnt_i,const fanjuInfo &info,InfoType infotype
void Play_box::setOneItem(quint8 rowIndex,quint8 rowCnt ,quint8 cnt_i,const fanjuInfo &info,InfoType infotype)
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
        //  qDebug()<<info.title;


}

void Play_box::setBox(quint16 rowIndex,quint8 rowcnt,InfoType infotype,const QList<fanjuInfo> &listinfo)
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



void Play_box::addBox(quint8 rowCount)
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

            connect(item,&RecItem_2::hovered,this,&Play_box::do_hovered);
            connect(item,&RecItem_2::leaved,this,&Play_box::do_leave);
            connect(item,&RecItem_2::currentStretchChanged,this,&Play_box::do_StretchChanged);

            layout->addWidget(item);

        }
        list_HLayout.append(layout);

        widget->setLayout(layout);

        layout_All->addWidget(widget);
        layout_All->addSpacing(20);

    }



}

void Play_box::do_hovered(RecItem_2 *item)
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

void Play_box::do_leave(RecItem_2 *item)
{
   // qDebug()<<"leave row"<<item->getRow();
    qreal defaultStretch = 1.0;

     quint8 row = item->getRow();
    for(int col=0;col<colCnt;col++)
    {
         if(row >= list_HLayout.size() || (row*colCnt+col) >= list_recItems.size()) continue;
        RecItem_2 *aitem = list_recItems[row*colCnt+col];
            aitem->setTargetStretch(defaultStretch);

    }
}

void Play_box::do_StretchChanged(RecItem_2 *item, qreal stretch, quint8 row)
{
    hashStretch[item] = stretch;

    updateStretch(row);
}

void Play_box::updateStretch(quint8 row)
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



void Play_box::resizeEvent(QResizeEvent *event)
{
   // qDebug()<<this->width();
    QWidget::resizeEvent(event);
}
