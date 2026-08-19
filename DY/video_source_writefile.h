#ifndef VIDEO_SOURCE_WRITEFILE_H
#define VIDEO_SOURCE_WRITEFILE_H

#include <QObject>

class Video_Source_WriteFile : public QObject
{
    Q_OBJECT
public:
    explicit Video_Source_WriteFile(QObject *parent = nullptr);


public:
    void downloadVideoToLocal(const QString &videoUrl, const QString &savePath, int index);
    void downloadPixToLocal(const QPixmap &Pix,const QString &savePath,int index);


signals:
};

#endif // VIDEO_SOURCE_WRITEFILE_H
