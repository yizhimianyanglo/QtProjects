#ifndef CUSTOMTHREAD_H
#define CUSTOMTHREAD_H

#include <QThread>

class CustomThread : public QThread
{
    Q_OBJECT
public:
    explicit CustomThread(QObject *parent = nullptr);
    ~CustomThread();
    void stopThread();

signals:
    void threadTimerout();

protected:
    void run() override;

private:
    bool m_isRunning;
};

#endif // CUSTOMTHREAD_H
