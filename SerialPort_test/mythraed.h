#ifndef MYTHRAED_H
#define MYTHRAED_H

#include <QMutex>
#include <QObject>

class MyThraed : public QObject
{
    Q_OBJECT
public:
    explicit MyThraed(QObject *parent = nullptr);

    //任务函数
    void doWork();

    void stop();
signals:
    void finsh();
private:
    volatile bool m_stop;
    QMutex m_mutex;
};

#endif // MYTHRAED_H
