#ifndef MENU_H
#define MENU_H

#include <QWidget>

class QToolButton;

class Menu : public QWidget
{
    Q_OBJECT
public:
    explicit Menu(QWidget *parent = nullptr);
    ~Menu();


    void initMenu();

    QWidget* getWidgetMenu();


signals:
    //最小化窗口-信号
    void showMin();
    //最大化窗口-信号
    void showMax();
    //还原窗口-信号
    void showNormal();
    //关闭窗口-信号
    void showClose();
    //去实时数据页面-信号

private:



};

#endif // MENU_H
