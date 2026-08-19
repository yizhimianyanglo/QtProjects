#ifndef LISTBOX_H
#define LISTBOX_H

#include "recitem.h"
#include <QWidget>


struct HomeVideoInfo
{
    QString videoPath;
    QString m_pix;
    QString title;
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

signals:
    void sendResource(QString videoPath,quint32 index);// 发送视频资源信号

public:
    // 存储着homePage 播放页面
    static QList<HomeVideoInfo> m_homeListVideo;  // 每个视频的信息
    /* 初始化 homePage的视频页 */
    void iniHomePage();

    void iniJieMian();



private:
    Ui::ListBox *ui;

    QString str = "widget_";

    QList<RecItem*> recItems;
};

#endif // LISTBOX_H
