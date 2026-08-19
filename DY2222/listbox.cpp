#include "listbox.h"
#include "ui_listbox.h"



QList<HomeVideoInfo> ListBox::m_homeListVideo;

ListBox::ListBox(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ListBox)
{
    ui->setupUi(this);


    iniHomePage();

    iniJieMian();


}

ListBox::~ListBox()
{
    delete ui;
}

void ListBox::on_recItemClicked()
{

    // Widget_index

    // 放松播放信号
    RecItem *recItem = static_cast<RecItem*>(sender()); //获取点击者
    QString m_name = recItem->objectName();
    QStringList pars = m_name.split("_"); //获取第多少个
    int index  = pars[1].toInt();

    qDebug()<<"点击了第"<<index<<"个视频"<<"  "<<m_homeListVideo[index].title;

    emit sendResource(m_homeListVideo[index].videoPath,index);

}


void ListBox::iniHomePage()
{
    // 视频储存在 本地文件夹中
    QString str ="C:/Users/22700/Desktop/home_video/";
    for(int i=1;i<=20;i++)
    {
        HomeVideoInfo info;
        info.videoPath = str + QString("%1.mp4").arg(i);
        info.m_pix = str+QString("%1.png").arg(i);
        info.title ="";

        m_homeListVideo.append(info);
    }

    m_homeListVideo[0].title = "【四慌/诀别书】 “每个升调都是我不舍得的回眸”#二次元 #四月是你的谎言";
    m_homeListVideo[1].title = "别给我小马唱死了呜呜呜 《王妃》 ";
    m_homeListVideo[2].title = "那为何紫灵能常伴韩立左右？这就不得不说韩天尊与紫灵仙子的七次 重逢啦！#凡人修仙传";
    m_homeListVideo[3].title = "“你才几岁，却要等她一辈子”#二次元";
    m_homeListVideo[4].title = "我不是什么二次元，只是一个臭看番的#中二病";
    m_homeListVideo[5].title = "“回头看见的永远都是你！” #二次元";
    m_homeListVideo[6].title = "“五岁小孩的人生哲理” #蜡笔小新";
    m_homeListVideo[7].title = "单细胞的小新是在太可爱了 #蜡笔小新";
    m_homeListVideo[8].title = "小新没有一顿打是白挨的 #蜡笔小新";
    m_homeListVideo[9].title = "“今天又是被自己帅醒的一天！”";
    m_homeListVideo[10].title = "“怕你知道，又怕你不知道我不喜欢你” #情书 #藤井树";
    m_homeListVideo[11].title = "完美的“灵魂伴侣”，是爱情里最大的隐形陷阱 #花束般的恋爱 #深度解析";
    m_homeListVideo[12].title = "球场上的羽球精灵，球场下的温柔姐姐-志田千阳";
    m_homeListVideo[13].title = "我是第一个上岛的中国人？在世界上最孤独的房子里过一夜！";
    m_homeListVideo[14].title = "Links | 隐藏着600万年的地球记忆！探索日本人最神秘的离岛群--隐岐诸岛";
    m_homeListVideo[15].title = "我们在东京，找到了异世界的入口！";
    m_homeListVideo[16].title = "【你为什么总是觉得很累？】如何高效休息！";
    m_homeListVideo[17].title = "【每天6杯咖啡】我的身体发生了什么变化! ";
    m_homeListVideo[18].title = "世界上最美的岛屿！断崖绝壁上的旷野之息！| 法罗群岛 ";
    m_homeListVideo[19].title = "《咋们结婚吧！》#中二病 ";

}

void ListBox::iniJieMian()
{
    recItems = findChildren<RecItem*>(); //20个

    for(int i=0;i<recItems.size();i++)
    {
        HomeVideoInfo info = m_homeListVideo[i]; //获取到第i个信息

        connect(recItems[i],&RecItem::recItemClicked,this,&ListBox::on_recItemClicked);

        recItems[i]->setImage(info.m_pix);
        recItems[i]->setText(info.title);
    }
}
