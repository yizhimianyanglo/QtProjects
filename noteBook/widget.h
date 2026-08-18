#ifndef WIDGET_H   //防止文件重命名
#define WIDGET_H

#include <QFile>
#include<QMap>
#include <QWidget>

QT_BEGIN_NAMESPACE  //确保其库中的类不会与其他库中的同名类名和函数冲突
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT //当你在Qt中定义一个类时，如果这个类继承自QObject 或 其子类时,并且你想使用Qt的信号和槽机制、国际化、属性系统或其他Qt元对象系统提供的功能
             // 就必须在类中包含 Q_OBJECT 宏

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    QMap<QString,QStringConverter::Encoding>mp;
    void oncurrentIndexChanged();
    void onCursorPositionChanged();

    void zoomIn();//放大
    void zoomOut();

    bool eventFilter(QObject *watched,QEvent *event);
    bool flage=false;

private slots:
    void on_btnOpenfile_clicked();

    void on_btnSaveFile_clicked();

    void on_btnCloseFile_clicked();



private:
    Ui::Widget *ui;

    QFile file;
};
#endif // WIDGET_H
