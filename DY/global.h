#ifndef GLOBAL_H
#define GLOBAL_H


#include <QWidget>
#include <QString>
#include <QPixmap>
#include <QDateTime>


class QMediaPlayer;
class QVideoSink;



//定义视频信息结构体
struct VideoInfo
{
    QString filePath="";    // 视频文件路径
    QString title="";       // 视频标题
   // QString duration;    // 视频时长
    QString thumbnail="";   // 视频图片
    qint64 fileSize=0;     // 文件大小
    qint64 index;        //索引



   // QString videoPath; // 视频链接
   // QString m_pix; // 封面图片

    QPixmap cover_pix;//封面图片
    QString UPName=0;
    QString UPTXPath = "";
    //quint64 duration=0; // 视频时长
    quint64 play_count=0; //播放量
    quint64  danmu_count=0; //弹幕数
    quint64 videoDurtion;//视频时长
    quint64 videoTime; //视频发布时间
    quint64 likeCount=0; //点赞数

    quint64 Shoucang = 0;//收藏
    quint64 Toubi = 0;//投币

    QString videoRealUrl="";    // 真实视频地址（用于播放）
    quint64 cid =0;

};

enum ChatInfo
{
    login=0,
    msgHead,
    msgDatas,
    fileHead,
    fileDatas,
};

enum MsgType
{
    itsMsg,
    itsImage,
    itsFile
    //itsVideo
};

enum Direction {
    In=0,  // 接收
    Out  // 发送
};

enum FileType
{
    txt=0,
    pdf,
    docx,
    mp4,
    filetypeEmpty
};

struct MsgSendorRecv
{
    QString text=""; //发送或接收的文本消息
    Direction dirtion; //方向，是发送还是接收的
    QString TXPath;
    QPixmap TX; //提前储存头像
    QDateTime time;
   // QDateTime lastTime=QDateTime::fromString("2025-01-15 14:30:00", "yyyy-MM-dd hh:mm:ss");; //初始化时间;
    quint64 time1Totime2=0;
    MsgType msgtype;
    FileType fileType = filetypeEmpty;
    quint64 fileAllSize =0;
    QString fileName="";
    QString filePath=""; // 文件或图片的路径
    QPixmap pix; // 提前储存好图片

    // 缓存缩放后的图片尺寸（在消息创建时计算一次）
    mutable QSize cachedImageSize; // mutable 允许在 const 函数中修改

    bool is_iniMsg = false; //判断当前信息是否是消息初始化

};



struct fanjuInfo
{
    QString cover_path="";//封面的网址
    QPixmap cover_pix=QPixmap();
    QString hover_cover_path = "";
    QPixmap hover_cover_pix = QPixmap(); //悬停侯的封面

    QString score="";//评分
    QString title="";
    QString text ="";


    QString UPName=0;
    QString UPTXPath = "";
    //quint64 duration=0; // 视频时长
    quint64 play_count=0; //播放量
    quint64  danmu_count=0; //弹幕数
    quint64 videoDurtion;//视频时长
    quint64 videoTime; //视频发布时间

    quint64 likeCount=0; //点赞数
    quint64 Shoucang = 0;//收藏
    quint64 Toubi = 0;//投币



};

enum InfoType
{
    Fanju = 0,
    GuoChuang,
    TV,  //电视剧
    Movie,  //电影
    Documentary, //纪录片
    TVMore, //更多推荐
    Hot

};





class Global :public QWidget
{
    Q_OBJECT
public:
    Global(QWidget *parent = nullptr);


    static QPixmap CreateHeadShot(QString pixPath); // 圆形头像
    static QPixmap CreateHeadShot2(QPixmap pix); // 圆形头像
    static QPixmap CreateRadiusborder(QString pixPath,int radius); //圆角
    static QPixmap CreateRadiusboorder(QPixmap pixmap,int radius);
    static QPixmap CreateCreateRadiusboorder(QPixmap &pix ,int w ,int h ,int radius);



    void iniFrameCp();//初始化缩略图参数
    void captureFirstFrame(const QString &videoPath); // 启动捕获，不返回值
    QPixmap getPixmap(const QImage &image, int width, int height); // 根据 QImage 生成缩放 QPixmap


    static void setAcc(QString path); //设置用户的文件夹
    static void createWorkPath(QString path);


signals:
    void firstFrameCaptured(const QImage &frame); // 图像捕获完成信号


public:
    //媒体视频相关
    QMediaPlayer *m_player;
    QVideoSink *sink;

    // 聊天相关
    static bool is_connectToHost;
    static quint32 acc;
    static QString pwd;
    static QString nick;

    static quint32 targetAcc; // 我正在给谁发消息
    static quint32 msgFromacc; // 谁给我发了消息，新的消息来自谁

    static QString TXPath;
    static QString userPath;



};

#endif // GLOBAL_H
