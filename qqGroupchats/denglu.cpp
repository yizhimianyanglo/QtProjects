#include "denglu.h"
#include "ui_denglu.h"
#include"widget.h"

#include<QIcon>
#include <QToolButton>
#include<QCloseEvent>

denglu::denglu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::denglu)
{
    ui->setupUi(this);

    connect(this,&QWidget::destroyed,[=]()
            {
        qDebug()<<"333";
    });

    this->setWindowIcon(QIcon(":/imd/QQ.png"));//设置图标

    //将每个人(用户）用容器储存起来


    //设置名称
    this->setWindowTitle("qq 2025");

    for(int i=0;i<=5;i++) //图片数量可以用循环加载 提高扩展性
    {
        QString name=QString(":/imd/%1.jpg").arg(i+1);

        QToolButton *btn=new QToolButton(this);
        //加载图片
        btn->setIcon(QPixmap(name));
        //设置图标大小
        btn->setIconSize(QSize(80,80));
        //设置网名
        btn->setText(QString("用户%1").arg(i+1));
        //设置为透明
        btn->setAutoRaise(true);

        // 设置显示样式
        btn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);//Qt::ToolButtonTextBesideIcon图标在左，文字在右（横向排列）

        ui->vlayout->addWidget(btn);
        vector.push_back(btn); //每个用户(按钮)储存起来

        IsShow.push_back(false);
        widgetList.push_back(nullptr);
    }


    //给每个按钮绑定信号槽. 点击哪个按钮就会弹出聊天框
    for(int i=0;i<=5;i++)
    {
//[this, i]() —— 只按值捕获 i，按 this 指针访问类成员 this 表示你可以访问当前类的成员变量和函数（如 IsShow, widgetList 等）
        //引用的方式: i是按引用捕获，但引用实质是访问地址 同一个i到最后i=5，而是直接用了原变量的地址 原变量地址上的值是5
        connect(vector[i], &QToolButton::clicked, [this, i]() // 注意这里捕获 this 和 i 的值
                {
                    if (IsShow[i] == false)
                    {
                        Widget *widget = new Widget(nullptr, vector[i]->text());
                        widget->setWindowTitle(vector[i]->text());
                        widget->setWindowIcon(vector[i]->icon());
                        IsShow[i] = true;
                        widgetList[i] = widget;

                        //连接窗口关闭信号，用于更新状态
                         /*Qt 会执行以下操作：
                                发送 QCloseEvent 给这个窗口；
                                    如果没有被忽略（默认是接受），就会继续执行关闭逻辑；
                                        最后会调用：widget->deleteLater();所以你不需要再手动调用 deleteLater()。 */
                        connect(widget,&QWidget::destroyed,[=]() //destroyed 信号 仅在对象被 delete 时触发。
                                {
                            IsShow[i]=false;
                           // qDebug()<<"6666";
                        });

                        widget->show();
                    }
                });


       // connect(vector[i], &QToolButton::clicked, [&]() //按&方式打印的i是地址
       //    {  qDebug()<<i<<" ";  }); // 最终会导致：点击事件是构造完之后进行的,所以当你点击时,你点击的每个用户他们的vector[i]都一样
    }
}

denglu::~denglu()
{
    delete ui;
}
