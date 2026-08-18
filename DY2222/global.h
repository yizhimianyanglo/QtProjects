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
    QString filePath;    // 视频文件路径
    QString title;       // 视频标题
   // QString duration;    // 视频时长
    QString thumbnail;   // 视频图片
    qint64 fileSize;     // 文件大小
    qint64 index;        //索引

    VideoInfo() : fileSize(0) {}

    VideoInfo(const QString &path, const QString &title = "",
              const QString &thumb = "",
              qint64 size = 0)
        : filePath(path), title(title),
        thumbnail(thumb), fileSize(size) {}
    // VideoInfo(const QString &path, const QString &title = "",
    //           const QString &duration = "", const QPixmap &thumb = QPixmap(),
    //           qint64 size = 0)
    //     : filePath(path), title(title), duration(duration),
    //     thumbnail(thumb), fileSize(size) {}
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
};

enum Direction {
    In=0,  // 接收
    Out  // 发送
};

enum FileType
{
    txt=0,
    pdf,
    docx
};

struct MsgSendorRecv
{
    QString text; //发送或接收的文本消息
    Direction dirtion; //方向，是发送还是接收的
    QString TXPath;
    QPixmap TX; //提前储存头像
    QDateTime time;
    MsgType msgtype;
    FileType fileType;
    quint64 fileAllSize;
    QString fileName;
    QString filePath; // 文件或图片的路径
    QPixmap pix; // 提前储存好图片

    // 缓存缩放后的图片尺寸（在消息创建时计算一次）
    mutable QSize cachedImageSize; // mutable 允许在 const 函数中修改
};




class Global :public QWidget
{
    Q_OBJECT
public:
    Global(QWidget *parent = nullptr);


    static QPixmap CreateHeadShot(QString pixPath); // 圆形头像
    static QPixmap CreateRadiusborder(QString pixPath,int radius); //圆角
    //static QPixmap CreateRadiusImage(QPixmap& src,int radius); //传入的是图片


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
