#include "listbox.h"
#include "ui_h/ui_listbox.h"

#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPropertyAnimation>
#include <QThread>
#include <QTimer>
#include <QUrlQuery>

//QList<VideoInfo> ListBox::m_homeListVideo;


ListBox::ListBox(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ListBox)
{
    ui->setupUi(this);

   // qDebug()<<"In listBox";

      recItems = findChildren<RecItem*>(); //20个
   // qDebug()<<"recItems.size:"<<recItems.size();

   //initNetwork(); // 获取视频接口数据





    // // // 多线程批量下载音频
    // v_S_W_1 = new Video_Source_WriteFile;
    // thread_1= new QThread(this);
    // v_S_W_1->moveToThread(thread_1);
    // connect(this,&ListBox::do_download_0_6,v_S_W_1,&Video_Source_WriteFile::downloadVideoToLocal);
    // thread_1->start();

    // v_S_W_2 = new Video_Source_WriteFile;
    // thread_2= new QThread(this);
    // v_S_W_2->moveToThread(thread_2);
    // connect(this,&ListBox::do_download_7_13,v_S_W_2,&Video_Source_WriteFile::downloadVideoToLocal);
    // thread_2->start();

    // v_S_W_3 = new Video_Source_WriteFile;
    // thread_3= new QThread(this);
    // v_S_W_3->moveToThread(thread_3);
    // connect(this,&ListBox::do_download_14_19,v_S_W_3,&Video_Source_WriteFile::downloadVideoToLocal);
    // thread_3->start();


    iniJieMian();


   connect(this,&ListBox::sendResource,videoDataProxy,&Video_Data_Proxy::do_OneVideo);


}


ListBox::~ListBox()
{
    if(thread_1 && thread_1->isRunning())
    {
        thread_1->quit();
        thread_1->wait();
        qDebug()<<"thread_1 stop";
    }

    if(thread_2 && thread_2->isRunning())
    {
        thread_2->quit();
        thread_2->wait();
         qDebug()<<"thread_2 stop";
    }

    if(thread_3 && thread_3->isRunning())
    {
        thread_3->quit();
        thread_3->wait();
         qDebug()<<"thread_3 stop";
    }
    if(v_S_W_1)
    {
        v_S_W_1->deleteLater();
        v_S_W_1 = nullptr;
        qDebug()<<"v_S_W_1 delete";
    }

    if(v_S_W_2)
    {
        v_S_W_2->deleteLater();
        v_S_W_2 = nullptr;
        qDebug()<<"v_S_W_2 delete";
    }

    if(v_S_W_3)
    {
        v_S_W_3->deleteLater();
        v_S_W_3 = nullptr;
        qDebug()<<"v_S_W_3 delete";
    }

    delete ui;
}

void ListBox::del()
{
    if(thread_1 && thread_1->isRunning())
    {
        thread_1->quit();
        thread_1->wait();
        qDebug()<<"thread_1 stop";
    }

    if(thread_2 && thread_2->isRunning())
    {
        thread_2->quit();
        thread_2->wait();
        qDebug()<<"thread_2 stop";
    }

    if(thread_3 && thread_3->isRunning())
    {
        thread_3->quit();
        thread_3->wait();
        qDebug()<<"thread_3 stop";
    }
    if(v_S_W_1)
    {
        v_S_W_1->deleteLater();
        v_S_W_1 = nullptr;
        qDebug()<<"v_S_W_1 delete";
    }

    if(v_S_W_2)
    {
        v_S_W_2->deleteLater();
        v_S_W_2 = nullptr;
        qDebug()<<"v_S_W_2 delete";
    }

    if(v_S_W_3)
    {
        v_S_W_3->deleteLater();
        v_S_W_3 = nullptr;
        qDebug()<<"v_S_W_3 delete";
    }
}


void ListBox::on_recItemClicked()
{

    // Widget_index

    // 放松播放信号
    RecItem *recItem = static_cast<RecItem*>(sender()); //获取点击者
    QString m_name = recItem->objectName();
    QStringList pars = m_name.split("_"); //获取第多少个
    int index  = pars[1].toInt();

   qDebug()<<"点击了第"<<index<<"个视频"<<"  "<<videoDataProxy->m_homeListVideo[index].title;

    emit sendResource(videoDataProxy->m_homeListVideo[index].filePath,index);

}

void ListBox::readHttpRply(QNetworkReply *reply)
{

    if(reply->error()==QNetworkReply::NoError)
    {
        downlocalInfoList.clear();
        auto data = reply->readAll();
        QJsonDocument document = QJsonDocument::fromJson(data);


        if(!document.isNull() && document.isObject())
        {
            QJsonObject root = document.object();

            // 检查API状态
            if (root["code"].toInt() == 0) {
                QJsonObject dataObj = root["data"].toObject();
                QJsonArray items = dataObj["item"].toArray();

                qDebug() << "成功获取" << items.size() << "条视频数据";

                // 解析每条视频
                for (int i = 0; i < items.size(); i++)
                {
                    QJsonObject video = items[i].toObject();

                    QString title = video["title"].toString(); //标题
                    QString cover_pix_path = video["pic"].toString(); // 封面图片
                    QString upName = video["owner"].toObject()["name"].toString();  // up name
                    QString upheadShotpath = video["owner"].toObject()["face"].toString(); // up 头像
                    quint64 viewCount = video["stat"].toObject()["view"].toInt(); //播放量
                    quint64 likeCount = video["stat"].toObject()["like"].toInt(); //点赞数
                    quint64 danmakuCount = video["stat"].toObject()["danmaku"].toInteger(); // 弹幕数

                    quint64 video_duration = video["duration"].toInteger();//视频时长
                    quint64 video_time = video["pubdate"].toInteger();//视频发布时间

                    QString video_url = video["uri"].toString(); // 视频网址链接

                    // 获取bvid
                    QString bvid = video["bvid"].toString();
                    quint64 cid = video["cid"].toInteger();


/*
                    qDebug() << "视频" << i+1 << ":";
                    qDebug() << "  标题:" << title;
                    qDebug() << "  UP主:" << upName;
                    qDebug()<<"up 头像："<<upheadShotpath;
                    qDebug() << "  播放量:" << viewCount;
                    qDebug() << "  点赞数:" << likeCount;
                    qDebug()<< " 弹幕数："<<danmakuCount;
                    qDebug()<<"视频时长："<<video_duration;
                    qDebug()<<"视频发布时间"<<video_time;
                    qDebug()<<"封面图片："<<cover_pix_path;
                    qDebug()<<"视频链接"<<video_url;

                    qDebug() << "  BV号:" << video["bvid"].toString();

                    qDebug() << "  --------------------";
*/


                    VideoInfo info;
                    info.filePath = QString("C:/Users/22700/Desktop/test/BiliBili/video_source/%1/%2.mp4").arg(videoDataProxy->allres_index).arg(i);
                    info.title = title;
                    info.thumbnail = cover_pix_path;
                    info.UPName = upName;
                    info.videoDurtion = video_duration;
                    info.play_count = viewCount;
                    info.danmu_count = danmakuCount;
                    info.videoTime = video_time;
                    info.likeCount = likeCount;
                    info.cid = cid;
                    info.UPTXPath = upheadShotpath;


                    downlocalInfoList.append(info);

                    getNetwork_cover_pix(i);

                    QString path = QString("C:/Users/22700/Desktop/test/BiliBili/video_info/%1/").arg(videoDataProxy->allres_index);
                    //写入视频信息
                    downloadTexttoLocal(info,path,i);


                    // 获取真实视频地址
                    getVideoRealUrl(bvid,cid, i);

                }

            }
        }

    }
    else {
        qDebug() << "网络错误:" << reply->errorString();
    }



    reply->deleteLater();

}

void ListBox::initNetwork()
{
    Requestpage++;
    manager = new QNetworkAccessManager(this);

   // auto url = QUrl("https://api.bilibili.com/x/web-interface/wbi/index/top/feed/rcmd");
    // QUrlQuery query(url); //创建 QUrlQuery 对象 作用是安全、正确地构建和管理 URL 中的查询参数
    // query.addQueryItem("fetch_idx",QString::number(Requestpage)); // 页数
    // url.setQuery(query);


    QUrl url = QUrl(QString("https://api.bilibili.com/x/web-interface/wbi/index/top/feed/rcmd?fetch_idx=%1").arg(Requestpage));

    QNetworkRequest request(url);
    //用于设置网络请求的特定属性，通过 QNetworkRequest::Attribute 枚举值指定属性类型，使用 QVariant 类型的值设置属性值。
    request.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::AlwaysNetwork); // 禁用缓存  禁用缓存：QNetworkRequest::AlwaysNetwork 确保每次请求都从服务器获取最新数据

    // HTTP 请求头设置：User-Agent、Accept、Cache-Control 和 Pragma
    // User-Agent：模拟浏览器请求（Bilibili 通常会检查 User-Agent）  伪装成Chrome浏览器. 模拟浏览器行为：告诉服务器"这是一个浏览器请求"，而非爬虫或自动化脚本
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
    request.setRawHeader("Accept", "application/json"); //Accept Header：指定服务器返回 JSON 格式数据    指定期望的响应格式：告诉服务器"我只接受 JSON 格式的数据"



    //确保获取最新数据：强制服务器不使用缓存，返回实时数据
    // Cache-Control	max-age=0	要求服务器返回最新数据	HTTP/1.1 标准头，max-age=0 表示不接受缓存
    //    Pragma	no-cache	兼容 HTTP/1.0 服务器	旧版 HTTP 标准头，no-cache 表示不使用缓存
    request.setRawHeader("Cache-Control", "max-age=0"); //缓存控制：Cache-Control 和 Pragma 头确保不使用缓存
    request.setRawHeader("Pragma", "no-cache");


    reply = manager->get(request);

    connect(manager,&QNetworkAccessManager::finished,this,&ListBox::readHttpRply);
}

void ListBox::getNetwork_cover_pix(int index)
{

    QNetworkAccessManager *manager_ = new QNetworkAccessManager(this);

    if(downlocalInfoList.size()<=index)
    {
        qDebug()<<"downlocalInfoList.size()<index";
        return;
    }
    QString path = downlocalInfoList[index].thumbnail;

    QUrl url((QUrl(path)));
    QNetworkRequest requ(url);

    QNetworkReply *reply2 = manager_->get(requ);

    connect(reply2,&QNetworkReply::finished,this,[this,reply2,manager_,index]()
            {
                if(reply2->error() == QNetworkReply::NoError)
                {
                   //qDebug()<<"In ";
                    QPixmap pix = QPixmap::fromImage(QImage::fromData(reply2->readAll()));
                    downlocalInfoList[index].cover_pix=pix;


                    if(pix.isNull())
                    {
                        qDebug()<<"图片为空";
                    }
                    else
                    {
                       // qDebug()<<"zhengch"<<" index:"<<index;
                        //qDebug()<<"index"<< index<<" pix ok";
                       cnt++;

                       // 把图片写入文件夹
                       QString pix_path = QString("C:/Users/22700/Desktop/test/BiliBili/video_source/%1/").arg(videoDataProxy->allres_index);

                      // 写入图片
                      downloadPixToLocal(pix,pix_path,index);

                    }

                }
                else
                {
                    qDebug()<<"图片获取失败";
                }





                reply2->deleteLater();
                manager_->deleteLater();


                // if(cnt==20)
                // {
                //     emit initNetwrk_ok();// 现在是全部获取完图片后发送信号
                //     cnt=0;
                // }
            });
}



void ListBox::getVideoRealUrl(const QString &bvid, const quint64 &cid ,quint32 index)
{



    QNetworkAccessManager *manager_ = new QNetworkAccessManager(this);


    // // 使用不需要WBI签名的简化API
    QString apiUrl = QString("https://api.bilibili.com/x/player/playurl?"
                             "bvid=%1&"
                             "cid=%2&"
                             "qn=32"        // 视频质量：80=1080p, 64=720p, 32=480p
                            // "fnval=16&"     // 请求dash格式
                            // "fourk=1"
                             )
                         .arg(bvid)
                         .arg(cid);





    QUrl url = QUrl(apiUrl);

    QNetworkRequest request(url);
    //用于设置网络请求的特定属性，通过 QNetworkRequest::Attribute 枚举值指定属性类型，使用 QVariant 类型的值设置属性值。
    request.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::AlwaysNetwork); // 禁用缓存  禁用缓存：QNetworkRequest::AlwaysNetwork 确保每次请求都从服务器获取最新数据

    // HTTP 请求头设置：User-Agent、Accept、Cache-Control 和 Pragma
    // User-Agent：模拟浏览器请求（Bilibili 通常会检查 User-Agent）  伪装成Chrome浏览器. 模拟浏览器行为：告诉服务器"这是一个浏览器请求"，而非爬虫或自动化脚本
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
    request.setRawHeader("Accept", "application/json"); //Accept Header：指定服务器返回 JSON 格式数据    指定期望的响应格式：告诉服务器"我只接受 JSON 格式的数据"

    request.setRawHeader("Referer", "https://www.bilibili.com");
    // 添加Cookie（重要）
    QString cookie = "DedeUserID=1249518163; DedeUserID__ckMd5=e7378e785145095a; theme-tip-show=SHOWED; buvid4=B83F698E-C4D4-AF3D-F1A2-627F0B2FE1FC80860-024091508-xo8sLX9UMyjx81NTR4s9JB95A4N5y9Xi3AIeMcZ/vpoHQme/CZ2yqxlFCnjf6tbR; _uuid=9A210BF10B-21B3-10436-96C6-B10112575824D07028infoc; enable_web_push=DISABLE; theme-avatar-tip-show=SHOWED; CURRENT_QUALITY=80; theme-switch-show=SHOWED; buvid_fp=5524c64b4cfe3ee43562da1e5b1023d9; rpdid=|(Juum)kmuJm0J'u~Yu|RuRJm; buvid3=E6513A30-3ABD-9A12-5E31-F84FE437FFCE43346infoc; b_nut=1762607243; bmg_af_switch=1; bmg_src_def_domain=i2.hdslb.com; SESSDATA=f129cf77%2C1778560549%2Cd4b79%2Ab2CjCr1UAKPIFOhY-2i-XvkxhgHNKXMIVv3R6khccyv_1H6KwGDGXbmbvSnAPa-yb-ZlUSVl9nNllndjdpUVpHemZ5TFV0bHdwN1EyeGI4YVgxTGd3elFNQlRuVHUwNlRHbHdMVzZOaUI4MXNldkFlTndBWVFDZXkxVlc2NF92RnIzSjBrVE0yaHhBIIEC; bili_jct=ecf6dcd9f65f8e947d6be8b9a4e0d9a1; bili_ticket=eyJhbGciOiJIUzI1NiIsImtpZCI6InMwMyIsInR5cCI6IkpXVCJ9.eyJleHAiOjE3NjMyNjg2MDEsImlhdCI6MTc2MzAwOTM0MSwicGx0IjotMX0.gwo4fZTlwCjQ89LhKq6nJbeeRKhZcckMt7lbpFpcEHg; bili_ticket_expires=1763268541; sid=78o5oaeu; bp_t_offset_1249518163=1134967617891598336; CURRENT_FNVAL=4048; b_lsid=41387168_19A81E579E9; home_feed_column=4; browser_resolution=728-941";
    if (!cookie.isEmpty()) {
        request.setRawHeader("Cookie", cookie.toUtf8());
    }

    //确保获取最新数据：强制服务器不使用缓存，返回实时数据
    // Cache-Control	max-age=0	要求服务器返回最新数据	HTTP/1.1 标准头，max-age=0 表示不接受缓存
    //    Pragma	no-cache	兼容 HTTP/1.0 服务器	旧版 HTTP 标准头，no-cache 表示不使用缓存
    request.setRawHeader("Cache-Control", "max-age=0"); //缓存控制：Cache-Control 和 Pragma 头确保不使用缓存
    request.setRawHeader("Pragma", "no-cache");


    QNetworkReply *reply_ = manager_->get(request);

    connect(reply_, &QNetworkReply::finished, this, [this, manager_, reply_,index]() {
        if (reply_->error() == QNetworkReply::NoError) {
            QByteArray data = reply_->readAll();
            QJsonDocument document = QJsonDocument::fromJson(data);

            if (!document.isNull() && document.isObject()) {
                QJsonObject root = document.object();

                if (root["code"].toInt() == 0)
                {
                    QJsonObject dataObj = root["data"].toObject();
                    QJsonArray durlArray = dataObj["durl"].toArray();

                    if (!durlArray.isEmpty())
                    {
                        QJsonObject durlObj = durlArray[0].toObject();

                        // 直接获取主URL，不检查是否为空
                        QString videoUrl = durlObj["url"].toString();

                        if (!videoUrl.isEmpty())
                        {
                           // qDebug() << "成功获取主视频URL:" << videoUrl;

                            downlocalInfoList[index].videoRealUrl = videoUrl;

                           cnt_url++;

                          //  qDebug()<<"真实视频地址："<<index<<" :"<<videoUrl;
                          // qDebug()<<"index "<<index<<" cnt_url:"<<cnt_url;

                           QString path = QString("C:/Users/22700/Desktop/test/BiliBili/video_source/%1/").arg(videoDataProxy->allres_index);

                           // 下载音频到本地
                          // downloadVideoToLocal(videoUrl,path,index);

                           if(index>=0 && index<=9)
                           {
                               emit do_download_0_6(videoUrl,path,index);
                           }
                           else if(index<=19)
                           {
                                emit do_download_7_13(videoUrl,path,index);
                           }
                           else if(index<=29)
                           {
                               emit do_download_14_19(videoUrl,path,index);
                           }


                            // 使用主URL进行后续操作
                        } else {
                            qDebug() << "主URL为空，这不应该发生";
                        }
                    }
                }


            }
        }

        manager_->deleteLater();
        reply_->deleteLater();
    });


}

QString ListBox::generateWBI(const QString &bvid, const QString &cid)
{
    const QString wbi_key = "bilibili";

    // 生成加密参数
    QString params = "bvid=" + bvid + "&cid=" + cid + "&qn=116";

    // 使用MD5生成签名
    QString sign = QCryptographicHash::hash(params.toUtf8(), QCryptographicHash::Md5).toHex();

    // 拼接签名和密钥
    QString wbi = sign + wbi_key;

    // 再次使用MD5生成
    QString wbi_sign = QCryptographicHash::hash(wbi.toUtf8(), QCryptographicHash::Md5).toHex();

    return wbi_sign; // 返回WBI签名，不要添加"wbi="
}

// void ListBox::downloadVideoToLocal(const QString &videoUrl, const QString &savePath, int index)
// {
//     QNetworkAccessManager *manager = new QNetworkAccessManager(this);

//     QUrl url(videoUrl);
//     QNetworkRequest request(url);

//     // 设置必要的HTTP头
//     request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36");
//     request.setRawHeader("Referer", "https://www.bilibili.com");
//     request.setRawHeader("Accept", "*/*");

//     QNetworkReply *reply = manager->get(request);

//     // 创建保存路径
//     QString fileName = QString("video_%1.mp4").arg(index);
//     QString fullPath = QDir(savePath).filePath(fileName);
//     QFile *file = new QFile(fullPath);

//     if (!file->open(QIODevice::WriteOnly)) {
//         qDebug() << "无法创建文件:" << fullPath;
//         delete file;
//         return;
//     }

//     // 连接信号
//     connect(reply, &QNetworkReply::readyRead, [file, reply]() {
//         if (file->isOpen()) {
//             file->write(reply->readAll());
//         }
//     });

//     connect(reply, &QNetworkReply::downloadProgress, [this, index](qint64 bytesReceived, qint64 bytesTotal) {
//         if (bytesTotal > 0) {
//             int progress = (bytesReceived * 100) / bytesTotal;
//             qDebug() << "下载进度" << index << ":" << progress << "% ("
//                      << bytesReceived / 1024 << "KB /" << bytesTotal / 1024 << "KB)";
//         }
//     });

//     connect(reply, &QNetworkReply::finished, [this, manager, reply, file, fullPath, index]() {
//         if (reply->error() == QNetworkReply::NoError) {
//             // 确保写入所有数据
//             if (file->isOpen()) {
//                 file->write(reply->readAll());
//                 file->close();
//             }
//             qDebug() << "视频下载完成:" << fullPath;
//            // emit videoDownloadFinished(index, fullPath);
//         }
//         else {
//             qDebug() << "下载失败:" << reply->errorString();
//             if (file->isOpen()) {
//                 file->close();
//                 file->remove(); // 删除不完整的文件
//             }
//         }

//         file->deleteLater();
//         reply->deleteLater();
//         manager->deleteLater();
//     });
// }

void ListBox::downloadPixToLocal(const QPixmap &Pix, const QString &savePath, int index)
{
    QString fileName = QString("%1.png").arg(index);
    QString fullPath = savePath+fileName;


    if(! Pix.save(fullPath,"PNG",100))
    {
        qDebug()<<"图片写入失败";
    }

}

void ListBox::downloadTexttoLocal(const VideoInfo &info, const QString &savePath, int index)
{
    QString fileName = QString("%1.txt").arg(index);
    fileName = savePath+fileName;

    QFile file(fileName);
    if(!file.open(QIODevice::WriteOnly))
    {
        qDebug()<<"视频信息写入失败";
        return;
    }

    // playCount##danmu##videoDuration#title##upName##videoTime
    QString text = QString("%1##%2##%3##%4##%5##%6##%7").arg(info.play_count).arg(info.danmu_count).arg(info.videoDurtion).arg(info.title)
                       .arg(info.UPName).arg(info.videoTime).arg(info.UPTXPath);

    if( -1== file.write(text.toUtf8()))
    {
        qDebug()<<"视频文件信息写入失败";
    }


    file.close();

}


void ListBox::update_data()
{

    /*
    //删除旧的数据
    QString path = QString("C:/Users/22700/Desktop/test/BiliBili/video_source/%1/").arg(videoDataProxy->allres_index);
    deleteFolderContents(path);
    path = QString("C:/Users/22700/Desktop/test/BiliBili/video_info/%1/").arg(videoDataProxy->allres_index);
    deleteFolderContents(path);


    initNetwork(); // 获取视频接口数据  下载数据到删除文件夹内
*/





    // 更新数据
    // videoDataProxy->allres_index ++;
    // videoDataProxy->allres_index%=2;

    iniJieMian();


    qDebug()<<"update data";
}


void ListBox::resizeEvent(QResizeEvent *event)
{
    int w = this->width();


    return QWidget::resizeEvent(event);
}


bool ListBox::deleteFolderContents(const QString &absolutePath)
{
  //  QString absolutePath = "C:/Users/22700/Desktop/test/BiliBili/video_source/";
    QDir dir(absolutePath);

    // 检查文件夹是否存在
    if (!dir.exists()) {
        qDebug() << "文件夹不存在:" << absolutePath;
        return false;
    }

    // 安全检查：确保路径是绝对路径
    if (!QDir::isAbsolutePath(absolutePath)) {
        qDebug() << "路径不是绝对路径:" << absolutePath;
        return false;
    }

    // 获取文件夹中的所有内容（文件和文件夹）
    QFileInfoList entries = dir.entryInfoList(QDir::NoDotAndDotDot | QDir::AllEntries);

    int deletedCount = 0;
    int errorCount = 0;

    for (const QFileInfo &entry : entries) {
        QString entryPath = entry.absoluteFilePath();

        if (entry.isDir()) {
            // 递归删除子文件夹
            QDir subDir(entryPath);
            if (subDir.removeRecursively()) {
                deletedCount++;
                qDebug() << "成功删除文件夹:" << entryPath;
            } else {
                errorCount++;
                qDebug() << "删除文件夹失败:" << entryPath;
            }
        } else {
            // 删除文件
            if (QFile::remove(entryPath)) {
                deletedCount++;
                qDebug() << "成功删除文件:" << entryPath;
            } else {
                errorCount++;
                qDebug() << "删除文件失败:" << entryPath;
            }
        }
    }

    qDebug() << "删除完成! 成功:" << deletedCount << "个, 失败:" << errorCount << "个";
    return (errorCount == 0);
}

void ListBox::iniHomePage()
{


}


// 设置前端界面
void ListBox::iniJieMian()
{
/*
  //  recItems = findChildren<RecItem*>(); //20个
    videoDataProxy->m_homeListVideo.clear();

    // 先判断视频下载的索引，是否有漏
  QString video_path = QString("C:/Users/22700/Desktop/test/BiliBili/video_source/%1/").arg(videoDataProxy->allres_index);
    QString text_data = QString("C:/Users/22700/Desktop/test/BiliBili/video_info/%1/").arg(videoDataProxy->allres_index);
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
      // playCount##danmu##videoDuration#title##upName##videoTime
       //  723301##729##159##西安交通大学2000名高雅人士同跳企鹅舞双人版##杨光723##1762877149

         VideoInfo info;
         info.play_count=infoList[0].toLongLong();
         info.danmu_count=infoList[1].toLongLong();
         info.videoDurtion=infoList[2].toLongLong();
         info.title=infoList[3];
         info.UPName=infoList[4];
         info.videoTime=infoList[5].toLongLong();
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

         videoDataProxy->m_homeListVideo.append(info);


          j++;
          if(j>19) break;
      }
  }

*/


    videoDataProxy->updataListData();


    for(int i=0;i<recItems.size();i++)
    {
        VideoInfo info = videoDataProxy->m_homeListVideo[i]; //获取到第i个信息

        if(recItems[i])
        {
            disconnect(recItems[i],&RecItem::recItemClicked,this,&ListBox::on_recItemClicked);
            connect(recItems[i],&RecItem::recItemClicked,this,&ListBox::on_recItemClicked);



            recItems[i]->setImage(videoDataProxy->m_homeListVideo[i].cover_pix);
            recItems[i]->setText(videoDataProxy->m_homeListVideo[i].title);
            recItems[i]->setPlayCount(videoDataProxy->m_homeListVideo[i].play_count);
            recItems[i]->setPlayDanmu(videoDataProxy->m_homeListVideo[i].danmu_count);
            recItems[i]->setUPName(videoDataProxy->m_homeListVideo[i].UPName);
            recItems[i]->setvideoduration(videoDataProxy->m_homeListVideo[i].videoDurtion);
            recItems[i]->setDurtime(videoDataProxy->m_homeListVideo[i].videoTime);
        }
    }

    if(is_first)
    {
        QTimer::singleShot(10,[=]()
                           {
                               emit initNetwrk_ok();
            is_first = false;
                           });
    }

    else
    {
        QTimer::singleShot(10,[=]()
                           {
                               emit shuaxinData();
                           });
    }

}
