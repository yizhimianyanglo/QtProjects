#include "customthread.h"

CustomThread::CustomThread(QObject *parent):QThread(parent)
{
    m_isRunning = true;
}

CustomThread::~CustomThread()
{
    stopThread();  // 确保线程停止
    wait();        // 等待线程结束
}

void CustomThread::stopThread()
{
    if (m_isRunning) {
        m_isRunning = false;
        if (!wait(3000)) { // 等待最多3秒
            terminate();    // 如果线程没有及时结束，强制终止
            wait();        // 确保线程完全停止
        }
    }
}

//start 线程的时候会调用这个run函数
void CustomThread::run()
{
    while(m_isRunning)
    {
        if (!m_isRunning) break;  // 添加额外的检查点
        msleep(1000);
        emit threadTimerout();//发出信号
    }
}
