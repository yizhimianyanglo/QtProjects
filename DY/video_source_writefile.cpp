#include "video_source_writefile.h"

#include <QPixmap>
#include <QDir>
#include <QFile>
#include <QNetworkAccessManager>
#include <QNetworkReply>

Video_Source_WriteFile::Video_Source_WriteFile(QObject *parent)
    : QObject{parent}
{}



void Video_Source_WriteFile::downloadVideoToLocal(const QString &videoUrl, const QString &savePath, int index)
{


    QNetworkAccessManager *manager = new QNetworkAccessManager(this);

    QUrl url(videoUrl);
    QNetworkRequest request(url);

    // 设置必要的HTTP头
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Safari/537.36");
    request.setRawHeader("Referer", "https://www.bilibili.com");
    request.setRawHeader("Accept", "*/*");

    QNetworkReply *reply = manager->get(request);

    // 创建保存路径
    QString fileName = QString("%1.mp4").arg(index);
    QString fullPath = QDir(savePath).filePath(fileName);
    QFile *file = new QFile(fullPath);

    if (!file->open(QIODevice::WriteOnly)) {
        qDebug() << "无法创建文件:" << fullPath;
        delete file;
        return;
    }

    // 连接信号
    connect(reply, &QNetworkReply::readyRead, [file, reply]() {
        if (file->isOpen()) {
            file->write(reply->readAll());
        }
    });

    connect(reply, &QNetworkReply::downloadProgress, [this, index](qint64 bytesReceived, qint64 bytesTotal) {
        if (bytesTotal > 0) {
            int progress = (bytesReceived * 100) / bytesTotal;
            qDebug() << "下载进度" << index << ":" << progress << "% ("
                     << bytesReceived / 1024 << "KB /" << bytesTotal / 1024 << "KB)";
        }
    });

    connect(reply, &QNetworkReply::finished, [this, manager, reply, file, fullPath, index]() {
        if (reply->error() == QNetworkReply::NoError) {
            // 确保写入所有数据
            if (file->isOpen()) {
                file->write(reply->readAll());
                file->close();
            }
            qDebug() << "视频下载完成:" << fullPath;
            // emit videoDownloadFinished(index, fullPath);
        }
        else {
            qDebug() << "下载失败:" << reply->errorString();
            if (file->isOpen()) {
                file->close();
            }
            file->remove(); // 删除不完整的文件
        }


        emit;

        file->deleteLater();
        reply->deleteLater();
        manager->deleteLater();
    });
}

void Video_Source_WriteFile::downloadPixToLocal(const QPixmap &Pix, const QString &savePath, int index)
{
    QString fileName = QString("%1.png").arg(index);
    QString fullPath = savePath+fileName;
    if(! Pix.save(fullPath,"PNG",100))
    {
        qDebug()<<"图片写入失败";
    }

}
