#ifndef VIDEO_DATA_PROXY_H
#define VIDEO_DATA_PROXY_H


#include "QtWidgets/qwidget.h"
#include "global.h"
#include "thread_qxlsx_read.h"


#include <QWidget>
class QMutex;
class QThread;


// 唯一实例数据代理
// 在listBox 中获取数据后，存储到这里，供 VideoPlaybackInterface 使用


// 储存数据


class Video_Data_Proxy : public QWidget
{
    Q_OBJECT
public:
    ~Video_Data_Proxy();
    Video_Data_Proxy(const Video_Data_Proxy&) = delete;
    Video_Data_Proxy& operator=(const Video_Data_Proxy&) = delete;

   static Video_Data_Proxy * getVideoDataProxy();
   quint8 allres_index = 0;


    // 存储着homePage 播放页面
    static QList<VideoInfo> m_homeListVideo;  // 每个视频的信息   负责存储该页的视频资源
    static QList<QUrl> m_homeListVideoUrl; // 每个视频的真实本地播放地址
    static QList<fanjuInfo> list_loveInfo;  // "猜你喜欢"
    static QList<fanjuInfo> list_GuocInfo; // "国创"

    bool is_initFanjuInfo  = false;
    bool is_guochuangInfo = false;
    bool is_TVInfo = false;
    bool is_MovieInfo = false;
    bool is_DocumentaryInfo = false;
    bool is_TVMoreInfo = false;
    bool is_Hot = false;


    static QList<fanjuInfo> list_TV; //电视剧
    static QList<fanjuInfo> list_Movie;//电影
    static QList<fanjuInfo> list_Documentary;//纪录片
    static QList<fanjuInfo> list_TVMore;//更多推荐
    static QList<fanjuInfo> list_hot;//热门

    void updataListData();

    void getInfo();
    void getfanjuInfo(); //获取"猜你喜欢" 发送信号给子线程获取番剧info
    void getGuoCInfo();// 获取

    void do_delThread();


public slots:
   void do_OneVideo(QString videoPath,quint32 index);


signals:
   void sendOneVideoPlayerIndo(QString videoPath, quint32 index);



private:

    explicit Video_Data_Proxy(QWidget *parent = nullptr);
    static Video_Data_Proxy *videoDataProxy;

    static QMutex  m_Mutex;


    Thread_QXlsx_Read *class_thread_xlsx = nullptr;
    QThread *thread_1 = nullptr;


   QMetaObject::Connection m_fanjuInfoConnection; //接收完要断开该信号

signals:
    void uodataModelData(); //更改模型数据

    // ‘猜你喜欢’ 信号
    void signal_getFanjuInfo(QString path,InfoType infotype);
    void signal_finshed_info(const QList<fanjuInfo> &listinfo,InfoType infotype);
    void signal_info_cnt_i(int cnt_i,const fanjuInfo &info,InfoType infotype);

    void signal_ZhuiFanScrollBar_max();
    void signal_TV_ScrollBarMax();
    void siganl_Hot_ScrollBarMax();




};

#endif // VIDEO_DATA_PROXY_H
