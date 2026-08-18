#ifndef MYTCPSOCKET_H
#define MYTCPSOCKET_H

#include <QTcpSocket>
#include <QWidget>

class MyTcpSocket : public QWidget
{
    Q_OBJECT
public:
    explicit MyTcpSocket(QWidget *parent = nullptr);
    void initConnect(QString ip,quint16 port);

signals:
    void connectServerOK();
    void updateData(double*Data);
    void updateFaultdetectAutoFeedingType(int);

private:
    QTcpSocket *m_tcp;
    double Data[13];
};

#endif // MYTCPSOCKET_H
