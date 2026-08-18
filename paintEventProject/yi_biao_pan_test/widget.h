#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    int redValue;
    int greenValue;
    int blueValue;
    int redValue_2;
    int greenValue_2;
    int blueValue_2;

    int leftWidth;
    int leftHeight;

    double angle; //一个小刻度的值
    QTimer *start;
    double startAngle;
    bool mark;
    double ans=0;

    int yuanvalue=0;


public slots:
    void ColorValueChanged(int value);

private:
    Ui::Widget *ui;
    void showLeft();
    void showRight();

    //画图事件
    void paintEvent(QPaintEvent *event)override;

    //窗口大小事件
    void resizeEvent(QResizeEvent *e) override;

    //初始化画布
    void initCanvas(QPainter &painteer,int width,int height);

    //画刻度
    void drawScale(QPainter &painter,int radius);

    //画指针
    void drawPointLine(QPainter &painter,int radius);

    //显示单位和值
    void showDanWeiAndValue(QPainter &painter);

    //画外环
    void drawOuterCircle(QPainter &painter,int radius);



};
#endif // WIDGET_H
