#include "mythraed.h"
#include "qdebug.h"
#include <QMutexLocker>
#include<QThread>


MyThraed::MyThraed(QObject *parent) : QObject(parent), m_stop(false) {}

void MyThraed::stop() {
    QMutexLocker locker(&m_mutex);
    m_stop = true;
}
void MyThraed::doWork()
{
    qDebug()<<"线程地址："<<QThread::currentThreadId();

    while (true) {
        QMutexLocker locker(&m_mutex);
        if (m_stop) {
            m_stop = false;
            break;
        }
        locker.unlock();

        // 模拟发送操作
        emit finsh();
        QThread::msleep(1000); // 模拟延时
    }
}
