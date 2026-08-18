#include "video_player_interface/video_data_proxy.h"




#include <QDir>
#include <QFile>
#include <QMutex>
#include <QThread>
#include <QUrl>


Video_Data_Proxy * Video_Data_Proxy::videoDataProxy = nullptr;
QList<VideoInfo> Video_Data_Proxy::m_homeListVideo;
QMutex  Video_Data_Proxy::m_Mutex ;
QList<QUrl> Video_Data_Proxy::m_homeListVideoUrl;

QList<fanjuInfo> Video_Data_Proxy::list_loveInfo;
QList<fanjuInfo> Video_Data_Proxy::list_GuocInfo;
QList<fanjuInfo> Video_Data_Proxy::list_TV;
QList<fanjuInfo> Video_Data_Proxy::list_Movie;
QList<fanjuInfo> Video_Data_Proxy::list_Documentary;
QList<fanjuInfo> Video_Data_Proxy::list_TVMore;
QList<fanjuInfo> Video_Data_Proxy::list_hot;

Video_Data_Proxy::Video_Data_Proxy(QWidget *parent)
    : QWidget{parent}
{

}


Video_Data_Proxy::~Video_Data_Proxy()
{

}

Video_Data_Proxy *Video_Data_Proxy::getVideoDataProxy()
{
    if(videoDataProxy == nullptr)
    {
        m_Mutex.lock();
        if(videoDataProxy==nullptr)
        {
            videoDataProxy = new Video_Data_Proxy();
        }
        m_Mutex.unlock();
    }

    return videoDataProxy;
}

void Video_Data_Proxy::updataListData()
{
    m_homeListVideo.clear();
    m_homeListVideoUrl.clear();

    // 先判断视频下载的索引，是否有漏
    QString video_path = QString("C:/Users/22700/Desktop/test/BiliBili/video_source/%1/").arg(allres_index);
    QString text_data = QString("C:/Users/22700/Desktop/test/BiliBili/video_info/%1/").arg(allres_index);

    allres_index++;
    allres_index%=2;

    QDir dir;
    int j=0;
    for(int i=0;i<30;++i)
    {
        QString filename = QString("%1.mp4").arg(i);
        filename = video_path+filename;
        if(dir.exists(filename)) // 这个视频如果存在
        {

            QString str = text_data+QString("%1.txt").arg(i);
            QFile file(str);

            if(!file.open(QIODevice::ReadOnly))
            {
                qDebug()<<"读取视频文件信息 打开失败";
                continue;
            }

            QStringList infoList =  QString::fromUtf8(file.readAll()).split("##");
            // playCount##danmu##videoDuration#title##upName##videoTime##UPTXPath
            //  723301##729##159##西安交通大学2000名高雅人士同跳企鹅舞双人版##杨光723##1762877149##头像路径

            VideoInfo info;
            info.play_count=infoList[0].toLongLong();
            info.danmu_count=infoList[1].toLongLong();
            info.videoDurtion=infoList[2].toLongLong();
            info.title=infoList[3];
            info.UPName=infoList[4];
            info.videoTime=infoList[5].toLongLong();
            info.UPTXPath = "";
            info.likeCount = info.danmu_count*15;
            info.Toubi = info.likeCount/4;
            info.Shoucang = info.Toubi*0.7;
            if(infoList.size()>6)
            info.UPTXPath = infoList[6];

            info.filePath=filename;


            // pix
            str = video_path + QString("%1.png").arg(i);
            if(!dir.exists(str)) {
                qDebug()<<"图片路径不存在:"<<str;
                // 使用默认图片
                info.cover_pix = QPixmap(":/images/tuijian.png");
                if(info.cover_pix.isNull()) {
                    qDebug()<<"默认图片也加载失败";
                    // 创建一个纯色图片作为最后的备用
                    info.cover_pix = QPixmap(250, 180);
                    info.cover_pix.fill(Qt::gray);
                }
            } else {
                info.cover_pix = QPixmap(str);
                if(info.cover_pix.isNull()) {
                    qDebug()<<"图片加载失败:"<<str;
                    // 使用默认图片
                    info.cover_pix = QPixmap(":/images/tuijian.png");
                }
            }

            m_homeListVideo.append(info);


            j++;
            if(j>19) break;
        }
    }



    for(int i=0;i<m_homeListVideo.size();i++)
    {
        m_homeListVideo[i].index = i; //index 与 url 索引对应
        m_homeListVideoUrl.append(QUrl::fromLocalFile(m_homeListVideo[i].filePath));
    }


   emit  uodataModelData();



    qDebug()<<"*****************************视频数据信息已初始化*****************************************";
}


void Video_Data_Proxy::getInfo()
{

    //判断线程是否创建
    if(class_thread_xlsx==nullptr && thread_1==nullptr)
    {
        class_thread_xlsx = new Thread_QXlsx_Read;
        thread_1 = new QThread(this);

        class_thread_xlsx->moveToThread(thread_1);
        thread_1->start();

        connect(this,&Video_Data_Proxy::signal_getFanjuInfo,class_thread_xlsx,&Thread_QXlsx_Read::getfanjuInfo);//发送获取番剧信息信号
      m_fanjuInfoConnection =  connect(class_thread_xlsx,&Thread_QXlsx_Read::finshed_Info,this,[this](const QList<fanjuInfo> &listinfo,InfoType infotype)
                {
                   // list_fanjuInfo = listinfo;


            switch(infotype)
            {
            case InfoType::Fanju: //番剧获取完之后 获取TV
            {
                emit signal_getFanjuInfo(tr("E:/Videosource/影视/电视剧/"),InfoType::TV);
                is_initFanjuInfo  = true;
                break;
            }
            case InfoType::GuoChuang:
            {
                emit signal_getFanjuInfo(tr("E:/Videosource/番剧/"),InfoType::Fanju);
                is_guochuangInfo = true;
                break;
            }
            case InfoType::TV: //接下来获取电影
            {
                emit signal_getFanjuInfo(tr("E:/Videosource/影视/电影/"),InfoType::Movie);
                is_TVInfo= true;
                break;
            }
            case InfoType::Movie: //接着获取 纪录片
            {
                emit signal_getFanjuInfo(tr("E:/Videosource/影视/纪录片/"),InfoType::Documentary);
                is_MovieInfo = true;
                break;

            }
            case InfoType::Documentary: //接着获取更多
            {
                emit signal_getFanjuInfo(tr("E:/Videosource/影视/更多推荐/"),InfoType::TVMore);
                is_DocumentaryInfo = true;
                break;
            }
            case InfoType::TVMore:
            {
                emit signal_getFanjuInfo(tr("E:/Videosource/热门/"),InfoType::Hot);
                is_TVMoreInfo = true;
                break;
            }
            case InfoType::Hot:
            {
                is_Hot = true;
                break;
            }
            default:
                break;
            }

                    emit  signal_finshed_info(listinfo,infotype);

                     if(is_initFanjuInfo && is_guochuangInfo && is_TVInfo && is_MovieInfo && is_DocumentaryInfo && is_TVMoreInfo && is_Hot)
                    do_delThread();
                });




        connect(class_thread_xlsx,&Thread_QXlsx_Read::Info_i,this,[=](quint16 i,const fanjuInfo &info,InfoType infotype)
              {

          switch(infotype)
              {
          case InfoType::Fanju:
          {
              list_loveInfo.append(info);
              break;
          }
          case InfoType::GuoChuang:
          {
              list_GuocInfo.append(info);
              break;
          }
          case InfoType::TV:
          {
              list_TV.append(info);
              break;
          }
          case InfoType::Movie:
          {
              list_Movie.append(info);
              break;
          }
          case InfoType::Documentary:
          {
              list_Documentary.append(info);
              break;
          }
          case InfoType::TVMore:
          {
              list_TVMore.append(info);
              break;
          }
          case InfoType::Hot:
          {
              list_hot.append(info);
              break;
          }
          }

          emit signal_info_cnt_i(i,info,infotype); //发送第i个索引 信息已完成
      });


    }




    // 发送信号给线程
    emit signal_getFanjuInfo(tr("E:/Videosource/国创/"),GuoChuang);




}

void Video_Data_Proxy::do_delThread()
{

    disconnect(this,nullptr,class_thread_xlsx,nullptr);// 断开所有连接的信号
    disconnect(class_thread_xlsx,nullptr,this,nullptr);// 断开所有连接到特定对象的信号

    if(thread_1!=nullptr)
    {
        thread_1->quit();
        thread_1->wait(500);
        delete thread_1;
        thread_1 = nullptr;

        qDebug()<<"del thread_1 ";
    }
    if(class_thread_xlsx!=nullptr)
    {
        delete class_thread_xlsx;
        class_thread_xlsx = nullptr;

        qDebug()<<"del class_thread_xlsx ";
    }



}



void Video_Data_Proxy::do_OneVideo(QString videoPath, quint32 index)
{
    emit sendOneVideoPlayerIndo(videoPath,index);
}


