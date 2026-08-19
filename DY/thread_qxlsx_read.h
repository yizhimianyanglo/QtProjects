#ifndef THREAD_QXLSX_READ_H
#define THREAD_QXLSX_READ_H

#include <QObject>
#include "global.h"


class QNetworkAccessManager;


class Thread_QXlsx_Read : public QObject
{
    Q_OBJECT
public:
    explicit Thread_QXlsx_Read(QObject *parent = nullptr);


    void getfanjuInfo(QString path,InfoType infotype); //获取番剧信息
   // void getGuoCInfo();

    QList<fanjuInfo> list_loveInfo;
    QList<fanjuInfo> list_GuoCInfo;
    QList<fanjuInfo> list_TV;
    QList<fanjuInfo> list_Movie;
    QList<fanjuInfo> list_Documentary;
    QList<fanjuInfo> list_TVMore;
    QList<fanjuInfo> list_Hot;

    QNetworkAccessManager *m_manager;

    int pendingRequests =0;
    quint16 cnt_i = 0;
    bool is_cover_pix = false , is_hoverCover_pix = false;

signals:
    void finshed_Info(const QList<fanjuInfo>& info,InfoType infotype);
    void Info_i(int cnt_i,const fanjuInfo &info,InfoType infotype);
};

#endif // THREAD_QXLSX_READ_H
