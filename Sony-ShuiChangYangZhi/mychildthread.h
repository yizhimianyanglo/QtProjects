#ifndef MYCHILDTHREAD_H
#define MYCHILDTHREAD_H

#include <QObject>
#include <QTimer>
#include <QSqlDatabase>

class MyChildThread : public QObject
{
    Q_OBJECT
public:
    explicit MyChildThread(QObject *parent = nullptr);
    //检测硬件和PC连接服务器的状态
    void WorkConnectServerStatus();

    void stop();

signals:
    void WorkConnectTypeSignal(int YJfd,int PCfd);
    void databaseError(const QString &message);

private:
    QTimer *timer;
    QSqlDatabase db;
};

#endif // MYCHILDTHREAD_H
