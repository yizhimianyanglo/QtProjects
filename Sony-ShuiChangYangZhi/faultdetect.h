#ifndef FAULTDETECT_H
#define FAULTDETECT_H

#include <QWidget>
#include "mypoint.h"

namespace Ui {
class FaultDetect;
}

class FaultDetect : public QWidget
{
    Q_OBJECT

public:
    explicit FaultDetect(QWidget *parent = nullptr);
    ~FaultDetect();

    QPoint getPosition(QWidget * widget,int x, int y);
    void setTWKZmodelType(int type);//设置投喂控制模块

public slots:
    void faultDetect();

protected:
    void paintEvent(QPaintEvent * event)override;
private:
    void init();

private:
    Ui::FaultDetect *ui;
    QTimer *timer;
    int timerCount=1;
    int paintType=2;
    QColor drawColor=QColor(18, 134, 190);
    int TWKZtype=0;
};

#endif // FAULTDETECT_H
