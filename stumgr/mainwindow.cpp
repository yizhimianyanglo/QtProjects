#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"page_login.h"
#include"stusql.h"
#include <QMessageBox>
#include<QTabBar>
#include<QTableWidgetItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->btn_data->setEnabled(false);

    m_dlgLogin.show();

    auto f=[&](){

        this->show();
    };
    connect(&m_dlgLogin,&Page_Login::sendLoginSuccess,this,f);

    // 当表格中某个单元格的内容发生变化时会自动发出。
   // connect(ui->tableWidget,&QTableWidget::cellChanged,this,&MainWindow::on_updateslots);


     m_stusql.init();

    // 设置 treeWidget 只有一列，并隐藏标题
    ui->treeWidget->setColumnCount(1);
    ui->treeWidget->header()->hide();

    QTreeWidgetItem *item=new QTreeWidgetItem(QStringList("学生信息管理系统"));
    ui->treeWidget->addTopLevelItem(item); //添加根节点

    QTreeWidgetItem *p1=new QTreeWidgetItem(QStringList("学生管理"));
    item->addChild(p1);

    QTreeWidgetItem *p2=new QTreeWidgetItem (QStringList("管理员管理"));
    item->addChild(p2);

    ui->treeWidget->expandAll();//默认全部展开

    styleSheet();


    //
    ui->tableWidget->setColumnCount(8);
    ui->tableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);//. 禁用水平滚动条
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); //. 自动调整列宽以填满表格宽度
    ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"序号"<<"姓名"<<"年龄"<<"年级"<<"班级"<<"学生id"<<"电话号码"<<"微信");



    int cnt=m_stusql.getStuCnt();

    ui->tableWidget->setRowCount(cnt+1);

    QList<StuInfo> l=m_stusql.getPageStu(1,cnt);

    for(int i=0;i<l.size();i++)
    {
        ui->tableWidget->setItem(i,0,new QTableWidgetItem(QString::number(i+1)));
        ui->tableWidget->setItem(i,1,new QTableWidgetItem(l[i].name));
        ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(l[i].age)));
        ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(l[i].grade)));
        ui->tableWidget->setItem(i,4,new QTableWidgetItem(QString::number(l[i].student_class)));
        ui->tableWidget->setItem(i,5,new QTableWidgetItem(QString::number(l[i].studentid)));
        ui->tableWidget->setItem(i,6,new QTableWidgetItem(l[i].phone));
        ui->tableWidget->setItem(i,7,new QTableWidgetItem(l[i].wechat));
    }

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btn_quit_clicked()
{
    exit(0);
}

 // 数据模拟
void MainWindow::on_btn_data_clicked()
{
    qDebug()<<"数据模拟";
    return;
    m_stusql.dataMoNi();
}

void MainWindow::styleSheet()
{
    // 退出按钮样式表
    ui->btn_quit->setStyleSheet(
        "QPushButton {"
        "background-color: #008CBA;"
        "color: white;"
        "border: none;"
        "}"
        "QPushButton:hover {"
        "background-color: #007399;" // 鼠标悬停时的背景色
        "}"
        "QPushButton:pressed {"
        "background-color: #005f7a;" // 按下状态的背景色
        "}"
        "QPushButton:disabled {"
        "background-color: #cccccc;" // 禁用状态的背景色
        "color: #666666;"
        "}");

    // 最顶部的标题
    ui->widget->setStyleSheet(
        "background-color: #005f7a;"
        );


    // 数据模拟 搜索一行
    ui->widget_4->setStyleSheet(
        " QPushButton{"
        "background-color: #117192;"
        "color: white;"
        "}"
        );


    ui->treeWidget->setStyleSheet(

        "background-color: #4F9AB3;"
        "color: white;"

        " QTreeWidget::item {"
        "height: 25px;" /* 每个项的高度 */
        " padding: 2px;" /* 内边距 */
        " border: 1px solid transparent;" /* 透明边框 */
        " }"

        " QTreeWidget::item:hover {"
        " background: #e6f3ff;" /* 鼠标悬停时的背景色 */
        "border: 1px solid #cce0ff; "/* 鼠标悬停时的边框颜色 */
        " }"

        " QTreeWidget::item:selected {"
        "background: #0078d4; "/* 选中状态的背景色 */
        " color: white; "/* 选中状态的文字颜色 */
        "  }"
        );
}

// 搜索
bool MainWindow::on_btn_sousuo_clicked()
{
    QString name=ui->lineEdit->text();
    if(name=="" ||  name==" ")
    {
        ui->tableWidget->clear();
        ui->tableWidget->setColumnCount(8);
        ui->tableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);//. 禁用水平滚动条
        ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); //. 自动调整列宽以填满表格宽度
        ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"序号"<<"姓名"<<"年龄"<<"年级"<<"班级"<<"学生id"<<"电话号码"<<"微信");
        int cnt=m_stusql.getStuCnt();
        ui->tableWidget->setRowCount(cnt+1);
        QList<StuInfo> l=m_stusql.getPageStu(1,cnt);

        for(int i=0;i<l.size();i++)
        {
            ui->tableWidget->setItem(i,0,new QTableWidgetItem(QString::number(i+1)));
            ui->tableWidget->setItem(i,1,new QTableWidgetItem(l[i].name));
            ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(l[i].age)));
            ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(l[i].grade)));
            ui->tableWidget->setItem(i,4,new QTableWidgetItem(QString::number(l[i].student_class)));
            ui->tableWidget->setItem(i,5,new QTableWidgetItem(QString::number(l[i].studentid)));
            ui->tableWidget->setItem(i,6,new QTableWidgetItem(l[i].phone));
            ui->tableWidget->setItem(i,7,new QTableWidgetItem(l[i].wechat));
        }
        return true;
    }
    else
    {
        stusql stu;
        QList<StuInfo>l=stu.selectStu(name);
        if(l.isEmpty()) // 列表为空 -- true
        {
            QMessageBox::about(this,"查询","查无此人");
            return false;
        }
        ui->tableWidget->clear();
        ui->tableWidget->setColumnCount(8);
        //Scroll Bar Always Off 滚动条始终关闭
        ui->tableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);//. 禁用水平滚动条
        ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); //. 自动调整列宽以填满表格宽度
        ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"序号"<<"姓名"<<"年龄"<<"年级"<<"班级"<<"学生id"<<"电话号码"<<"微信");

        // ✅ 关键点 1: 设置正确的行数
        ui->tableWidget->setRowCount(l.size());

        for(int i=0;i<l.size();i++)
        {
            ui->tableWidget->setItem(i,0,new QTableWidgetItem(QString::number(i+1)));
            ui->tableWidget->setItem(i,1,new QTableWidgetItem(l[i].name));
            ui->tableWidget->setItem(i,2,new QTableWidgetItem(QString::number(l[i].age)));
            ui->tableWidget->setItem(i,3,new QTableWidgetItem(QString::number(l[i].grade)));
            ui->tableWidget->setItem(i,4,new QTableWidgetItem(QString::number(l[i].student_class)));
            ui->tableWidget->setItem(i,5,new QTableWidgetItem(QString::number(l[i].studentid)));
            ui->tableWidget->setItem(i,6,new QTableWidgetItem(l[i].phone));
            ui->tableWidget->setItem(i,7,new QTableWidgetItem(l[i].wechat));
        }

        return true;
    }
}

// 添加学生
void MainWindow::on_btn_add_clicked()
{
    if(addStuIs==false)
    {
        addStuIs=true;
        ui->btn_add->setText("提交");
        ui->tableWidget->clear();
        ui->tableWidget->setColumnCount(8);
        ui->tableWidget->setRowCount(1);

        //Scroll Bar Always Off 滚动条始终关闭
        ui->tableWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);//. 禁用水平滚动条
        ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch); //. 自动调整列宽以填满表格宽度
        ui->tableWidget->setHorizontalHeaderLabels(QStringList()<<"序号"<<"姓名"<<"年龄"<<"年级"<<"班级"<<"学生id"<<"电话号码"<<"微信");
    }
    else
    {
        addStuIs=false;
        StuInfo stu;

        // 固定读取第 0 行
        int row = 0;

        // 逐个读取单元格内容并赋值给结构体成员
        bool ok;
        if(ui->tableWidget->item(row, 1)->text().isEmpty())
        {
            ui->btn_add->setText("增加单个学生");
            return;
        }
        stu.name = ui->tableWidget->item(row, 1)->text();
        if(ui->tableWidget->item(row, 2)->text().isEmpty())
        {
            ui->btn_add->setText("增加单个学生");
            return;
        }
        stu.age = ui->tableWidget->item(row, 2)->text().toInt(&ok);
        if(ui->tableWidget->item(row, 3)->text().isEmpty())
        {
            ui->btn_add->setText("增加单个学生");
            return;
        }
        stu.grade = ui->tableWidget->item(row, 3)->text().toInt(&ok);
        if(ui->tableWidget->item(row, 4)->text().isEmpty())
        {
            ui->btn_add->setText("增加单个学生");
            return;
        }
        stu.student_class = ui->tableWidget->item(row, 4)->text().toInt(&ok);
        if(ui->tableWidget->item(row, 5)->text().isEmpty())
        {
            ui->btn_add->setText("增加单个学生");
            return;
        }
        stu.studentid = ui->tableWidget->item(row, 5)->text().toInt(&ok);

        if(ui->tableWidget->item(row, 6)->text().isEmpty())
        {
            stu.phone =QString("无");
        }
        else
            stu.phone = ui->tableWidget->item(row, 6)->text();

        if(ui->tableWidget->item(row, 7)->text().isEmpty())  stu.wechat =QString("无");
        else
            stu.wechat = ui->tableWidget->item(row, 7)->text(); // 如果有微信这一列

        qDebug()<<stu.name<<" "<<stu.studentid;

        if( m_stusql.isStu(stu)==true)
        {

            QMessageBox::about(this,"提示","该学生已存在");
            return;
        }

        if( m_stusql.addStu(stu))
        {
            QMessageBox::about(this,"添加","添加成功");
        }
        else
        {
            QMessageBox::about(this,"添加","添加失败");
        }
    }
}



// 删除  表格 QList 数据库
void MainWindow::on_btn_del_clicked()
{
    int row=ui->tableWidget->currentRow(); // 行从0开始
    //qDebug()<<row;

    if(row==-1)
    {
        return;
    }
    QTableWidgetItem *item= ui->tableWidget->item(row,5); // 第5列是学生id 每个学生的id是唯一的
    if (!item) {
        QMessageBox::warning(this, "错误", "无法获取学生ID");
        return;
    }
    //qDebug()<<item->text().toInt();

    if(m_stusql.delStu(item->text().toInt()))
    {
        ui->tableWidget->removeRow(row);
        update();
         QMessageBox::about(this,"提示","删除成功");
    }
    else
    {
        QMessageBox::warning(this,"提醒","删除失败");
    }

}

// 修改学生
void MainWindow::on_btn_update_clicked()
{
    int row = ui->tableWidget->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选中要修改的学生行");
        return;
    }

    StuInfo stu;
    QTableWidgetItem* item;
    bool ok;

    // 姓名
    item = ui->tableWidget->item(0, 1);
    if (!item || item->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "姓名不能为空");
        return;
    }
    stu.name = item->text();

    // 年龄
    item = ui->tableWidget->item(0, 2);
    if (!item || item->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "年龄不能为空");
        return;
    }
    stu.age = item->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "提示", "请输入有效的年龄数字");
        return;
    }

    // 年级
    item = ui->tableWidget->item(0, 3);
    if (!item || item->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "年级不能为空");
        return;
    }
    stu.grade = item->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "提示", "请输入有效的年级数字");
        return;
    }

    // 班级
    item = ui->tableWidget->item(0, 4);
    if (!item || item->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "班级不能为空");
        return;
    }
    stu.student_class = item->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "提示", "请输入有效的班级数字");
        return;
    }

    // 学生ID
    item = ui->tableWidget->item(0, 5);
    if (!item || item->text().isEmpty()) {
        QMessageBox::warning(this, "提示", "学生ID不能为空");
        return;
    }
    stu.studentid = item->text().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "提示", "请输入有效的学生ID");
        return;
    }

    // 电话号码
    item = ui->tableWidget->item(0, 6);
    stu.phone = item ? item->text() : "无";

    // 微信
    item = ui->tableWidget->item(0, 7);
    stu.wechat = item ? item->text() : "无";

    // 删除原行并插入新行
    ui->tableWidget->removeRow(row);
    ui->tableWidget->insertRow(row);

    if (m_stusql.UpdateStuInfo(stu)) {
        QMessageBox::information(this, "成功", "学生信息已更新");
    } else {
        QMessageBox::critical(this, "错误", "更新失败，请检查输入或数据库连接");
    }

    // 设置单元格内容
    ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1)));
    ui->tableWidget->setItem(row, 1, new QTableWidgetItem(stu.name));
    ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::number(stu.age)));
    ui->tableWidget->setItem(row, 3, new QTableWidgetItem(QString::number(stu.grade)));
    ui->tableWidget->setItem(row, 4, new QTableWidgetItem(QString::number(stu.student_class)));
    ui->tableWidget->setItem(row, 5, new QTableWidgetItem(QString::number(stu.studentid)));
    ui->tableWidget->setItem(row, 6, new QTableWidgetItem(stu.phone));
    ui->tableWidget->setItem(row, 7, new QTableWidgetItem(stu.wechat));

}



