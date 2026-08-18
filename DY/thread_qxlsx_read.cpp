#include "thread_qxlsx_read.h"


#include "xlsxdocument.h"
#include "xlsxchartsheet.h"
#include "xlsxcellrange.h"
#include "xlsxchart.h"
#include "xlsxrichstring.h"
#include "xlsxworkbook.h"

#include <QDir>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

using namespace QXlsx;


Thread_QXlsx_Read::Thread_QXlsx_Read(QObject *parent)
    : QObject{parent}
{
    m_manager = new QNetworkAccessManager(this);
}

void Thread_QXlsx_Read::getfanjuInfo(QString filePath,InfoType infotype)
{

    QDir dir(filePath);
    int count = dir.entryList(QStringList() << "*.xlsx",QDir::Files).size();
    QStringList strs = dir.entryList(   //只要 .xlsx 文件
        QStringList() << "*.xlsx",
        QDir::Files
        );

    pendingRequests =0;
    cnt_i=0;
    is_cover_pix = false;
    is_hoverCover_pix = false;


    // 多个xlsx表
    for(int i=0;i<count;i++)
    {
        QString path = QString(filePath+"%1").arg(strs[i]);
        // qDebug()<<path;

        //  qDebug()<<"当前正在获取 path"<<path;

        if(!QFile(path).exists())
        {
            qDebug()<<"文件不存在";
            continue;
        }
        QXlsx::Document xlsx(path);


        if (!xlsx.load()) {
            qDebug() << "文件加载失败";
            continue;
        }


        QXlsx::Worksheet *sheet = xlsx.currentWorksheet();
        if (!sheet) {
            qDebug() << "没有工作表";
            continue;
        }

        QXlsx::CellRange range = sheet->dimension();

        int firstRow = range.firstRow();
        int lastRow = range.lastRow();
        int col = range.columnCount();



        if(infotype!=Hot)

        {

            // 读取其中一个表
            for(int i = firstRow+1;i<=lastRow;i++)
            {
                fanjuInfo info;
                info.cover_path=sheet->read(i,5).toString();

                quint8 index = info.cover_path.indexOf("@");
                info.cover_path = info.cover_path.left(index);//封面
                info.score = sheet->read(i,6).toString(); //评分
                info.title = sheet->read(i,7).toString(); //标题
                info.text = sheet ->read(i,8).toString(); //文本
                info.hover_cover_path = sheet->read(i,9).toString(); //悬停封面
                index = info.hover_cover_path.indexOf("@");
                info.hover_cover_path = info.hover_cover_path.left(index);




                if(info.cover_path.isNull())
                {

                    if (infotype == InfoType::Fanju)
                        list_loveInfo.append(info);
                    else if (infotype == InfoType::GuoChuang)
                        list_GuoCInfo.append(info);
                    else if(infotype == InfoType::TV)
                        list_TV.append(info);
                    else if(infotype == InfoType::Movie)
                        list_Movie.append(info);
                    else if(infotype == InfoType::Documentary)
                        list_Documentary.append(info);
                    else if(infotype == InfoType::TVMore)
                        list_TVMore.append(info);
                    qDebug()<<"封面图片路径 is nullptr";
                    continue;
                }

                pendingRequests++;  // 网络请求计数

                //  qDebug()<<"pendingRequests++ 目前== " <<pendingRequests;




                // 获取封面图片的网络请求
                {
                    // 发送封面图请求
                    QUrl coverUrl(QString("https:" + info.cover_path));
                    //  qDebug() << "封面图请求：" << coverUrl.toString();
                    QNetworkRequest coverRequest(coverUrl);


                    QNetworkReply *coverReply = m_manager->get(coverRequest);
                    connect(coverReply, &QNetworkReply::finished, this, [this, coverReply, info, infotype]() mutable {
                        if (coverReply->error() == QNetworkReply::NoError)
                        {
                            info.cover_pix = QPixmap::fromImage(QImage::fromData(coverReply->readAll()));
                            if (info.cover_pix.isNull()) {
                                qDebug() << "封面图加载失败";
                            } else {
                                //  qDebug() << "成功加载封面图";

                            }



                            QUrl hover_CoverPix(QString("https:"+info.hover_cover_path));
                            //  qDebug()<<"hover cover pix rerequest";
                            QNetworkRequest hoverRequest(hover_CoverPix);
                            QNetworkReply *hoverReply = m_manager->get(hoverRequest);
                            connect(hoverReply,&QNetworkReply::finished,this,[this,hoverReply,info,infotype]()mutable
                                    {

                                        if(hoverReply->error() == QNetworkReply::NoError)
                                        {
                                            info.hover_cover_pix = QPixmap::fromImage(QImage::fromData(hoverReply->readAll()));
                                            if(!info.hover_cover_pix.isNull())
                                            {
                                                //   qDebug()<<"加载悬停图片成功";
                                            }
                                            else
                                            {
                                                qDebug()<<"获取悬停图片 失败 is null";
                                            }

                                            pendingRequests--;

                                            //  qDebug()<<"pendingRequests-- 目前== " <<pendingRequests;


                                            if (infotype == InfoType::Fanju)
                                                list_loveInfo.append(info);
                                            else if (infotype == InfoType::GuoChuang)
                                                list_GuoCInfo.append(info);
                                            else if(infotype == InfoType::TV)
                                                list_TV.append(info);
                                            else if(infotype == InfoType::Movie)
                                                list_Movie.append(info);
                                            else if(infotype == InfoType::Documentary)
                                                list_Documentary.append(info);
                                            else if(infotype == InfoType::TVMore)
                                                list_TVMore.append(info);


                                            emit Info_i(cnt_i++, info, infotype); // 发送已处理信息

                                            if (pendingRequests == 0)
                                            {
                                                if (infotype == InfoType::Fanju)
                                                    emit finshed_Info(list_loveInfo, infotype);
                                                else if (infotype == InfoType::GuoChuang)
                                                    emit finshed_Info(list_GuoCInfo, infotype);
                                                else if (infotype == InfoType::TV)
                                                    emit finshed_Info(list_TV, infotype);
                                                else if (infotype == InfoType::Movie)
                                                    emit finshed_Info(list_Movie, infotype);
                                                else if (infotype == InfoType::Documentary)
                                                    emit finshed_Info(list_Documentary, infotype);
                                                else if (infotype == InfoType::TVMore)
                                                    emit finshed_Info(list_TVMore, infotype);

                                                cnt_i = 0;
                                                pendingRequests = 0;
                                                //  qDebug() << "已完成初始化信息一个" << list_GuoCInfo.size() << list_loveInfo.size();
                                            }
                                        }

                                        hoverReply->deleteLater();

                                    });

                        }

                        coverReply->deleteLater();

                    });

                }




            }
        }
        else //单独处理 Hot 情况
        {
            for(int i = firstRow+1;i<=lastRow;i++)
            {
                fanjuInfo info;
                QString cover_path = sheet->read(i,5).toString();
                quint16 index = cover_path.indexOf("@");
                cover_path = cover_path.left(index);

                info.title = sheet->read(i,6).toString();
                info.UPName = sheet->read(i,7).toString();
                info.play_count = sheet->read(i,8).toInt();
                info.danmu_count = sheet->read(i,9).toInt();

                pendingRequests++;  // 网络请求计数

                //  qDebug()<<"pendingRequests++ 目前== " <<pendingRequests;




                // 获取封面图片的网络请求
                {
                    // 发送封面图请求
                    QUrl coverUrl(QString("https:" + cover_path));
                    //  qDebug() << "封面图请求：" << coverUrl.toString();
                    QNetworkRequest coverRequest(coverUrl);


                    QNetworkReply *coverReply = m_manager->get(coverRequest);
                    connect(coverReply, &QNetworkReply::finished, this, [this, coverReply, info, infotype]() mutable {
                        if (coverReply->error() == QNetworkReply::NoError)
                        {
                            info.cover_pix = QPixmap::fromImage(QImage::fromData(coverReply->readAll()));
                            if (info.cover_pix.isNull()) {
                                qDebug() << "封面图加载失败";
                            } else {
                                //  qDebug() << "成功加载封面图";

                            }


                            pendingRequests--;
                            if (infotype == InfoType::Hot)
                                list_Hot.append(info);

                            emit Info_i(cnt_i++, info, infotype); // 发送已处理信息

                            if (pendingRequests == 0)
                            {
                                if(infotype == InfoType::Hot)
                                {
                                    emit finshed_Info(list_Hot,InfoType::Hot);
                                }

                                cnt_i = 0;
                                pendingRequests = 0;
                                  qDebug() << "已完成初始化信息一个" << list_GuoCInfo.size() << list_loveInfo.size();
                            }

                        }
                        else
                            {
                            if(InfoType::Hot)
                            list_Hot.append(info);
                        }

                        coverReply->deleteLater();
                    });




                }

            }
        }
    }


}



