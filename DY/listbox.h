#ifndef LISTBOX_H
#define LISTBOX_H

#include "recitem.h"
#include "global.h"
#include "video_source_writefile.h"
#include <QWidget>

#include "video_player_interface/video_data_proxy.h"


class QNetworkAccessManager;
class QNetworkReply;


struct HomeVideoInfo
{
    QString videoPath; // 视频链接
    QString m_pix; // 封面图片
    QString title; // 标题


    QString UPName=0;
    quint64 duration=0; // 视频时长
    quint64 play_count=0; //播放量
    quint64  danmu_count=0; //弹幕数
    quint64 videoDurtion;//视频时长
    quint64 videoTime; //视频发布时间
    quint64 likeCount=0; //点赞数
};


namespace Ui {
class ListBox;
}

class ListBox : public QWidget
{
    Q_OBJECT

public:
    explicit ListBox(QWidget *parent = nullptr);
    ~ListBox();


public slots:
    void on_recItemClicked();

    void readHttpRply(QNetworkReply *reply);

signals:
    void sendResource(QString videoPath,quint32 index);// 发送视频资源信号

    void initNetwrk_ok();
    void shuaxinData();


    void do_download_0_6(const QString &videoUrl, const QString &savePath, int index);
    void do_download_7_13(const QString &videoUrl, const QString &savePath, int index);
    void do_download_14_19(const QString &videoUrl, const QString &savePath, int index);

public:
    // 存储着homePage 播放页面
   // static QList<VideoInfo> m_homeListVideo;  // 每个视频的信息   负责存储该页的视频资源
    /* 初始化 homePage的视频页 */
    void iniHomePage();

    void iniJieMian();

    void initNetwork(); // 获取视频接口数据

    void getNetwork_cover_pix(int index);

    void getVideoRealUrl(const QString &bvid,const quint64& cid, quint32 index);

    QString generateWBI(const QString& bvid, const QString& cid);

   // void downloadVideoToLocal(const QString &videoUrl, const QString &savePath, int index);
     void downloadPixToLocal(const QPixmap &Pix, const QString &savePath, int index);
    void downloadTexttoLocal(const VideoInfo &info,const QString &savePath,int index);


    bool deleteFolderContents(const QString &absolutePath);


    void update_data();



    void del();



private:
    Ui::ListBox *ui;


    Video_Data_Proxy *videoDataProxy = Video_Data_Proxy::getVideoDataProxy();

    QString str = "widget_";

    QList<RecItem*> recItems;

    QList<VideoInfo> downlocalInfoList; // 储存网络获取到的资源，并保存到本地

    QNetworkAccessManager *manager;
    QNetworkReply *reply;

    quint8 cnt=0;
    quint8 cnt_url =0;


    // 多线程下载音频到本地
    Video_Source_WriteFile *v_S_W_1 = nullptr;
    QThread *thread_1 = nullptr;

    Video_Source_WriteFile *v_S_W_2 = nullptr;
    QThread *thread_2 = nullptr;

    Video_Source_WriteFile *v_S_W_3 = nullptr;
    QThread *thread_3 = nullptr;



    bool is_first = true;

   // quint8 allres_index = 0;

    int Requestpage=1;


    // QWidget interface
protected:
    void resizeEvent(QResizeEvent *event) override;
};



#endif // LISTBOX_H
