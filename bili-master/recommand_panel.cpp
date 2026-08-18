#include "recommand_panel.h"
#include <QHBoxLayout>
#include <QStackedLayout>
#include "net_image_label2.h"
#include <QStackedWidget>
#include <QPushButton>
#include <QTextEdit>
#include <QTextBlock>
#include <QTextList>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "play_item.h"
#include <QScrollArea>
#include <QScrollBar>
#include <QUrlQuery>
#include <QNetworkCookieJar>
#include <QNetworkCookie>

#include "main_window.h"
#include "app.h"

RecommandPanel::RecommandPanel(QWidget *parent)
    : QScrollArea{parent}
{

}

void RecommandPanel::init() {
    top_widget_ = new QWidget;
    QNetworkRequest request(QUrl("https://api.bilibili.com/x/web-interface/wbi/index/top/feed/rcmd?fetch_idx=1"));
    manager_.setCookieJar(new QNetworkCookieJar(&manager_)); // 启用 Cookie 管理
    QNetworkReply *reply = manager_.get(request);
    connect(reply, &QNetworkReply::finished, [this, reply, request]() {
        if (reply->error() == QNetworkReply::NoError) {

            // 获取响应的 Cookie
            QList<QNetworkCookie> cookies = manager_.cookieJar()->cookiesForUrl(request.url());
            for (const QNetworkCookie &cookie : cookies) {
                qDebug() << "Cookie:" << cookie.name() << "=" << cookie.value();
            }

            auto data = reply->readAll();
            QString s = QString::fromUtf8(data);
            QJsonDocument document = QJsonDocument::fromJson(s.toUtf8());
            if (!document.isObject()) {
                reply->deleteLater();
                return;
            }

            auto jdata = document["data"].toObject()["item"].toArray();
            for (int i = 0; i < jdata.size(); i++) {
                PlayData d;
                d.fromJson(jdata[i].toObject());
                datas_.push_back(d);
            }

            int rows_count = datas_.size()/4;
            top_widget_->setFixedHeight(rows_count * 260);

            for (int row = 0; row < datas_.size()/4; row++) {
                QWidget *w = new QWidget(this);
                // w->setFixedHeight(230);
                auto parent = parentWidget()->parentWidget();
                // w->setFixedWidth(parent->width() - 120);
                // w->setFixedHeight(w->width()*16/9);
                w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                QHBoxLayout * l = new QHBoxLayout;
                l->setSpacing(20);
                for (int j = row*4; j < (row+1)*4 && j < datas_.size(); j++) {
                    PlayItem *item = new PlayItem(this);
                    item->init(datas_[j]);
                    l->addWidget(item);
                }
                w->setLayout(l);
                items_.push_back(w);
                layout_->addWidget(w, Qt::AlignTop);
            }
            layout_->addStretch(1);
        }
        reply->deleteLater();
        setWidget(top_widget_);
        update();
    });


    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    layout_ = new QVBoxLayout(top_widget_);
    top_widget_->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);
    layout_->setContentsMargins(20, 20, 20, 20);
    layout_->setSpacing(40);
    top_widget_->setFixedHeight(230);
    top_widget_->setLayout(layout_);
    auto scrollBar = verticalScrollBar();
    scrollBar->setStyleSheet("QScrollBar:vertical{background-color:transparent}"
                             "QScrollBar::handle{"
                             "background-color:#46494e;"
                             "border-radius:5px;"
                             "}"
                             "QScrollBar::handle:hover{"
                             "    background-color:#595d63;"
                             "}"
                             "QScrollBar::sub-page{"
                             "    background-color:transparent;"
                             "}"
                             "QScrollBar::add-page{"
                             "    background-color:transparent;"
                             "}"
                             "QScrollBar::sub-line{"
                             "    background-color:transparent;"
                             "}"
                             "QScrollBar::add-line{"
                             "    background-color:transparent;"
                             "}");
    scrollBar->setCursor(Qt::PointingHandCursor);
    scrollBar->setFixedWidth(10);

    QObject::connect(scrollBar, &QScrollBar::valueChanged, [scrollBar, this]() {
        if (scrollBar->value() == scrollBar->maximum()) {
            qDebug() << "滚动条已经滚动到末尾";
            onScrollBottom();
        }
    });

    connect(App::getInstance().getMainWindow(), &MainWindow::resized, [this](QResizeEvent *ev) {
        auto parent = parentWidget()->parentWidget();
        auto w = parent->width();
        top_widget_->setFixedWidth(w - 80);
        top_widget_->setFixedHeight(w*15/9);
        qDebug() << "size:" << parent->size();
        for (auto  item : items_) {
            // item->setFixedWidth(w - 120);
            // item->setFixedHeight(w*16/9);
        }
        // top_widget_->setStyleSheet("QWidget{border:2px solid red;}");
        update();

    });


    recmd_refresh_outter_ = new QPushButton(this);
    recmd_refresh_outter_->setStyleSheet("QPushButton{background-color:#242628;border-radius:8px;}QPushButton:hover{background-color:#2f3134}");
    recmd_refresh_outter_->setFixedSize(46, 46);
    recmd_refresh_outter_->setToolTip("我要开播");
    recmd_refresh_btn_ = new QPushButton(recmd_refresh_outter_);
    recmd_refresh_btn_->setFixedSize(28, 28);
    recmd_refresh_btn_->setCursor(Qt::PointingHandCursor);
    recmd_refresh_btn_->move(9, 9);
    recmd_refresh_btn_->setStyleSheet("QPushButton{border-image:url(:res/images/bi/refresh2.png)}");
    recmd_refresh_outter_->setVisible(true);

}

void RecommandPanel::onScrollBottom() {
    fetch_count_++;
    auto url = QUrl("https://api.bilibili.com/x/web-interface/wbi/index/top/feed/rcmd");

    // qDebug() << "url:" << request.url().toString();

    QUrlQuery query;
    query.addQueryItem("fetch_idx", QString::number(fetch_count_));
    url.setQuery(query);
    QNetworkRequest request(url);
    request.setAttribute(QNetworkRequest::CacheLoadControlAttribute, QNetworkRequest::AlwaysNetwork); // 禁用缓存
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36");
    request.setRawHeader("Accept", "application/json");
    request.setRawHeader("Cache-Control", "max-age=0");
    request.setRawHeader("Pragma", "no-cache");
    QNetworkReply *reply = manager_.get(request);
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            auto data = reply->readAll();

            QString s = QString::fromUtf8(data);
            qDebug()<< s;
            QJsonDocument document = QJsonDocument::fromJson(s.toUtf8());
            if (!document.isObject()) {
                reply->deleteLater();
                return;
            }
            std::vector<PlayData> datas;
            auto jdata = document["data"].toObject()["item"].toArray();
            for (int i = 0; i < jdata.size(); i++) {
                PlayData d;
                d.fromJson(jdata[i].toObject());
                datas.push_back(d);
                datas_.push_back(d);
            }

            int rows_count = datas_.size()/4;
            top_widget_->setFixedHeight(rows_count * 260);

            for (int row = 0; row < datas.size()/4; row++) {
                QWidget *w = new QWidget(this);
                auto parent = parentWidget()->parentWidget();
                w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
                QHBoxLayout * l = new QHBoxLayout;
                l->setSpacing(20);
                for (int j = row*4; j < (row+1)*4 && j < datas.size(); j++) {
                    PlayItem *item = new PlayItem(this);  //一个play_item  包含封面图片。视频
                    item->init(datas[j]);
                    l->addWidget(item);
                }
                w->setLayout(l);
                items_.push_back(w);
                layout_->addWidget(w, Qt::AlignTop);
            }
            layout_->addStretch(1);
        }
        reply->deleteLater();
        setWidget(top_widget_);
        update();
    });
}

void RecommandPanel::resizeEvent(QResizeEvent *ev) {
    recmd_refresh_outter_->setVisible(true);
    recmd_refresh_outter_->move(width() - 58, height() - 98);
}
