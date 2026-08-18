#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include"page_login.h"
#include<stusql.h>


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    stusql  m_stusql;


private slots:
    void on_btn_quit_clicked();

    void on_btn_data_clicked();

    bool on_btn_sousuo_clicked();

    void on_btn_add_clicked();

    void on_btn_del_clicked();

    void on_btn_update_clicked();



private:
    Ui::MainWindow *ui;
     Page_Login m_dlgLogin;

    void styleSheet();

     bool addStuIs=false;

    void  setupAddStudentTable();// 初始化表格用于添加学生
     bool validateInput(StuInfo& stu, QStringList& missingFields);// 验证输入并填充 StuInfo





};
#endif // MAINWINDOW_H
